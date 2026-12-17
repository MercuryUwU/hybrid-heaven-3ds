// Hybrid Heaven host functions the generated code may call on the 3DS.
#include <chrono>
#include <cmath>
#include <cstdio>

#include "recomp.h"
#include "librecomp/helpers.hpp"
#include "librecomp/overlays.hpp"
#include "ultramodern/ultramodern.hpp"

extern "C" void recomp_update_inputs(uint8_t*, recomp_context*) {}

extern "C" void sqrtf_recomp(uint8_t*, recomp_context* ctx) {
    ctx->f0.fl = sqrtf(ctx->f12.fl);
}

extern "C" void __ll_rshift_recomp(uint8_t*, recomp_context* ctx) {
    int64_t a = ((int64_t)(uint32_t)ctx->r4 << 32) | (uint32_t)ctx->r5;
    int64_t b = ((int64_t)(uint32_t)ctx->r6 << 32) | (uint32_t)ctx->r7;
    int64_t ret = a >> b;
    ctx->r2 = (int32_t)(ret >> 32);
    ctx->r3 = (int32_t)(ret >> 0);
}

extern "C" void recomp_puts(uint8_t* rdram, recomp_context* ctx) {
    PTR(char) cur_str = _arg<0, PTR(char)>(rdram, ctx);
    u32 length = _arg<1, u32>(rdram, ctx);
    for (u32 i = 0; i < length; i++) fputc(MEM_B(i, (gpr)cur_str), stderr);
}

extern "C" void recomp_exit(uint8_t*, recomp_context*) { ultramodern::quit(); }

extern "C" void recomp_get_gyro_deltas(uint8_t* rdram, recomp_context* ctx) {
    *_arg<0, float*>(rdram, ctx) = 0.0f; *_arg<1, float*>(rdram, ctx) = 0.0f;
}
extern "C" void recomp_get_mouse_deltas(uint8_t* rdram, recomp_context* ctx) {
    *_arg<0, float*>(rdram, ctx) = 0.0f; *_arg<1, float*>(rdram, ctx) = 0.0f;
}
extern "C" void recomp_powf(uint8_t* rdram, recomp_context* ctx) {
    float a = _arg<0, float>(rdram, ctx);
    float b = ctx->f14.fl;
    _return(ctx, std::pow(a, b));
}
extern "C" void recomp_get_target_framerate(uint8_t* rdram, recomp_context* ctx) {
    int frame_divisor = _arg<0, u32>(rdram, ctx);
    _return(ctx, 60 / (frame_divisor ? frame_divisor : 1));
}
extern "C" void recomp_get_window_resolution(uint8_t* rdram, recomp_context* ctx) {
    gpr width_out = _arg<0, PTR(u32)>(rdram, ctx);
    gpr height_out = _arg<1, PTR(u32)>(rdram, ctx);
    MEM_W(0, width_out) = 400u;
    MEM_W(0, height_out) = 240u;
}
// The 4:3 picture: the matrix patch keeps the game's own aspect ratio.
extern "C" void recomp_get_target_aspect_ratio(uint8_t* rdram, recomp_context* ctx) {
    _return(ctx, _arg<0, float>(rdram, ctx));
}
extern "C" void recomp_get_targeting_mode(uint8_t*, recomp_context* ctx) { _return(ctx, 0); }
extern "C" void recomp_get_bgm_volume(uint8_t*, recomp_context* ctx) { _return(ctx, 1.0f); }
extern "C" void recomp_get_sfx_volume(uint8_t*, recomp_context* ctx) { _return(ctx, 1.0f); }
extern "C" void recomp_get_voice_volume(uint8_t*, recomp_context* ctx) { _return(ctx, 1.0f); }
extern "C" void recomp_get_low_health_beeps_enabled(uint8_t*, recomp_context* ctx) { _return(ctx, (u32)1); }
extern "C" void recomp_time_us(uint8_t*, recomp_context* ctx) {
    _return(ctx, static_cast<u32>(std::chrono::duration_cast<std::chrono::microseconds>(ultramodern::time_since_start()).count()));
}
extern "C" void recomp_get_film_grain_enabled(uint8_t*, recomp_context* ctx) { _return(ctx, (s32)0); }
extern "C" void recomp_load_overlays(uint8_t* rdram, recomp_context* ctx) {
    u32 rom = _arg<0, u32>(rdram, ctx);
    PTR(void) ram = _arg<1, PTR(void)>(rdram, ctx);
    u32 size = _arg<2, u32>(rdram, ctx);
    load_overlays(rom, ram, size);
}
extern "C" void recomp_high_precision_fb_enabled(uint8_t*, recomp_context* ctx) { _return(ctx, (s32)0); }
extern "C" void recomp_get_resolution_scale(uint8_t*, recomp_context* ctx) { _return(ctx, 1.0f); }
extern "C" void recomp_get_inverted_axes(uint8_t* rdram, recomp_context* ctx) {
    *_arg<0, s32*>(rdram, ctx) = 0; *_arg<1, s32*>(rdram, ctx) = 0;
}
extern "C" void recomp_get_radio_comm_box_mode(uint8_t*, recomp_context* ctx) { _return<s32>(ctx, 0); }
extern "C" void recomp_get_analog_inverted_axes(uint8_t* rdram, recomp_context* ctx) {
    *_arg<0, s32*>(rdram, ctx) = 0; *_arg<1, s32*>(rdram, ctx) = 0;
}
extern "C" void recomp_get_invert_y_axis_mode(uint8_t*, recomp_context* ctx) { _return<s32>(ctx, 0); }
extern "C" void recomp_get_camera_inputs(uint8_t* rdram, recomp_context* ctx) {
    *_arg<0, float*>(rdram, ctx) = 0.0f; *_arg<1, float*>(rdram, ctx) = 0.0f;
}
extern "C" void recomp_set_right_analog_suppressed(uint8_t*, recomp_context*) {}
extern "C" void rmonPrintf_recomp(uint8_t*, recomp_context*) {}
extern "C" void bzero_recomp(uint8_t* rdram, recomp_context* ctx) {
    gpr ptr = _arg<0, PTR(void)>(rdram, ctx);
    u32 size = _arg<1, u32>(rdram, ctx);
    for (u32 i = 0; i < size; i++) MEM_B(i, ptr) = 0;
}
extern "C" void recomp_get_pending_warp(uint8_t*, recomp_context* ctx) { _return(ctx, (u32)0xFFFF); }
extern "C" void recomp_get_pending_set_time(uint8_t*, recomp_context* ctx) { _return(ctx, (u32)0xFFFF); }
