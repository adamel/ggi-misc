INCLUDES = -I${top_srcdir}/include ${extra_includes}

lib_LTLIBRARIES = libggiwmh.la

libggiwmh_la_SOURCES = init.c stubs.c
libggiwmh_la_LDFLAGS = ${extra_libraries} -version-info 1:0
libggiwmh_la_ = ${top_builddir}/ggi/libggi.la

ggiincludedir = ${includedir}/ggi
ggiinclude_HEADERS = wmh.h
internincludedir = ${includedir}/ggi/internal
interninclude_HEADERS = wmh_int.h
