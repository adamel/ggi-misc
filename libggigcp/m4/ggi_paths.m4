dnl libgii (un)installed path

AC_DEFUN([GGI_INST_PATH],
[

AC_ARG_WITH([ggi],
[  --with-ggi=DIR          use the LibGGI installed with prefix DIR
                           (can be used to specify location of LibGII too)],
CFLAGS="$CFLAGS -I$withval/include"
  CPPFLAGS="$CPPFLAGS -I$withval/include"
  LDFLAGS="$LDFLAGS -L$withval/lib",
CFLAGS="$CFLAGS -I$prefix/include"
  CPPFLAGS="$CPPFLAGS -I$prefix/include"
  LDFLAGS="$LDFLAGS -L$prefix/lib")

])


AC_DEFUN([GGI_UNINST_PATH],
[

AC_ARG_WITH([uninst-ggi],
[  --with-uninst-ggi=DIR   use uninstalled copy of LibGGI found in DIR],
absval=`(cd "$withval"; pwd)`
CFLAGS="$CFLAGS -I$absval/include"
  CPPFLAGS="$CPPFLAGS -I$absval/include"
  LDFLAGS="$LDFLAGS -L$absval/ggi",
CFLAGS="$CFLAGS -I$prefix/include"
  CPPFLAGS="$CPPFLAGS -I$prefix/include"
  LDFLAGS="$LDFLAGS -L$prefix/ggi")

])
