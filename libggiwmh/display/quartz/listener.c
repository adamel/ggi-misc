/* $Id: listener.c,v 1.3 2007/04/06 08:22:27 cegger Exp $
******************************************************************************

   LibGGI - listener for display-quartz

   Copyright (C) 2006   Christoph Egger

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
#include <ggi/input/quartz.h>
#include <ggi/gii.h>
#include "quartzwmh.h"

int _WMH_quartz_listener(void *arg, uint32_t ctl, void *data)
{
	struct wmh_window *win = arg;
	ggi_quartz_priv *ggi_qzpriv = QUARTZ_PRIV(win->vis);
	gii_event giiev;

	switch (ctl) {
	case GII_CMDCODE_RESIZE:
		do {
			struct gii_cmddata_resize *resize;

			resize = (struct gii_cmddata_resize *)data;
		} while (0);
		break;

	case GII_CMDCODE_QZWINCLOSE:
		do {
			fprintf(stderr, "libggiwmh: received GII_CMDCODE_QZWINCLOSE\n");
			if (!ggi_qzpriv->inp)
				break;

			giiev.any.size = sizeof(gii_fromapi_nodata_event);
			giiev.any.type = evFromAPI;
			giiev.fromapi.api_id = libggiwmh->id;
			giiev.fromapi.code = GII_SLI_CODE_WMH_CLOSEREQUEST;
			ggControl(ggi_qzpriv->inp->channel,
				GII_CMDCODE_INJECT_EVENT, &giiev);
		} while (0);
		break;
	}

	return 0;
}

