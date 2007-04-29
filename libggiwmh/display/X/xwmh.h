/* $Id: xwmh.h,v 1.8 2007/04/29 00:19:47 cegger Exp $
******************************************************************************

   WMH extension - X target header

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


wmhfunc_move		WMH_x_move;
wmhfunc_resize		WMH_x_resize;
wmhfunc_getpos		WMH_x_getpos;
wmhfunc_getsize		WMH_x_getsize;
wmhfunc_settitle	WMH_x_settitle;
wmhfunc_maximize	WMH_x_maximize;
wmhfunc_zorder		WMH_x_zorder;
wmhfunc_iconify		WMH_x_iconify;
wmhfunc_moveicon	WMH_x_moveicon;
wmhfunc_seticontitle	WMH_x_seticontitle;
wmhfunc_allowresize	WMH_x_allowresize;
wmhfunc_setflags	WMH_x_setflags;

struct ggiwmh_x_priv {
	struct gg_observer *observ;
};

#endif /* _GGI_DISPLAY_XWMH_H */
