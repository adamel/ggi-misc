/* $Id: clip.c,v 1.2 2009/07/31 12:48:57 pekberg Exp $
******************************************************************************

   Graphics library for GGI. WMH/Clipboard stuff.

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

#include <string.h>

#include "vncwmh.h"
#include <ggi/internal/wmh_debug.h>

static int
clipopen_add(struct wmh_context *ctxt)
{
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;

	while (FIRST_CLIP(wmh_priv)) {
		struct wmh_vnc_clip *c = FIRST_CLIP(wmh_priv);
		DEL_CLIP(wmh_priv, c);
		free(c->mime_type);
		free(c->data);
		free(c);
	}

	wmh_priv->opened = GGIWMH_CLIPBOARD_ADD;

	return GGI_OK;
}

static void
handle_clipboard_format(struct wmh_context *ctxt, struct wmh_vnc_clip *clip)
{
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;
	struct wmh_clipboard_type *type;

	if (!strcmp(clip->mime_type, GGIWMH_MIME_TEXT))
		wmh_priv->emu_utf8 |= 2;
	else if (!strcmp(clip->mime_type, GGIWMH_MIME_TEXT_UTF8))
		wmh_priv->emu_utf8 |= 1;

	type = malloc(sizeof(*type));
	if (!type)
		return;
	type->mime_type = strdup(clip->mime_type);
	if (!type->mime_type) {
		free(type);
		return;
	}

	wmh_ADD_CLIP_TYPE(ctxt, type);
}

static int
clipopen_get(struct wmh_context *ctxt)
{
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;
	struct wmh_clipboard_type *type;
	struct wmh_vnc_clip *clip;

	/* Zap previous list */
	while (wmh_FIRST_CLIP_TYPE(ctxt)) {
		type = wmh_FIRST_CLIP_TYPE(ctxt);
		wmh_DEL_CLIP_TYPE(ctxt, type);
		free(type->mime_type);
		free(type);
	}

	wmh_priv->emu_utf8 = 0;

	FOREACH_CLIP(clip, wmh_priv)
		handle_clipboard_format(ctxt, clip);

	if (wmh_priv->emu_utf8 == 2) {
		// Add implicit utf-8 clipboard type */
		type = malloc(sizeof(*type));
		if (type) {
			type->mime_type = strdup(GGIWMH_MIME_TEXT_UTF8);
			if (type->mime_type)
				wmh_ADD_CLIP_TYPE(ctxt, type);
			else
				free(type);
		}
	}

	wmh_priv->opened = GGIWMH_CLIPBOARD_GET;

	return GGI_OK;
}

int
WMH_vnc_clipopen(struct wmh_context *ctxt, uint32_t flags)
{
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;
	int ret = GGI_EARGINVAL;

	DPRINT_MISC("clip_open %u\n", flags);

	flags &= GGIWMH_CLIPBOARD_ADD | GGIWMH_CLIPBOARD_GET;
	if (!flags || flags == (GGIWMH_CLIPBOARD_ADD | GGIWMH_CLIPBOARD_GET))
		return ret;

	if (wmh_priv->opened)
		return GGI_EBUSY;

	if (flags & GGIWMH_CLIPBOARD_ADD)
		ret = clipopen_add(ctxt);
	else if (flags & GGIWMH_CLIPBOARD_GET)
		ret = clipopen_get(ctxt);

	return ret;
}

int
WMH_vnc_clipclose(struct wmh_context *ctxt)
{
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;
	struct wmh_vnc_clip *c;
	struct wmh_vnc_clip *best = NULL;
	struct ggi_vnc_cmddata_clipboard clip;
	size_t i;
	uint32_t opened;
	uint8_t *data = NULL;
	size_t size;

	DPRINT_MISC("clip_close\n");

	if (!wmh_priv->opened)
		return GGI_ENOTALLOC;

	opened = wmh_priv->opened;
	wmh_priv->opened = 0;

	if (!(opened & GGIWMH_CLIPBOARD_ADD))
		return GGI_OK;

	FOREACH_CLIP(c, wmh_priv) {
		if (!strcmp(c->mime_type, GGIWMH_MIME_TEXT)) {
			best = c;
			break;
		}
		if (best)
			continue;
		if (!strcmp(c->mime_type, GGIWMH_MIME_TEXT_UTF8))
			best = c;
	}

	if (!best)
		return GGI_OK;

	if (best->callback) {
		int rc;
		rc = best->callback(best->user, best->mime_type, NULL, &size);
		if (rc)
			return GGI_OK;
		data = malloc(size);
		if (!data)
			return GGI_OK;
		rc = best->callback(best->user, best->mime_type, data, &size);
		if (rc) {
			free(data);
			return GGI_OK;
		}
	}
	else {
		data = best->data;
		size = best->size;
	}

	clip.data = malloc(size);
	if (!clip.data)
		 /* Don't want to return GGI_ENOMEM, what is the
		  * app supposed to do in that case?
		  */
		return GGI_OK;

	for (i = clip.size = 0; i < size; ++i) {
		if (!data[i])
			break;
		if (!(data[i] & 0x80))
			clip.data[clip.size++] = data[i];
	}

	if (clip.size)
		ggControl(ctxt->vis->instance.channel,
			GGI_VNC_CLIPBOARD, &clip);

	free(clip.data);
	if (best->callback)
		free(data);

	return GGI_OK;
}

