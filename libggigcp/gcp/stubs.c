/* $Id: stubs.c,v 1.6 2005/07/30 16:31:59 cegger Exp $
   ******************************************************************************

   LIBGCP: extension stubs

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
#include <ggi/internal/gcp_debug.h>


/* Color palette manipulation
 */

/* RGBA */
gcp_pixel gcpMapRGBAColor(ggi_visual_t vis, gcp_RGBAcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->MapRGBAColor(ctxt, col);
}	/* gcpMapRGBAColor */


int gcpUnmapRGBAPixel(ggi_visual_t vis, gcp_pixel pixel, gcp_RGBAcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnmapRGBAPixel(ctxt, pixel, col);
}	/* gcpUnmapRGBAPixel */


int gcpPackRGBAColors(ggi_visual_t vis,void *buf,gcp_RGBAcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->PackRGBAColors(ctxt, buf, cols, len);
}	/* gcpPackRGBAColors */


int gcpUnpackRGBAPixels(ggi_visual_t vis,void *buf,gcp_RGBAcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnpackRGBAPixels(ctxt, buf, cols, len);
}	/* gcpUnpackRGBAPixels */


int gcpGetRGBAPalette(ggi_visual_t vis,int s,int len,gcp_RGBAcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetRGBAPalette(ctxt, s, len, cmap);
}	/* gcpRGBAPalette */


int gcpSetRGBAPalette(ggi_visual_t vis,int s,int len,gcp_RGBAcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetRGBAPalette(ctxt, s, len, cmap);
}	/* gcpSetRGBAPalette */




/* YUV */
gcp_pixel gcpMapYUVColor(ggi_visual_t vis, gcp_YUVcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->MapYUVColor(ctxt, col);
}	/* gcpMapYUVColor */


int gcpUnmapYUVPixel(ggi_visual_t vis, gcp_pixel pixel, gcp_YUVcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnmapYUVPixel(ctxt, pixel, col);
}	/* gcpUnmapYUVPixel */



int gcpPackYUVColors(ggi_visual_t vis,void *buf,gcp_YUVcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->PackYUVColors(ctxt, buf, cols, len);
}	/* gcpPackYUVColors */


int gcpUnpackYUVPixels(ggi_visual_t vis,void *buf,gcp_YUVcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnpackYUVPixels(ctxt, buf, cols, len);
}	/* gcpUnpackYUVPixels */



int gcpGetYUVPalette(ggi_visual_t vis,int s,int len,gcp_YUVcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetYUVPalette(ctxt, s, len, cmap);
}	/* gcpGetYUVPalette */


int gcpSetYUVPalette(ggi_visual_t vis,int s,int len,gcp_YUVcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetYUVPalette(ctxt, s, len, cmap);
}	/* gcpSetYUVPalette */




/* CMYK */
gcp_pixel gcpMapCMYKColor(ggi_visual_t vis, gcp_CMYKcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->MapCMYKColor(ctxt, col);
}	/* gcpMapCMYKColor */


int gcpUnmapCMYKPixel(ggi_visual_t vis, gcp_pixel pixel, gcp_CMYKcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnmapCMYKPixel(ctxt, pixel, col);
}	/* gcpUnmapCMYKPixel */



int gcpPackCMYKColors(ggi_visual_t vis,void *buf,gcp_CMYKcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->PackCMYKColors(ctxt, buf, cols, len);
}	/* gcpPackCMYKColors */


int gcpUnpackCMYKPixels(ggi_visual_t vis,void *buf,gcp_CMYKcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnpackCMYKPixels(ctxt, buf, cols, len);
}	/* gcpUnpackCMYKPixels */



int gcpGetCMYKPalette(ggi_visual_t vis,int s,int len,gcp_CMYKcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetCMYKPalette(ctxt, s, len, cmap);
}	/* gcpGetCMYKPalette */


int gcpSetCMYKPalette(ggi_visual_t vis,int s,int len,gcp_CMYKcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetCMYKPalette(ctxt, s, len, cmap);
}	/* gcpSetCMYKPalette */




