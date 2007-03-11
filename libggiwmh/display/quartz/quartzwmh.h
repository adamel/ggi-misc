/* $Id: quartzwmh.h,v 1.6 2007/02/24 08:41:13 cegger Exp $
******************************************************************************

   WMH extension - quartz sublib header

   Copyright (C) 2004 Christoph Egger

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

#ifndef _GGI_DISPLAY_QUARTZWMH_H
#define _GGI_DISPLAY_QUARTZWMH_H

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/quartz.h>
#include <ggi/internal/wmh.h>


wmhfunc_move		GGIwmh_quartz_move;
wmhfunc_resize		GGIwmh_quartz_resize;
wmhfunc_getpos		GGIwmh_quartz_getpos;
wmhfunc_getsize		GGIwmh_quartz_getsize;
wmhfunc_settitle	GGIwmh_quartz_settitle;
wmhfunc_maximize	GGIwmh_quartz_maximize;
wmhfunc_zorder		GGIwmh_quartz_zorder;
wmhfunc_iconify		GGIwmh_quartz_iconify;
wmhfunc_moveicon	GGIwmh_quartz_moveicon;
wmhfunc_seticontitle	GGIwmh_quartz_seticontitle;
wmhfunc_allowresize	GGIwmh_quartz_allowresize;
wmhfunc_setflags	GGIwmh_quartz_setflags;

struct ggiwmh_quartz_priv {
	struct gg_observer *observ;

};

int GGIWMH_quartz_listener(void *arg, uint32_t flag, void *data);

#endif /* _GGI_DISPLAY_QUARTZWMH_H */
