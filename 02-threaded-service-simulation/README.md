# Assignment 2 — Multithreaded Airline Check-In Simulation

A C/POSIX threads exercise modelling customer arrivals, business and economy queues, and a shared pool of five service clerks. It uses threads, mutexes, condition variables, and linked-list queues.

```sh
make
./ACS input0.txt
```

Input format: customer count, followed by records `id:class,arrival,service` (0 = economy, 1 = business). Two sample inputs and original design notes are included.

Historical coursework; synchronization and timing logic have not been fully audited for race conditions or timing accuracy.
