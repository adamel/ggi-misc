/* $Id: clip.c,v 1.4 2008/02/10 17:33:20 pekberg Exp $
******************************************************************************

   Graphics library for GGI. Windows clipboard stuff.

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
#include "directxwmh.h"
#include <ggi/internal/wmh_debug.h>

static const char clip_windows[] = "x-ggiclipboard-windows/";

static int
wc2mb(void *data,
	void **to, size_t *to_size, void *from, size_t from_size)
{
	int cp = (int)data;
	int res;

	from_size /= sizeof(WCHAR);
	*to_size = WideCharToMultiByte(cp, 0,
		from, from_size, NULL, 0,
		NULL, NULL);

	if (!*to_size)
		return GGI_EUNKNOWN;

	*to = malloc(*to_size);
	if (!*to)
		return GGI_ENOMEM;

	res = WideCharToMultiByte(cp, 0,
		from, from_size, *to, *to_size,
		NULL, NULL);

	if (!res) {
		free(*to);
		return GGI_EUNKNOWN;
	}

	return GGI_OK;
}

static int
mb2wc(void *data,
	void **to, size_t *to_size, void *from, size_t from_size)
{
	int cp = (int)data;
	int res;

	*to_size = MultiByteToWideChar(cp, 0, from, from_size, NULL, 0);

	if (!*to_size)
		return GGI_EUNKNOWN;

	*to = malloc(*to_size * sizeof(WCHAR));
	if (!*to)
		return GGI_ENOMEM;

	res = MultiByteToWideChar(cp, 0, from, from_size, *to, *to_size);
	*to_size *= sizeof(WCHAR);

	if (!res) {
		free(*to);
		return GGI_EUNKNOWN;
	}

	return GGI_OK;
}

#define UNICODE_CONVERTERS \
	CONV(utf16_usascii,    TEXT,             20127, mb2wc, wc2mb) \
	CONV(utf16_utf8,       TEXT_UTF8,      CP_UTF8, mb2wc, wc2mb) \
	CONV(utf16_iso8859_1,  TEXT_ISO_8859_1,  28591, mb2wc, wc2mb) \
	CONV(utf16_iso8859_2,  TEXT_ISO_8859_2,  28592, mb2wc, wc2mb) \
	CONV(utf16_iso8859_3,  TEXT_ISO_8859_3,  28593, mb2wc, wc2mb) \
	CONV(utf16_iso8859_4,  TEXT_ISO_8859_4,  28594, mb2wc, wc2mb) \
	CONV(utf16_iso8859_5,  TEXT_ISO_8859_5,  28595, mb2wc, wc2mb) \
	CONV(utf16_iso8859_6,  TEXT_ISO_8859_6,  28596, mb2wc, wc2mb) \
	CONV(utf16_iso8859_7,  TEXT_ISO_8859_7,  28597, mb2wc, wc2mb) \
	CONV(utf16_iso8859_8,  TEXT_ISO_8859_8,  28598, mb2wc, wc2mb) \
	CONV(utf16_iso8859_9,  TEXT_ISO_8859_9,  28599, mb2wc, wc2mb) \
	CONV(utf16_iso8859_13, TEXT_ISO_8859_13, 28603, mb2wc, wc2mb) \
	CONV(utf16_iso8859_15, TEXT_ISO_8859_15, 28605, mb2wc, wc2mb) \
	CONV(utf16_win1252,    TEXT_WIN_1252,     1252, mb2wc, wc2mb)

#define CONVERTERS \
	UNICODE_CONVERTERS

typedef int (converter)(void *data,
	void **to, size_t *to_size, void *from, size_t from_size);

struct convert {
	const char *mime_type;
	void *data;
	converter *to_clip;
	converter *to_app;
};

#define CONV(name, mime, data, to_clip, to_app) \
	{ GGIWMH_MIME_ ## mime, (void *)data, to_clip, to_app },

static const struct convert converters[] = {
	CONVERTERS
	{ NULL, NULL, NULL, NULL }
};
#undef CONV

#define CONV(name, mime, data, to_clip, to_app) \
	CONV_ ## name,
enum {
	NO_CONV = -1,
	CONVERTERS
	NUM_CONV
};
#undef CONV

struct code_page {
	const char *mime_type;
	UINT cp;
};

#define CONV(name, mime, data, to_clip, to_app) \
	{ GGIWMH_MIME_ ## mime, data },

static const struct code_page code_pages[] = {
	UNICODE_CONVERTERS
};
#undef CONV


static UINT
lookup_format_add(struct wmh_context *ctxt, const char *mime_type, int *conv)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	struct wmh_dx_clipboard_type *type;
	const char *reg_type = mime_type;

	*conv = NO_CONV;

	if (!strncmp(clip_windows, mime_type, sizeof(clip_windows) - 1))
		reg_type += sizeof(clip_windows) - 1;
	else if (!strcmp(GGIWMH_MIME_TEXT_UTF16, mime_type)) {
		wmh_priv->utf16 |= 1;
		return CF_UNICODETEXT;
	}
	else if (!strcmp(GGIWMH_MIME_TEXT_UTF8, mime_type)) {
		/* special treatment, not lossy */
		wmh_priv->utf16 |= 2;
		*conv = CONV_utf16_utf8;
	}
	else if (!(wmh_priv->utf16 & 2)) {
		int i;
		UINT acp = GetACP();
		for (i = 0; i < NUM_CONV; ++i) {
			if (strcmp(converters[i].mime_type, mime_type))
				continue;
			if (code_pages[i].cp == acp)
				return CF_TEXT;
			wmh_priv->utf16 |= 2;
			*conv = i;
			break;
		}
	}

	FOREACH_REG_CLIP_TYPE(type, wmh_priv) {
		if (!strcmp(type->mime_type, mime_type))
			return type->format;
	}

	type = malloc(sizeof(*type));
	if (!type)
		return 0;
	type->mime_type = strdup(mime_type);
	if (!type->mime_type) {
		free(type);
		return 0;
	}
	type->format = RegisterClipboardFormat(reg_type);
	if (!type->format) {
		free(type->mime_type);
		free(type);
		return 0;
	}

	ADD_REG_CLIP_TYPE(wmh_priv, type);

	return type->format;
}

