// Copyright (c) theRealThor. All rights reserved.
// SPDX-License-Identifier: MIT

/*
 * This is the firmware for a handwheel compatible with Candle 2.0. To use this, you need to run Candle 2.0 on 
 * your desktop, connect the ESP32 to your dektop via USB and configure Candle 2.0 to use the appropriate 
 * handwheel port to communicate with the ESP. 
 *   
 */

#define HIGH_WATER_MARK_LOOP_SKIP 120

#include "Arduino.h"
#include "Esp.h"
#include <WiFi.h>
#include <SPI.h>
#include <esp_heap_caps.h>
#include <BluetoothSerial.h>

// C99 libraries
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <new>

// local libraries
#include "src/config/config_page.h"
#include "src/logging/SerialLogger.h"
#include "src/display/display_wheel.h"
#include "src/connection_monitor/connection_monitor.h"
#include "src/battery_gauge/battery_gauge.h"
#include "version.h"
#include "src/wheel/wheel.h"
#include "src/status/stack_watch.h"
#include "src/status/status_format.h"

#define AP_ENABLE_PIN 5
#define WIFI_TASK_STACK 2560
#define AP_RETRY_STACK 3072             // retry_WiFi_from_AP: the same work as the connector task, plus starting the access point
#define WIFI_RETRY_ROUND_MS 5000        // pause between rounds of connection attempts
#define AP_RETRY_MS 120000              // in access point mode: how long nobody has used the wheel before it tries the WiFi again
#define TIME_RETRY_MS 60000             // pause between requests to the time server when it did not answer
#define LOW_HEAP_BYTES (12 * 1024)  // free internal heap below this makes the status "warn". Not a percentage: Bluetooth and
                                    // Wi-Fi permanently take most of the heap (about 26 KB free after the boot, 20 KB with a
                                    // Bluetooth client and WiFi, 36 KB with the client and WiFi paused).

/**
+ * @brief Note on the UART clock. On the original ESP32 (and the ESP32-S2) the Arduino core runs the UART from the 
+ * 1 MHz REF_TICK clock for baud rates up to 250000, so the rate does not change with the CPU frequency. The 
+ * communication with Candle2 and the bridge needs 230400 baud, and with REF_TICK there we saw corrupted and 
+ * garbled characters that go away when the UART runs from the 80 MHz APB clock instead. Since core 3.3.0 the 
+ * clock can be selected: HostLink calls Serial.setClockSource(UART_CLK_SRC_APB) before every Serial.begin(), so 
+ * the core does not need to be patched any more. The firmware therefore requires core 3.3.0 or newer.
+ * @remarks The APB clock is 80 MHz as long as the CPU runs at 80 MHz or faster. If you ever lower the CPU 
+ * frequency below that, the baud rate follows it.
+ */

static Config config;
Wheel *wheel = NULL;
TaskHandle_t wifi_task = NULL;
BluetoothSerial bt;
static bool has_wifi = true;
static bool config_mode = false;
static bool ap_only = false;       // configuration mode fell back to the access point: no WiFi station, so no connector task (until retry_WiFi_from_AP joins the WiFi)
static volatile bool wifi_paused = false;   // the WiFi station is down on purpose while a Bluetooth client is connected
static TaskHandle_t ap_retry_task = NULL;

/**
 * @brief Logs the heap: free internal heap now, the lowest it has been, and the largest block that could be 
 * allocated. A WiFi (re)start needs several blocks of a few KB, so the largest block says more about its chances than the 
 * free total does.
 * @param what - what the numbers belong to
 */
static void log_heap(const char* what)
{
  Logger.Info_f(F("Heap %s: free %u, lowest %u, largest block %u"), what, (unsigned)ESP.getFreeHeap(), 
    (unsigned)ESP.getMinFreeHeap(), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));
}

