/* $Id: color.c,v 1.5 2005/05/21 22:42:21 cegger Exp $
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



/* Color palette manipulation
 */

/* RGBA */
gcp_pixel GCP_color_MapRGBAColor(struct gcp_context *ctxt, gcp_RGBAcolor *col)
{
	return ggiMapColor(ctxt->plugin.stem, col);
}	/* GCP_color_MapRGBAColor */


int GCP_color_UnmapRGBAPixel(struct gcp_context *ctxt, gcp_pixel pixel, gcp_RGBAcolor *col)
{
	return ggiUnmapPixel(ctxt->plugin.stem, pixel, col);
}	/* GCP_color_UnmapRGGAPixel */


int GCP_color_PackRGBAColors(struct gcp_context *ctxt,void *buf,gcp_RGBAcolor *cols,int len)
{
	return ggiPackColors(ctxt->plugin.stem, buf, cols, len);
}	/* GCP_color_PackRGBAColors */


int GCP_color_UnpackRGBAPixels(struct gcp_context *ctxt,void *buf,gcp_RGBAcolor *cols,int len)
{
	return ggiUnpackPixels(ctxt->plugin.stem, buf, cols, len);
}	/* GCP_color_UnpackRGBA_Pixels */


int GCP_color_GetRGBAPalette(struct gcp_context *ctxt,int s,int len,gcp_RGBAcolor *cmap)
{
	return ggiGetPalette(ctxt->plugin.stem, s, len, cmap);
}	/* GCP_color_GetRGBAPalette */


int GCP_color_SetRGBAPalette(struct gcp_context *ctxt,int s,int len,gcp_RGBAcolor *cmap)
{
	return ggiSetPalette(ctxt->plugin.stem, s, len, cmap);
}	/* GCP_color_SetRGBAPalette */





/* YUV */
gcp_pixel GCP_color_MapYUVColor(struct gcp_context *ctxt, gcp_YUVcolor *col)
{
	int rc = 0;
	gcp_RGBAcolor rgba;

	rc = gcpYUV2RGBA(ctxt, col, &rgba);
	LIB_ASSERT(rc == 0, "gcpYUV2RGBA() failed");

	return gcpMapRGBAColor(ctxt->plugin.stem, &rgba);
}	/* GCP_color_MapYUVColor */


int GCP_color_UnmapYUVPixel(struct gcp_context *ctxt, gcp_pixel pixel, gcp_YUVcolor *col)
{
	int rc = 0;
	gcp_RGBAcolor rgba;

	rc = gcpUnmapRGBAPixel(ctxt->plugin.stem, pixel, &rgba);
	LIB_ASSERT(rc == 0, "gcpUnmapRGBAPixel() failed");

	return gcpRGBA2YUV(ctxt, &rgba, col);
}	/* GCP_color_UnmapYUVPixel */


int GCP_color_PackYUVColors(struct gcp_context *ctxt,void *buf,gcp_YUVcolor *cols,int len)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	for (i = 0; i < len; i++) {
		rc = gcpYUV2RGBA(ctxt, &cols[i], &rgba[i]);
		LIB_ASSERT(rc == 0, "gcpYUV2RGBA() failed");
	}	/* while */

	rc = ggiPackColors(ctxt->plugin.stem, buf, rgba, len);

	free(rgba);

	return rc;
}	/* GCP_color_PackYUVColors */


int GCP_color_UnpackYUVPixels(struct gcp_context *ctxt,void *buf,gcp_YUVcolor *cols,int len)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	rc = ggiUnpackPixels(ctxt->plugin.stem, buf, rgba, len);
	if (rc != 0) goto err0;

	for (i = 0; i < len; i++) {
		rc = gcpRGBA2YUV(ctxt, &rgba[i], &cols[i]);
		LIB_ASSERT(rc == 0, "gcpRGBA2YUV() failed");
	}	/* while */


err0:
	free(rgba);

	return rc;
}	/* GCP_color_UnpackYUVPixels */


int GCP_color_GetYUVPalette(struct gcp_context *ctxt,int s,int len,gcp_YUVcolor *cmap)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	rc = ggiGetPalette(ctxt->plugin.stem, s, len, rgba);
	if (rc != 0) goto err0;

	for (i = 0; i < len; i++) {
		rc = gcpRGBA2YUV(ctxt, &rgba[i], &cmap[i]);
		LIB_ASSERT(rc == 0, "gcpRGBA2YUV() failed");
	}	/* while */


err0:
	free(rgba);

	return rc;
}	/* GCP_color_GetYUVPalette */


int GCP_color_SetYUVPalette(struct gcp_context *ctxt,int s,int len,gcp_YUVcolor *cmap)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	for (i = 0; i < len; i++) {
		rc = gcpYUV2RGBA(ctxt, &cmap[i], &rgba[i]);
		LIB_ASSERT(rc == 0, "gcpYUV2RGBA() failed");
	}	/* while */


	rc = ggiSetPalette(ctxt->plugin.stem, s, len, rgba);

	free(rgba);

	return rc;
}	/* GCP_color_SetYUVPalette */





