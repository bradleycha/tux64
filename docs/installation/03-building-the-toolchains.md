# Tux64 Installation Guide
<img src="../logo.png" width="156" height="156"/>

* Previous Page: [Chapter 2 - Obtaining Sources](02-obtaining-sources.md)
* Next Page: [Chapter 4 - Building Host Software](04-building-host-software.md)

## Chapter 3 - Building The Toolchains

In order to build code for the Nintendo 64, we need to create a toolchain which
can build such code.  In fact, we need multiple toolchains, as we are building
both binaries to run under Linux and flat code to run without an operating
system.  We also want to use the 3-stage bootstrapping process to get a
self-compiled compiler to ensure consistent code generation.

### Chapter 3.1 - Building The Host's Toolchain

Before we can build a cross toolchain, we need to build a host toolchain.  This
is so we can build a cross toolchain that was compiled by itself, which gives
more consistent behavior, and have no worry about the quality of our system's
toolchain.

First, we need to build `binutils`, which can be done with the following:

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_HOST}-binutils-bootstrap
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_HOST}-binutils-bootstrap

../../sources/binutils-*/configure \
   --disable-dependency-tracking \
   --host=${TUX64_TARGET_HOST} \
   --prefix=${TUX64_BUILD_ROOT}/tools \
   --program-prefix=${TUX64_TARGET_HOST}- \
   CFLAGS="${TUX64_CFLAGS_HOST}" \
   CXXFLAGS="${TUX64_CXXFLAGS_HOST}" \
   ASFLAGS="${TUX64_ASFLAGS_HOST}" \
   LDFLAGS="${TUX64_LDFLAGS_HOST}" \
   --disable-werror \
   --enable-host-pie \
   --enable-lto
```

This will create our build directory and configure `binutils`.

Next, we need to build `binutils` with the following:

```
make -j${TUX64_MAKEOPTS}
```

This will compile `binutils`, but not install it to our tools directory.  We can
do that with the following:

```
make -j${TUX64_MAKEOPTS} install
```

This will install the compiled binaries for `binutils` to our tools directory.
Note that as part of the default `buildconf.sh`, we have the `-s` flag.  This
strips unused code and data from the final built binaries.  This produces more
efficient binaries, but removes important information for debugging.  We aren't
debugging, so we can strip binaries without consequence.

We now have `binutils` installed for bootstrapping the rest of the toolchain.
Next we configure and build `gcc`.  This process takes 3 stages:

* (stage-1) Compile `gcc` with the system's toolchain
* (stage-2) Compile `gcc` with the stage-1 build
* (stage-3) Compile `gcc` with the stage-2 build, and compare stage-2 and stage-3 to make sure they're the same
* (stage-4) Compile `gcc` with the stage-3 build, but enable link-time optimization (LTO)

This achieves a toolchain which was effectively compiled by itself.  The
advantage to this is the `gcc` binary isn't affected by a potentially buggy or
inferior host toolchain, while downside is it takes much longer to build, likely
hours.

Additionally, we will need to bootstrap the host `gcc` twice.  The first time,
we must disable link-time optimization (LTO) because `gcc` requires that `gcc`
is installed so that its required LTO tools are present.  This is a catch-22
which can be resolved by first building `gcc` with LTO disabled, then building
again with LTO enabled.  Since the code for this `gcc` builds host software,
optimizing `gcc` itself with LTO isn't necessary.  Thus, if you would like to
save some build time for the host toolchain at the cost of efficiency, it is
safe to skip this step.  There will be no difference in generated code between
the stage-3 and stage-4 `gcc`.

Anyways, since it takes so long, let's not waste time and get to building!

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_HOST}-gcc-bootstrap
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_HOST}-gcc-bootstrap

../../sources/gcc-*/configure \
   --disable-dependency-tracking \
   --host=${TUX64_TARGET_HOST} \
   --prefix=${TUX64_BUILD_ROOT}/tools \
   CFLAGS="${TUX64_CFLAGS_HOST} -fno-lto" \
   CXXFLAGS="${TUX64_CXXFLAGS_HOST} -fno-lto" \
   ASFLAGS="${TUX64_ASFLAGS_HOST}" \
   LDFLAGS="${TUX64_LDFLAGS_HOST} -fno-lto" \
   CFLAGS_FOR_TARGET="${TUX64_CFLAGS_HOST} -fno-lto" \
   CXXFLAGS_FOR_TARGET="${TUX64_CXXFLAGS_HOST} -fno-lto" \
   ASFLAGS_FOR_TARGET="${TUX64_ASFLAGS_HOST}" \
   LDFLAGS_FOR_TARGET="${TUX64_LDFLAGS_HOST} -fno-lto" \
   --disable-werror \
   --enable-host-pie \
   --enable-lto \
   --enable-bootstrap \
   --enable-languages=c,c++

make -j${TUX64_MAKEOPTS} all
make -j${TUX64_MAKEOPTS} install
```

