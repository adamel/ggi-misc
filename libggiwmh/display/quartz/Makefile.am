INCLUDES = -I$(top_srcdir)/include $(extra_includes)
quartz_wmh_la_LIBADD = $(top_builddir)/wmh/libggiwmh.la
quartz_wmh_la_LDFLAGS = $(extra_libraries) -module -no-undefined \
	-avoid-version -export-symbols $(srcdir)/EXPSYMS \
	-Xlinker -framework -Xlinker ApplicationServices \
	-Xlinker -framework -Xlinker Carbon

sublib_LTLIBRARIES = quartz_wmh.la

quartz_wmh_la_SOURCES = init.c move.c order.c size.c texts.c


sublibdir = $(libdir)/$(ggi_subdir)/wmh/display

EXTRA_DIST = EXPSYMS quartzwmh.h

MAINTAINERCLEANFILES = Makefile.in

AM_CPPFLAGS = -no-cpp-precomp -I/System/Library/Frameworks -DDEBUG_NAMESPACE='"libggiwmh.display.quartz"'
