CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2

.PHONY: all clean
all: pman background_workload

pman: main.c linked_list.c linked_list.h
	$(CC) $(CFLAGS) main.c linked_list.c -o $@

background_workload: background_workload.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	$(RM) pman background_workload