This will build the aforementioned non-LTO build of `gcc`.  Before we continue
to build the rest of the toolchain, we need to create symbolic links for
`usetoolchain.sh`.

```
cd ${TUX64_BUILD_ROOT}/tools/bin
ln -sf cpp ${TUX64_TARGET_HOST}-cpp
```

We will now build `gcc` with LTO enabled.  As mentioned previously, if you want
to save some build time, it is safe to skip this step.  Additionally, if you
modified `buildconf.sh` to remove `-flto` from `${TUX64_CFLAGS_HOST}`, there is
no purpose to this step, so you can skip this without consequence.

Note that the `configure` step also sets environment variables for the toolchain
using `usetoolchain.sh`.  Also note that this has to be wrapped using shell slop
to prevent the environment variables from leaking to other builds, which could
cause major problems.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_HOST}-gcc
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_HOST}-gcc

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_HOST} \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_HOST}
   ../../sources/gcc-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_HOST} \
      --prefix=${TUX64_BUILD_ROOT}/tools \
      CFLAGS="${TUX64_CFLAGS_HOST}" \
      CXXFLAGS="${TUX64_CXXFLAGS_HOST}" \
      ASFLAGS="${TUX64_ASFLAGS_HOST}" \
      LDFLAGS="${TUX64_LDFLAGS_HOST}" \
      CFLAGS_FOR_TARGET="${TUX64_CFLAGS_HOST} -fno-lto" \
      CXXFLAGS_FOR_TARGET="${TUX64_CXXFLAGS_HOST} -fno-lto" \
      ASFLAGS_FOR_TARGET="${TUX64_ASFLAGS_HOST} -fno-lto" \
      LDFLAGS_FOR_TARGET="${TUX64_LDFLAGS_HOST} -fno-lto" \
      --disable-werror \
      --enable-host-pie \
      --enable-lto \
      --disable-bootstrap \
      --enable-languages=c,c++
)

