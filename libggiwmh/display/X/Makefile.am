AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggiwmh.display.X"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)
X_wmh_la_LIBADD = $(top_builddir)/wmh/libggiwmh.la -lgg \
	$(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
X_wmh_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = X_wmh.la

X_wmh_la_SOURCES = init.c move.c texts.c order.c

sublibdir = $(libdir)/ggi/wmh/display

EXTRA_DIST = EXPSYMS xwmh.h
