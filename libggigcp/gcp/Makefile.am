INCLUDES = -DBUILDING_LIBGCP  -I$(top_srcdir)/include $(extra_includes)
libgcp_la_LIBADD = -lggi -lgg

lib_LTLIBRARIES = libgcp.la

libgcp_la_SOURCES = init.c stubs.c color.c
libgcp_la_LDFLAGS = $(extra_libraries) -version-info 0:8:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
