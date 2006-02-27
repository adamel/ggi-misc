AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigcp.default.color"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
libcolor_gcp_la_LIBADD = -lm

noinst_LTLIBRARIES = libcolor_gcp.la

libcolor_gcp_la_SOURCES = init.c color.c gamma.c blending.c lightness.c \
		   luminance.c

EXTRA_DIST = EXPSYMS color.h
