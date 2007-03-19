/* $Id: color.h,v 1.4 2004/09/18 12:00:30 cegger Exp $
******************************************************************************

   Generic default library defines

   Copyright (C) 2000 Christoph Eggerg	[Christoph_Egger@t-online.de]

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

#ifndef _LIBGCP_DEFAULT_COLOR_H
#define _LIBGCP_DEFAULT_COLOR_H

#include <ggi/internal/gcp.h>
#include <ggi/internal/gcp_debug.h>
#include <ggi/internal/color.h>


/* Color palette manipulation
 */

/* RGBA */
gcpfunc_MapRGBAColor		GCP_color_MapRGBAColor;
gcpfunc_UnmapRGBAPixel		GCP_color_UnmapRGBAPixel;

gcpfunc_PackRGBAColors		GCP_color_PackRGBAColors;
gcpfunc_UnpackRGBAPixels	GCP_color_UnpackRGBAPixels;
gcpfunc_GetRGBAPalette		GCP_color_GetRGBAPalette;
gcpfunc_SetRGBAPalette		GCP_color_SetRGBAPalette;


/* YUV */
gcpfunc_MapYUVColor		GCP_color_MapYUVColor;
gcpfunc_UnmapYUVPixel		GCP_color_UnmapYUVPixel;

gcpfunc_PackYUVColors		GCP_color_PackYUVColors;
gcpfunc_UnpackYUVPixels		GCP_color_UnpackYUVPixels;

gcpfunc_GetYUVPalette		GCP_color_GetYUVPalette;
gcpfunc_SetYUVPalette		GCP_color_SetYUVPalette;


/* CMYK */
gcpfunc_MapCMYKColor		GCP_color_MapCMYKColor;
gcpfunc_UnmapCMYKPixel		GCP_color_UnmapCMYKPixel;

gcpfunc_PackCMYKColors		GCP_color_PackCMYKColors;
gcpfunc_UnpackCMYKPixels	GCP_color_UnpackCMYKPixels;

gcpfunc_GetCMYKPalette		GCP_color_GetCMYKPalette;
gcpfunc_SetCMYKPalette		GCP_color_SetCMYKPalette;


/* HSV */
gcpfunc_MapHSVColor		GCP_color_MapHSVColor;
gcpfunc_UnmapHSVPixel		GCP_color_UnmapHSVPixel;

gcpfunc_PackHSVColors		GCP_color_PackHSVColors;
gcpfunc_UnpackHSVPixels		GCP_color_UnpackHSVPixels;

gcpfunc_GetHSVPalette		GCP_color_GetHSVPalette;
gcpfunc_SetHSVPalette		GCP_color_SetHSVPalette;


/* Kodak PhotoCD */
gcpfunc_MapYCCColor		GCP_color_MapYCCColor;
gcpfunc_UnmapYCCPixel		GCP_color_UnmapYCCPixel;

gcpfunc_PackYCCColors		GCP_color_PackYCCColors;
gcpfunc_UnpackYCCPixels		GCP_color_UnpackYCCPixels;

gcpfunc_GetYCCPalette		GCP_color_GetYCCPalette;
gcpfunc_SetYCCPalette		GCP_color_SetYCCPalette;




/* Gamma map manipulation
 */

/* RGBA */
gcpfunc_GetRGBAGamma		GCP_color_GetRGBAGamma;
gcpfunc_SetRGBAGamma		GCP_color_SetRGBAGamma;

gcpfunc_GetRGBAGammaMap		GCP_color_GetRGBAGammaMap;
gcpfunc_SetRGBAGammaMap		GCP_color_SetRGBAGammaMap;


/* YUV */
gcpfunc_GetYUVGamma		GCP_color_GetYUVGamma;
gcpfunc_SetYUVGamma		GCP_color_SetYUVGamma;

gcpfunc_GetYUVGammaMap		GCP_color_GetYUVGammaMap;
gcpfunc_SetYUVGammaMap		GCP_color_SetYUVGammaMap;


/* CMYK */
gcpfunc_GetCMYKGamma		GCP_color_GetCMYKGamma;
gcpfunc_SetCMYKGamma		GCP_color_SetCMYKGamma;

gcpfunc_GetCMYKGammaMap		GCP_color_GetCMYKGammaMap;
gcpfunc_SetCMYKGammaMap		GCP_color_SetCMYKGammaMap;


/* HSV */
gcpfunc_GetHSVGamma		GCP_color_GetHSVGamma;
gcpfunc_SetHSVGamma		GCP_color_SetHSVGamma;

gcpfunc_GetHSVGammaMap		GCP_color_GetHSVGammaMap;
gcpfunc_SetHSVGammaMap		GCP_color_SetHSVGammaMap;


/* Kodak PhotoCD */
gcpfunc_GetYCCGamma		GCP_color_GetYCCGamma;
gcpfunc_SetYCCGamma		GCP_color_SetYCCGamma;

gcpfunc_GetYCCGammaMap		GCP_color_GetYCCGammaMap;
gcpfunc_SetYCCGammaMap		GCP_color_SetYCCGammaMap;




/* Blending manipulation
 */

/* Color blending */
gcpfunc_BlendColor		GCP_color_BlendColor;


/* Luminance manipulation
 */

gcpfunc_GetLuminance		GCP_color_GetLuminance;


/* Lightness manipulation
 */

gcpfunc_SetIntensity		GCP_color_SetIntensity;
gcpfunc_GetIntensity		GCP_color_GetIntensity;






#endif /* _LIBGCP_DEFAULT_COLOR_H */