static UINT
lookup_format_get(struct wmh_context *ctxt, const char *mime_type, int *conv)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	struct wmh_dx_clipboard_type *type;
	const char *reg_type = mime_type;

	if (!strncmp(clip_windows, mime_type, sizeof(clip_windows) - 1))
		reg_type += sizeof(clip_windows) - 1;
	else if (!strcmp(GGIWMH_MIME_TEXT_UTF16, mime_type))
		return CF_UNICODETEXT;
	else {
		int i;
		UINT acp = GetACP();
		for (i = 0; i < NUM_CONV; ++i) {
			if (code_pages[i].cp != acp)
				continue;
			if (!strcmp(code_pages[i].mime_type, mime_type))
				return CF_TEXT;
		}
	}

	if (wmh_priv->emu_utf8 == 2) {
		if (!strcmp(GGIWMH_MIME_TEXT_UTF8, mime_type)) {
			*conv = CONV_utf16_utf8;
			return CF_UNICODETEXT;
		}
	}

	FOREACH_REG_CLIP_TYPE(type, wmh_priv) {
		if (!strcmp(type->mime_type, mime_type))
			return type->format;
	}

	type = malloc(sizeof(*type));
	if (!type)
		return 0;
	type->mime_type = strdup(mime_type);
	if (!type->mime_type) {
		free(type);
		return 0;
	}
	type->format = RegisterClipboardFormat(reg_type);
	if (!type->format) {
		free(type->mime_type);
		free(type);
		return 0;
	}

	ADD_REG_CLIP_TYPE(wmh_priv, type);

	return type->format;
}

static const char *
lookup_type(struct wmh_context *ctxt, UINT format)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	struct wmh_dx_clipboard_type *type;

	FOREACH_REG_CLIP_TYPE(type, wmh_priv) {
		if (type->format == format)
			return type->mime_type;
	}

	return NULL;
}

