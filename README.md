# Testing RVV example programs

This repo contains tests for the example programs found in Chapter 10 of the [RISC-V Vector C Intrinsic
Specification Document](v-intrinsic-spec.pdf).

Example run:

```
$ make qemu
riscv64-suse-linux-gcc matmul.c -g -Wall -march=rv64gcv -o matmul
QEMU_LD_PREFIX=/usr/riscv64-suse-linux/sys-root qemu-riscv64 matmul; QEMU_LD_PREFIX=/usr/riscv64-suse-linux/sys-root qemu-riscv64 memcpy; QEMU_LD_PREFIX=/usr/riscv64-suse-linux/sys-root qemu-riscv64 saxpy; QEMU_LD_PREFIX=/usr/riscv64-suse-linux/sys-root qemu-riscv64 strcpy;
Testing rv64v matmul:
Test success.
Testing rv64v memcpy:
Test success.
Testing rv64v saxpy:
Test success.
Testing strcpy_rvv:
Test success.
```
