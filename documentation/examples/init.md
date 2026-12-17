# Booting Linux into lone lisp

Booting Linux directly into lone lisp has always been
one of the long term goals of this project. It perfectly
demonstrates lone's systems programming capabilities:
a program written in pure lone lisp must work in a
constrained environment with no shell, no users,
nor any other traditional facility to bring up
a Linux system from nothing to a usable state.

By preparing a lone lisp interpreter with an init program,
a root file system with a single executable, `/lone`,
and a Linux kernel with `init=lone`, it is possible
to run this today in QEMU. This has been implemented
and scripted for an x86_64 build as an example.
The [init program](../../examples/init.ln) runs
as PID 1, reports what it inherited from Linux,
mounts two filesystems, starts a child and
collects its exit status.

## Booting the example

Requirements:

 - The usual [build tools](../../CONTRIBUTING.md#building-and-testing)
 - `mke2fs`
 - `qemu-system-x86_64`
 - x86_64 Linux kernel
   - Boot protocol >= 2.12
   - Required builtin drivers
     - [Virtio PCI][pci]
     - [Virtio block][block]
     - ext4
     - [devtmpfs automount][devtmpfs]
     - 8250 serial driver

The [boot script](../../examples/boot.bash) uses `/boot/vmlinuz-linux`
by default. Set `KERNEL` to the path of your kernel image to override.

From the repository root, run:

```bash
examples/boot.bash
```

The guest waits after printing its report.
Press <kbd>Ctrl+A</kbd>, then <kbd>x</kbd>
to stop QEMU. The script removes the disk
image.

## How it works

The script builds `lone` and `lone-embed` under `build/$(uname -m)`.
Set `CONFIGURATION=review` to use `build/review` instead.

Then it embeds the init program in a copy of the interpreter
and puts that copy at the root of a small ext4 filesystem.
This temporary disk image is placed in `TMPDIR` if set,
or in the build directory if not.

QEMU presents that image to Linux as the `/dev/vda` disk.
Linux mounts it read-only and starts `/lone` directly.
No initramfs is supplied.

### The embedded program

The [embedded segment](../tools/lone-embed/segment.md) begins
with a single table, followed by the contents of `examples/init.ln`.

```lisp
{ path [] program follows }
```

The example uses only intrinsic modules. With `path []`,
lone opens no module directories, leaving the lowest
available file descriptor for init.

`program follows` tells lone to read and evaluate a program
starting from the end of the segment descriptor table instead
of reading it from file descriptor 0. The program is then free
to use file descriptor 0 for its own purposes.

### The first process

On x86_64 Linux 7.3.8 with `init=lone console=null`,
the program printed this report. The `auxv` line has
been shortened and wrapped.

```text
(pid 1)
(argv [ b"lone" ])
(envp { b"HOME" b"/" b"TERM" b"linux" })
(auxv { ... page-size 4096 clock-tick 100 ... user-id 0 ...
        executable-file-name b"lone" platform b"x86_64" ... })
(fds -9 -9 -9)
(root 0)
(serial 1)
(proc 0 /sysfs 0)
(child 63)
(reaped 63 status 10752)
```

### Standard streams

Linux [tries to open the console][console] for PID 1.
If that fails, lone can start with no open file descriptors.
So before opening anything, the init program checks the
standard file descriptors via [`fcntl`][fcntl] with [`F_GETFD`][getfd].
The `fds` line shows the raw system call results: `-9` means `-EBADF`.

Linux gives each new file the [lowest available file descriptor][open].
Opening the root directory gave lone descriptor 0. Opening `/dev/ttyS0`,
the first serial port, gave it descriptor 1. Now lone can print to the
terminal hooked up to QEMU.

### Mounting filesystems

The root file system already contains empty `/proc` and `/sys`
directories. The init program uses the `mount` system call
to set up procfs and sysfs on the usual directories.
The two zeros on the `proc` line mean both system calls succeeded.

### Starting and reaping children

The init program calls `fork`. The child exits with code 42.
The parent calls [`wait4`][wait] to reap it. The PID will
most likely vary between boots, but the numbers on the `child`
and `reaped` lines should match.

The raw wait status is 10752, or `0x2a00`. For a child that
exited normally, bits 8-15 hold the exit code. In this case,
that's `0x2a`, or 42.

Finally, the init program calls `pause` so that
the user may glance at the results. Linux [panics][exit]
if the last thread of the system's init process exits.

## Booting with a console

The script uses `console=null` by default. If your kernel has
[8250 console support][8250], the first serial port can be used
as the system console.

```bash
CONSOLE=ttyS0,115200 examples/boot.bash
```

On the same kernel, lone now reports these descriptors:

```text
(fds 0 0 0)
(root 3)
(serial 4)
```

Zeroes from `F_GETFD` mean the file descriptors were open
with no file descriptor flags set. Opening `/` and `/dev/ttyS0`
now gives lone file descriptors 3 and 4. Init uses `dup2` to make
file descriptor 1 refer to the serial port.

## Passing arguments to init

The boot script appends its arguments to the [kernel command line][cmdline].
Environment variables and arguments can be passed to lone.

```bash
examples/boot.bash LONE_MODE=rescue -- single verbose=1
```

Linux puts the unrecognized `LONE_MODE=rescue` parameter
in init's environment. After `--`, every word goes into
the argument vector, including `verbose=1`.

```text
(argv [ b"lone" b"single" b"verbose=1" ])
(envp { b"HOME" b"/" b"TERM" b"linux" b"LONE_MODE" b"rescue" })
```

## Limitations

The example reaps one child and waits for the user to stop the guest.
That's a good proof of concept, but it's not a full init system.
To fully bring up an entire Linux system, lone would need to set up
devices, start and supervise services, reap any children it [adopts][adoption]
and even coordinate shutdown. PID 1 must keep running even if it loses
its console or one of its services fails.

[pci]: https://github.com/torvalds/linux/blob/v6.12/drivers/virtio/Kconfig#L44-L56
[block]: https://github.com/torvalds/linux/blob/v6.12/drivers/block/Kconfig#L317-L323
[devtmpfs]: https://github.com/torvalds/linux/blob/v6.12/drivers/base/Kconfig#L44-L57
[fcntl]: https://man7.org/linux/man-pages/man2/fcntl.2.html
[getfd]: https://man7.org/linux/man-pages/man2/F_GETFD.2const.html
[cmdline]: https://docs.kernel.org/admin-guide/kernel-parameters.html
[console]: https://github.com/torvalds/linux/blob/v6.12/init/main.c#L1442-L1456
[open]: https://man7.org/linux/man-pages/man2/open.2.html
[wait]: https://man7.org/linux/man-pages/man2/wait4.2.html
[exit]: https://github.com/torvalds/linux/blob/v6.12/kernel/exit.c#L850-L859
[8250]: https://github.com/torvalds/linux/blob/v6.12/drivers/tty/serial/8250/Kconfig#L78-L95
[adoption]: https://man7.org/linux/man-pages/man2/wait.2.html
