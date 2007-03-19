/* $Id: gamma.c,v 1.5 2005/05/21 22:42:22 cegger Exp $
******************************************************************************

   Generic color default library implementation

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


#include <stdlib.h>

#include "config.h"
#include "color.h"



/* Gamma map manipulation
 */

/* RGBA */
int GCP_color_GetRGBAGamma(struct gcp_context *ctxt,double *r,double *g,double *b)
{
	return ggiGetGamma(ctxt->plugin.stem, r,g,b);
}	/* GCP_color_GetRGBAGamma */


int GCP_color_SetRGBAGamma(struct gcp_context *ctxt,double r,double g,double b)
{
	return ggiSetGamma(ctxt->plugin.stem, r,g,b);
}	/* GCP_color_SetRGBAGamma */


int GCP_color_GetRGBAGammaMap(struct gcp_context *ctxt,int s,int len,gcp_RGBAcolor *gammamap)
{
	return ggiGetGammaMap(ctxt->plugin.stem, s,len, gammamap);
}	/* GCP_color_GetRGBAGammaMap */


int GCP_color_SetRGBAGammaMap(struct gcp_context *ctxt,int s,int len,gcp_RGBAcolor *gammamap)
{
	return ggiSetGammaMap(ctxt->plugin.stem, s, len, gammamap);
}	/* GCP_color_SetRGBAGammaMap */





/* YUV */
int GCP_color_GetYUVGamma(struct gcp_context *ctxt,double *y,double *u,double *v)
{
	int rc;
	double r,g,b;
	gcp_RGBAcolor rgba;
	gcp_YUVcolor yuv;

	rc = gcpGetRGBAGamma(ctxt->plugin.stem, &r,&g,&b);
	if (rc != 0) goto err0;

	rgba.r = r;
	rgba.g = g;
	rgba.b = b;
	rgba.a = 0xFFFF;

	rc = gcpRGBA2YUV(ctxt, &rgba, &yuv);
	LIB_ASSERT(rc == 0, "gcpRGBA2YUV() failed");

	*y = yuv.y;
	*u = yuv.u;
	*v = yuv.v;

err0:
	return rc;
}	/* GCP_color_GetYUVGamma */


int GCP_color_SetYUVGamma(struct gcp_context *ctxt,double y,double u,double v)
{
	int rc;
	double r,g,b;
	gcp_RGBAcolor rgba;
	gcp_YUVcolor yuv;

	yuv.y = y;
	yuv.u = u;
	yuv.v = v;

	rc = gcpYUV2RGBA(ctxt, &yuv, &rgba);
	if (rc != 0) goto err0;

	r = rgba.r;
	g = rgba.g;
	b = rgba.b;

	rc = gcpSetRGBAGamma(ctxt->plugin.stem, r,g,b);

err0:
	return rc;
}	/* GCP_color_SetYUVGamma */


int GCP_color_GetYUVGammaMap(struct gcp_context *ctxt,int s,int len,gcp_YUVcolor *gammamap)
{
	int rc;
	int i;
	gcp_RGBAcolor *gmap;

	gmap = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!gmap) {
		rc = -1;
		goto err0;
	}	/* if */

	rc = gcpGetRGBAGammaMap(ctxt->plugin.stem, s, len, gmap);
	if (rc != 0) goto err1;

	for (i = 0; i < len; i++) {
			rc = gcpRGBA2YUV(ctxt, &gmap[i], &gammamap[i]);
			LIB_ASSERT(rc == 0, "gcpRGBA2YUV() failed");
	}	/* for */

err1:
	free(gmap);
err0:
	return rc;
}	/* GCP_color_GetYUVGammaMap */


int GCP_color_SetYUVGammaMap(struct gcp_context *ctxt,int s,int len,gcp_YUVcolor *gammamap)
{
	int rc;
	int i;
	gcp_RGBAcolor *gmap;

	gmap = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!gmap) {
		rc = -1;
		goto err0;
	}	/* if */

	for (i = 0; i < len; i++) {
		rc = gcpYUV2RGBA(ctxt, &gammamap[i], &gmap[i]);
		LIB_ASSERT(rc == 0, "gcpYUV2RGBA() failed");
	}	/* for */

	rc = gcpSetRGBAGammaMap(ctxt->plugin.stem, s, len, gmap);

	free(gmap);
err0:
	return rc;
}	/* GCP_color_SetYUVGammaMap */