static int
clipopen_add(struct wmh_context *ctxt)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	struct wmh_dx_callback *cb;
	directx_priv *priv = GGIDIRECTX_PRIV(ctxt->vis);

	if (!OpenClipboard(priv->hWnd)) {
		DPRINT_MISC("OpenClipboard failed %d\n", GetLastError());
		return GGI_EUNKNOWN;
	}

	if (!EmptyClipboard()) {
		DPRINT_MISC("EmptyClipboard failed %d\n", GetLastError());
		CloseClipboard();
		return GGI_EUNKNOWN;
	}

	while (FIRST_CALLBACK(wmh_priv)) {
		cb = FIRST_CALLBACK(wmh_priv);
		DEL_HEAD_CALLBACK(wmh_priv);
		free(cb->mime_type);
		free(cb);
	}

	wmh_priv->opened = GGIWMH_CLIPBOARD_ADD;
	wmh_priv->utf16_conv = NO_CONV;
	wmh_priv->utf16_handle = NULL;
	wmh_priv->utf16 = 0;

	return GGI_OK;
}

static int
is_mime_type(const char *name)
{
	const char *end;
	const char *tmp;

	end = strchr(name, ';');
	if (!end)
		end = name + strlen(name);
	tmp = strchr(name, '/');
	if (!tmp || tmp == name || tmp >= end - 1)
		// no slash embedded!
		return 0;
	tmp = strchr(tmp + 1, '/');
	if (tmp && tmp < end)
		// two slashes!
		return 0;
	tmp = strchr(name, ' ');
	if (tmp && tmp < end)
		// a space!
		return 0;

	return 1;
}

static void
handle_clipboard_format(struct wmh_context *ctxt, UINT format)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	const char *mime_type = NULL;
	struct wmh_clipboard_type *type;
	char name[200];
	int i;
	UINT acp;

	switch (format) {
	case CF_UNICODETEXT:
		wmh_priv->emu_utf8 |= 2;
		mime_type = GGIWMH_MIME_TEXT_UTF16;
		break;
	case CF_TEXT:
		acp = GetACP();
		for (i = 0; i < NUM_CONV; ++i) {
			if (code_pages[i].cp != acp)
				continue;
			mime_type = code_pages[i].mime_type;
			break;
		}
		if (i != NUM_CONV)
			break;
		/* fall through */
	default:
		mime_type = lookup_type(ctxt, format);
		break;
	}

	type = calloc(1, sizeof(*type));
	if (!type)
		return;

	if (mime_type)
		type->mime_type = strdup(mime_type);
	else {
		int len = GetClipboardFormatName(format, name, sizeof(name));
		if (!len) {
			free(type);
			return;
		}
		name[sizeof(name) - 1] = '\0';
		if (!is_mime_type(name)) {
			len = strlen(name) + 1;
			type->mime_type = malloc(sizeof(clip_windows) + len);
			if (type->mime_type) {
				ggstrlcpy(type->mime_type, clip_windows,
					sizeof(clip_windows) + len);
				ggstrlcat(type->mime_type, name,
					sizeof(clip_windows) + len);
			}
		}
		else
			type->mime_type = strdup(name);
	}

	if (!type->mime_type) {
		free(type);
		return;
	}
	if (!strcmp(type->mime_type, GGIWMH_MIME_TEXT_UTF8))
		wmh_priv->emu_utf8 |= 1;
	wmh_ADD_CLIP_TYPE(ctxt, type);
}

static int
clipopen_get(struct wmh_context *ctxt)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	directx_priv *priv = GGIDIRECTX_PRIV(ctxt->vis);
	struct wmh_clipboard_type *type;
	UINT format = 0;

	if (!OpenClipboard(priv->hWnd)) {
		DPRINT_MISC("OpenClipboard failed %d\n", GetLastError());
		return GGI_EUNKNOWN;
	}

	/* Zap previous list */
	while (wmh_FIRST_CLIP_TYPE(ctxt)) {
		type = wmh_FIRST_CLIP_TYPE(ctxt);
		wmh_DEL_CLIP_TYPE(ctxt, type);
		free(type->mime_type);
		free(type);
	}

	wmh_priv->emu_utf8 = 0;

	while ((format = EnumClipboardFormats(format)))
		handle_clipboard_format(ctxt, format);

	if (wmh_priv->emu_utf8 == 2) {
		// Add implicit utf-8 clipboard type */
		type = calloc(1, sizeof(*type));
		if (type) {
			type->mime_type = strdup(GGIWMH_MIME_TEXT_UTF8);
			if (type->mime_type)
				wmh_ADD_CLIP_TYPE(ctxt, type);
			else
				free(type);
		}
	}

	if (GetLastError() != ERROR_SUCCESS) {
		DPRINT_MISC("EnumClipboardFormats failed %d\n",
			GetLastError());
		CloseClipboard();
		return GGI_EUNKNOWN;
	}

	wmh_priv->opened = GGIWMH_CLIPBOARD_GET;

	return GGI_OK;
}

