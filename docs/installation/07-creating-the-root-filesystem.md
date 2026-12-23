# Tux64 Installation Guide
<img src="../logo.png" width="156" height="156"/>

* Previous Page: [Chapter 6 - Building The Kernel](06-building-the-kernel.md)
* Next Page: [Chapter 8 - Creating The Initramfs](08-creating-the-initramfs.md)

## Chapter 7 - Creating The Root Filesystem

We will now create our root filesystem which we will use to install the
userspace software to the Nintendo 64.

### Chapter 7.1 - Installing The Userspace Software

We will now install all the software we built in
[Chapter 5](05-building-userspace-software.md).  We manually install because
there tends to be many unnecessary build files which are installed by default,
such as static libraries.  These do nothing but bloat our already limited root
filesystem, thus we only install what needs to be installed.

First, we need to create the base directory structure.

```
cd ${TUX64_BUILD_ROOT}/rootfs
mkdir -p usr/bin usr/lib usr/libexec usr/share etc home root dev proc sys
ln -sf usr/bin bin
ln -sf usr/bin sbin
ln -sf usr/lib lib
ln -sf usr/libexec libexec
```

We will now start installing all of our built userspace software.

#### Chapter 7.1.1 - Installing `gcc`

While `gcc` is a compiler which runs on the host, it also contains support
libraries which must be linked to userspace applications at runtime.

```
cd ${TUX64_BUILD_ROOT}/rootfs/lib
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib/libgcc*.so* ./
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib/libstdc++.so.6.0.36 ./
${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}-strip libstdc++.so.6.0.36
ln -sf libstdc++.so.6.0.36 libstdc++.so.6
ln -sf libstdc++.so.6 libstdc++.so
```

#### Chapter 7.1.2 - Installing `musl`

```
cd ${TUX64_BUILD_ROOT}/rootfs/lib
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib/libc.so ./
ln -sf libc.so ld-musl-mips.so.1
```

#### Chapter 7.1.3 - Installing `tux64-lib`

```
cd ${TUX64_BUILD_ROOT}/rootfs/lib
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib/libtux64-0.1.0+setup.so ./
ln -sf libtux64-0.1.0+setup.so libtux64.so
```

#### Chapter 7.1.4 - Installing `tux64-init`

```
cd ${TUX64_BUILD_ROOT}/rootfs/sbin
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/tux64-init ./
ln -sf tux64-init init
```

#### Chapter 7.1.5 - Installing `openssl`

```
cd ${TUX64_BUILD_ROOT}/rootfs/lib
for lib in libcrypto.so.4 libssl.so.4; do
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib/$lib ./
done
ln -sf libcrypto.so.4 libcrypto.so
ln -sf libssl.so.4 libssl.so
```

#### Chapter 7.1.6 - Installing `ncurses`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
for bin in clear infocmp ncurses6-config tabs tic toe tput tset; do
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/$bin ./
done
ln -sf tic captoinfo
ln -sf tic infotocap
ln -sf tset reset

cd ${TUX64_BUILD_ROOT}/rootfs/lib
for lib in ncurses ncursesw ncurses++ ncurses++w form formw menu menuw panel\
    panelw; do
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib/lib${lib}.so.6.6 ./
    ln -sf lib${lib}.so.6.6 lib${lib}.so.6
    ln -sf lib${lib}.so.6 lib${lib}.so
done

