/* $Id: init.c,v 1.1 1999/01/12 18:11:55 becka Exp $
******************************************************************************

   Graphics library for GGI.

   Copyright (C) 1999 Andreas Beck	[becka@ggi-project.org]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#include <ggi/internal/ggi-dl.h>
#include "wmh_int.h"

int GGIdlinit(ggi_visual *vis,const char *args,void *argptr)
{
	wmhext *me=LIBGGI_WMHEXT(vis);

	me->move    =GGIwmhmove;
	me->resize  =GGIwmhresize;
	me->settitle=GGIwmhsettitle;
	me->maximize=GGIwmhmaximize;
	me->zorder  =GGIwmhzorder;
	me->iconify =GGIwmhiconify;
	me->moveicon=GGIwmhmoveicon;
	me->seticontitle=GGIwmhseticontitle;
	
	return GGI_DL_EXTENSION;
}

int GGIdlcleanup(ggi_visual *vis)
{
	return 0;
}

#include <ggi/internal/ggidlinit.h>
