#ifndef __GF_IMGUI_UI_MAIN_INCLUDED_H__
#define __GF_IMGUI_UI_MAIN_INCLUDED_H__

#include "constants/ui_types.h"
#include "layout/ui_layout.h"

void gf_init_imgui(struct ui_context *ctx, int viewport_w, int viewport_h);

static inline void gf_ui_begin(struct ui_context *ctx, float screen_w,
			       float screen_h)
{
	struct ui_layout *layout = &ctx->layout;
	gf_layout_reset(layout, screen_w, screen_h);
}

static inline void gf_ui_end(struct ui_context *ctx)
{
	ctx->input.mouse_click = 0;
}

#endif // __GF_IMGUI_UI_MAIN_INCLUDED_H__