cd ${TUX64_BUILD_ROOT}/rootfs/usr/share
for dir in tabset terminfo; do
    rm -rf $dir
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/share/$dir ./ -r
done
```

#### Chapter 7.1.7 - Installing `coreutils`

```
cd ${TUX64_BUILD_ROOT}/rootfs
for bin in \[ b2sum base32 base64 basename basenc cat chgrp chmod chown chroot\
    cksum comm cp csplit cut date dd df dir dircolors dirname du echo env\
    expand expr factor false fmt fold groups head hostid id install join link\
    ln logname ls md5sum mkdir mkfifo mknod mktemp mv nice nl nm nohup nproc\
    numfmt od paste pathchk pinky pr printenv printf ptx pwd readlink realpath\
    rm rmdir seq sha1sum sha224sum sha256sum sha384sum sha512sum shred shuf\
    sleep sort split stat stdbuf stty sum sync tac tail tee test timeout touch\
    tr true truncate tsort tty uname unexpand uniq unlink users vdir wc whoami\
    yes; do
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/$bin ./bin/
done
cp -r ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/libexec/coreutils ./libexec/
```

#### Chapter 7.1.8 - Installing `util-linux`

```
cd ${TUX64_BUILD_ROOT}/rootfs/lib
for lib in blkid fdisk smartcols; do
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib/lib${lib}.so.1.1.0 ./
    ln -sf lib${lib}.so.1.1.0 lib${lib}.so.1
    ln -sf lib${lib}.so.1 lib${lib}.so
done
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib/libuuid.so.1.3.0 ./
ln -sf libuuid.so.1.3.0 libuuid.so.1
ln -sf libuuid.so.1 libuuid.so

cd ${TUX64_BUILD_ROOT}/rootfs/bin
for bin in bits cal chmem choom chrt colcrt colrm column copyfilerange\
    coresched dmesg eject enosys exch fadvise fallocate fincore findmnt flock\
    getino getopt hardlink hexdump ionice ipcmk ipcrm ipcs irqtop isosize kill\
    last logger look lsblk lsclocks lscpu lsfd lsipc lsirq lslocks lslogins\
    lsmem lsns mcookie mesg more mountpoint namei nsenter pipesz prlimit rename\
    renice rev script scriptlive scriptreplay setarch setpgid setsid setterm\
    taskset uclampset ul unshare utmpdump uuidgen uuidparse waitpid wdctl\
    whereis; do
    
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/$bin ./
done

for link in linux32 linux64 mips mips32 mips64 uname26; do
    ln -sf setarch $link
done
ln -sf last lastb
```

#### Chapter 7.1.9 - Installing `kmod`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/kmod ./
for link in lsmod rmmod insmod modinfo modprobe depmod; do
    ln -sf kmod $link
done
```

#### Chapter 7.1.10 - Installing `procps`

```
cd ${TUX64_BUILD_ROOT}/rootfs
for bin in free hugetop kill pgrep pidof pidwait pkill pmap ps pwdx slabtop\
   tload top uptime vmstat w watch; do
   cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/$bin ./bin/
done
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/sbin/sysctl ./sbin/

cd ${TUX64_BUILD_ROOT}/rootfs/lib
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/lib/libproc2.so.1.0.3 ./
${TUX64_BUILD_ROOT}/tools/bin/${TUX64_TARGET_N64_LINUX}-strip libproc2.so.1.0.3
ln -sf libproc2.so.1.0.3 libproc2.so.1
ln -sf libproc2.so.1.0.3 libproc2.so
```

#### Chapter 7.1.11 - Installing `dash`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/dash ./
ln -sf dash sh
```

#### Chapter 7.1.12 - Installing `grep`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
for bin in grep egrep fgrep; do
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/$bin ./
done
```

#### Chapter 7.1.13 - Installing `sed`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/sed ./
```

#### Chapter 7.1.14 - Installing `bc`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
for bin in bc dc; do
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/$bin ./
done
```

#### Chapter 7.1.15 - Installing `tar`

```
cd ${TUX64_BUILD_ROOT}/rootfs
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/tar ./bin/
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/libexec/rmt ./libexec/
```

#### Chapter 7.1.16 - Installing `gzip`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
for bin in gunzip gzexe gzip uncompress zcat zcmp zdiff zegrep zfgrep zforce\
    zgrep zless zmore znew; do
    cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/$bin ./
done
```

#### Chapter 7.1.17 - Installing `time`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/time ./
```

#### Chapter 7.1.18 - Installing `nano`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/nano ./
ln -sf nano rnano
```

#### Chapter 7.1.19 - Installing `fastfetch`

```
cd ${TUX64_BUILD_ROOT}/rootfs/bin
cp ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_LINUX}/bin/fastfetch ./
```

### Chapter 7.2 - Configuring The Root Filesystem

We now need to create configuration files which will be used by our userspace
software.

#### Chapter 7.2.1 - Configuring `/etc/passwd`

`/etc/passwd` defines the accounts for the system.  Some software, such as
`whoami`, will use `/etc/passwd` to get the name of an account.  Therefore, we
need to at least define the root account.  Open
`${TUX64_BUILD_ROOT}/rootfs/etc/passwd` in your text editor of choice and add
the following:

```
root:x:0:0::/root:/bin/sh
```

This assigns the name "root" to account 0 with a home directory located at
`/root` and login shell `/bin/sh`.

#### Chapter 7.2.2 - Configuring `/etc/group`

`/etc/group` defines the groups for the system and every account from
`/etc/passwd` which is part of each group.  Open
`${TUX64_BUILD_ROOT}/rootfs/etc/group` in your text editor and paste in the
following:

```
root:x:0:root
```

This will create a group named "root" with group ID 0 with the user account
"root" belonging to the group.

#### Chapter 7.2.3 - Configuring `/etc/profile`

`/etc/profile` is a shell script run on startup by `dash`.  It can be useful
for setting global shell configuration.  Open
`${TUX64_BUILD_ROOT}/rootfs/etc/profile` in your text editor and paste in the
following:

```
# /etc/profile sample configuration