static void
add_implicit_utf16(struct wmh_context *ctxt)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	void *mem;
	size_t size;
	void *clip_conv;
	size_t clip_size;
	int res;
	HGLOBAL h;
	void *clip;
	struct wmh_dx_callback *cb_orig;
	struct wmh_dx_callback *cb;

	if (wmh_priv->utf16_handle) {
		DPRINT_MISC("- add_implicit_utf16\n");
		size = GlobalSize(wmh_priv->utf16_handle);
		if (!size)
			return;
		mem = GlobalLock(wmh_priv->utf16_handle);
		if (!mem)
			return;
		res = converters[wmh_priv->utf16_conv].to_clip(
			converters[wmh_priv->utf16_conv].data,
			&clip_conv, &clip_size, mem, size);
		GlobalUnlock(wmh_priv->utf16_handle);
		if (res != GGI_OK)
			return;
		h = GlobalAlloc(GMEM_MOVEABLE, clip_size);
		if (!h) {
			free(clip_conv);
			return;
		}
		clip = GlobalLock(h);
		if (!clip) {
			free(clip_conv);
			GlobalFree(h);
			return;
		}
		memcpy(clip, clip_conv, clip_size);
		free(clip_conv);
		GlobalUnlock(h);
		if (!SetClipboardData(CF_UNICODETEXT, h))
			GlobalFree(h);
		return;
	}

	DPRINT_MISC("- add_implicit_utf16 from callback\n");

	FOREACH_CALLBACK(cb_orig, wmh_priv) {
		if (strcmp(cb_orig->mime_type,
			converters[wmh_priv->utf16_conv].mime_type))
		{
			continue;
		}
		cb = malloc(sizeof(*cb));
		if (!cb)
			break;
		cb->mime_type = strdup(cb_orig->mime_type);
		if (!cb->mime_type) {
			free(cb);
			break;
		}
		cb->callback = cb_orig->callback;
		cb->user = cb_orig->user;
		cb->conv = wmh_priv->utf16_conv;

		cb->format = CF_UNICODETEXT;

		SetClipboardData(cb->format, NULL);

		ADD_CALLBACK(wmh_priv, cb);
		break;
	}
}

static size_t
count_nl(const char *mime_type, const void *data, size_t size)
{
	size_t i;
	size_t extra = 0;

	if (strncmp(mime_type, "text/", 5))
		;
	else if (!strcmp(mime_type, GGIWMH_MIME_TEXT_UTF16) ||
		!strcmp(mime_type, GGIWMH_MIME_HTML_UTF16))
	{
		/* count NL */
		const uint16_t *text = data;
		for (i = 0; i < size / sizeof(text[0]); ++i) {
			if (text[i] == '\n')
				extra += sizeof(text[0]);
		}
	}
	else if (!strcmp(mime_type, GGIWMH_MIME_TEXT_UTF32) ||
		!strcmp(mime_type, GGIWMH_MIME_HTML_UTF32))
	{
		/* count NL */
		const uint32_t *text = data;
		for (i = 0; i < size / sizeof(text[0]); ++i) {
			if (text[i] == '\n')
				extra += sizeof(text[0]);
		}
	}
	else {
		/* count NL */
		const uint8_t *text = data;
		for (i = 0; i < size; ++i) {
			if (text[i] == '\n')
				++extra;
		}
	}

	return extra;
}