make -j${TUX64_MAKEOPTS} all
make -j${TUX64_MAKEOPTS} install
```

Once `gcc` finally finishes building and installing, we will have a fully built
host toolchain.  We will now compile `binutils` using our built version of
`gcc`:

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_HOST}-binutils
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_HOST}-binutils

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_HOST}
   ../../sources/binutils-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_HOST} \
      --prefix=${TUX64_BUILD_ROOT}/tools \
      --program-prefix=${TUX64_TARGET_HOST}- \
      CFLAGS="${TUX64_CFLAGS_HOST}" \
      CXXFLAGS="${TUX64_CXXFLAGS_HOST}" \
      ASFLAGS="${TUX64_ASFLAGS_HOST}" \
      LDFLAGS="${TUX64_LDFLAGS_HOST}" \
      --disable-werror \
      --enable-host-pie \
      --enable-lto
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

If successful so far, you will now have a fully built host toolchain!

### Chapter 3.2 - Building The Bootloader's Toolchain

We will start by building `binutils` for the Nintendo 64's bootloader toolchain.
Note that we use our bootstrapped host toolchain to build the cross toolchain,
however we are still building code to run on the host right now, so we use the
host's compiler flags.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_BOOTLOADER}-binutils
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_BOOTLOADER}-binutils

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_HOST}
   ../../sources/binutils-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_HOST} \
      --target=${TUX64_TARGET_N64_BOOTLOADER} \
      --prefix=${TUX64_BUILD_ROOT}/tools \
      --program-prefix=${TUX64_TARGET_N64_BOOTLOADER}- \
      CFLAGS="${TUX64_CFLAGS_HOST}" \
      CXXFLAGS="${TUX64_CXXFLAGS_HOST}" \
      ASFLAGS="${TUX64_ASFLAGS_HOST}" \
      LDFLAGS="${TUX64_LDFLAGS_HOST}" \
      --disable-werror \
      --enable-host-pie \
      --enable-lto \
      --with-cpu=mips64vr4300
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

Next, we will build `gcc`.  We don't need to build the full toolchain since we
will only be using it to build the bootloader, which only requires the compiler
runtime for basic operations.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_BOOTLOADER}-gcc
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_BOOTLOADER}-gcc

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_HOST} \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_BOOTLOADER}
   ../../sources/gcc-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_HOST} \
      --target=${TUX64_TARGET_N64_BOOTLOADER} \
      --prefix=${TUX64_BUILD_ROOT}/tools \
      CFLAGS="${TUX64_CFLAGS_HOST}" \
      CXXFLAGS="${TUX64_CXXFLAGS_HOST}" \
      ASFLAGS="${TUX64_ASFLAGS_HOST}" \
      LDFLAGS="${TUX64_LDFLAGS_HOST}" \
      CFLAGS_FOR_TARGET="${TUX64_CFLAGS_N64_BOOTLOADER} -fno-lto" \
      CXXFLAGS_FOR_TARGET="${TUX64_CXXFLAGS_N64_BOOTLOADER} -fno-lto" \
      ASFLAGS_FOR_TARGET="${TUX64_ASFLAGS_N64_BOOTLOADER}" \
      LDFLAGS_FOR_TARGET="${TUX64_LDFLAGS_N64_BOOTLOADER} -fno-lto" \
      --disable-werror \
      --enable-host-pie \
      --enable-lto \
      --disable-bootstrap \
      --enable-languages=c \
      --with-arch=vr4300 \
      --with-tune=vr4300 \
      --with-abi=o64 \
      --disable-multilib \
      --without-headers \
      --disable-shared \
      --disable-libssp
)

make -j${TUX64_MAKEOPTS} all-gcc
make -j${TUX64_MAKEOPTS} install-gcc
make -j${TUX64_MAKEOPTS} all-target-libgcc
make -j${TUX64_MAKEOPTS} install-target-libgcc
```

Once complete, you will now have a cross toolchain for the bootloader!

### Chapter 3.3 - Building The Nintendo 64 Kernel and Userspace Toolchain

Now we need to build the toolchain which will compile the Nintendo 64's Linux
kernel and userspace software.  This is the most tedious part, because we have
to build `musl` to build the toolchain, but we need the toolchain to build
`musl`.

First, we will install kernel headers.  These are required for various
supporting `gcc` libraries.

```
mkdir ${TUX64_BUILD_ROOT}/builds/linux-headers
cd ${TUX64_BUILD_ROOT}/builds/linux-headers

${TUX64_BUILD_ROOT}/scripts/kernel-make.sh headers_install
```

We will now build `binutils` as we did for the previous parts, but now
targetting Linux instead of the bootloader.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-binutils
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-binutils

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_HOST}
   ../../sources/binutils-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_HOST} \
      --target=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools \
      --program-prefix=${TUX64_TARGET_N64_LINUX}- \
      CFLAGS="${TUX64_CFLAGS_HOST}" \
      CXXFLAGS="${TUX64_CXXFLAGS_HOST}" \
      ASFLAGS="${TUX64_ASFLAGS_HOST}" \
      LDFLAGS="${TUX64_LDFLAGS_HOST}" \
      --disable-werror \
      --enable-host-pie \
      --enable-lto \
      --with-cpu=mips64vr4300
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

Next, we build the bootstrapping `gcc`.  This will be used to compile `musl`,
which whill then be used to build the full `gcc` toolchain.  We only want to
build and install the compiler itself, as `libgcc` depends on `musl`.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-gcc-bootstrap
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-gcc-bootstrap

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_HOST} \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/gcc-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_HOST} \
      --target=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools \
      CFLAGS="${TUX64_CFLAGS_HOST}" \
      CXXFLAGS="${TUX64_CXXFLAGS_HOST}" \
      ASFLAGS="${TUX64_ASFLAGS_HOST}" \
      LDFLAGS="${TUX64_LDFLAGS_HOST}" \
      CFLAGS_FOR_TARGET="${TUX64_CFLAGS_N64_LINUX} -fno-lto" \
      CXXFLAGS_FOR_TARGET="${TUX64_CXXFLAGS_N64_LINUX} -fno-lto" \
      ASFLAGS_FOR_TARGET="${TUX64_ASFLAGS_N64_LINUX}" \
      LDFLAGS_FOR_TARGET="${TUX64_LDFLAGS_N64_LINUX} -fno-lto" \
      --disable-werror \
      --enable-host-pie \
      --enable-lto \
      --disable-bootstrap \
      --enable-languages=c,c++ \
      --with-arch=vr4300 \
      --with-tune=vr4300 \
      --with-abi=32 \
      --disable-multilib \
      --enable-static \
      --disable-shared \
      --disable-libssp \
      --disable-libgomp \
      --disable-libsanitizer \
      --disable-libatomic
)

