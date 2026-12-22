# Tux64 Installation Guide
<img src="../logo.png" width="156" height="156"/>

* Previous Page: [Chapter 7 - Creating The Root Filesystem](07-creating-the-root-filesystem.md)
* Next Page: [Chapter 9 - Building The Bootloader](09-building-the-bootloader.md)

## Chapter 8 - Creating The Initramfs

This chapter is optional, as we do not need an initramfs image to boot, by
default.  However, if you choose to use an initramfs image for your own specific
setup, this chapter may be of interest to you.

An initramfs image is a small self-contained root stored inside a CPIO archive.
An initramfs image is usually used to assist in preparing the system to mount
the root filesystem.  For example, if you have an encrypted root partition,
you will need an initramfs image to first decrypt the root, mount the root, and
finally `chroot` into the root partition.

For the initramfs, everything we need to run our desired software must be copied
from the root filesystem.  Notably, this includes `gcc` and `musl`.  If you
would like, it may be of interest to link such libraries statically to reduce
memory usage and improve code performance since usually there is only one or
a couple of programs in the initramfs.  For more information on initramfs
images, see [here](https://wiki.gentoo.org/wiki/Custom_Initramfs).

To create the initramfs image, first install all the files you wish to include
to `${TUX64_BUILD_ROOT}/initramfs`.  This will be very similar to the process of
creating the root filesystem, therefore documentation will not be provided for
this step.

Next, you will use the following fat command to create a CPIO archive from the
initramfs directory:

```
cd ${TUX64_BUILD_ROOT}/initramfs
find . -print0 | cpio \
    --null \
    --create \
    --verbose \
    --format=newc \
    > ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_BOOTLOADER}/boot/initramfs.cpio
```

We now have everything for our Linux installation created.  However, we don't
yet have a way to boot Linux.  To solve this, we will proceed to
[building the bootloader](09-building-the-bootloader.md).

