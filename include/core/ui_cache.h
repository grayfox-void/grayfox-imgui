#ifndef __GF_IMGUI_UI_CACHE_INCLUDED_H__
#define __GF_IMGUI_UI_CACHE_INCLUDED_H__

#include "constants/ui_types.h"

#include <stdint.h>

struct ui_slot *_gf_get_state(struct ui_slot *table, gf_id id,
			      uint32_t current_frame) __attribute__((nonnull));

struct ui_slot *_gf_find_state(struct ui_slot *table, gf_id id)
	__attribute__((nonnull));

#endif // __GF_IMGUI_UI_CACHE_INCLUDED_H__
