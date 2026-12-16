# Assignment 3 — FAT12 Filesystem Utilities

C programs demonstrating binary data parsing, memory mapping (`mmap`), FAT directory entries and allocation tables.

```sh
make
cp demo-fat12.ima /tmp/csc360-demo.ima
./diskinfo /tmp/csc360-demo.ima
./disklist /tmp/csc360-demo.ima
```

`diskget` is an experimental extraction utility. The synthetic 1.44 MB FAT12 fixture contains a small text file. Always work on disposable image copies; the historical implementations open images read/write and are not hardened against malformed inputs.

`diskput-draft.c` is the original incomplete file insertion experiment, deliberately excluded from the default build.
