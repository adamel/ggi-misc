/* $Id: flags.c,v 1.7 2007/04/13 10:16:27 ggibecka Exp $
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
#include "xwmh.h"
#include <ggi/internal/wmh_debug.h>


int WMH_x_setflags(struct wmh_context *ctxt, uint32_t flags)
{
	ggi_x_priv *priv;
	int flagdiff;
	int rc;

	flagdiff=ctxt->flags^flags;
	flagdiff&=GGIWMHFLAG_GRAB_HOTKEYS|GGIWMHFLAG_CATCH_CLOSE;
	priv = GGIX_PRIV(ctxt->vis);
	
	if (!priv->parentwin) return GGI_ENODEVICE;	
	
	rc=0;

	if (flagdiff&GGIWMHFLAG_CATCH_CLOSE) {
		struct gii_xwin_cmddata_exitonclose gixceoc;
		gixceoc.exitonclose=1;
		if (flags&GGIWMHFLAG_CATCH_CLOSE) gixceoc.exitonclose=0;
		ggControl(priv->inp->channel, 
			GII_CMDCODE_EXITONCLOSE , &gixceoc );
	}
	if (flagdiff&GGIWMHFLAG_GRAB_HOTKEYS) {
		/* ok, the GRAB HOTKEYS state has been changed. */
		if (flags&GGIWMHFLAG_GRAB_HOTKEYS) {
			/* new state is to be "grab". */
			ggLock(priv->xliblock);
			rc=XGrabKeyboard(priv->disp,priv->parentwin,
				True,GrabModeAsync,GrabModeAsync,CurrentTime);
			if (rc) {
				DPRINT("RC is %d.\n",rc);
				rc=GGI_EBUSY;
			} else {
				ctxt->flags|=GGIWMHFLAG_GRAB_HOTKEYS;
				rc=0;
			}
			ggUnlock(priv->xliblock);
		} else {
			/* New State is "ungrab" */
			ggLock(priv->xliblock);
			rc=XUngrabKeyboard(priv->disp,CurrentTime);
			if (rc!=0&&rc!=AlreadyGrabbed) {
				DPRINT("RC is %d.\n",rc);
				rc=GGI_ENOTALLOC;
			} else {
				ctxt->flags&=~GGIWMHFLAG_GRAB_HOTKEYS;
				rc=0;
			}
			ggUnlock(priv->xliblock);
		}
	}

	ctxt->flags = flags;

	/* Unknown & unsupported flags don't take */
#if 0
	ctxt->flags &= GGIWMHFLAG_WITHDECORATION;
#endif
	
	return 0;
}
