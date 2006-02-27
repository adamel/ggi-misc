builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS += -DBUILDING_LIBGCP -DDEBUG_NAMESPACE='"libggigcp"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)

libggigcp_la_LIBADD = $(builtins_libs) -lggi -lgg -lm
lib_LTLIBRARIES = libggigcp.la

libggigcp_la_SOURCES = builtins.c color.c init.c stubs.c
libggigcp_la_LDFLAGS = $(extra_libraries) -version-info 1:1:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
