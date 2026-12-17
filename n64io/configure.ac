#------------------------------------------------------------------------------#
#                           Copyright (c) Tux64 2026                           #
#                     https://github.com/bradleycha/tux64                      #
#------------------------------------------------------------------------------#
# n64io/configure.ac - GNU Autoconf script for tux64-n64io.                    #
#------------------------------------------------------------------------------#

m4_include([m4/ax_prefix_config_h.m4])

AC_INIT([tux64-n64io], 0.1.0+setup, [bradleycha@proton.me])

AC_CONFIG_SRCDIR([src/tux64-n64io/tux64-n64io.h])
AC_CONFIG_AUX_DIR([configdir])
AC_CONFIG_HEADERS([configdir/config-noprefix.h])

AC_CANONICAL_HOST

AM_INIT_AUTOMAKE([-Wall -Werror subdir-objects])
AC_CONFIG_FILES([Makefile])
AC_CONFIG_MACRO_DIRS([configdir/m4])
AX_PREFIX_CONFIG_H(configdir/tux64-n64io/config.h)

AC_PROG_CC
AM_PROG_AR
LT_INIT

AC_OUTPUT

