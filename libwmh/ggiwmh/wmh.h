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

int ggiWmhMove  (ggi_visual_t vis,int x,int y);
int ggiWmhResize(ggi_visual_t vis,int x,int y);
int ggiWmhSetTitle (ggi_visual_t vis, const char *title);

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif /* _GGI_WMH_H */