/* CMYK */
gcp_pixel GCP_color_MapCMYKColor(struct gcp_context *ctxt, gcp_CMYKcolor *col)
{
	int rc = 0;
	gcp_RGBAcolor rgba;

	rc = gcpCMYK2RGBA(ctxt, col, &rgba);
	LIB_ASSERT(rc == 0, "gcpCMYK2RGBA() failed");

	return gcpMapRGBAColor(ctxt->plugin.stem, &rgba);
}	/* GCP_color_MapCMYKColor */


int GCP_color_UnmapCMYKPixel(struct gcp_context *ctxt, gcp_pixel pixel, gcp_CMYKcolor *col)
{
	int rc = 0;
	gcp_RGBAcolor rgba;

	rc = gcpUnmapRGBAPixel(ctxt->plugin.stem, pixel, &rgba);
	LIB_ASSERT(rc == 0, "gcpUnmapRGBAPixel() failed");

	return gcpRGBA2CMYK(ctxt, &rgba, col);
}	/* GCP_color_UnmapCMYKPixel */


int GCP_color_PackCMYKColors(struct gcp_context *ctxt,void *buf,gcp_CMYKcolor *cols,int len)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	for (i = 0; i < len; i++) {
		rc = gcpCMYK2RGBA(ctxt, &cols[i], &rgba[i]);
		LIB_ASSERT(rc == 0, "gcpCMYK2RGBA() failed");
	}	/* while */

	rc = ggiPackColors(ctxt->plugin.stem, buf, rgba, len);

	free(rgba);

	return rc;
}	/* GCP_color_PackCMYKColors */


int GCP_color_UnpackCMYKPixels(struct gcp_context *ctxt,void *buf,gcp_CMYKcolor *cols,int len)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	rc = ggiUnpackPixels(ctxt->plugin.stem, buf, rgba, len);
	if (rc != 0) goto err0;

	for (i = 0; i < len; i++) {
		rc = gcpRGBA2CMYK(ctxt, &rgba[i], &cols[i]);
		LIB_ASSERT(rc == 0, "gcpRGBA2CMYK() failed");
	}	/* while */


err0:
	free(rgba);

	return rc;
}	/* GCP_color_UnpackCMYKPixels */


int GCP_color_GetCMYKPalette(struct gcp_context *ctxt,int s,int len,gcp_CMYKcolor *cmap)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	rc = ggiGetPalette(ctxt->plugin.stem, s, len, rgba);
	if (rc != 0) goto err0;

	for (i = 0; i < len; i++) {
		rc = gcpRGBA2CMYK(ctxt, &rgba[i], &cmap[i]);
		LIB_ASSERT(rc == 0, "gcpRGBA2CMYK() failed");
	}	/* while */


err0:
	free(rgba);

	return rc;
}	/* GCP_color_GetCMYKPalette */


int GCP_color_SetCMYKPalette(struct gcp_context *ctxt,int s,int len,gcp_CMYKcolor *cmap)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	for (i = 0; i < len; i++) {
		rc = gcpCMYK2RGBA(ctxt, &cmap[i], &rgba[i]);
		LIB_ASSERT(rc == 0, "gcpCMYK2RGBA() failed");
	}	/* while */


	rc = ggiSetPalette(ctxt->plugin.stem, s, len, rgba);

	free(rgba);

	return rc;
}	/* GCP_color_SetCMYKPalette */





/* HSV */
gcp_pixel GCP_color_MapHSVColor(struct gcp_context *ctxt, gcp_HSVcolor *col)
{
	int rc = 0;
	gcp_RGBAcolor rgba;

	rc = gcpHSV2RGBA(ctxt, col, &rgba);
	LIB_ASSERT(rc == 0, "gcpHSV2RGBA() failed");

	return gcpMapRGBAColor(ctxt->plugin.stem, &rgba);
}	/* GCP_color_MapHSVColor */


int GCP_color_UnmapHSVPixel(struct gcp_context *ctxt, gcp_pixel pixel, gcp_HSVcolor *col)
{
	int rc = 0;
	gcp_RGBAcolor rgba;

	rc = gcpUnmapRGBAPixel(ctxt->plugin.stem, pixel, &rgba);
	LIB_ASSERT(rc == 0, "gcpUnmapRGBAPixel() failed");

	return gcpRGBA2HSV(ctxt, &rgba, col);
}	/* GCP_color_UnmapHSVPixel */


int GCP_color_PackHSVColors(struct gcp_context *ctxt,void *buf,gcp_HSVcolor *cols,int len)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	for (i = 0; i < len; i++) {
		rc = gcpHSV2RGBA(ctxt, &cols[i], &rgba[i]);
		LIB_ASSERT(rc == 0, "gcpHSV2RGBA() failed");
	}	/* while */

	rc = ggiPackColors(ctxt->plugin.stem, buf, rgba, len);

	free(rgba);

	return rc;
}	/* GCP_color_PackHSVColors */


