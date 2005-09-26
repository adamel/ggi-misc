/* $Id: directxwmh.h,v 1.1 2004/03/25 10:43:25 pekberg Exp $
******************************************************************************

   WMH extension - directx sublib header

   Copyright (C) 2004 Peter Ekberg	[peda@lysator.liu.se]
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

#ifndef _GGI_DISPLAY_DIRECTXWMH_H
#define _GGI_DISPLAY_DIRECTXWMH_H

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/directx.h>
#include <ggi/internal/wmh.h>


ggiwmhfunc_move		GGIwmh_directx_move;
ggiwmhfunc_resize	GGIwmh_directx_resize;
ggiwmhfunc_getpos	GGIwmh_directx_getpos;
ggiwmhfunc_getsize	GGIwmh_directx_getsize;
ggiwmhfunc_settitle	GGIwmh_directx_settitle;
ggiwmhfunc_maximize	GGIwmh_directx_maximize;
ggiwmhfunc_zorder	GGIwmh_directx_zorder;
ggiwmhfunc_iconify	GGIwmh_directx_iconify;
ggiwmhfunc_moveicon	GGIwmh_directx_moveicon;
ggiwmhfunc_seticontitle GGIwmh_directx_seticontitle;
ggiwmhfunc_allowresize	GGIwmh_directx_allowresize;
ggiwmhfunc_setflags	GGIwmh_directx_setflags;

#endif /* _GGI_DISPLAY_DIRECTXWMH_H */