int
WMH_vnc_clipadd(struct wmh_context *ctxt,
	const char *mime_type, const void *data, size_t size)
{
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;
	struct wmh_vnc_clip *c;

	DPRINT_MISC("clip_add, type \"%s\"\n", mime_type);

	if (!size)
		return GGI_EARGINVAL;

	if (!(wmh_priv->opened & GGIWMH_CLIPBOARD_ADD))
		return GGI_ENOTALLOC;

	if (size == GGIWMH_CLIPBOARD_STRLEN)
		size = strlen(data) + 1;

	c = malloc(sizeof(*c));
	if (!c)
		return GGI_ENOMEM;
	c->callback = NULL;
	c->mime_type = strdup(mime_type);
	if (!c) {
		free(c);
		return GGI_ENOMEM;
	}
	c->data = malloc(size);
	if (!c->data) {
		free(c->mime_type);
		free(c);
		return GGI_ENOMEM;
	}
	memcpy(c->data, data, size);
	c->size = size;

	if (!strcmp(mime_type, GGIWMH_MIME_TEXT) ||
		!strcmp(mime_type, GGIWMH_MIME_TEXT_UTF8))
	{
		c->data[size - 1] = '\0';
	}

	ADD_CLIP(wmh_priv, c);

	return GGI_OK;
}

int
WMH_vnc_clipaddcb(struct wmh_context *ctxt,
	const char *mime_type,
	ggiwmh_clipboard_callback *callback, void *user)
{
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;
	struct wmh_vnc_clip *c;

	DPRINT_MISC("clip_addcb, type \"%s\"\n", mime_type);

	if (!(wmh_priv->opened & GGIWMH_CLIPBOARD_ADD))
		return GGI_ENOTALLOC;

	c = malloc(sizeof(*c));
	if (!c)
		return GGI_ENOMEM;
	c->data = NULL;
	c->size = 0;
	c->mime_type = strdup(mime_type);
	if (!c) {
		free(c);
		return GGI_ENOMEM;
	}
	c->callback = callback;
	c->user = user;

	ADD_CLIP(wmh_priv, c);

	return GGI_OK;
}

int
WMH_vnc_clipget(struct wmh_context *ctxt,
	const char *mime_type, void *data, size_t *size)
{
	struct wmh_vnc_priv *wmh_priv = ctxt->priv;
	struct wmh_vnc_clip *c;
	struct wmh_vnc_clip *best = NULL;
	int utf8 = !strcmp(mime_type, GGIWMH_MIME_TEXT_UTF8);
	size_t copy;
	int res;

	DPRINT_MISC("clip_get, type \"%s\"\n", mime_type);

	if (!(wmh_priv->opened & GGIWMH_CLIPBOARD_GET))
		return GGI_ENOTALLOC;

	FOREACH_CLIP(c, wmh_priv) {
		if (!strcmp(c->mime_type, mime_type)) {
			best = c;
			break;
		}
		if (!utf8 || best)
			continue;
		if (!strcmp(c->mime_type, GGIWMH_MIME_TEXT))
			best = c;
	}

	if (!best)
		return GGI_ENOMATCH;

	if (best->callback)
		return best->callback(best->user, mime_type, data, size);

	if (!data) {
		*size = best->size;
		return GGI_OK;
	}

	if (*size < best->size) {
		copy = *size;
		res = GGI_ENOSPACE;
	}
	else {
		copy = best->size;
		res = GGI_OK;
	}

	*size = best->size;
	memcpy(data, best->data, copy);

	return res;
}
