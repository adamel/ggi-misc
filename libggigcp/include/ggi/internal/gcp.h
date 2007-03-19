/* $Id: gcp.h,v 1.6 2005/07/30 16:32:00 cegger Exp $
*****************************************************************************
   LIBGCP: extension internals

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


*****************************************************************************
*/

#ifndef _GGI_GCP_INT_H
#define _GGI_GCP_INT_H

#include <ggi/internal/ggi.h>
#include <ggi/gcp.h>


/* Data types for the API functions */

#ifndef MIN
#define MIN(x,y)     (((x) < (y)) ? (x) : (y))
#define MAX(x,y)     (((x) > (y)) ? (x) : (y))
#define MID(x,y,z)   MAX((x), MIN((y), (z)))
#endif



struct gcp_context;

/* Color palette manipulation
 */

/* RGBA */
typedef gcp_pixel (gcpfunc_MapRGBAColor)(struct gcp_context *ctxt, gcp_RGBAcolor *col);
typedef int (gcpfunc_UnmapRGBAPixel)(struct gcp_context *ctxt, gcp_pixel pixel, gcp_RGBAcolor *col);

typedef int (gcpfunc_PackRGBAColors)(struct gcp_context *ctxt,void *buf,gcp_RGBAcolor *cols,int len);
typedef int (gcpfunc_UnpackRGBAPixels)(struct gcp_context *ctxt,void *buf,gcp_RGBAcolor *cols,int len);
typedef int (gcpfunc_GetRGBAPalette)(struct gcp_context *ctxt,int s,int len,gcp_RGBAcolor *cmap);
typedef int (gcpfunc_SetRGBAPalette)(struct gcp_context *ctxt,int s,int len,gcp_RGBAcolor *cmap);


/* YUV */
typedef gcp_pixel (gcpfunc_MapYUVColor)(struct gcp_context *ctxt, gcp_YUVcolor *col);
typedef int (gcpfunc_UnmapYUVPixel)(struct gcp_context *ctxt, gcp_pixel pixel, gcp_YUVcolor *col);

typedef int (gcpfunc_PackYUVColors)(struct gcp_context *ctxt,void *buf,gcp_YUVcolor *cols,int len);
typedef int (gcpfunc_UnpackYUVPixels)(struct gcp_context *ctxt,void *buf,gcp_YUVcolor *cols,int len);

typedef int (gcpfunc_GetYUVPalette)(struct gcp_context *ctxt,int s,int len,gcp_YUVcolor *cmap);
typedef int (gcpfunc_SetYUVPalette)(struct gcp_context *ctxt,int s,int len,gcp_YUVcolor *cmap);


/* CMYK */
typedef gcp_pixel (gcpfunc_MapCMYKColor)(struct gcp_context *ctxt, gcp_CMYKcolor *col);
typedef int (gcpfunc_UnmapCMYKPixel)(struct gcp_context *ctxt, gcp_pixel pixel, gcp_CMYKcolor *col);

typedef int (gcpfunc_PackCMYKColors)(struct gcp_context *ctxt,void *buf,gcp_CMYKcolor *cols,int len);
typedef int (gcpfunc_UnpackCMYKPixels)(struct gcp_context *ctxt,void *buf,gcp_CMYKcolor *cols,int len);

typedef int (gcpfunc_GetCMYKPalette)(struct gcp_context *ctxt,int s,int len,gcp_CMYKcolor *cmap);
typedef int (gcpfunc_SetCMYKPalette)(struct gcp_context *ctxt,int s,int len,gcp_CMYKcolor *cmap);


/* HSV */
typedef gcp_pixel (gcpfunc_MapHSVColor)(struct gcp_context *ctxt, gcp_HSVcolor *col);
typedef int (gcpfunc_UnmapHSVPixel)(struct gcp_context *ctxt, gcp_pixel pixel, gcp_HSVcolor *col);

typedef int (gcpfunc_PackHSVColors)(struct gcp_context *ctxt,void *buf,gcp_HSVcolor *cols,int len);
typedef int (gcpfunc_UnpackHSVPixels)(struct gcp_context *ctxt,void *buf,gcp_HSVcolor *cols,int len);

typedef int (gcpfunc_GetHSVPalette)(struct gcp_context *ctxt,int s,int len,gcp_HSVcolor *cmap);
typedef int (gcpfunc_SetHSVPalette)(struct gcp_context *ctxt,int s,int len,gcp_HSVcolor *cmap);


/* Kodak PhotoCD */
typedef gcp_pixel (gcpfunc_MapYCCColor)(struct gcp_context *ctxt, gcp_YCCcolor *col);
typedef int (gcpfunc_UnmapYCCPixel)(struct gcp_context *ctxt, gcp_pixel pixel, gcp_YCCcolor *col);

