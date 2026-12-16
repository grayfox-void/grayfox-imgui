#ifndef __GF_IMGUI_UI_CACHE_INCLUDED_H__
#define __GF_IMGUI_UI_CACHE_INCLUDED_H__

#include "constants/ui_types.h"
#include "core/ui_hash.h"

#include <stdint.h>

static inline __attribute__((always_inline)) void
_gf_id_push(struct ui_context *ctx, const char *id)
{
	gf_id _id = _gf_hash_str(id);
	struct ui_cache *_c = &ctx->cache;

	_c->table[_c->reg_cnt++].id = _id;
}

static inline __attribute__((always_inline)) void
_gf_id_pop(struct ui_context *ctx)
{
	struct ui_cache *_c = &ctx->cache;
	_c->reg_cnt--;
}

struct ui_slot *_gf_get_state(struct ui_slot *table, gf_id id,
			      uint32_t current_frame) __attribute__((nonnull));

struct ui_slot *_gf_find_state(struct ui_slot *table, gf_id id)
	__attribute__((nonnull));

#endif // __GF_IMGUI_UI_CACHE_INCLUDED_H__
