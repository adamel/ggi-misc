INCLUDES = -I${top_srcdir}/include ${extra_includes}

lib_LTLIBRARIES = libggiwmh.la

libggiwmh_la_SOURCES = init.c stubs.c
libggiwmh_la_LDFLAGS = ${extra_libraries} -export-symbols ${srcdir}/EXPSYMS \
	-version-info 0:1
libggiwmh_la_LIBADD = -lggi

ggiincludedir = ${includedir}/ggi
ggiinclude_HEADERS = wmh.h
internincludedir = ${includedir}/ggi/internal
interninclude_HEADERS = wmh_int.h