static void
insert_cr(const char *mime_type, void *dst, size_t extra,
	const void *data, size_t size)
{
	size_t i = 0;
	size_t j = 0;

	if (!extra)
		memcpy(dst, data, size);
	else if (!strcmp(mime_type, GGIWMH_MIME_TEXT_UTF16) ||
		!strcmp(mime_type, GGIWMH_MIME_HTML_UTF16))
	{
		/* add CR before every NL */
		const uint16_t *nltext = data;
		uint16_t *crtext = dst;
		while (i < size / sizeof(nltext[0])) {
			if (nltext[i] == '\n')
				crtext[j++] = '\r';
			crtext[j++] = nltext[i++];
		}
	}
	else if (!strcmp(mime_type, GGIWMH_MIME_TEXT_UTF32) ||
		!strcmp(mime_type, GGIWMH_MIME_HTML_UTF32))
	{
		/* add CR before every NL */
		const uint32_t *nltext = data;
		uint32_t *crtext = dst;
		while (i < size / sizeof(nltext[0])) {
			if (nltext[i] == '\n')
				crtext[j++] = '\r';
			crtext[j++] = nltext[i++];
		}
	}
	else {
		/* add CR before every NL */
		const uint8_t *nltext = data;
		uint8_t *crtext = dst;
		while (i < size) {
			if (nltext[i] == '\n')
				crtext[j++] = '\r';
			crtext[j++] = nltext[i++];
		}
	}
}

static int
render_convert(struct wmh_context *ctxt, struct wmh_dx_callback *cb)
{
	int res;
	void *mem;
	size_t size;
	size_t extra;
	void *clip_conv;
	size_t clip_size;
	HGLOBAL h;
	void *clip;

	DPRINT_MISC("- render_convert\n");
	res = cb->callback(cb->user, cb->mime_type, NULL, &size);
	if (res < 0)
		return res;

	DPRINT_MISC("- size %d\n", size);
	mem = malloc(size);
	if (!mem)
		return res;

	DPRINT_MISC("- address %p\n", mem);
	res = cb->callback(cb->user, cb->mime_type, mem, &size);
	if (res < 0)
		return res;
	res = converters[cb->conv].to_clip(converters[cb->conv].data,
		&clip_conv, &clip_size, mem, size);
	free(mem);
	if (res < 0) {
		DPRINT_MISC("- callback failed %d\n", res);
		free(clip_conv);
		return res;
	}
	extra = count_nl(cb->mime_type, clip_conv, clip_size);

	DPRINT_MISC("- conv size %d\n", clip_size + extra);
	h = GlobalAlloc(GMEM_MOVEABLE, clip_size + extra);
	if (!h) {
		free(clip_conv);
		return GGI_ENOMEM;
	}
	clip = GlobalLock(h);
	if (!clip) {
		free(clip_conv);
		GlobalFree(h);
		return GGI_ENOMEM;
	}

	DPRINT_MISC("- conv address %p\n", clip);
	insert_cr(cb->mime_type, clip, extra, clip_conv, clip_size);
	GlobalUnlock(h);
	if (!SetClipboardData(CF_UNICODETEXT, h)) {
		DPRINT_MISC("- SetClipboardData failed %d\n", GetLastError());
		GlobalFree(h);
	}

	return GGI_OK;
}

int
GGIwmh_directx_cliprender(struct wmh_context *ctxt, UINT format)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	struct wmh_dx_callback *cb;
	int ret = format ? GGI_ENOMATCH : GGI_OK;
	int res;
	HGLOBAL h;
	void *mem;
	size_t size;

	DPRINT_MISC("clip_render %d\n", format);

	FOREACH_CALLBACK(cb, wmh_priv) {
		DPRINT_MISC("format %d\n", cb->format);
		if (format && format != cb->format)
			continue;

		if (cb->conv != NO_CONV) {
			if (render_convert(ctxt, cb) == GGI_OK)
				ret = GGI_OK;
			continue;
		}

		DPRINT_MISC("- render\n");
		res = cb->callback(cb->user, cb->mime_type, NULL, &size);
		if (res < 0)
			continue;

		DPRINT_MISC("- size %d\n", size);
		h = GlobalAlloc(GMEM_MOVEABLE, size);
		if (!h)
			continue;
		mem = GlobalLock(h);
		if (!mem) {
			GlobalFree(h);
			continue;
		}

		DPRINT_MISC("- address %p\n", mem);
		res = cb->callback(cb->user, cb->mime_type, mem, &size);

		GlobalUnlock(h);
		if (res < 0) {
			DPRINT_MISC("- callback failed %d\n", res);
			GlobalFree(h);
			continue;
		}

		if (!SetClipboardData(cb->format, h)) {
			DPRINT_MISC("- SetClipboardData failed %d\n",
				GetLastError());
			GlobalFree(h);
			continue;
		}

		ret = GGI_OK;
	}

	return ret;
}

