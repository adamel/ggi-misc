#!/bin/sh
aclocal -I .
autoheader
automake --add-missing --verbose
autoconf