/**
 * @brief Task runner keeping the Wifi connection up. Every second it checks the connection and, if it is 
 * down, tries to (re)connect (a round of up to 6 attempts, at most every WIFI_RETRY_ROUND_MS). It runs for the lifetime 
 * of the firmware and never returns.
 * 
 * With config.pause_wifi_with_bt, the WiFi station is taken down while a Bluetooth client is connected. That gives its
 * memory back (WiFi uses about 24 KB, the Bluetooth connection about 7 KB) and keeps the two from competing for the radio. 
 * The configuration page is for when no host is connected. The rules (all times are set on the configuration page):
 *   - WiFi is paused once a Bluetooth client has been connected for config.wifi_pause_after_s, but not before the time has 
 *     been set from the time server (or config.wifi_time_wait_s have passed since the boot, in case there is no time 
 *     server). The host usually connects within seconds of the boot, long before the time server has answered.
 *   - It resumes after no Bluetooth client has been seen for config.wifi_resume_after_s. The delay keeps a Bluetooth link 
 *     that comes and goes from taking WiFi down and up all the time.
 * Pausing stops the station only. The web server keeps its routes and its listening socket and serves again 
 * once WiFi is back. The access point mode has no connector task and is not affected (until retry_WiFi_from_AP has joined the WiFi).
 * @param args - Task arguments 
 */
