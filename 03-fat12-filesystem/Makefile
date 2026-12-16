CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2
TOOLS = diskinfo disklist diskget

.PHONY: all clean
all: $(TOOLS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	$(RM) $(TOOLS)
