AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggiwmh.display.pseudo_stubs"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
pseudo_stubs_wmh_la_LIBADD = $(top_builddir)/wmh/libggiwmh.la -lgg
pseudo_stubs_wmh_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = pseudo_stubs_wmh.la

pseudo_stubs_wmh_la_SOURCES = init.c move.c texts.c order.c

sublibdir = $(libdir)/ggi/wmh/display

EXTRA_DIST = EXPSYMS pseudostubswmh.h
