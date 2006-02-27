builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS += -DBUILDING_LIBWMH  -DDEBUG_NAMESPACE='"libggiwmh"'
INCLUDES  = -I$(top_srcdir)/include $(extra_includes)

libggiwmh_la_LIBADD = $(builtins_libs) -lggi -lgg
lib_LTLIBRARIES = libggiwmh.la

libggiwmh_la_SOURCES = builtins.c init.c stubs.c
libggiwmh_la_LDFLAGS = $(extra_libraries) -version-info 0:4:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
