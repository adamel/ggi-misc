AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggigcp.default.color"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
color_gcp_la_LIBADD = $(top_builddir)/gcp/libggigcp.la -lggi -lgg -lm
color_gcp_la_LDFLAGS = $(extra_libraries) -module -no-undefined \
		-avoid-version -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = color_gcp.la

color_gcp_la_SOURCES = init.c color.c gamma.c blending.c lightness.c \
		   luminance.c

sublibdir = $(libdir)/ggi/gcp/default

EXTRA_DIST = EXPSYMS color.h
