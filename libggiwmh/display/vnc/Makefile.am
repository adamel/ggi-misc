AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiwmh.display.vnc"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libvnc_wmh_la_LIBADD =

noinst_LTLIBRARIES = libvnc_wmh.la

libvnc_wmh_la_SOURCES = clip.c flags.c init.c texts.c

EXTRA_DIST = EXPSYMS vncwmh.h
