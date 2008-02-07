AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiwmh.display.directx"'
INCLUDES = -I$(top_srcdir)/include
libdirectx_wmh_la_LIBADD = -luser32

noinst_LTLIBRARIES = libdirectx_wmh.la

libdirectx_wmh_la_SOURCES = clip.c flags.c init.c move.c order.c texts.c

EXTRA_DIST = EXPSYMS directxwmh.h

MAINTAINERCLEANFILES = Makefile.in
