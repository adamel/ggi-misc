/* $Id: move.c,v 1.1 1999/01/12 18:11:55 becka Exp $
******************************************************************************

   Graphics library for GGI. WMH stuff.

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

int GGIwmhmove(ggi_visual *vis,int x,int y)
{
	struct Xhooks *xhook;                                                   
	xhook=LIBGGI_PRIVATE(vis);

	ggLock(xhook->XLibLock);                                        
	XMoveWindow(xhook->display, xhook->window, x, y);
        XSync(xhook->display,0);
	ggUnlock(xhook->XLibLock);

	return 0;
}

int GGIwmhresize(ggi_visual *vis,int x,int y)
{
	struct Xhooks *xhook;                                                   
	xhook=LIBGGI_PRIVATE(vis);

	ggLock(xhook->XLibLock);                                        
	XResizeWindow(xhook->display, xhook->window, x, y);
        XSync(xhook->display,0);
	ggUnlock(xhook->XLibLock);

	return 0;
}

int GGIwmhmaximize(ggi_visual *vis,int x,int y)
{
	struct Xhooks *xhook;
	Window w_dummy;
	int i_dummy;
	unsigned int ui_dummy,width,height;
	
	xhook=LIBGGI_PRIVATE(vis);

	ggLock(xhook->XLibLock);                                        

	XGetGeometry(xhook->display, RootWindow(xhook->display, xhook->screen), 
		&w_dummy, &i_dummy, &i_dummy,
		&width,&height,
		&ui_dummy,&ui_dummy);
	XResizeWindow(xhook->display, xhook->window, x*width/100, y*height/100);
        XSync(xhook->display,0);
	ggUnlock(xhook->XLibLock);

	return 0;
}

int GGIwmhmoveicon(ggi_visual *vis,int x,int y)
{
	return -1;
}
