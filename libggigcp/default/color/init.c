/* $Id: init.c,v 1.11 2006/02/04 22:29:47 soyt Exp $
   ******************************************************************************

   LIBGCP: default color

   Copyright (C) 2000-2001 Christoph Egger	[Christoph_Egger@t-online.de]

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
#include <ggi/internal/gcp.h>
#include "color.h"

static struct gcp_context_ops gcp_color_ops = {
	/* Color and palette manipulation
	 */

	/* RGBA */
	GCP_color_MapRGBAColor,
	GCP_color_UnmapRGBAPixel,

	GCP_color_PackRGBAColors,
	GCP_color_UnpackRGBAPixels,
	GCP_color_GetRGBAPalette,
	GCP_color_SetRGBAPalette,

	/* YUV */
	GCP_color_MapYUVColor,
	GCP_color_UnmapYUVPixel,
	GCP_color_PackYUVColors,
	GCP_color_UnpackYUVPixels,
	GCP_color_GetYUVPalette,
	GCP_color_SetYUVPalette,

	/* CMYK */
	GCP_color_MapCMYKColor,
	GCP_color_UnmapCMYKPixel,
	GCP_color_PackCMYKColors,
	GCP_color_UnpackCMYKPixels,
	GCP_color_GetCMYKPalette,
	GCP_color_SetCMYKPalette,

	/* HSV */
	GCP_color_MapHSVColor,
	GCP_color_UnmapHSVPixel,
	GCP_color_PackHSVColors,
	GCP_color_UnpackHSVPixels,
	GCP_color_GetHSVPalette,
	GCP_color_SetHSVPalette,

	/* Kodak PhotoCD */
	GCP_color_MapYCCColor,
	GCP_color_UnmapYCCPixel,
	GCP_color_PackYCCColors,
	GCP_color_UnpackYCCPixels,
	GCP_color_GetYCCPalette,
	GCP_color_SetYCCPalette,

	/* Gamma map manipulation
	 */

	/* RGBA */
	GCP_color_GetRGBAGamma,
	GCP_color_SetRGBAGamma,
	GCP_color_GetRGBAGammaMap,
	GCP_color_SetRGBAGammaMap,

	/* YUV */
	GCP_color_GetYUVGamma,
	GCP_color_SetYUVGamma,
	GCP_color_GetYUVGammaMap,
	GCP_color_SetYUVGammaMap,

	/* CMYK */
	GCP_color_GetCMYKGamma,
	GCP_color_SetCMYKGamma,
	GCP_color_GetCMYKGammaMap,
	GCP_color_SetCMYKGammaMap,

	/* HSV */
	GCP_color_GetHSVGamma,
	GCP_color_SetHSVGamma,
	GCP_color_GetHSVGammaMap,
	GCP_color_SetHSVGammaMap,

	/* Kodak PhotoCD */
	GCP_color_GetYCCGamma,
	GCP_color_SetYCCGamma,
	GCP_color_GetYCCGammaMap,
	GCP_color_SetYCCGammaMap,

	/* Blending manipulation
	 */

	/* Color blending */
	GCP_color_BlendColor,

	/* Luminance manipulation
	 */
	GCP_color_GetLuminance,

	/* Lightness manipulation
	 */
	GCP_color_SetIntensity,
	GCP_color_GetIntensity,
};


static int
GCP_color_init(struct gcp_context *ctxt,
		const char *target,
		const char *args, void *argptr)
{
	DPRINT_CORE("GCP_color_init(%p, %s, %s, %p) called for color sublib\n",
	       ctxt, target, args ? args : "(NULL)", argptr);

	ctxt->ops = &gcp_color_ops;
	ctxt->flags = 0;

	return 0;
}

struct gcp_module_context GCP_color = {
	GG_MODULE_INIT("generic-color-gcp", 0, 1, GCP_MODULE_CONTEXT),
	GCP_color_init,
	NULL /* GCP_color_exit */
};

static struct gcp_module_context *_GCPdl_color[] = {
	&GCP_color,
	NULL
};

EXPORTFUNC
int GCPdl_color(int item, void **itemptr);
int GCPdl_color(int item, void **itemptr)
{
	struct gcp_module_context ***modulesptr;

	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct gcp_module_context ***)itemptr;
		*modulesptr = _GCPdl_color;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
} 
