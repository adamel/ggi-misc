AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiwmh.display.pseudo_stubs"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libpseudo_stubs_wmh_la_LIBADD =

noinst_LTLIBRARIES = libpseudo_stubs_wmh.la

libpseudo_stubs_wmh_la_SOURCES = clip.c flags.c init.c move.c order.c texts.c

EXTRA_DIST = EXPSYMS pseudostubswmh.h

MAINTAINERCLEANFILES = Makefile.in