void connect_WiFi(void* args)
{
  bool connected = false;       // true once a connection was established; used to word the first message
  bool time_set = false;        // true once the time was set from the time server
  uint32_t last_round = 0;      // when the last round of connection attempts started (0: none yet)
  uint32_t last_time_try = 0;   // when the time server was asked last (0: never)
  uint32_t bt_since = 0;        // when the Bluetooth client appeared (0: none present)
  uint32_t bt_gone_since = 0;   // when the Bluetooth client was last seen to be absent (0: one is present)
  int restart_failures = 0;     // WiFi restarts that failed since the last Bluetooth client

  while(true)
  {  
    uint32_t now = millis();
    bool client = bt.hasClient();
    const uint32_t pause_after = (uint32_t)config.wifi_pause_after_s * 1000UL;      // read every pass: a saved change applies at once
    const uint32_t resume_after = (uint32_t)config.wifi_resume_after_s * 1000UL;
    const uint32_t time_wait = (uint32_t)config.wifi_time_wait_s * 1000UL;
    if(client)
    {
      if(bt_since == 0) bt_since = now;
      bt_gone_since = 0;
    }
    else
    {
      bt_since = 0;
      if(bt_gone_since == 0) bt_gone_since = now;
    }

    if(!wifi_paused)
    {
      if(config.pause_wifi_with_bt && client && now - bt_since >= pause_after && (time_set || now >= time_wait))
      {
        log_heap("before pausing WiFi");
        Logger.Info(F("Bluetooth client connected: pausing WiFi (the configuration page is not available until it leaves)"));
        if(wheel != NULL) wheel->write_status_message(F("WiFi paused while Bluetooth is connected"));
        WiFi.disconnect(true, false);               // keep the stored credentials
        WiFi.mode(WIFI_OFF);
        wifi_paused = true;
        restart_failures = 0;
        log_heap("after pausing WiFi");
      }
    }
    else if(!client && now - bt_gone_since >= resume_after)
    {
      log_heap("before resuming WiFi");
      Logger.Info(F("No Bluetooth client: resuming WiFi"));
      if(wheel != NULL) wheel->write_status_message(F("No Bluetooth client: resuming WiFi"));
      if(WiFi.mode(WIFI_STA))
      {
        config.ApplyWifiSleep();
        wifi_paused = false;
        last_round = 0;                             // connect right away
        log_heap("after resuming WiFi");
      }
      else
      {
        // Not enough memory to start WiFi. Try again, and after 3 failures restart: nothing is connected that a restart 
        // would interrupt, and without WiFi the configuration page cannot be reached at all.
        Logger.Error(F("WiFi did not restart"));
        log_heap("after failed WiFi restart");
        if(++restart_failures >= 3) ESP.restart();
        bt_gone_since = now - resume_after + 5000;  // next try in 5 seconds
      }
    }

    if(wifi_paused)
    {
      vTaskDelay(pdMS_TO_TICKS(1000));
      continue;
    }

    if(WiFi.status() != WL_CONNECTED)
    {
      if(last_round != 0 && now - last_round < WIFI_RETRY_ROUND_MS)
      {
        vTaskDelay(pdMS_TO_TICKS(1000));
        continue;
      }
      last_round = now;
      if(wheel != NULL)
      {
        wl_status_t status = WiFi.status();
        if(status == WL_CONNECTION_LOST) wheel->write_status_message(F("Connection to Wifi %s lost, attempting to reconnect"), config.ssid.c_str());
        else if(status == WL_CONNECT_FAILED) wheel->write_status_message(F("Connection to Wifi %s failed, retrying..."), config.ssid.c_str());
        else if(!connected) wheel->write_status_message(F("Attempting to connect to Wifi %s"), config.ssid.c_str());
      }

      // a fresh set of attempts per round. (The counter used to live outside the loop and was never reset, 
      // so after the first 6 failures in the lifetime of the device every round got a single attempt.)
      int attempts = 0;
      connected = false;
      while (!connected && attempts++ < 6) connected = config.Connect_Wifi();

      if(connected) 
      {
        if(wheel != NULL) wheel->write_status_message(F("Wifi connected to %s: %s"), config.ssid.c_str(), WiFi.localIP().toString().c_str());
        last_time_try = millis();
        time_set = config.InitializeTime() || time_set;
      }
      else
      {
        if(wheel != NULL) wheel->write_status_message(F("Wifi failed to connect to %s"), config.ssid.c_str());
      }
      Logger.Info_f(F("Free heap: %d"), ESP.getFreeHeap()); 
    }
    else if(!time_set && (last_time_try == 0 || now - last_time_try >= TIME_RETRY_MS))
    {
      // Configuration mode joins the WiFi before this task exists, so the connection is up from the start and the 
      // block above never runs. Set the time here instead. Also retries when the time server did not answer.
      if(!connected)
      {
        connected = true;
        if(wheel != NULL) wheel->write_status_message(F("Wifi connected to %s: %s"), config.ssid.c_str(), WiFi.localIP().toString().c_str());
      }
      last_time_try = millis();
      time_set = config.InitializeTime();
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }

  vTaskDelete(NULL);
  wifi_task=NULL;
}

/**
 * @brief Sends the status report if it is due: when forced, when st or the charging state changed, 
 * and at least every 20 seconds. Builds the report from the cached battery status, the heap and the 
 * stack watch, and logs the reason when st is not ok.
 * @param force - true to send now regardless (a Bluetooth client just connected).
 */
static void report_status(bool force)
{
    static const char* last_st = "";
    static uint32_t last_ms = 0; static int last_chg = -2;
    const uint32_t kIntervalMs = 20000;

    HwStatus s;
    if (BatteryGauge::get_instance() != nullptr && BatteryGauge::get_instance()->has_battery_status)
    {
        BatteryStatus_t bs = BatteryGauge::get_instance()->last_battery_status;
        s.bat = (int)bs.state_of_charge;
        s.chg = bs.charging ? 1 : 0;
        s.eta_s = bs.charging ? bs.time_to_full : bs.time_to_empty;
    }
    uint32_t total = ESP.getHeapSize(), freeh = ESP.getFreeHeap();
    s.have_heap = true; s.heap = freeh;
    const char* low_task = nullptr;
    s.stk = StackWatch::scan(10, &low_task);
    s.st = (freeh < LOW_HEAP_BYTES || s.stk > 0) ? "warn" : "ok";   // "err" if you have a real fault source

    uint32_t now = millis();
    bool changed = strcmp(last_st, s.st) != 0 || last_chg != s.chg;
    if (!force && !changed && now - last_ms < kIntervalMs) return;

    char line[128];
    if (format_hw_status(line, sizeof line, s)) HostLink::instance().write_line(line, HostLink::Kind::Status);
    if (changed && strcmp(s.st, "ok") != 0) 
    {
        HostLink::instance().write_linef(
            HostLink::Kind::Log, 
            "; [WARN] status %s: heap %u/%u, %d task(s) low on stack%s%s",
            s.st, 
            (unsigned)freeh, 
            (unsigned)total, 
            s.stk, 
            low_task ? ", first: " : "", low_task ? low_task : "");
    }
    last_st = s.st; // safe: s.st always points at a string literal
    last_chg = s.chg; 
    last_ms = now;
}

#ifdef SET_LOOP_TASK_STACK_SIZE
SET_LOOP_TASK_STACK_SIZE(4096);
  //
  // This will only work with ESP-Arduino 2.0.7 or higher. 
  //
#endif

/**
 * @brief Starts the task that keeps the WiFi connected (and sets the time).
 */
static void start_wifi_connector()
{
  xTaskCreatePinnedToCore(connect_WiFi, "wificonnector", WIFI_TASK_STACK, NULL, 1, &wifi_task, 1);
  StackWatch::add("wificonnector", wifi_task, WIFI_TASK_STACK);
}

/**
 * @brief Task for the access point mode of the configuration mode: the wheel fell back to the access point because the 
 * stored WiFi was not there (or did not answer in time), for example because the router was still starting. It tries 
 * that WiFi again every AP_RETRY_MS, but only while the wheel is not being used:
 *   - nobody is connected to the access point (the configuration page may be open), and
 *   - no Bluetooth client is connected (a host is using the wheel).
 * Any use restarts the wait. A try takes the access point down for up to about 20 seconds. If it fails the access point 
 * comes back. If it works the wheel continues as it would have after a normal start: the connector task keeps the WiFi 
 * up, and this task ends.
 * @param args - Task arguments
 */
void retry_WiFi_from_AP(void* args)
{
  uint32_t since = millis();                      // when the wait for the next try started
  while(true)
  {
    vTaskDelay(pdMS_TO_TICKS(1000));
    uint32_t now = millis();
    if(WiFi.softAPgetStationNum() > 0 || bt.hasClient())
    {
      since = now;
      continue;
    }
    if(now - since < AP_RETRY_MS) continue;

    if(wheel != NULL) wheel->write_status_message(F("Trying to join WiFi %s..."), config.ssid.c_str());
    if(config.TryJoinFromAP())
    {
      ap_only = false;
      if(wheel != NULL) wheel->write_status_message(F("Wifi connected to %s: %s"), config.ssid.c_str(), WiFi.localIP().toString().c_str());
      start_wifi_connector();
      break;
    }
    if(wheel != NULL) wheel->write_status_message(F("Access point %s: http://%s/ (WiFi %s not available)"), WiFi.softAPSSID().c_str(), WiFi.softAPIP().toString().c_str(), config.ssid.c_str());
    since = millis();
  }
  ap_retry_task = NULL;
  vTaskDelete(NULL);
}

/**
 * @brief Performs system setup activities, including connecting to WIFI, setting time, obtaining the IoTHub info 
 * from DPS if necessary and connecting the IoTHub. Use this method to also register various delegates and command
 * handlers.
 * 
 */
void setup()
{
  // Enable PSRAM if available. This will allow us to use the PSRAM for dynamic memory allocation, 
  // which is crucial for the display and other memory intensive operations.
  esp_log_level_set("*", ESP_LOG_NONE);
  if (psramFound()) {
    heap_caps_malloc_extmem_enable(256);   // allow malloc/new to use PSRAM, threshold in bytes
  }

  //
  // Initialize configuration data from EEPROM
  //
  config.Initialize(false);
  Command_t::merge(&config.Commands, &Wheel::Commands);
  Logger.SetSpeed(config.baud_rate);
  HostLink::instance().set_suppress_logs(config.suppress_logging);
  HostLink::instance().set_suppress_status(config.suppress_status);

  //
  // Startup
  //
  Logger.Info_f(F("Copyright 2024, Thor Schueler, Firmware Version: %d.%d.%d.%u+%s"), FW_VERSION_MAJOR, FW_VERSION_MINOR, FW_VERSION_PATCH, (unsigned)FW_BUILD_NUMBER, FW_BUILD_COMMIT);
  Logger.Info_f(F("Loop task stack size: %i"), getArduinoLoopTaskStackSize());
  Logger.Info_f(F("Loop task stack high water mark: %i"), uxTaskGetStackHighWaterMark(NULL));
  Logger.Info_f(F("Total heap: %d"), ESP.getHeapSize()); 
  Logger.Info_f(F("Free heap: %d"), ESP.getFreeHeap()); 
  Logger.Info_f(F("Total PSRAM: %d"), ESP.getPsramSize()); 
  Logger.Info_f(F("Free PSRAM: %d"), ESP.getFreePsram());
  Logger.Info(F("... Startup"));
  config.Print();

  //
  // Configuration Mode: only the decision is taken here, the pin is read before anything else uses it. Joining the WiFi 
  // (or starting the access point) comes after the screen is up, see below.
  //
  bool start_config = false;
  if(AP_ENABLE_PIN == 0)
  {
    start_config = true;
  }
  else
  {
    Logger.Info_f(F("Checking Configuration Mode Enable on pin GPIO%i."), AP_ENABLE_PIN);
    pinMode(AP_ENABLE_PIN, INPUT_PULLUP); 
    if(digitalRead(AP_ENABLE_PIN) == LOW)
    {
      Logger.Info_f(F("Config mode enabled. Pull GPIO%i high to disable the Config mode."), AP_ENABLE_PIN);
      config_mode = true;
      start_config = true;
    }
    else
    {
      config_mode = false;
      Logger.Info_f(F("Config mode disabled. Pull GPIO%i low to enable the Config mode."), AP_ENABLE_PIN);  
    }
  }

  //
  // The screen and the input tasks come first. Joining the WiFi in configuration mode can take 10 to 20 seconds (two 
  // attempts of about 10 seconds each when the network is slow or gone), and the wheel used to show nothing until then.
  //
  wheel = new Wheel();

  //
  // Configuration mode: join the stored WiFi as a station and serve the page there, or fall back to the access point. 
  // This still finishes before Bluetooth starts below: WiFi and Bluetooth must not initialise at the same time, and the 
  // page's web server needs the memory before the Bluetooth stack takes its share. What changed is only that the screen
  // is up and says what is going on while it waits.
  //
  if(start_config)
  {
    if(config.ssid.isEmpty()) wheel->write_status_message(F("Configuration mode: starting the access point"));
    else wheel->write_status_message(F("Configuration mode: joining WiFi %s..."), config.ssid.c_str());
    ap_only = !config.StartConfigMode();
    if(ap_only) wheel->write_status_message(F("Access point %s: http://%s/"), WiFi.softAPSSID().c_str(), WiFi.softAPIP().toString().c_str());
    else wheel->write_status_message(F("Configuration page: http://%s/"), WiFi.localIP().toString().c_str());
  }

  // The connector keeps the WiFi up (and sets the time), also after configuration mode joined the WiFi. It stays off 
  // only while the access point is serving the page: connecting would bring the station up next to it again.
  if(config.enable_wifi && !ap_only)
  {
    start_wifi_connector();
    vTaskDelay(pdMS_TO_TICKS(3000));
      // this delay is critical to give the BT stack enough time to initialize before we start initializing WiFi.
      // these two cannot initialize in parallel, at least not without significant refactoring of the code and 
      // careful management of the BT stack initialization. 
      // Without this, the BT stack will crash with a Guru Meditation error
  }
  if(config.enable_bt)
  {
    Logger.Info_f(F("Free heap: %d"), ESP.getFreeHeap()); 
    Logger.Info(F("Starting Bluetooth"));

    bt.disableSSP();
    bt.begin(config.bt_device_name, false, true);
    ConnectionMonitor::get_instance()->set_bluetooth_instance(&bt);
    HostLink::instance().set_bluetooth_instance(&bt);
    Logger.Info_f(F("Free heap: %d"), ESP.getFreeHeap()); 
  }
  
  // In access point mode the WiFi is tried again from time to time while the wheel is not in use. It starts after Bluetooth
  // is up, because WiFi and Bluetooth must not initialise at the same time. Without stored credentials there is nothing to try.
  if(ap_only && config.enable_wifi && !config.ssid.isEmpty())
  {
    // Not added to StackWatch: the task ends itself once the WiFi is joined, and StackWatch cannot forget a task.
    xTaskCreatePinnedToCore(retry_WiFi_from_AP, "apretry", AP_RETRY_STACK, NULL, 1, &ap_retry_task, 1);
  }

  ConnectionMonitor::get_instance()->set_wheel_instance(wheel);
  BatteryGauge::set_wheel_instance(wheel);
  StackWatch::add("loop", NULL, getArduinoLoopTaskStackSize());
  Logger.Info(F("... Init done"));
  Logger.Info_f(F("Free heap: %d"), ESP.getFreeHeap()); 
  Logger.Info_f(F("Free PSRAM: %d"), ESP.getFreePsram());
}

/**
 * @brief Main loop. Runs once a second: delivers log history to a Bluetooth client and sends the 
 * status report when it is due.
 */
void loop()
{
  static bool had_client = false;
  vTaskDelay(pdMS_TO_TICKS(1000));
  HostLink::instance().service();            // delivers log history to a Bluetooth client
  bool client = bt.hasClient();
  if(client && !had_client) log_heap("when the Bluetooth client connected");
  report_status(client && !had_client);      // force one right when a BT client connects
  had_client = client;
}