int
GGIwmh_directx_clipopen(struct wmh_context *ctxt, uint32_t flags)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	directx_priv *priv = GGIDIRECTX_PRIV(ctxt->vis);
	int ret = GGI_EARGINVAL;

	DPRINT_MISC("clip_open %u\n", flags);

	flags &= GGIWMH_CLIPBOARD_ADD | GGIWMH_CLIPBOARD_GET;
	if (!flags || flags == (GGIWMH_CLIPBOARD_ADD | GGIWMH_CLIPBOARD_GET))
		return ret;

	if (wmh_priv->opened) {
		DPRINT_MISC("clipboard busy\n");
		return GGI_EBUSY;
	}

	GGI_directx_Lock(priv->cs);

	if (flags & GGIWMH_CLIPBOARD_ADD)
		ret = clipopen_add(ctxt);
	else if (flags & GGIWMH_CLIPBOARD_GET)
		ret = clipopen_get(ctxt);

	GGI_directx_Unlock(priv->cs);
	return ret;
}

int
GGIwmh_directx_clipclose(struct wmh_context *ctxt)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;

	DPRINT_MISC("clip_close\n");

	if (!wmh_priv->opened)
		return GGI_ENOTALLOC;

	if (wmh_priv->utf16 == 2)
		add_implicit_utf16(ctxt);

	CloseClipboard();

	wmh_priv->opened = 0;

	return GGI_OK;
}

int
GGIwmh_directx_clipadd(struct wmh_context *ctxt,
	const char *mime_type, const void *data, size_t size)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	HGLOBAL h;
	void *mem;
	UINT format;
	int conv;
	size_t extra;

	DPRINT_MISC("clip_add, type \"%s\"\n", mime_type);

	if (!(wmh_priv->opened & GGIWMH_CLIPBOARD_ADD))
		return GGI_ENOTALLOC;

	if (size == GGIWMH_CLIPBOARD_STRLEN)
		size = strlen(data) + 1;

	extra = count_nl(mime_type, data, size);

	h = GlobalAlloc(GMEM_MOVEABLE, size + extra);
	if (!h)
		return GGI_ENOMEM;
	mem = GlobalLock(h);
	if (!mem) {
		GlobalFree(h);
		return GGI_ENOMEM;
	}
	insert_cr(mime_type, mem, extra, data, size);
	GlobalUnlock(h);

	format = lookup_format_add(ctxt, mime_type, &conv);
	if (!format) {
		DPRINT_MISC("- lookup_format failed\n");
		GlobalFree(h);
		return GGI_ENOMATCH;
	}
	DPRINT_MISC("- format %d\n", format);

	if (!SetClipboardData(format, h)) {
		DPRINT_MISC("- SetClipboardData failed %d\n",
			GetLastError());
		GlobalFree(h);
		return GGI_EUNKNOWN;
	}

	DPRINT_MISC("- added\n");

	if (conv != NO_CONV) {
		DPRINT("- implicit utf16 converter: %d\n", conv);
		wmh_priv->utf16_conv = conv;
		wmh_priv->utf16_handle = h;
	}

	return GGI_OK;
}

int
GGIwmh_directx_clipaddcb(struct wmh_context *ctxt,
	const char *mime_type,
	ggiwmh_clipboard_callback *callback, void *user)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	struct wmh_dx_callback *cb;
	int conv;

	DPRINT_MISC("clip_addcb, type \"%s\"\n", mime_type);

	if (!(wmh_priv->opened & GGIWMH_CLIPBOARD_ADD))
		return GGI_ENOTALLOC;

	cb = malloc(sizeof(*cb));
	if (!cb)
		return GGI_ENOMEM;
	cb->mime_type = strdup(mime_type);
	if (!cb->mime_type) {
		free(cb);
		return GGI_ENOMEM;
	}
	cb->callback = callback;
	cb->user = user;
	cb->conv = NO_CONV;

	cb->format = lookup_format_add(ctxt, mime_type, &conv);
	if (!cb->format) {
		DPRINT_MISC("- lookup_format failed\n");
		free(cb->mime_type);
		free(cb);
		return GGI_ENOMATCH;
	}
	DPRINT_MISC("- format %d\n", cb->format);

	SetClipboardData(cb->format, NULL);

	DPRINT_MISC("- callback registered\n");
	ADD_CALLBACK(wmh_priv, cb);

	if (conv != NO_CONV) {
		DPRINT("- implicit utf16 converter: %d\n", conv);
		wmh_priv->utf16_conv = conv;
		wmh_priv->utf16_handle = NULL;
	}

	return GGI_OK;
}

