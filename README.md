# CSC360 — Operating Systems

A collection of C programming projects completed for the University of Victoria's CSC360 Operating Systems course (2022). These assignments explore Linux process management, concurrent programming with POSIX threads, and FAT12 filesystem structures.

| Project | Topics |
| --- | --- |
| [01 — Process Manager](01-process-manager/) | Processes, signals, linked lists, Linux /proc |
| [02 — Threaded Service Simulation](02-threaded-service-simulation/) | pthreads, mutexes, condition variables, customer queues |
| [03 — FAT12 Filesystem Utilities](03-fat12-filesystem/) | Binary parsing, memory mapping, allocation tables |

## Build

Use Linux (or WSL on Windows) with a C compiler and Make:

```sh
make -C 01-process-manager
make -C 02-threaded-service-simulation
make -C 03-fat12-filesystem
```

See each project's README for example commands and limitations. The repository contains historical coursework; the original implementations are retained with small build, input-handling and portability fixes. The FAT12 insertion utility remains a draft. These are educational programs rather than production-ready tools.
