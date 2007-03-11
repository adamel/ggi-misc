/* $Id: xwmh.h,v 1.5 2005/09/26 13:53:28 cegger Exp $
******************************************************************************

   WMH extension - X sublib header

   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]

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

#ifndef _GGI_DISPLAY_XWMH_H
#define _GGI_DISPLAY_XWMH_H

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/x.h>
#include <ggi/internal/wmh.h>


wmhfunc_move		GGIwmh_x_move;
wmhfunc_resize		GGIwmh_x_resize;
wmhfunc_getpos		GGIwmh_x_getpos;
wmhfunc_getsize		GGIwmh_x_getsize;
wmhfunc_settitle	GGIwmh_x_settitle;
wmhfunc_maximize	GGIwmh_x_maximize;
wmhfunc_zorder		GGIwmh_x_zorder;
wmhfunc_iconify		GGIwmh_x_iconify;
wmhfunc_moveicon	GGIwmh_x_moveicon;
wmhfunc_seticontitle	GGIwmh_x_seticontitle;
wmhfunc_allowresize	GGIwmh_x_allowresize;
wmhfunc_setflags	GGIwmh_x_setflags;


#endif /* _GGI_DISPLAY_XWMH_H */
