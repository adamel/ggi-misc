/* $Id: flags.c,v 1.7 2007/04/16 12:57:19 pekberg Exp $
******************************************************************************

   Graphics library for GGI. WMH stuff.

   Copyright (C) 2004 Peter Ekberg	[peda@lysator.liu.se]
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

#include "config.h"
#include "directxwmh.h"


int
GGIwmh_directx_setflags(struct wmh_context *ctxt, uint32_t flags)
{
	uint32_t change = ctxt->flags ^ flags;

	ctxt->flags = flags;

	/* don't take unknown & unsupported flags */
	ctxt->flags &= GGIWMHFLAG_WITHDECORATION | GGIWMHFLAG_GRAB_HOTKEYS
		| GGIWMHFLAG_CATCH_CLOSE;

	if (change & GGIWMHFLAG_GRAB_HOTKEYS) {
		uint32_t grab_hotkeys = ctxt->flags & GGIWMHFLAG_GRAB_HOTKEYS;
		ggControl(ctxt->vis->instance.channel,
			GGI_DIRECTX_GRAB_HOTKEYS, &grab_hotkeys);
	}

	if (change & GGIWMHFLAG_CATCH_CLOSE) {
		struct ggi_directx_cmddata_exitonclose eoc;
		eoc.exitonclose = !(ctxt->flags & GGIWMHFLAG_CATCH_CLOSE);
		ggControl(ctxt->vis->instance.channel,
			GGI_DIRECTX_EXITONCLOSE, &eoc);
	}

	return 0;
}