int GCP_color_UnpackHSVPixels(struct gcp_context *ctxt,void *buf,gcp_HSVcolor *cols,int len)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	rc = ggiUnpackPixels(ctxt->plugin.stem, buf, rgba, len);
	if (rc != 0) goto err0;

	for (i = 0; i < len; i++) {
		rc = gcpRGBA2HSV(ctxt, &rgba[i], &cols[i]);
		LIB_ASSERT(rc == 0, "gcpRGBA2HSV() failed");
	}	/* while */


err0:
	free(rgba);

	return rc;
}	/* GCP_color_UnpackHSVPixels */


int GCP_color_GetHSVPalette(struct gcp_context *ctxt,int s,int len,gcp_HSVcolor *cmap)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	rc = ggiGetPalette(ctxt->plugin.stem, s, len, rgba);
	if (rc != 0) goto err0;

	for (i = 0; i < len; i++) {
		rc = gcpRGBA2HSV(ctxt, &rgba[i], &cmap[i]);
		LIB_ASSERT(rc == 0, "gcpRGBA2HSV() failed");
	}	/* while */


err0:
	free(rgba);

	return rc;
}	/* GCP_color_GetHSVPalette */


int GCP_color_SetHSVPalette(struct gcp_context *ctxt,int s,int len,gcp_HSVcolor *cmap)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	for (i = 0; i < len; i++) {
		rc = gcpHSV2RGBA(ctxt, &cmap[i], &rgba[i]);
		LIB_ASSERT(rc == 0, "gcpHSV2RGBA() failed");
	}	/* while */


	rc = ggiSetPalette(ctxt->plugin.stem, s, len, rgba);

	free(rgba);

	return rc;
}	/* GCP_color_SetHSVPalette */



/* Kodak PhotoCD */
gcp_pixel GCP_color_MapYCCColor(struct gcp_context *ctxt, gcp_YCCcolor *col)
{
	int rc = 0;
	gcp_RGBAcolor rgba;

	rc = gcpYCC2RGBA(ctxt, col, &rgba);
	LIB_ASSERT(rc == 0, "gcpYCC2RGBA() failed");

	return gcpMapRGBAColor(ctxt->plugin.stem, &rgba);
}	/* GCP_color_MapYCCColor */


int GCP_color_UnmapYCCPixel(struct gcp_context *ctxt, gcp_pixel pixel, gcp_YCCcolor *col)
{
	int rc = 0;
	gcp_RGBAcolor rgba;

	rc = gcpUnmapRGBAPixel(ctxt->plugin.stem, pixel, &rgba);
	LIB_ASSERT(rc == 0, "gcpUnmapRGBAPixel() failed");

	return gcpRGBA2YCC(ctxt, &rgba, col);
}	/* GCP_color_UnmapYCCPixel */


int GCP_color_PackYCCColors(struct gcp_context *ctxt,void *buf,gcp_YCCcolor *cols,int len)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	for (i = 0; i < len; i++) {
		rc = gcpYCC2RGBA(ctxt, &cols[i], &rgba[i]);
		LIB_ASSERT(rc == 0, "gcpYCC2RGBA() failed");
	}	/* while */

	rc = ggiPackColors(ctxt->plugin.stem, buf, rgba, len);

	free(rgba);

	return rc;
}	/* GCP_color_PackYCCColors */


int GCP_color_UnpackYCCPixels(struct gcp_context *ctxt,void *buf,gcp_YCCcolor *cols,int len)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	rc = ggiUnpackPixels(ctxt->plugin.stem, buf, rgba, len);
	if (rc != 0) goto err0;

	for (i = 0; i < len; i++) {
		rc = gcpRGBA2YCC(ctxt, &rgba[i], &cols[i]);
		LIB_ASSERT(rc == 0, "gcpRGBA2YCC() failed");
	}	/* while */


err0:
	free(rgba);

	return rc;
}	/* GCP_color_UnpackYCCPixels */


int GCP_color_GetYCCPalette(struct gcp_context *ctxt,int s,int len,gcp_YCCcolor *cmap)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	rc = ggiGetPalette(ctxt->plugin.stem, s, len, rgba);
	if (rc != 0) goto err0;

	for (i = 0; i < len; i++) {
		rc = gcpRGBA2YCC(ctxt, &rgba[i], &cmap[i]);
		LIB_ASSERT(rc == 0, "gcpRGBA2YCC() failed");
	}	/* while */


err0:
	free(rgba);

	return rc;
}	/* GCP_color_GetYCCPalette */


int GCP_color_SetYCCPalette(struct gcp_context *ctxt,int s,int len,gcp_YCCcolor *cmap)
{
	int rc = 0;
	int i;
	gcp_RGBAcolor *rgba;

	rgba = malloc(sizeof(gcp_RGBAcolor) * len);
	if (!rgba) return GGI_ENOMEM;

	for (i = 0; i < len; i++) {
		rc = gcpYCC2RGBA(ctxt, &cmap[i], &rgba[i]);
		LIB_ASSERT(rc == 0, "gcpYCC2RGBA() failed");
	}	/* while */


	rc = ggiSetPalette(ctxt->plugin.stem, s, len, rgba);

	free(rgba);

	return rc;
}	/* GCP_color_SetYCCPalette */

