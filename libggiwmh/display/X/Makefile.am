AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiwmh.display.X"'
INCLUDES = -I$(top_srcdir)/include $(X_CFLAGS)
libX_wmh_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)

noinst_LTLIBRARIES = libX_wmh.la

libX_wmh_la_SOURCES = clip.c flags.c init.c move.c order.c texts.c

EXTRA_DIST = EXPSYMS xwmh.h

MAINTAINERCLEANFILES = Makefile.in
