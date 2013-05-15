builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS =
AM_CPPFLAGS += -DBUILDING_LIBGCP
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigcp"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libggigcp_la_LIBADD = $(builtins_libs) -lggi -lgg -lm
lib_LTLIBRARIES = libggigcp.la

libggigcp_la_SOURCES = builtins.c color.c init.c stubs.c
BUILT_SOURCES = $(top_builddir)/gcp/builtins.inc
libggigcp_la_LDFLAGS = $(extra_libraries) -version-info 2:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS

MOSTLYCLEANFILES = builtins.inc
MAINTAINERCLEANFILES = Makefile.in

$(top_builddir)/gcp/builtins.inc: $(top_srcdir)/libggigcp.conf.in
	SED=$(SED) $(srcdir)/genconf.sh $(top_srcdir) libggigcp.conf.in >$@
