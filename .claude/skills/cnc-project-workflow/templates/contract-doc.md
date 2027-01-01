# <Interface>: what <side A> does and what <side B> does

Written <date> so that <thread/PR A> and <thread/PR B> work from one description. Details of A: `claude/<doc>.md`.

## The rule on A

<Numbered or short bullets: states, what is accepted, what is refused and with which message.>

Reason for each limit: <the real reason, for example the 128-byte buffer.>

## The rule on B

<What B mirrors, the limits it keeps for itself, the retry and reporting rules, anything it deliberately does not do yet.>

## The two limits are not the same limit

<Where they differ, which one covers which case. State plainly what must not be relaxed.>

## To check on the machine

- <Observable, with the field or log line to read.>

## Changes to the contract

<When one side changes, the other must be changed too: where to look.>