/* HSV */
gcp_pixel gcpMapHSVColor(ggi_visual_t vis, gcp_HSVcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->MapHSVColor(ctxt, col);
}	/* gcpMapHSVColor */


int gcpUnmapHSVPixel(ggi_visual_t vis, gcp_pixel pixel, gcp_HSVcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnmapHSVPixel(ctxt, pixel, col);
}	/* gcpUnmapHSVPixel */



int gcpPackHSVColors(ggi_visual_t vis,void *buf,gcp_HSVcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->PackHSVColors(ctxt, buf, cols, len);
}	/* gcpPackHSVColors */


int gcpUnpackHSVPixels(ggi_visual_t vis,void *buf,gcp_HSVcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnpackHSVPixels(ctxt, buf, cols, len);
}	/* gcpUnpackHSVPixels */



int gcpGetHSVPalette(ggi_visual_t vis,int s,int len,gcp_HSVcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetHSVPalette(ctxt, s, len, cmap);
}	/* gcpGetHSVPalette */


int gcpSetHSVPalette(ggi_visual_t vis,int s,int len,gcp_HSVcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetHSVPalette(ctxt, s, len, cmap);
}	/* gcpSetHSVPalette */



/* Kodak PhotoCD */
gcp_pixel gcpMapYCCColor(ggi_visual_t vis, gcp_YCCcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->MapYCCColor(ctxt, col);
}	/* gcpMapYCCColor */


int gcpUnmapYCCPixel(ggi_visual_t vis, gcp_pixel pixel, gcp_YCCcolor *col)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnmapYCCPixel(ctxt, pixel, col);
}	/* gcpUnmapYCCPixel */



int gcpPackYCCColors(ggi_visual_t vis,void *buf,gcp_YCCcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->PackYCCColors(ctxt, buf, cols, len);
}	/* gcpPackYCCColors */


int gcpUnpackYCCPixels(ggi_visual_t vis,void *buf,gcp_YCCcolor *cols,int len)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->UnpackYCCPixels(ctxt, buf, cols, len);
}	/* gcpUnpackYCCPixels */



int gcpGetYCCPalette(ggi_visual_t vis,int s,int len,gcp_YCCcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetYCCPalette(ctxt, s, len, cmap);
}	/* gcpGetYCCPalette */


int gcpSetYCCPalette(ggi_visual_t vis,int s,int len,gcp_YCCcolor *cmap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetYCCPalette(ctxt, s, len, cmap);
}	/* gcpSetYCCPalette */






int gcpSetColorfulPalette(ggi_visual_t vis)
{
	return ggiSetColorfulPalette(vis);
}	/* gcpSetColorfulPalette */




/* Gamma map manipulation
 */

/* RGBA */
int gcpGetRGBAGamma(ggi_visual_t vis,double *r,double *g,double *b)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetRGBAGamma(ctxt, r, g, b);
}	/* gcpGetRGBAGamma */


int gcpSetRGBAGamma(ggi_visual_t vis,double r,double g,double b)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetRGBAGamma(ctxt, r, g, b);
}	/* gcpSetRGBAGamma */



int gcpGetRGBAGammaMap(ggi_visual_t vis,int s,int len,gcp_RGBAcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetRGBAGammaMap(ctxt, s, len, gammamap);
}	/* gcpGetRGBAGammaMap */


int gcpSetRGBAGammaMap(ggi_visual_t vis,int s,int len,gcp_RGBAcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetRGBAGammaMap(ctxt, s, len, gammamap);
}	/* gcpSetRGBAGammaMap */




/* YUV */
int gcpGetYUVGamma(ggi_visual_t vis,double *y,double *u,double *v)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetYUVGamma(ctxt, y, u, v);
}	/* gcpGetYUVGamma */


int gcpSetYUVGamma(ggi_visual_t vis,double y,double u,double v)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetYUVGamma(ctxt, y, u, v);
}	/* gcpSetYUVGamma */



