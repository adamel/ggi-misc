/* $Id: pseudostubswmh.h,v 1.7 2008/01/03 20:25:58 cegger Exp $
******************************************************************************

   WMH extension - pseudo_stubs target header

   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]
   Copyright (C) 2004 Peter Ekberg	[peda@lysator.liu.se]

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

#ifndef _GGI_DISPLAY_PSEUDO_STUBS_WMH_H
#define _GGI_DISPLAY_PSEUDO_STUBS_WMH_H

#include <ggi/internal/ggi-dl.h>
#include <ggi/internal/wmh.h>

wmhfunc_move		WMH_pseudo_stubs_move;
wmhfunc_resize		WMH_pseudo_stubs_resize;
wmhfunc_getpos		WMH_pseudo_stubs_getpos;
wmhfunc_getsize		WMH_pseudo_stubs_getsize;
wmhfunc_settitle	WMH_pseudo_stubs_settitle;
wmhfunc_maximize	WMH_pseudo_stubs_maximize;
wmhfunc_zorder		WMH_pseudo_stubs_zorder;
wmhfunc_iconify		WMH_pseudo_stubs_iconify;
wmhfunc_moveicon	WMH_pseudo_stubs_moveicon;
wmhfunc_seticontitle	WMH_pseudo_stubs_seticontitle;
wmhfunc_allowresize	WMH_pseudo_stubs_allowresize;
wmhfunc_setflags	WMH_pseudo_stubs_setflags;
wmhfunc_clipopen	WMH_pseudo_stubs_clipopen;
wmhfunc_clipclose	WMH_pseudo_stubs_clipclose;
wmhfunc_clipadd		WMH_pseudo_stubs_clipadd;
wmhfunc_clipaddcb	WMH_pseudo_stubs_clipaddcb;
wmhfunc_clipget		WMH_pseudo_stubs_clipget;

struct pseudo_priv {
	struct wmh_context *parent;
	struct gg_stem *parent_stem;
};

#endif /* _GGI_DISPLAY_PSEUDO_STUBS_WMH_H */
