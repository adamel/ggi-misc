AM_CPPFLAGS = -DBUILDING_LIBGCP -DDEBUG_NAMESPACE='"libggigcp"'
INCLUDES  = -I$(top_srcdir)/include $(extra_includes)
libggigcp_la_LIBADD = -lggi -lgg -lm

lib_LTLIBRARIES = libggigcp.la

libggigcp_la_SOURCES = init.c stubs.c color.c
libggigcp_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
