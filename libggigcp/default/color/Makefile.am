AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigcp.default.color"'
INCLUDES = -I$(top_srcdir)/include
libcolor_gcp_la_LIBADD = -lm

noinst_LTLIBRARIES = libcolor_gcp.la

libcolor_gcp_la_SOURCES = blending.c color.c init.c gamma.c lightness.c \
		   luminance.c

EXTRA_DIST = EXPSYMS color.h

MAINTAINERCLEANFILES = Makefile.in
