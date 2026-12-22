# Tux64 Installation Guide
<img src="../logo.png" width="156" height="156"/>

* Previous Page: [Chapter 7 - Creating The Root Filesystem](07-creating-the-root-filesystem.md)
* Next Page: [Chapter 9 - Building The Bootloader](09-building-the-bootloader.md)

## Chapter 8 - Creating The Initramfs

TODO: figure out what exactly we need in our initramfs, if we even need one at
all.  for now, just do the following:

```
touch ${TUX64_BUILD_ROOT}/tools/${TUX64_TARGET_N64_BOOTLOADER}/boot/initramfs.cpio
```

We will now proceed to [building the bootloader](09-building-the-bootloader.md).

