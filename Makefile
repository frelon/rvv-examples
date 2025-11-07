CC=gcc
CROSS_COMPILE=riscv64-suse-linux-
CFLAGS=-g -Wall -march=rv64gcv

TARGETS = $(patsubst %.c, %, $(wildcard *.c))
SOURCES = $(wildcard *.c)

.PHONY: default all clean qemu

default: $(TARGETS)
all: default

%: %.c
	$(CROSS_COMPILE)$(CC) $@.c $(CFLAGS) -o $@

clean:
	$(foreach prog,$(TARGETS),rm $(prog);)

tests: $(TARGETS)
	$(foreach prog,$(TARGETS),./$(prog);)

qemu: $(TARGETS)
	$(foreach prog,$(TARGETS),QEMU_LD_PREFIX=/usr/riscv64-suse-linux/sys-root qemu-riscv64 $(prog);)
	

