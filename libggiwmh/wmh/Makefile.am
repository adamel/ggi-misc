builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS += -DBUILDING_LIBWMH  -DDEBUG_NAMESPACE='"libggiwmh"'
INCLUDES  = -I$(top_srcdir)/include

libggiwmh_la_LIBADD = $(builtins_libs) -lggi -lgg
lib_LTLIBRARIES = libggiwmh.la

libggiwmh_la_SOURCES = builtins.c clip.c init.c stubs.c
BUILT_SOURCES = $(top_builddir)/wmh/builtins.inc
libggiwmh_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS

MOSTLYCLEANFILES = builtins.inc
MAINTAINERCLEANFILES = Makefile.in

$(top_builddir)/wmh/builtins.inc: $(top_srcdir)/libggiwmh.conf.in
	SED=$(SED) $(srcdir)/genconf.sh $(top_srcdir) libggiwmh.conf.in >$@
