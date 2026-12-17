#------------------------------------------------------------------------------#
#                           Copyright (c) Tux64 2026                           #
#                     https://github.com/bradleycha/tux64                      #
#------------------------------------------------------------------------------#
# n64io/Makefile.am - GNU Automake script for tux64-n64io.			 			 	 #
#------------------------------------------------------------------------------#

ACLOCAL_AMFLAGS = -I configdir/m4

lib_LTLIBRARIES = \
	libtux64-n64io.la

AM_CFLAGS = \
	-I$(top_srcdir)/src \
	-std=c99 \
	-Wall \
	-Wextra \
	-Wpedantic
LDADD = \
	-ltux64 \
	$(libdir)/libtux64-core.a
libtux64_n64io_la_LDFLAGS = \
	-release $(PACKAGE_VERSION)

libtux64_n64io_la_SOURCES = \
	src/tux64-n64io/controller.c

libtux64_n64io_includedir = $(pkgincludedir)

nodist_libtux64_n64io_include_HEADERS = \
	$(top_builddir)/configdir/tux64-n64io/config.h
libtux64_n64io_include_HEADERS = \
	src/tux64-n64io/tux64-n64io.h \
	src/tux64-n64io/controller.h