/* CMYK */
int GCP_color_GetCMYKGamma(struct gcp_context *ctxt,double *c,double *m,double *y,double *k)
{
	int rc;
	double r,g,b;
	gcp_RGBAcolor rgba;
	gcp_CMYKcolor cmyk;

	rc = gcpGetRGBAGamma(ctxt->plugin.stem, &r,&g,&b);
	if (rc != 0) goto err0;

	rgba.r = r;
	rgba.g = g;
	rgba.b = b;
	rgba.a = 0xFFFF;

	rc = gcpRGBA2CMYK(ctxt, &rgba, &cmyk);
	LIB_ASSERT(rc == 0, "gcpRGBA2CMYK() failed");

	*c = cmyk.c;
	*m = cmyk.m;
	*y = cmyk.y;
	*k = cmyk.k;

err0:
	return rc;
}	/* GCP_color_GetCMYKGamma */


int GCP_color_SetCMYKGamma(struct gcp_context *ctxt,double c,double m,double y,double k)
{
	int rc;
	double r,g,b;
	gcp_RGBAcolor rgba;
	gcp_CMYKcolor cmyk;

	cmyk.c = c;
	cmyk.m = m;
	cmyk.y = y;
	cmyk.k = k;

	rc = gcpCMYK2RGBA(ctxt, &cmyk, &rgba);
	if (rc != 0) goto err0;

	r = rgba.r;
	g = rgba.g;
	b = rgba.b;

	rc = gcpSetRGBAGamma(ctxt->plugin.stem, r,g,b);

err0:
	return rc;
}	/* GCP_color_SetCMYKGamma */


int GCP_color_GetCMYKGammaMap(struct gcp_context *ctxt,int s,int len,gcp_CMYKcolor *gammamap)
{
	int rc;
	int i;
	gcp_RGBAcolor *gmap;

	gmap = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!gmap) {
		rc = -1;
		goto err0;
	}	/* if */

	rc = gcpGetRGBAGammaMap(ctxt->plugin.stem, s, len, gmap);
	if (rc != 0) goto err1;

	for (i = 0; i < len; i++) {
			rc = gcpRGBA2CMYK(ctxt, &gmap[i], &gammamap[i]);
			LIB_ASSERT(rc == 0, "gcpRGBA2CMYK() failed");
	}	/* for */

err1:
	free(gmap);
err0:
	return rc;
}	/* GCP_color_GetCMYKGammaMap */


int GCP_color_SetCMYKGammaMap(struct gcp_context *ctxt,int s,int len,gcp_CMYKcolor *gammamap)
{
	int rc;
	int i;
	gcp_RGBAcolor *gmap;

	gmap = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!gmap) {
		rc = -1;
		goto err0;
	}	/* if */

	for (i = 0; i < len; i++) {
		rc = gcpCMYK2RGBA(ctxt, &gammamap[i], &gmap[i]);
		LIB_ASSERT(rc == 0, "gcpCMYK2RGBA() failed");
	}	/* for */

	rc = gcpSetRGBAGammaMap(ctxt->plugin.stem, s, len, gmap);

	free(gmap);
err0:
	return rc;
}	/* GCP_color_SetCMYKGammaMap */





/* HSV */
int GCP_color_GetHSVGamma(struct gcp_context *ctxt,double *h,double *s,double *v)
{
	int rc;
	double r,g,b;
	gcp_RGBAcolor rgba;
	gcp_HSVcolor hsv;

	rc = gcpGetRGBAGamma(ctxt->plugin.stem, &r,&g,&b);
	if (rc != 0) goto err0;

	rgba.r = r;
	rgba.g = g;
	rgba.b = b;
	rgba.a = 0xFFFF;

	rc = gcpRGBA2HSV(ctxt, &rgba, &hsv);
	LIB_ASSERT(rc == 0, "gcpRGBA2HSV() failed");

	*h = hsv.h;
	*s = hsv.s;
	*v = hsv.v;

err0:
	return rc;
}	/* GCP_color_GetHSVGamma */


int GCP_color_SetHSVGamma(struct gcp_context *ctxt,double h,double s,double v)
{
	int rc;
	double r,g,b;
	gcp_RGBAcolor rgba;
	gcp_HSVcolor hsv;

	hsv.h = h;
	hsv.s = s;
	hsv.v = v;

	rc = gcpHSV2RGBA(ctxt, &hsv, &rgba);
	if (rc != 0) goto err0;

	r = rgba.r;
	g = rgba.g;
	b = rgba.b;

	rc = gcpSetRGBAGamma(ctxt->plugin.stem, r,g,b);

err0:
	return rc;
}	/* GCP_color_SetHSVGamma */


