# Toolchain selection:
#   make CC=riscv64-linux-gnu-gcc
#   make CROSS_COMPILE=arm-linux-gnueabihf-
#   make CROSS_COMPILE=mipsel-openwrt-linux-

CROSS_COMPILE ?=
# Use '=' so GNU make's built-in default CC (cc) does not block CROSS_COMPILE.
# Users can still override with: make CC=<compiler>
CC = $(CROSS_COMPILE)gcc

CPPFLAGS ?=
CFLAGS ?= -O0
LDFLAGS ?=
LDLIBS ?= -pthread

ARCH_CFLAGS :=
ifeq ($(CROSS_COMPILE),mipsel-openwrt-linux-)
ARCH_CFLAGS += -march=1004kc -mtune=1004kc -mabi=32
endif
ifeq ($(CC),mipsel-openwrt-linux-gcc)
ARCH_CFLAGS += -march=1004kc -mtune=1004kc -mabi=32
endif

PROGRAMS := tso sc lb iriw

.PHONY: all clean run-sc

all: $(PROGRAMS)

%: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(ARCH_CFLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)

run-sc: sc
	taskset -c 1 ./sc

clean:
	rm -f $(PROGRAMS)