typedef int (gcpfunc_PackYCCColors)(struct gcp_context *ctxt,void *buf,gcp_YCCcolor *cols,int len);
typedef int (gcpfunc_UnpackYCCPixels)(struct gcp_context *ctxt,void *buf,gcp_YCCcolor *cols,int len);

typedef int (gcpfunc_GetYCCPalette)(struct gcp_context *ctxt,int s,int len,gcp_YCCcolor *cmap);
typedef int (gcpfunc_SetYCCPalette)(struct gcp_context *ctxt,int s,int len,gcp_YCCcolor *cmap);



/* Gamma map manipulation
 */

/* RGBA */
typedef int (gcpfunc_GetRGBAGamma)(struct gcp_context *ctxt,
				double *r, double *g, double *b);
typedef int (gcpfunc_SetRGBAGamma)(struct gcp_context *ctxt,
				double r, double g, double b);

typedef int (gcpfunc_GetRGBAGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_RGBAcolor *gammamap);
typedef int (gcpfunc_SetRGBAGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_RGBAcolor *gammamap);


/* YUV */
typedef int (gcpfunc_GetYUVGamma)(struct gcp_context *ctxt,
				double *y, double *u, double *v);
typedef int (gcpfunc_SetYUVGamma)(struct gcp_context *ctxt,
				double y, double u, double v);

typedef int (gcpfunc_GetYUVGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_YUVcolor *gammamap);
typedef int (gcpfunc_SetYUVGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_YUVcolor *gammamap);


/* CMYK */
typedef int (gcpfunc_GetCMYKGamma)(struct gcp_context *ctxt,
				double *c, double *m, double *y, double *k);
typedef int (gcpfunc_SetCMYKGamma)(struct gcp_context *ctxt,
				double c, double m, double y, double k);

typedef int (gcpfunc_GetCMYKGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_CMYKcolor *gammamap);
typedef int (gcpfunc_SetCMYKGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_CMYKcolor *gammamap);


/* HSV */
typedef int (gcpfunc_GetHSVGamma)(struct gcp_context *ctxt,
				double *h, double *s, double *v);
typedef int (gcpfunc_SetHSVGamma)(struct gcp_context *ctxt,
				double h, double s, double v);

typedef int (gcpfunc_GetHSVGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_HSVcolor *gammamap);
typedef int (gcpfunc_SetHSVGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_HSVcolor *gammamap);


/* Kodak PhotoCD */
typedef int (gcpfunc_GetYCCGamma)(struct gcp_context *ctxt,
				double *y, double *c1, double *c2);
typedef int (gcpfunc_SetYCCGamma)(struct gcp_context *ctxt,
				double y,double c1,double c2);

typedef int (gcpfunc_GetYCCGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_YCCcolor *gammamap);
typedef int (gcpfunc_SetYCCGammaMap)(struct gcp_context *ctxt,int s,int len,gcp_YCCcolor *gammamap);



/* Blending manipulation
 */

/* Color blending */
typedef gcp_pixel (gcpfunc_BlendColor)(struct gcp_context *ctxt, const gcp_pixel *pix1, const gcp_pixel *pix2, uint16_t alpha);


/* Luminance manipulation
 */

typedef double (gcpfunc_GetLuminance)(struct gcp_context *ctxt, const gcp_pixel pix);


/* Lightness manipulation
 */

typedef gcp_pixel (gcpfunc_SetIntensity)(struct gcp_context *ctxt, const gcp_pixel *pix1, const gcp_pixel *light_color);
typedef gcp_pixel (gcpfunc_GetIntensity)(struct gcp_context *ctxt, const gcp_pixel *pix1, const gcp_pixel *pix2);





struct gcp_context_ops {
	/* Color palette manipulation
	 */

	/* RGBA */
	gcpfunc_MapRGBAColor		*MapRGBAColor;
	gcpfunc_UnmapRGBAPixel		*UnmapRGBAPixel;

	gcpfunc_PackRGBAColors		*PackRGBAColors;
	gcpfunc_UnpackRGBAPixels	*UnpackRGBAPixels;
	gcpfunc_GetRGBAPalette		*GetRGBAPalette;
	gcpfunc_SetRGBAPalette		*SetRGBAPalette;


	/* YUV */
	gcpfunc_MapYUVColor		*MapYUVColor;
	gcpfunc_UnmapYUVPixel		*UnmapYUVPixel;

	gcpfunc_PackYUVColors		*PackYUVColors;
	gcpfunc_UnpackYUVPixels		*UnpackYUVPixels;

	gcpfunc_GetYUVPalette		*GetYUVPalette;
	gcpfunc_SetYUVPalette		*SetYUVPalette;


	/* CMYK */
	gcpfunc_MapCMYKColor		*MapCMYKColor;
	gcpfunc_UnmapCMYKPixel		*UnmapCMYKPixel;

	gcpfunc_PackCMYKColors		*PackCMYKColors;
	gcpfunc_UnpackCMYKPixels	*UnpackCMYKPixels;

