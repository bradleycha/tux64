# Tux64 Installation Guide
<img src="../logo.png" width="156" height="156"/>

* Previous Page: [Chapter 4 - Building Host Software](04-building-host-software.md)
* Next Page: [Chapter 6 - Building The Kernel](06-building-the-kernel.md)

## Chapter 5 - Building Userspace Software

Now that we have all of our required tools and software for the host, we will
now build software for the Nintendo 64's Linux userspace.  For this chapter, we
will only install to the build root's `tools` directory.  Later on, we will
install our userspace software to the `rootfs` directory, which will ultimately
be used to create the root filesystem image for the Nintendo 64.

### Chapter 5.1 - Building `tux64-lib` For The Nintendo 64 Userspace

We will now compile `tux64-lib` again, but now targetting the Nintendo 64
running under Linux.  Notice that while the configure command is similar to the
host's `tux64-lib` build, we now use `${TUX64_TARGET_N64_LINUX}` instead of
`${TUX64_TARGET_HOST}`, as well as enabling different features.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-tux64-lib
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-tux64-lib

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/tux64-*/lib/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --enable-platform-cpu-signed-integer-format-twos-complement \
      --enable-platform-mips-n64 \
      --enable-platform-mips-n64-procfs \
      --enable-platform-mips-vr4300 \
      --enable-core \
      --enable-log \
      --enable-log-ansi
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.2 - Building `tux64-n64io`

`tux64-n64io` is a library which provides abstractions for handing N64-specific
I/O devices, such as controllers.  Note that we only compile a static library.
That is because currently, we only use `tux64-n64io` for `tux64-termkb`, so
there is no benefit to creating a shared library.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-tux64-n64io
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-tux64-n64io

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/tux64-*/n64io/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-shared
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.3 - Building `tux64-init`

`tux64-init` is our own init process, which is designed to be extremely
minimal and lightweight, while also provided a standard and portable codebase.

```
mkdir ${TUX64_BUILD_ROOT}/builds/tux64-init
cd ${TUX64_BUILD_ROOT}/builds/tux64-init

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/tux64-*/init/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      ASFLAGS="${TUX64_ASFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --enable-startup-system-info \
      --enable-procfs \
      --enable-sysfs \
      --enable-pseudo-terminals
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.4 - Building `zlib`

`zlib` is a compression library which implements the Deflate algorithm.  With
the tools we are installing, only `openssl` uses `zlib`, so we will build `zlib`
only as a static library.

```
mkdir ${TUX64_BUILD_ROOT}/builds/zlib
cd ${TUX64_BUILD_ROOT}/builds/zlib

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
   LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
   ../../sources/zlib-*/configure \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      --disable-shared
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.5 - Building `openssl`

`openssl` provides cryptography and network communication functions which are
used by many different packages.  Note that if you are compiling a 64-bit
userland, you will need to replace `linux-mips32` with `linux-mips64`.

```
mkdir ${TUX64_BUILD_ROOT}/builds/openssl
cd ${TUX64_BUILD_ROOT}/builds/openssl

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/openssl-*/config \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      ASFLAGS="${TUX64_ASFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      linux-mips32 \
      zlib \
      no-threads \
      no-egd
)

make -j${TUX64_MAKEOPTS} build_libs
make -j${TUX64_MAKEOPTS} install_dev
```

### Chapter 5.6 - Building `ncurses`

Ncurses is a library which provides terminal control and textual user
interfaces inside a terminal.  It is a dependency for many terminal
applications which provide on-screen menus.  Note that we disable stripping as
part of the `make install` step.  This is because `ncurses` attempts to use the
host's `strip`, which causes the installation to fail.  Recall that we strip
binaries using `-s` in `buildconf.sh`, so this does not affect the final output
binaries.

We have to build two versions of the library.  The first version disables
wide-character and UTF-8 support, while the second version enables them.  This
is necessary because some programs are designed for the former, while others for
the latter.

Additinoally, we need to manually edit the configuration header to specify the
`terminfo` directory for our installed root after we run the upcoming
`configure` commands.  Without this, programs which use `ncurses` will fail to
start, giving errors about a missing terminals database.  Unfortunately, this
seems to be the cleanest way to accomplish this.  Edit `include/ncurses_cfg.h`
to replace `TERMINFO_DIRS` and `TERMINFO` to look like the following:

```
#define TERMINFO_DIRS "/usr/share/terminfo"
#define TERMINFO "/usr/share/terminfo"
```

We will now proceed to build and install both the standard and wide-character
version of `ncurses`:

```
mkdir ${TUX64_BUILD_ROOT}/builds/ncurses-no-widec
cd ${TUX64_BUILD_ROOT}/builds/ncurses-no-widec

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/ncurses-*/configure \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX} -fno-lto" \
      CXXFLAGS="${TUX64_CXXFLAGS_N64_LINUX} -fno-lto" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX} -fno-lto" \
      --with-shared \
      --with-cxx-shared \
      --without-ada \
      --without-manpages \
      --disable-big-core \
      --disable-widec \
      --disable-lp64 \
      --disable-largefile \
      --without-develop \
      --disable-stripping \
      --enable-overwrite
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

```
mkdir ${TUX64_BUILD_ROOT}/builds/ncurses-widec
cd ${TUX64_BUILD_ROOT}/builds/ncurses-widec

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/ncurses-*/configure \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX} -fno-lto" \
      CXXFLAGS="${TUX64_CXXFLAGS_N64_LINUX} -fno-lto" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX} -fno-lto" \
      --with-shared \
      --with-cxx-shared \
      --without-ada \
      --without-manpages \
      --disable-big-core \
      --enable-widec \
      --disable-lp64 \
      --disable-largefile \
      --without-develop \
      --disable-stripping \
      --enable-overwrite
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.7 - Building `coreutils`

GNU Coreutils provides basic commands expected on unix-like operating systems,
such as `cat`, `ls`, `whoami`, `uname`, etc.

```
mkdir ${TUX64_BUILD_ROOT}/builds/coreutils
cd ${TUX64_BUILD_ROOT}/builds/coreutils

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/coreutils-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-largefile \
      --disable-threads \
      --disable-acl \
      --disable-assert \
      --disable-xattr \
      --disable-libsmack \
      --without-libsmack \
      --disable-year2038 \
      --disable-libcap \
      --disable-nls \
      --with-gnu-ld \
      --without-selinux \
      --without-libgmp \
      --with-openssl=yes
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.8 - Building `util-linux`

`util-linux` provides many standard Linux utilities such as `cal`, `lsblk`,
`more`, `dmesg`, and `hexdump`.

```
mkdir ${TUX64_BUILD_ROOT}/builds/util-linux
cd ${TUX64_BUILD_ROOT}/builds/util-linux

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/util-linux-*/configure \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-largefile \
      --disable-assert \
      --disable-nls \
      --disable-asciidoc \
      --disable-poman \
      --disable-tls \
      --disable-widechar \
      --disable-liblastlog2 \
      --disable-pam-lastlog2 \
      --disable-fallocate \
      --disable-nsenter \
      --disable-setpriv \
      --disable-eject \
      --disable-plymouth_support \
      --disable-cramfs \
      --disable-bfs \
      --disable-wdctl \
      --disable-waitpid \
      --disable-enosys \
      --disable-lsmem \
      --disable-chmem \
      --disable-ipcmk \
      --disable-ipcrm \
      --disable-irqtop \
      --disable-scriptutils \
      --disable-last \
      --disable-raw \
      --disable-chfn-chsh \
      --disable-login \
      --disable-mount \
      --disable-su \
      --disable-runuser \
      --disable-wall \
      --disable-minix \
      --disable-hwclock-cmos \
      --disable-pylibmount \
      --disable-year2038 \
      --with-gnu-ld \
      --without-ncursesw \
      --with-ncurses \
      --without-btrfs \
      --without-systemd \
      --without-python
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.9 - Building `kmod`

`kmod` provides utilities for managing kernel modules, such as loading and
unloading.  Importantly, it is used by the kernel to dynamically load and
unload kernel modules on-demand.

