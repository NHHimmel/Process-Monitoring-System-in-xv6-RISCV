# Process Monitoring System in xv6-RISCV

Kernel-level process monitoring syscalls and user-space utilities implemented in **xv6-riscv** (C / RISC-V).

## Overview

This project extends the MIT `xv6-riscv` kernel with process inspection, filtering, counting, and statistics primitives exposed through custom system calls and matching user-space CLI tools.

## Kernel Extensions

| Component | Files | Details |
| :--- | :--- | :--- |
| **Process Table Inspection** | `kernel/proc.c` | Implements `monitor_state_name`, `procinfo(pid)`, `procfilter(state)`, `proccount()`, and `procstat()` over the kernel process table (`proc[NPROC]`). |
| **System Call Dispatch** | `kernel/syscall.h`, `kernel/syscall.c`, `kernel/sysproc.c` | Registers `SYS_ps` (23), `SYS_psinfo` (25), `SYS_psfilter` (26), `SYS_pscount` (27), `SYS_psstat` (28), and `sys_sleep`. |
| **User-Space Interface** | `user/user.h`, `user/usys.pl`, `Makefile` | Exposes syscall stubs and builds the userland monitoring binaries. |

## User-Space Utilities

- `ps` (`user/ps.c`) — Lists active processes via kernel process dump.
- `psinfo` (`user/psinfo.c`) — Displays detailed state and metadata for a given PID.
- `psfilter` (`user/psfilter.c`) — Filters processes by lifecycle state.
- `pscount` (`user/pscount.c`) — Reports process counts across the process table.
- `psstat` (`user/psstat.c`) — Summarizes aggregate process statistics.
- `pstest` (`user/pstest.c`) — Verification harness for the monitoring syscalls.
- `sleep` (`user/sleep.c`) — Utility used for creating sleeping processes during monitoring tests.

## Setup & Usage

1. Install the RISC-V toolchain and QEMU (Ubuntu/Debian), or run `./script.sh`:

```bash
sudo apt-get update
sudo apt-get install -y git build-essential gdb-multiarch qemu-system-misc qemu-system-riscv gcc-riscv64-linux-gnu binutils-riscv64-linux-gnu
```

2. Apply the patch on top of `xv6-riscv` (or build directly from the included `xv6-riscv/` tree):

```bash
cd xv6-riscv
make qemu
```

Inside the xv6 shell, run `ps`, `psinfo <pid>`, `psfilter <state>`, `pscount`, `psstat`, or `pstest`.
