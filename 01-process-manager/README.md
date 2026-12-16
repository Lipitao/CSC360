# Assignment 1 — Linux Process Manager

An interactive C program demonstrating POSIX process creation, signals and linked-list tracking of background jobs.

```sh
make
./pman
```

Try `bg sleep 10`, `bglist`, `bgstop PID`, `bgstart PID`, `bgkill PID` and `q`. Replace PID with the job identifier. `background_workload` is an intentionally long-running helper; stop it after use. `pstat PID` is experimental. Historical coursework, not a production shell.