# color codes which can prefix text to add color
NOCOLOR="$(tput sgr0)"
BLACK="$(tput setaf 0)"
RED="$(tput setaf 1)"
GREEN="$(tput setaf 2)"
BROWN="$(tput setaf 3)"
BLUE="$(tput setaf 4)"
PURPLE="$(tput setaf 5)"
CYAN="$(tput setaf 6)"
LIGHT_GRAY="$(tput setaf 7)"

# these must be gathered from the system
USER=$(whoami)
HOST=$(uname -n 2>/dev/null)

# this formats the shell prompt to look like "[user@host] $"
PS1="$LIGHT_GRAY[${RED}${USER}${LIGHT_GRAY}@${BROWN}${HOST}$LIGHT_GRAY] $LIGHT_GRAY\$$NOCOLOR "

# export our shell path, used by some programs such as dircolors
export SHELL=/bin/dash

# enable color output on tools which support it
alias ls="ls --color=auto"
alias grep="grep --color=auto"
alias dir="dir --color=auto"
alias vdir="vdir --color=auto"
```

### Chapter 7.3 - Creating The Root Filesystem Image

To use our root filesystem with Linux on the Nintendo 64, we need to embed it
as an image file into the cartridge.  Thus, we need to create a disk image.

First, we will create an empty file which we will create the root filesystem
image in.  This can be done with the following commands:

```
dd \
    if=/dev/zero \
    of=${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_BOOTLOADER}/boot/rootfs.img \
    bs=1M \
    count=48
```

This will create a 48MiB image file.  This should be plently enough for most
users.  Note that `bs=1M` means "block size of 1 mebibyte", and `count=48`
means "copy 48 blocks of size 1 mebibyte".  This should help if you would like
to create root filesystem images of different sizes.  Note, however, that the
root filesystem image must be aligned to a 4KiB boundary.

We will now create our filesystem within the image and install the root
filesystem.  We can accomplish this using the following command:

```
${TUX64_BUILD_ROOT}/tools/bin/mke2fs \
    ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_BOOTLOADER}/boot/rootfs.img \
    -d ${TUX64_BUILD_ROOT}/rootfs \
    -t ext4 \
    -b 4096
```

This will make an ext4 filesystem with a block size of 4KiB, and copy all files
from `${TUX64_BUILD_ROOT}/rootfs` into the root filesystem image.  While
theoretically we could use a block size of 1KiB, this would currently fail to
boot as the kernel expects a minimum block size of 4KiB.

Note that the above command does not create completely reproducible root
filesystem images.  This is because, by default, some randomness is used to
configure certain properties, such as the GUID.  For more information, it is
recommended to read the manpages for `mke2fs`.

We now have our root filesystem image created, and ready to be installed.
However, depending on if you installed extra software or have your setup
configured differently from this tutorial, you may need extra work done to
prepare the root filesystem to be mounted.

To fix this, we need to [create an initramfs image](08-creating-the-initramfs.md).

