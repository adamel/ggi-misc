defaultdir=$(top_builddir)/default
defaultlibdir=${libdir}/${ggi_subdir}/gcp/default

EXTRA_LTLIBRARIES = color_gcp.la

defaultlib_LTLIBRARIES = @DEFAULTMODULES@


libggigcp = ${top_builddir}/gcp/libggigcp.la


color_gcp_la_LIBADD = ${defaultdir}/color/libcolor_gcp.la ${libggigcp}
color_gcp_la_SOURCES =
color_gcp_la_LDFLAGS = -rpath ${defaultlibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/default/color/EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
