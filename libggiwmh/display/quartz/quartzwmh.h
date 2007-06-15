/* $Id: quartzwmh.h,v 1.9 2007/04/29 00:19:48 cegger Exp $
******************************************************************************

   WMH extension - quartz target header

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


wmhfunc_move		WMH_quartz_move;
wmhfunc_resize		WMH_quartz_resize;
wmhfunc_getpos		WMH_quartz_getpos;
wmhfunc_getsize		WMH_quartz_getsize;
wmhfunc_settitle	WMH_quartz_settitle;
wmhfunc_maximize	WMH_quartz_maximize;
wmhfunc_zorder		WMH_quartz_zorder;
wmhfunc_iconify		WMH_quartz_iconify;
wmhfunc_moveicon	WMH_quartz_moveicon;
wmhfunc_seticontitle	WMH_quartz_seticontitle;
wmhfunc_allowresize	WMH_quartz_allowresize;
wmhfunc_setflags	WMH_quartz_setflags;

struct ggiwmh_quartz_priv {
	struct gg_observer *observ;

};

int _WMH_quartz_listener(void *arg, uint32_t flag, void *data);

int _WMH_quartz_numberForKey(CFDictionaryRef desc, CFStringRef key);

#define _wmh_screenwidth(desc) _WMH_quartz_numberForKey((desc), kCGDisplayWidth)
#define _wmh_screenheight(desc) _WMH_quartz_numberForKey((desc), kCGDisplayHeight)


#endif /* _GGI_DISPLAY_QUARTZWMH_H */