```
mkdir ${TUX64_BUILD_ROOT}/builds/kmod
cd ${TUX64_BUILD_ROOT}/builds/kmod

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/kmod-*/configure \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-dependency-tracking \
      --disable-maintainer-mode \
      --disable-manpages \
      --disable-logging \
      --with-gnu-ld
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.10 - Building `procps`

`procps` provides many command-line utilities for interacting with Linux's
proc filesystem, such as `ps`, `free`, and `top`.

```
mkdir ${TUX64_BUILD_ROOT}/builds/procps
cd ${TUX64_BUILD_ROOT}/builds/procps

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/procps-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-largefile \
      --disable-nls \
      --disable-assert \
      --disable-static \
      --enable-shared \
      --disable-numa \
      --with-gnu-ld \
      --without-libintl-prefix
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.11 - Building `dash`

`dash` is a minimal POSIX-compliant shell which is designed for embedded or
otherwise memory-restricted systems.

```
mkdir ${TUX64_BUILD_ROOT}/builds/dash
cd ${TUX64_BUILD_ROOT}/builds/dash

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/dash-*/configure \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --enable-fnmatch
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.12 - Building `grep`

`grep` is a tool which allows searching for text in files via regular
expressions.

```
mkdir ${TUX64_BUILD_ROOT}/builds/grep
cd ${TUX64_BUILD_ROOT}/builds/grep

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/grep-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-threads \
      --disable-assert \
      --disable-nls \
      --disable-largefile \
      --disable-perl-regexp \
      --disable-year2038 \
      --with-gnu-ld
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.13 - Building `sed`

`sed` is a stream editor which is often used in bash scripts for preforming
transformations on text streams.

```
mkdir ${TUX64_BUILD_ROOT}/builds/sed
cd ${TUX64_BUILD_ROOT}/builds/sed

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/sed-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-largefile \
      --disable-year2038 \
      --disable-threads \
      --disable-acl \
      --disable-nls \
      --disable-i18n \
      --without-selinux \
      --with-gnu-ld
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.14 - Building `bc`

`bc` is an arbitrary precision calculator with scripting support.  It can be
useful for performing basic arithmetic from the command line.

```
mkdir ${TUX64_BUILD_ROOT}/builds/bc
cd ${TUX64_BUILD_ROOT}/builds/bc

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/bc-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX} -D__GNU_LIBRARY__" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}"
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.15 - Building `tar`

`tar` is a tool for creating, extracting, and inspecting tape archives, also
called tarballs.

```
mkdir ${TUX64_BUILD_ROOT}/builds/tar
cd ${TUX64_BUILD_ROOT}/builds/tar

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/tar-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-largefile \
      --disable-acl \
      --disable-nls \
      --disable-year2038 \
      --without-selinux \
      --with-gnu-ld
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.16 - Building `gzip`

`gzip` is a compression and decompression utility for gzip-compressed files.

```
mkdir ${TUX64_BUILD_ROOT}/builds/gzip
cd ${TUX64_BUILD_ROOT}/builds/gzip

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/gzip-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-largefile \
      --disable-year2038
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.17 - Building `time`

`time` is a program which runs another program, then reports how long it took
to execute the program.

```
mkdir ${TUX64_BUILD_ROOT}/builds/time
cd ${TUX64_BUILD_ROOT}/builds/time

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/time-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-largefile
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.18 - Building `nano`

`nano` is a simple terminal-based text editor useful for memory-constrained
environment (such as a Nintendo 64!).

```
mkdir ${TUX64_BUILD_ROOT}/builds/nano
cd ${TUX64_BUILD_ROOT}/builds/nano

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/nano-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX}" \
      --disable-largefile \
      --disable-threads \
      --disable-nls \
      --disable-browser \
      --disable-comment \
      --disable-extra \
      --disable-formatter \
      --disable-help \
      --disable-histories \
      --disable-justify \
      --disable-libmagic \
      --disable-linter \
      --disable-mouse \
      --disable-speller \
      --disable-tabcomp \
      --disable-wordcomp \
      --disable-wrapping \
      --enable-tiny \
      --with-gnu-ld
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

### Chapter 5.19 - Building `fastfetch`

`fastfetch` is a modern neofetch substitute written in C.  This program prints
system information to aid in flexing your Linux rice.

