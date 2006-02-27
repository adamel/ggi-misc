AM_CPPFLAGS += -no-cpp-precomp -I/System/Library/Frameworks -DDEBUG_NAMESPACE='"libggiwmh.display.quartz"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)

noinst_LTLIBRARIES = libquartz_wmh.la

libquartz_wmh_la_SOURCES = flags.c init.c move.c order.c size.c texts.c
libquartz_wmh_la_LDFLAGS = -framework ApplicationServices -framework Carbon


EXTRA_DIST = EXPSYMS quartzwmh.h

MAINTAINERCLEANFILES = Makefile.in
