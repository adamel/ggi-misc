/* $Id: texts.c,v 1.1 1999/01/12 18:11:55 becka Exp $
******************************************************************************

   Graphics library for GGI. WMH stuff. Texts, titles and stuff.

   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]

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

#include <ggi/internal/ggi-dl.h>
#include "wmh_int.h"
#include <ggi/display/x.h>

int GGIwmhsettitle(ggi_visual *vis,const char *title)
{
	struct Xhooks *xhook;                                                   
	xhook=LIBGGI_PRIVATE(vis);

	ggLock(xhook->XLibLock);
	XStoreName(xhook->display, xhook->window, title);
        XSync(xhook->display,0);
	ggUnlock(xhook->XLibLock);

	return 0;
}

int GGIwmhseticontitle(ggi_visual *vis,const char *title)
{
	struct Xhooks *xhook;                                                   
	xhook=LIBGGI_PRIVATE(vis);

	ggLock(xhook->XLibLock);
	XSetIconName(xhook->display, xhook->window, title);
        XSync(xhook->display,0);
	ggUnlock(xhook->XLibLock);

	return 0;
}

int GGIwmhiconify(ggi_visual *vis,int onoff)
{
	struct Xhooks *xhook;                                                   
	xhook=LIBGGI_PRIVATE(vis);

	ggLock(xhook->XLibLock);
	if (onoff) {
		XIconifyWindow(xhook->display, xhook->window, xhook->screen);
	} else {
		XMapWindow(xhook->display, xhook->window);
	}
        XSync(xhook->display,0);
	ggUnlock(xhook->XLibLock);

	return 0;
}