int gcpGetYUVGammaMap(ggi_visual_t vis,int s,int len,gcp_YUVcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetYUVGammaMap(ctxt, s, len, gammamap);
}	/* gcpGetYUVGammaMap */


int gcpSetYUVGammaMap(ggi_visual_t vis,int s,int len,gcp_YUVcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetYUVGammaMap(ctxt, s, len, gammamap);
}	/* gcpSetYUVGammaMap */




/* CMYK */
int gcpGetCMYKGamma(ggi_visual_t vis,double *c,double *m,double *y,double *k)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetCMYKGamma(ctxt, c, m, y, k);
}	/* gcpGetCMYKGamma */


int gcpSetCMYKGamma(ggi_visual_t vis,double c,double m,double y,double k)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetCMYKGamma(ctxt, c, m, y, k);
}	/* gcpSetCMYKGamma */



int gcpGetCMYKGammaMap(ggi_visual_t vis,int s,int len,gcp_CMYKcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetCMYKGammaMap(ctxt, s, len, gammamap);
}	/* gcpGetCMYKGammaMap */


int gcpSetCMYKGammaMap(ggi_visual_t vis,int s,int len,gcp_CMYKcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetCMYKGammaMap(ctxt, s, len, gammamap);
}	/* gcpSetCMYKGammaMap */




/* HSV */
int gcpGetHSVGamma(ggi_visual_t vis,double *h,double *s,double *v)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetHSVGamma(ctxt, h, s, v);
}	/* gcpGetHSVGamma */


int gcpSetHSVGamma(ggi_visual_t vis,double h,double s,double v)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetHSVGamma(ctxt, h, s, v);
}	/* gcpSetHSVGamma */



int gcpGetHSVGammaMap(ggi_visual_t vis,int s,int len,gcp_HSVcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetHSVGammaMap(ctxt, s, len, gammamap);
}	/* gcpGetHSVGammaMap */


int gcpSetHSVGammaMap(ggi_visual_t vis,int s,int len,gcp_HSVcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetHSVGammaMap(ctxt, s, len, gammamap);
}	/* gcpSetHSVGammaMap */




/* Kodak PhotoCD */
int gcpGetYCCGamma(ggi_visual_t vis,double *h,double *s,double *v)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetYCCGamma(ctxt, h, s, v);
}	/* gcpGetYCCGamma */


int gcpSetYCCGamma(ggi_visual_t vis,double h,double s,double v)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetYCCGamma(ctxt, h, s, v);
}	/* gcpSetYCCGamma */



int gcpGetYCCGammaMap(ggi_visual_t vis,int s,int len,gcp_YCCcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetYCCGammaMap(ctxt, s, len, gammamap); 
}	/* gcpGetYCCGammaMap */


int gcpSetYCCGammaMap(ggi_visual_t vis,int s,int len,gcp_YCCcolor *gammamap)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetYCCGammaMap(ctxt, s, len, gammamap); 
}	/* gcpSetYCCGammaMap */





/* Blending manipulation
 */

/* Color blending */
gcp_pixel gcpBlendColor(ggi_visual_t vis,
			const gcp_pixel *pix1,
			const gcp_pixel *pix2, uint16_t alpha)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->BlendColor(ctxt, pix1, pix2, alpha);
}	/* gcpBlendColor */



/* Luminance manipulation
 */

double gcpGetLuminance(ggi_visual_t vis, const gcp_pixel pix)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetLuminance(ctxt, pix);
}	/* gcpGetLuminance */



/* Lightness manipulation
 */

gcp_pixel gcpSetIntensity(ggi_visual_t vis, const gcp_pixel *pix1, const gcp_pixel *light_color)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->SetIntensity(ctxt, pix1, light_color);
}	/* gcpSetIntensity */


gcp_pixel gcpGetIntensity(ggi_visual_t vis, const gcp_pixel *pix1, const gcp_pixel *pix2)
{
	struct gcp_context *ctxt = GCP_CONTEXT(vis);
	return ctxt->ops->GetIntensity(ctxt, pix1, pix2);
}	/* gcpGetIntensity */
