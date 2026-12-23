# Tux64 Installation Guide
<img src="../logo.png" width="156" height="156"/>

* Previous Page: [Chapter 5 - Building Userspace Software](05-building-userspace-software.md)
* Next Page: [Chapter 7 - Creating The Root Filesystem](07-creating-the-root-filesystem.md)

## Chapter 6 - Building The Kernel

Now is the time you've been waiting for (or dreading!)  Time to build a Linux
kernel for the Nintendo 64!

Since the kernel is built with raw Makefiles, there is no `configure` step to
store the build tools and flags.  This means we have to specify our toolchain
every time we run a make command.  To mitigate this, we'll make use of the
`kernel-make.sh` script.  If you'd like to customize your kernel make command,
take a look at `${TUX64_BUILD_ROOT}/scripts/kernel-make.sh`.

### Chapter 6.1 - Configuring The Kernel

First, we'll set up our build directory and generate a minimal config.

```
mkdir ${TUX64_BUILD_ROOT}/builds/linux
cd ${TUX64_BUILD_ROOT}/builds/linux

${TUX64_BUILD_ROOT}/scripts/kernel-make.sh tinyconfig
```

Next, we'll launch the configuration tool and begin configuring the kernel.

```
${TUX64_BUILD_ROOT}/scripts/kernel-make.sh menuconfig
```

We will need to set the following configuration items:

```
Machine selection  --->
  System type  --->
    (X) Nintendo 64 console

Kernel type  --->
  Kernel code model  --->
    (X) 32-bit kernel

  [*] Floating Point support
  [*] Tux64 support

General setup  --->
  (-tux64) Local version - append to kernel release
  (/sbin/init) Default init path
  (tux64) Default hostname
  [*] Initial RAM filesystem and RAM disk (initramfs/initrd) support
  [ ] Support initial ramdisk/ramfs compressed using gzip
  [ ] Support initial ramdisk/ramfs compressed using bzip2
  [ ] Support initial ramdisk/ramfs compressed using LZMA
  [ ] Support initial ramdisk/ramfs compressed using XZ
  [ ] Support initial ramdisk/ramfs compressed using LZO
  [ ] Support initial ramdisk/ramfs compressed using LZ4
  [ ] Support initial ramdisk/ramfs compressed using ZSTD
  (0) Length to try to wrap the cmdline when logged at boot

  Configure standard kernel features (expert users)  --->
    [*] Enable support for printk
    [*] Enable smaller-sized data structures for core

  (12) Kernel log buffer size (16 => 64KB, 17 => 128KB)

[*] Enable loadable module support  --->
  [*] Module unloading
  [*] Trim unused exported kernel symbols

[*] Enable the block layer  --->
  [ ] Legacy autoloading support

  Partition Types  --->
    [*] Advanced partition selection
    [ ] PC BIOS (MSDOS partition tables) support
    [ ] EFI GUID Partition support

  IO Schedulers  --->
    < > MQ deadline I/O scheduler
    < > Kyber I/O scheduler

Executable file formats  --->
  [*] Kernel support for ELF binaries
  <*> Kernel support for scripts starting with #!

Memory Management options  --->
  [ ] Support for paging of anonymous memory (swap)  ----
  [*] Allow for memory compaction

Device drivers  --->
  Generic Driver Options  --->
    [*] Maintain a devtmpfs filesystem to mount at /dev

  [*] Block devices  --->
    [*] N64 cart support

  Character devices  --->
    [*] Enable TTY
    [*]   Virtual terminal
    [ ]     Enable character translations in console
    [*]     Support for console on virtual terminal
    [*]   Unix98 PTY support
    [ ]   Legacy (BSD) PTY support
    [ ]   Allow legacy TIOCSTI usage
    [ ]   Automatically load TTY Line Disciplines

  Graphics support  --->
    Frame buffer Devices  --->
      <*> Support for frame buffer device drivers
      <*> Simple framebuffer support
      [ ] Provide legacy /dev/fb* device

    Console display driver support  --->
      [*] Framebuffer Console support
      [*] Map the console to the primary display device

    [*] Bootup logo  --->
      [ ] Standard black and white Linux logo
      [ ] Standard 16-color Linux logo
      [*] Standard 224-color Linux logo
      (drivers/video/logo/logo_tux64_clut224.ppm) 224-color logo .ppm file

  Input device support  --->
    <M>   Event interface
    [ ]   Keyboards  ----
    [ ]   Mice  ----
    [*]  Joysticks/Gamepads  --->
      [*]  N64 Controller

  [ ] Device Tree and Open Firmware support
  [ ] HID bus support
  [ ] Common Clock Framework

File systems  --->
  <*> The Extended 4 (ext4) filesystem

  Pseudo filesystems  --->
    [*] /proc file system support
    [ ] Sysctl support (/proc/sys)
    [ ] Enable /proc page monitoring
    [*] sysfs file system support

Security options  --->
  Kernel hardening options  --->
    Memory initialization  --->
      Initialize kernel stack variables at function entry
        (X) no automatic stack variable initialization (weakest)

Library routines  --->
  [*] Select compiled-in fonts
  [*]   OLED 6x8 font

Kernel hacking  --->
  printk and dmesg options  --->
    [*] Show timing information on printks
```

Additionally, if you are building a 32-bit kernel, or are intending on building
a 64-bit kernel with the intent to use either N32 binaries (32/64-bit
interworking) or O32 binaries (32-bit only), you will want to set the
following configuration items:

```
General architecture-dependent options  --->
  [*] Provide system calls for 32-bit time_t
```

Note that you don't necessarily have to use "-tux64" as the local version, but
you will likely face extreme system instability and brain corruption if you
skip this step ;)

Make sure to save the kernel config before exiting.  You are now ready to build
a kernel image.

### Chapter 6.2 - Building The Kernel

Building the kernel should be as simple as a single `make` command:

```
${TUX64_BUILD_ROOT}/scripts/kernel-make.sh
```

The kernel image will be named `vmlinux` in the build directory.  Note that
there is also a `vmlinuz`, with a `z`.  This is a compressed kernel image which
decompresses itself at runtime.  While this may sound good, the decompression
code uses a (relatively) huge amount of memory, and is not recommended to use
over the standard kernel image.

### Chapter 6.3 - Installing The Kernel

Now we need to install the kernel image and modules.  The kernel image will be
used by the bootloader, while the modules will be used once we are already
booted into linux.

We first install the kernel image to the bootloader tools directory with the
following:

```
mkdir ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_BOOTLOADER}/boot
cp vmlinux ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_BOOTLOADER}/boot/
```

We then install kernel modules to the Nintendo 64's root filesystem with the
following:

```
${TUX64_BUILD_ROOT}/scripts/kernel-make.sh modules_install
rm ${TUX64_BUILD_ROOT}/rootfs/lib/modules/*/build
```

Note that we remove the symlink to the kernel sources.  This is because storing
the kernel sources on the root filesystem would use way too much memory, in
addition to the automatically generated symlink being broken.

If successful, we will now proceed to
[creating the root filesystem](07-creating-the-root-filesystem.md).

