INCLUDES = -I${top_srcdir}/ggiwmh \
	-I${top_srcdir}/include ${extra_includes} ${X_CFLAGS}
X_wmh_la_LIBADD = ${top_builddir}/ggiwmh/libggiwmh.la \
	${X_LIBS} -lX11 -lXext
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = X-wmh.la

X_wmh_la_SOURCES = init.c move.c texts.c order.c

sublibdir = ${libdir}/ggi/display
