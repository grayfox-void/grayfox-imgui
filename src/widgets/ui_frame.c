#include "widgets/ui_frame.h"

#include "constants/ui_constants.h"
#include "constants/ui_types.h"

void gf_frame_init(struct ui_context *ctx)
{
	struct ui_frame *frame = &ctx->frame;

	frame->frequency = SDL_GetPerformanceFrequency();
	frame->inv_frequency = (double)1.0 / (double)frame->frequency;
	frame->inv_frequency_ms = (double)1000.0 / (double)frame->frequency;

	frame->target_fps = UI_TARGET_FPS;
	frame->nominal_dt = 1.0f / frame->target_fps;

	frame->ticks_per_frame = (uint64_t)((double)frame->frequency /
					    (double)frame->target_fps);

	frame->idle_threshold_ticks = frame->frequency / 10;

	frame->current_frame = 0;
	frame->current_fps = frame->target_fps;
	frame->delta_time = frame->nominal_dt;
	frame->prev_frame_time =
		SDL_GetPerformanceCounter() - frame->ticks_per_frame;
}
