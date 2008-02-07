/* $Id: clip.c,v 1.1 2008/02/07 11:41:45 pekberg Exp $
******************************************************************************

   Graphics library for GGI. Clipboard stuff.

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

#include "config.h"
#include "pseudostubswmh.h"

int
WMH_pseudo_stubs_clipopen(struct wmh_context *ctxt, uint32_t flags)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhClipboardOpen(priv->parent, flags);
}

int
WMH_pseudo_stubs_clipclose(struct wmh_context *ctxt)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhClipboardClose(priv->parent);
}

int
WMH_pseudo_stubs_clipadd(struct wmh_context *ctxt,
	const char *mime_type, const void *data, size_t size)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhClipboardAdd(priv->parent, mime_type, data, size);
}

int
WMH_pseudo_stubs_clipaddcb(struct wmh_context *ctxt,
	const char *mime_type,
	ggiwmh_clipboard_callback *callback, void *user)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhClipboardAddCB(priv->parent, mime_type, callback, user);
}

int
WMH_pseudo_stubs_clipget(struct wmh_context *ctxt,
	const char *mime_type, void *data, size_t *size)
{
	struct pseudo_priv *priv = ctxt->priv;

	return _ggiWmhClipboardGet(priv->parent, mime_type, data, size);
}
