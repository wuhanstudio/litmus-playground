
# TSO Litmus Playground

This repository contains small multi-threaded litmus-style programs to explore memory-ordering behavior across CPU ISAs.

Code locations:
- Linux tests and Makefile: [linux](linux)
- ESP32 variant: [esp32_dual_core](esp32_dual_core)

## Tests in this repo

- SC test: [linux/sc.c](linux/sc.c)
	- Thread 0: store x, then load y
	- Thread 1: store y, then load x
	- Interesting outcome: tmp1=0 and tmp2=0 (store-buffering behavior)

- LB test: [linux/lb.c](linux/lb.c)
	- Thread 0: load x, then store y
	- Thread 1: load y, then store x
	- Interesting outcome: tmp1=0 and tmp2=0 (often reachable from timing/interleaving, even without a strong weak-memory effect)

- "tso" message-passing test: [linux/tso.c](linux/tso.c)
	- Writer: A=1, B=1, flag=1
	- Reader waits for flag, then prints A and B
	- Checks whether flag visibility can race ahead of data visibility

- IRIW test: [linux/iriw.c](linux/iriw.c)
	- Two writers update x and y
	- Two readers observe x/y in opposite read orders
	- Interesting outcome in code: r1=1 r2=0 r3=1 r4=0

## Build and run (Linux)

From [linux](linux):

```bash
make clean
make
./sc
./lb
./tso
./iriw
```

Cross-compile examples with [linux/Makefile](linux/Makefile):

```bash
# ARM
make clean && make CROSS_COMPILE=arm-linux-gnueabihf-

# RISC-V
make clean && make CROSS_COMPILE=riscv64-linux-gnu-

# MIPSEL OpenWRT
make clean && make CROSS_COMPILE=mipsel-openwrt-linux-
```

## OpenWRT toolchain example

```bash
wget https://downloads.openwrt.org/releases/23.05.5/targets/ramips/mt7621/openwrt-toolchain-23.05.5-ramips-mt7621_gcc-12.3.0_musl.Linux-x86_64.tar.xz
tar -xvf openwrt-toolchain-23.05.5-ramips-mt7621_gcc-12.3.0_musl.Linux-x86_64.tar.xz -C /opt
export PATH=$PATH:/opt/openwrt-toolchain-23.05.5-ramips-mt7621_gcc-12.3.0_musl.Linux-x86_64/toolchain-mipsel_24kc_gcc-12.3.0_musl/bin
```

## ISA comparison (expected behavior)

The table below is a practical expectation guide for these tests under default weak/no-fence coding style.

| ISA / Model (typical) | SC 0,0 in [linux/sc.c](linux/sc.c) | LB 0,0 in [linux/lb.c](linux/lb.c) | Flag-before-data risk in [linux/tso.c](linux/tso.c) | IRIW outcome in [linux/iriw.c](linux/iriw.c) |
|---|---|---|---|---|
| x86-64 (TSO-like) | Observed | Observed | Usually not expected | Usually not expected |
| ARMv8-A (weaker than TSO) | Observed | Observed | Possible without barriers | Possible without barriers |
| RISC-V RVWMO | Observed | Observed | Possible without fences | Possible without fences |
| MIPS32 (OpenWRT class) | Not observed yet (can be rare) | Observed | Possible without barriers | Possible without barriers |
| Xtensa (ESP32 class) | Not observed yet | Not observed yet | Not observed yet | Not observed yet |

Notes:
- "Possible" means architecturally allowed and may be observable with enough iterations, not guaranteed on every run.
- "Observed" means empirically seen in this repo/test setup.
- "Not observed yet" means not seen in current runs; it does not prove impossibility.
- For this litmus style, LB 0,0 is typically easier to observe than SC 0,0: [linux/lb.c](linux/lb.c) performs loads before stores, while [linux/sc.c](linux/sc.c) needs tighter overlap/visibility timing after stores.
- Results also depend on compiler choices, optimization level, kernel scheduling, and coherence implementation details.
- [linux/sc.c](linux/sc.c), [linux/lb.c](linux/lb.c), and [linux/tso.c](linux/tso.c) use volatile shared variables and data races; behavior is useful for experimentation but not strict C language proof.

## Repro tips

- Pin threads/cores when possible for repeatability.
- Run each test for many iterations.
- Keep optimization level consistent across ISAs when comparing.
