AM_CPPFLAGS =
AM_CPPFLAGS += -no-cpp-precomp
AM_CPPFLAGS += -I/System/Library/Frameworks
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiwmh.display.quartz"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = libquartz_wmh.la

libquartz_wmh_la_SOURCES = flags.c init.c listener.c \
			move.c order.c size.c texts.c
libquartz_wmh_la_LDFLAGS = -framework ApplicationServices -framework Carbon


EXTRA_DIST = EXPSYMS quartzwmh.h

MAINTAINERCLEANFILES = Makefile.in
