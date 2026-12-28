#ifndef __GF_IMGUI_UI_FRAME_INCLUDED_H__
#define __GF_IMGUI_UI_FRAME_INCLUDED_H__

#include "constants/ui_types.h"

#include <SDL3/SDL_timer.h>
#include <math.h>
#include <stdint.h>

// TODO move this to arch header
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || \
	defined(_M_IX86)
#ifdef _WIN32
#include <immintrin.h>
static inline void _pause(void)
{
	_mm_pause();
}
#else
static inline void _pause(void)
{
	__builtin_ia32_pause();
}
#endif
#elif defined(__aarch64__) || defined(__arm__)
static inline void _pause(void)
{
	__asm__ __volatile__("yield" ::: "memory");
}
#else
#include <sched.h>
static inline void _pause(void)
{
	sched_yield();
}
#endif

void gf_frame_init(struct ui_context *ctx);

static inline void gf_frame_begin(struct ui_context *ctx)
{
	struct ui_frame *frame = &ctx->frame;

	frame->begin_frame_time = SDL_GetPerformanceCounter();
	uint64_t delta_ticks = frame->begin_frame_time - frame->prev_frame_time;
	frame->prev_frame_time = frame->begin_frame_time;

	if (delta_ticks > frame->idle_threshold_ticks) {
		frame->delta_time = frame->nominal_dt;
	} else {
		frame->delta_time =
			(float)((double)delta_ticks * frame->inv_frequency);

		float safe_dt = fmaxf(frame->delta_time, 1e-6f);
		float instant_fps = 1.0f / safe_dt;
		frame->current_fps =
			(frame->current_fps * 0.9f) + (instant_fps * 0.1f);
	}
}

static inline void gf_frame_end(struct ui_context *ctx)
{
	struct ui_frame *frame = &ctx->frame;

	uint64_t now = SDL_GetPerformanceCounter();
	uint64_t target_time = frame->begin_frame_time + frame->ticks_per_frame;

	if (now < target_time) {
		uint64_t ticks_left = target_time - now;
		uint64_t delay_ms = (uint64_t)((double)ticks_left *
					       frame->inv_frequency_ms);

		if (delay_ms > 2)
			SDL_Delay((uint32_t)(delay_ms - 2));

		while (SDL_GetPerformanceCounter() < target_time)
			_pause();
	}

	frame->end_frame_time = SDL_GetPerformanceCounter();
	frame->current_frame++;
}

#endif // __GF_IMGUI_UI_FRAME_INCLUDED_H__
