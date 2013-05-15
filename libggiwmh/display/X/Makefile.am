AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiwmh.display.X"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += $(X_CFLAGS)
AM_CPPFLAGS += @AM_CPPFLAGS@

libX_wmh_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)

noinst_LTLIBRARIES = libX_wmh.la

libX_wmh_la_SOURCES = clip.c flags.c init.c move.c order.c texts.c

EXTRA_DIST = EXPSYMS xwmh.h

MAINTAINERCLEANFILES = Makefile.in