```
mkdir ${TUX64_BUILD_ROOT}/builds/fastfetch
cd ${TUX64_BUILD_ROOT}/builds/fastfetch

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   cmake -S ../../sources/fastfetch-* \
      -DCMAKE_TOOLCHAIN_FILE=${TUX64_BUILD_ROOT}/scripts/cmake/target_n64_linux.cmake \
      -DENABLE_VULKAN=OFF \
      -DENABLE_WAYLAND=OFF \
      -DENABLE_XCB_RANDR=OFF \
      -DENABLE_XRANDR=OFF \
      -DENABLE_DRM=OFF \
      -DENABLE_VADRM=OFF \
      -DENABLE_VAX11=OFF \
      -DENABLE_VDPAU=OFF \
      -DENABLE_GIO=OFF \
      -DENABLE_DCONF=OFF \
      -DENABLE_EET=OFF \
      -DENABLE_DBUS=OFF \
      -DENABLE_SQLITE3=OFF \
      -DENABLE_RPM=OFF \
      -DENABLE_EGL=OFF \
      -DENABLE_GLX=OFF \
      -DENABLE_OPENCL=OFF \
      -DENABLE_FREETYPE=OFF \
      -DENABLE_ELF=OFF \
      -DENABLE_THREADS=OFF \
      -DENABLE_IMAGE_LOGO=OFF \
      -DENABLE_ZLIB=OFF \
      -DBUILD_FLASHFETCH=OFF \
      -DIS_MUSL=ON \
      -DINSTALL_LICENSE=OFF \
      -DENABLE_LUA=OFF \
      -DENABLE_LIBZFS=OFF \
      -DENABLE_WCWIDTH=OFF \
      -DMODULE_DISABLE_BATTERY=ON \
      -DMODULE_DISABLE_BIOS=ON \
      -DMODULE_DISABLE_BLUETOOTH=ON \
      -DMODULE_DISABLE_BLUETOOTHRADIO=ON \
      -DMODULE_DISABLE_BOARD=ON \
      -DMODULE_DISABLE_BOOTMGR=ON \
      -DMODULE_DISABLE_BREAK=ON \
      -DMODULE_DISABLE_BRIGHTNESS=ON \
      -DMODULE_DISABLE_BTRFS=ON \
      -DMODULE_DISABLE_CAMERA=ON \
      -DMODULE_DISABLE_CHASSIS=ON \
      -DMODULE_DISABLE_CODEC=ON \
      -DMODULE_DISABLE_COMMAND=ON \
      -DMODULE_DISABLE_CURSOR=ON \
      -DMODULE_DISABLE_CUSTOM=ON \
      -DMODULE_DISABLE_DE=ON \
      -DMODULE_DISABLE_DISPLAY=ON \
      -DMODULE_DISABLE_FONT=ON \
      -DMODULE_DISABLE_ICONS=ON \
      -DMODULE_DISABLE_LM=ON \
      -DMODULE_DISABLE_LOCALE=ON \
      -DMODULE_DISABLE_MEDIA=ON \
      -DMODULE_DISABLE_MONITOR=ON \
      -DMODULE_DISABLE_MOUSE=ON \
      -DMODULE_DISABLE_OPENCL=ON \
      -DMODULE_DISABLE_OPENGL=ON \
      -DMODULE_DISABLE_PACKAGES=ON \
      -DMODULE_DISABLE_PLAYER=ON \
      -DMODULE_DISABLE_POWERADAPTER=ON \
      -DMODULE_DISABLE_TERMINAL=ON \
      -DMODULE_DISABLE_TERMINALFONT=ON \
      -DMODULE_DISABLE_TERMINALSIZE=ON \
      -DMODULE_DISABLE_TERMINALTHEME=ON \
      -DMODULE_DISABLE_THEME=ON \
      -DMODULE_DISABLE_TPM=ON \
      -DMODULE_DISABLE_VULKAN=ON \
      -DMODULE_DISABLE_WALLPAPER=ON \
      -DMODULE_DISABLE_WEATHER=ON \
      -DMODULE_DISABLE_WM=ON \
      -DMODULE_DISABLE_WMTHEME=ON \
      -DPACKAGES_REMOVE_DISABLED=ON
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

If you're still here...it's not over yet!  We now need a kernel to run all of
our software on.  Therefore, we must proceed to
[building the kernel](06-building-the-kernel.md).