make -j${TUX64_MAKEOPTS} all-gcc
make -j${TUX64_MAKEOPTS} install-gcc
```

Once this completes, we need to configure `musl` and install its headers and
compiler runtime.  We will build a shared object for `musl` once our toolchain
is complete.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-musl-bootstrap
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-musl-bootstrap

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/musl-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      --syslibdir=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX} -fno-lto" \
      ASFLAGS="${TUX64_ASFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX} -fno-lto" \
      --enable-static \
      --disable-shared
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
make -j${TUX64_MAKEOPTS} install-headers
```

Now we will return to the bootstrapping `gcc` build to build the rest of the
toolchain.  We only need `libgcc` to build, so we will skip all other
libraries.

```
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-gcc-bootstrap
make -j${TUX64_MAKEOPTS} all-target-libgcc
make -j${TUX64_MAKEOPTS} install-target-libgcc
```

We now build `musl` as a shared object.  This is dependent on having `libgcc`
present, however `libgcc` depends on having `musl` built.  This circular
dependency is why we couldn't just build `musl` as a shared library right away.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-musl
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-musl

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/musl-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX} \
      --syslibdir=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib \
      CFLAGS="${TUX64_CFLAGS_N64_LINUX} -fno-lto" \
      ASFLAGS="${TUX64_ASFLAGS_N64_LINUX}" \
      LDFLAGS="${TUX64_LDFLAGS_N64_LINUX} -fno-lto" \
      --enable-static \
      --enable-shared
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
make -j${TUX64_MAKEOPTS} install-headers
```

Lastly, we will build the full `gcc` toolchain.  Notice that we will link
against the shared libc object created by the previous step.

```
mkdir ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-gcc
cd ${TUX64_BUILD_ROOT}/builds/${TUX64_TARGET_N64_LINUX}-gcc

(
   . ${TUX64_BUILD_ROOT}/scripts/usetoolchain.sh \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_HOST} \
      ${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}
   ../../sources/gcc-*/configure \
      --disable-dependency-tracking \
      --host=${TUX64_TARGET_HOST} \
      --target=${TUX64_TARGET_N64_LINUX} \
      --prefix=${TUX64_BUILD_ROOT}/tools \
      CFLAGS="${TUX64_CFLAGS_HOST}" \
      CXXFLAGS="${TUX64_CXXFLAGS_HOST}" \
      ASFLAGS="${TUX64_ASFLAGS_HOST}" \
      LDFLAGS="${TUX64_LDFLAGS_HOST}" \
      CFLAGS_FOR_TARGET="${TUX64_CFLAGS_N64_LINUX} -fno-lto" \
      CXXFLAGS_FOR_TARGET="${TUX64_CXXFLAGS_N64_LINUX} -fno-lto" \
      ASFLAGS_FOR_TARGET="${TUX64_ASFLAGS_N64_LINUX}" \
      LDFLAGS_FOR_TARGET="${TUX64_LDFLAGS_N64_LINUX} -fno-lto" \
      --disable-werror \
      --enable-host-pie \
      --enable-lto \
      --disable-bootstrap \
      --enable-languages=c,c++ \
      --with-arch=vr4300 \
      --with-tune=vr4300 \
      --with-abi=32 \
      --disable-multilib \
      --enable-static \
      --enable-shared \
      --disable-libsanitizer
)

make -j${TUX64_MAKEOPTS}
make -j${TUX64_MAKEOPTS} install
```

We now have a fully bootstrapped cross-compiler which can build both the Linux
kernel, as well as userspace software to run on the Nintendo 64!

We will now proceed to [building host software](04-building-host-software.md).

