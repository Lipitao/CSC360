CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2

.PHONY: all clean
all: ACS

ACS: ACS.c
	$(CC) $(CFLAGS) -pthread $< -o $@

clean:
	$(RM) ACS
