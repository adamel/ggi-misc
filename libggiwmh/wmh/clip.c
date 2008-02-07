/* $Id: $
******************************************************************************

   Wmh extension clipboard functions.

   Copyright (C) 2008 Peter Rosin	[peda@lysator.liu.se]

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
#include <string.h>

#include "config.h"
#include <ggi/errors.h>
#include <ggi/internal/wmh.h>
#include <ggi/internal/wmh_debug.h>

#include <ggi/internal/gg_replace.h>	/* for snprintf() */


static int
_clipboard_type_next(struct ggiwmh_clipboard_type_iter *iter)
{
	struct wmh_clipboard_type *type = iter->_state;
	struct wmh_context *ctxt = iter->_ctxt;

	if (!type)
		return ITER_DONE;

	iter->mime_type = type->mime_type;
	iter->_state = wmh_NEXT_CLIP_TYPE(ctxt, type);
	return ITER_YIELD;
}

int
ggiWmhClipboardTypeIter(ggi_visual_t vis,
	struct ggiwmh_clipboard_type_iter *iter)
{
	struct wmh_context *ctxt = WMH_CONTEXT(vis);

	DPRINT("ggiWmhClipboardTypeIter(%p, %p)\n", vis, iter);

	iter->_ctxt = ctxt;

	GG_ITER_PREPARE(iter, _clipboard_type_next, NULL);
	iter->mime_type = NULL;
	iter->_state = wmh_FIRST_CLIP_TYPE(ctxt);
	return GGI_OK;
}
