displaydir=$(top_builddir)/display
displaylibdir=${libdir}/${ggi_subdir}/wmh/display

EXTRA_LTLIBRARIES = X_wmh.la directx_wmh.la pseudo_stubs_wmh.la quartz_wmh.la \
	vnc_wmh.la

displaylib_LTLIBRARIES = @DISPLAYMODULES@


libggiwmh = ${top_builddir}/wmh/libggiwmh.la


directx_wmh_la_LIBADD = ${displaydir}/directx/libdirectx_wmh.la ${libggiwmh}
directx_wmh_la_SOURCES =
directx_wmh_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/directx/EXPSYMS

pseudo_stubs_wmh_la_LIBADD = ${displaydir}/pseudo_stubs/libpseudo_stubs_wmh.la ${libggiwmh}
pseudo_stubs_wmh_la_SOURCES =
pseudo_stubs_wmh_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/pseudo_stubs/EXPSYMS

quartz_wmh_la_LIBADD = ${displaydir}/quartz/libquartz_wmh.la ${libggiwmh}
quartz_wmh_la_SOURCES =
quartz_wmh_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/quartz/EXPSYMS

vnc_wmh_la_LIBADD = ${displaydir}/vnc/libvnc_wmh.la ${libggiwmh}
vnc_wmh_la_SOURCES =
vnc_wmh_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/vnc/EXPSYMS

X_wmh_la_LIBADD = ${displaydir}/X/libX_wmh.la ${libggiwmh}
X_wmh_la_SOURCES =
X_wmh_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/X/EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
