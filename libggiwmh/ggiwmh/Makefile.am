INCLUDES = -DBUILDING_LIBGGIWMH  -I$(top_srcdir)/include $(extra_includes)
libggiwmh_la_LIBADD = -lggi -lgg

lib_LTLIBRARIES = libggiwmh.la

libggiwmh_la_SOURCES = init.c stubs.c
libggiwmh_la_LDFLAGS = $(extra_libraries) -version-info 0:1 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

ggiincludedir = $(includedir)/ggi
ggiinclude_HEADERS = wmh.h
internincludedir = $(includedir)/ggi/internal
interninclude_HEADERS = wmh_int.h

EXTRA_DIST = EXPSYMS