	gcpfunc_GetCMYKPalette		*GetCMYKPalette;
	gcpfunc_SetCMYKPalette		*SetCMYKPalette;


	/* HSV */
	gcpfunc_MapHSVColor		*MapHSVColor;
	gcpfunc_UnmapHSVPixel		*UnmapHSVPixel;

	gcpfunc_PackHSVColors		*PackHSVColors;
	gcpfunc_UnpackHSVPixels		*UnpackHSVPixels;

	gcpfunc_GetHSVPalette		*GetHSVPalette;
	gcpfunc_SetHSVPalette		*SetHSVPalette;


	/* Kodak PhotoCD */
	gcpfunc_MapYCCColor		*MapYCCColor;
	gcpfunc_UnmapYCCPixel		*UnmapYCCPixel;

	gcpfunc_PackYCCColors		*PackYCCColors;
	gcpfunc_UnpackYCCPixels		*UnpackYCCPixels;

	gcpfunc_GetYCCPalette		*GetYCCPalette;
	gcpfunc_SetYCCPalette		*SetYCCPalette;


	/* Gamma map manipulation
	 */

	/* RGBA */
	gcpfunc_GetRGBAGamma		*GetRGBAGamma;
	gcpfunc_SetRGBAGamma		*SetRGBAGamma;

	gcpfunc_GetRGBAGammaMap		*GetRGBAGammaMap;
	gcpfunc_SetRGBAGammaMap		*SetRGBAGammaMap;


	/* YUV */
	gcpfunc_GetYUVGamma		*GetYUVGamma;
	gcpfunc_SetYUVGamma		*SetYUVGamma;

	gcpfunc_GetYUVGammaMap		*GetYUVGammaMap;
	gcpfunc_SetYUVGammaMap		*SetYUVGammaMap;


	/* CMYK */
	gcpfunc_GetCMYKGamma		*GetCMYKGamma;
	gcpfunc_SetCMYKGamma		*SetCMYKGamma;

	gcpfunc_GetCMYKGammaMap		*GetCMYKGammaMap;
	gcpfunc_SetCMYKGammaMap		*SetCMYKGammaMap;


	/* HSV */
	gcpfunc_GetHSVGamma		*GetHSVGamma;
	gcpfunc_SetHSVGamma		*SetHSVGamma;

	gcpfunc_GetHSVGammaMap		*GetHSVGammaMap;
	gcpfunc_SetHSVGammaMap		*SetHSVGammaMap;


	/* Kodak PhotoCD */
	gcpfunc_GetYCCGamma		*GetYCCGamma;
	gcpfunc_SetYCCGamma		*SetYCCGamma;

	gcpfunc_GetYCCGammaMap		*GetYCCGammaMap;
	gcpfunc_SetYCCGammaMap		*SetYCCGammaMap;



	/* Blending manipulation
	 */

	/* Color blending */
	gcpfunc_BlendColor		*BlendColor;


	/* Luminance manipulation
	 */

	gcpfunc_GetLuminance		*GetLuminance;


	/* Lightness manipulation
	 */

	gcpfunc_SetIntensity		*SetIntensity;
	gcpfunc_GetIntensity		*GetIntensity;
};


#define GCP_CONTEXTFLAG_PUBLIC	0x0000ffff
#define GCP_CONTEXTFLAG_PRIVATE	0xffff0000

#define GCP_CONTEXTFLAG_OPENING	0x00010000
#define GCP_CONTEXTFLAG_CLOSING 0x00020000

/*
 * A context is a visual augmented with the gcp API.
 */
struct gcp_context {

	struct gg_plugin plugin;

	uint32_t flags;

	/* The visual that we manage */
	struct ggi_visual *vis;

	/*
	 * I choosed to let the modules handle the ops structure
	 * itself (usually as a static struct), since it will probably
	 * not be really necessary to set up a stack of functions
	 * implemented in different modules (as in libggi).  - eric
	 */
	struct gcp_context_ops *ops;

	/* plugin private data */
	void *priv;
};


/*
 * MODULE
 *
 * A gcp_module_context if a module that defines an initializer for a
 * gcp_context
 */
typedef int (gcpfunc_context_init)(struct gcp_context *,
				const char *, const char *,
				void *);
typedef int (gcpfunc_context_exit)(struct gcp_context *);


#define GCP_MODULE_CONTEXT 0
struct gcp_module_context {

	struct gg_module module;

	gcpfunc_context_init *init; /* alloc priv and set up ctxt->ops */
	gcpfunc_context_exit *exit; /* free priv */
};

#define GCP_PRIV(stem) STEM_API_PRIV(stem, libggigcp)
#define GCP_CONTEXT(stem) STEM_API_DATA(stem, libggigcp, struct gcp_context *)

#endif /* _GGI_GCP_INT_H */