int GCP_color_GetHSVGammaMap(struct gcp_context *ctxt,int s,int len,gcp_HSVcolor *gammamap)
{
	int rc;
	int i;
	gcp_RGBAcolor *gmap;

	gmap = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!gmap) {
		rc = -1;
		goto err0;
	}	/* if */

	rc = gcpGetRGBAGammaMap(ctxt->plugin.stem, s, len, gmap);
	if (rc != 0) goto err1;

	for (i = 0; i < len; i++) {
			rc = gcpRGBA2HSV(ctxt, &gmap[i], &gammamap[i]);
			LIB_ASSERT(rc == 0, "gcpRGBA2HSV() failed");
	}	/* for */

err1:
	free(gmap);
err0:
	return rc;
}	/* GCP_color_GetHSVGammaMap */


int GCP_color_SetHSVGammaMap(struct gcp_context *ctxt,int s,int len,gcp_HSVcolor *gammamap)
{
	int rc;
	int i;
	gcp_RGBAcolor *gmap;

	gmap = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!gmap) {
		rc = -1;
		goto err0;
	}	/* if */

	for (i = 0; i < len; i++) {
		rc = gcpHSV2RGBA(ctxt, &gammamap[i], &gmap[i]);
		LIB_ASSERT(rc == 0, "gcpHSV2RGBA() failed");
	}	/* for */

	rc = gcpSetRGBAGammaMap(ctxt->plugin.stem, s, len, gmap);

	free(gmap);
err0:
	return rc;
}	/* GCP_color_SetHSVGammaMap */



/* Kodak PhotoCD */
int GCP_color_GetYCCGamma(struct gcp_context *ctxt,double *y,double *c1,double *c2)
{
	int rc;
	double r,g,b;
	gcp_RGBAcolor rgba;
	gcp_YCCcolor ycc;

	rc = gcpGetRGBAGamma(ctxt->plugin.stem, &r,&g,&b);
	if (rc != 0) goto err0;

	rgba.r = r;
	rgba.g = g;
	rgba.b = b;
	rgba.a = 0xFFFF;

	rc = gcpRGBA2YCC(ctxt, &rgba, &ycc);
	LIB_ASSERT(rc == 0, "gcpRGBA2YCC() failed");

	*y = ycc.y;
	*c1 = ycc.c1;
	*c2 = ycc.c2;

err0:
	return rc;
}	/* GCP_color_GetYCCGamma */


int GCP_color_SetYCCGamma(struct gcp_context *ctxt,double y,double c1,double c2)
{
	int rc;
	double r,g,b;
	gcp_RGBAcolor rgba;
	gcp_YCCcolor ycc;

	ycc.y = y;
	ycc.c1 = c1;
	ycc.c2 = c2;

	rc = gcpYCC2RGBA(ctxt, &ycc, &rgba);
	if (rc != 0) goto err0;

	r = rgba.r;
	g = rgba.g;
	b = rgba.b;

	rc = gcpSetRGBAGamma(ctxt->plugin.stem, r,g,b);

err0:
	return rc;
}	/* GCP_color_SetYCCGamma */


int GCP_color_GetYCCGammaMap(struct gcp_context *ctxt,int s,int len,gcp_YCCcolor *gammamap)
{
	int rc;
	int i;
	gcp_RGBAcolor *gmap;

	gmap = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!gmap) {
		rc = -1;
		goto err0;
	}	/* if */

	rc = gcpGetRGBAGammaMap(ctxt->plugin.stem, s, len, gmap);
	if (rc != 0) goto err1;

	for (i = 0; i < len; i++) {
			rc = gcpRGBA2YCC(ctxt, &gmap[i], &gammamap[i]);
			LIB_ASSERT(rc == 0, "gcpRGBA2YCC() failed");
	}	/* for */

err1:
	free(gmap);
err0:
	return rc;
}	/* GCP_color_GetYCCGammaMap */


int GCP_color_SetYCCGammaMap(struct gcp_context *ctxt,int s,int len,gcp_YCCcolor *gammamap)
{
	int rc;
	int i;
	gcp_RGBAcolor *gmap;

	gmap = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!gmap) {
		rc = -1;
		goto err0;
	}	/* if */

	for (i = 0; i < len; i++) {
		rc = gcpYCC2RGBA(ctxt, &gammamap[i], &gmap[i]);
		LIB_ASSERT(rc == 0, "gcpYCC2RGBA() failed");
	}	/* for */

	rc = gcpSetRGBAGammaMap(ctxt->plugin.stem, s, len, gmap);

	free(gmap);
err0:
	return rc;
}	/* GCP_color_SetYCCGammaMap */

