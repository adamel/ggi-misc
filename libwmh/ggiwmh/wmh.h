#ifndef _GGI_WMH_H
#define _GGI_WMH_H

#include <ggi/ggi.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

int ggiWmhInit(void);
int ggiWmhExit(void);

int ggiWmhAttach(ggi_visual_t vis);
int ggiWmhDetach(ggi_visual_t vis);

/* Moving/Resizing the window
 */
int ggiWmhMove		(ggi_visual_t vis,int x,int y);
int ggiWmhResize	(ggi_visual_t vis,int x,int y);
int ggiWmhMaximize	(ggi_visual_t vis,int xperc,int yperc);

/* Set the window title
 */
int ggiWmhSetTitle	(ggi_visual_t vis, const char *title);

/* Move the window in the window stack
 */
enum ordercmd { ZO_TOP, ZO_ONE_UP, ZO_ONE_DOWN, ZO_BOTTOM };
int ggiWmhZOrder	(ggi_visual_t vis,enum ordercmd command);

/* Icon stuff.
 */
int ggiWmhIconify	(ggi_visual_t vis,int icon);
int ggiWmhMoveIcon	(ggi_visual_t vis,int x,int y);
int ggiWmhSetIconTitle	(ggi_visual_t vis, const char *title);
/* Icon Pixmaps and flags ? */

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif /* _GGI_WMH_H */