static size_t
remove_cr(const char *mime_type, void *mem, size_t old_size)
{
	size_t new_size = 0;
	size_t i;

	if (strncmp(mime_type, "text/", 5))
		return old_size;

	if (!strcmp(mime_type, GGIWMH_MIME_TEXT_UTF16) ||
		!strcmp(mime_type, GGIWMH_MIME_HTML_UTF16))
	{
		uint16_t *src = mem;
		uint16_t *dst;
		i = old_size / sizeof(src[0]);
		while (i && *src != '\r') {
			++src;
			--i;
			++new_size;
		}
		dst = src;
		while (i) {
			while (i && *src == '\r') {
				++src;
				--i;
			}
			while (i && *src != '\r') {
				*dst++ = *src++;
				--i;
				++new_size;
			}
		}
		return new_size * sizeof(src[0]);
	}
	else if (!strcmp(mime_type, GGIWMH_MIME_TEXT_UTF32) ||
		!strcmp(mime_type, GGIWMH_MIME_HTML_UTF32))
	{
		uint32_t *src = mem;
		uint32_t *dst;
		i = old_size / sizeof(src[0]);
		while (i && *src != '\r') {
			++src;
			--i;
			++new_size;
		}
		dst = src;
		while (i) {
			while (i && *src == '\r') {
				++src;
				--i;
			}
			while (i && *src != '\r') {
				*dst++ = *src++;
				--i;
				++new_size;
			}
		}
		return new_size * sizeof(src[0]);
	}
	else {
		uint8_t *src = mem;
		uint8_t *dst;
		i = old_size;
		while (i && *src != '\r') {
			++src;
			--i;
			++new_size;
		}
		dst = src;
		while (i) {
			while (i && *src == '\r') {
				++src;
				--i;
			}
			while (i && *src != '\r') {
				*dst++ = *src++;
				--i;
				++new_size;
			}
		}
		return new_size;
	}
}

int
GGIwmh_directx_clipget(struct wmh_context *ctxt,
	const char *mime_type, void *data, size_t *size)
{
	struct wmh_dx_priv *wmh_priv = ctxt->priv;
	HGLOBAL h;
	void *mem;
	UINT format;
	size_t clip_size;
	int res;
	int conv = NO_CONV;

	DPRINT_MISC("clip_get, type \"%s\"\n", mime_type);

	if (!(wmh_priv->opened & GGIWMH_CLIPBOARD_GET))
		return GGI_ENOTALLOC;

	format = lookup_format_get(ctxt, mime_type, &conv);
	if (!format)
		return GGI_ENOMATCH;

	h = GetClipboardData(format);
	if (!h)
		return GGI_ENOMATCH;
	clip_size = GlobalSize(h); /* might be bigger than needed... */
	if (!clip_size)
		return GGI_EUNKNOWN;
	if (!data) {
		*size = clip_size;
		return GGI_OK;
	}

	mem = GlobalLock(h);
	if (!mem)
		return GGI_ENOMEM;

	if (conv != NO_CONV) {
		void *app_conv;
		size_t app_size;
		res = converters[conv].to_app(converters[conv].data,
			&app_conv, &app_size,
			mem, clip_size);
		if (res != GGI_OK) {
			GlobalUnlock(h);
			return res;
		}
		app_size = remove_cr(mime_type, app_conv, app_size);
		clip_size = app_size;
		if (*size < clip_size) {
			clip_size = *size;
			res = GGI_ENOSPACE;
		}
		else
			res = GGI_OK;
		*size = app_size;

		memcpy(data, app_conv, clip_size);
		free(app_conv);
	}
	else {
		size_t tmp = clip_size;
		if (*size < clip_size) {
			clip_size = *size;
			res = GGI_ENOSPACE;
		}
		else
			res = GGI_OK;
		*size = tmp;

		memcpy(data, mem, clip_size);
	}

	GlobalUnlock(h);

	return res;
}
