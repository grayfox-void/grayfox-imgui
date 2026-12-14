#ifndef __GF_IMGUI_UI_CACHE_INCLUDED_H__
#define __GF_IMGUI_UI_CACHE_INCLUDED_H__

#include "common/ui_common.h"
#include "constants/ui_types.h"

static inline __attribute__((always_inline)) void
gf_id_push(struct ui_context *ctx, const char *id)
{
	gf_id _id = gf_hash_str(id);
	struct ui_widget_status *_ws = &ctx->widget_stat;

	_ws->cache[_ws->reg_cnt++].id = _id;
}

static inline __attribute__((always_inline)) void
gf_id_pop(struct ui_context *ctx)
{
	struct ui_widget_status *_ws = &ctx->widget_stat;
	_ws->reg_cnt--;
}

#endif // __GF_IMGUI_UI_CACHE_INCLUDED_H__
