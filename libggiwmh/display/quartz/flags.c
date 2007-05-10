/* $Id: flags.c,v 1.5 2007/04/05 21:14:37 cegger Exp $
******************************************************************************

   Graphics library for GGI. WMH stuff.

   Copyright (C) 2005 Christoph Egger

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
#include "quartzwmh.h"


int WMH_quartz_setflags(struct wmh_window *wmh, uint32_t flags)
{
	uint32_t change = wmh->flags ^ flags;
	ggi_quartz_priv *priv = QUARTZ_PRIV(wmh->vis);

	wmh->flags = flags;

	/* Unknown & unsupported flags don't take */
	wmh->flags &= (GGIWMHFLAG_WITHDECORATION | GGIWMHFLAG_CATCH_CLOSE);

	if (change & GGIWMHFLAG_CATCH_CLOSE) {
		if ((wmh->flags & GGIWMHFLAG_CATCH_CLOSE) == GGIWMHFLAG_CATCH_CLOSE) {
			fprintf(stderr, "flag has been set\n");
			/* flag has been set */
			priv->windowAttrs |= kWindowCloseBoxAttribute;
			if (priv->theWindow != NULL)
				ChangeWindowAttributes(priv->theWindow,
					kWindowCloseBoxAttribute, 0);
		} else {
			fprintf(stderr, "flag has been removed\n");
			/* flag has been removed */
			priv->windowAttrs &= ~kWindowCloseBoxAttribute;
			if (priv->theWindow != NULL)
				ChangeWindowAttributes(priv->theWindow,
					0, kWindowCloseBoxAttribute);
		}
	}

	return 0;
}
