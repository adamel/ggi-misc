AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggiwmh.display.directx"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
directx_wmh_la_LIBADD = $(top_builddir)/wmh/libggiwmh.la -lgg -luser32
directx_wmh_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = directx_wmh.la

directx_wmh_la_SOURCES = init.c move.c texts.c order.c

sublibdir = $(libdir)/ggi/wmh/display

EXTRA_DIST = EXPSYMS directxwmh.h
