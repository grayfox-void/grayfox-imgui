#include "core/ui_cache.h"

#include "constants/ui_constants.h"
#include "constants/ui_types.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

struct ui_slot *_gf_get_state(struct ui_slot *table, gf_id id,
			      uint32_t current_frame)
{
	assert(table != NULL);

	uint32_t mask = GF_STATE_CAP - 1;
	uint32_t idx = (uint32_t)(id & mask);
	struct ui_slot *oldest = NULL;

	for (uint32_t i = 0; i < GF_STATE_CAP; i++) {
		struct ui_slot *slot = &table[(idx + i) & mask];

		if (slot->id == id) {
			slot->last_frame = current_frame;
			return slot;
		}

		if (slot->id == 0) {
			*slot = (struct ui_slot){ .id = id,
						  .last_frame = current_frame };
			return slot;
		}

		if (!oldest || slot->last_frame < oldest->last_frame) {
			oldest = slot;
		}
	}

	*oldest = (struct ui_slot){ .id = id, .last_frame = current_frame };
	return oldest;
}

struct ui_slot *_gf_find_state(struct ui_slot *table, gf_id id)
{
	assert(table != NULL);

	uint32_t mask = GF_STATE_CAP - 1;
	uint32_t idx = (uint32_t)(id & mask);

	for (uint32_t i = 0; i < GF_STATE_CAP; i++) {
		struct ui_slot *slot = &table[(idx + i) & mask];

		if (slot->id == id)
			return slot;
	}

	return NULL;
}
