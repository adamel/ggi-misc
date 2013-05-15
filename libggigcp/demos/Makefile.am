AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

LDADD = $(top_builddir)/gcp/libggigcp.la -lggi -lgii

noinst_PROGRAMS = gcpconv gcpblend gcplight

MAINTAINERCLEANFILES = Makefile.in
