INCLUDES = -DBUILDING_LIBWMH  -I$(top_srcdir)/include $(extra_includes)
libwmh_la_LIBADD = -lggi -lgg

lib_LTLIBRARIES = libwmh.la

libwmh_la_SOURCES = init.c stubs.c
libwmh_la_LDFLAGS = $(extra_libraries) -version-info 0:1:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
