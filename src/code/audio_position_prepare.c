#include "types.h"

extern s32 D_80073508;
extern s32 D_80085108;
extern s32 D_8008B8CC;
extern s8 D_80087B10[];
extern void audio_channel_process(s32 index, s32 left, s32 right);

void audio_position_prepare(s32 index, s16 value, s32 scale)
{
    s32 base = D_80073508;

    if (base != 0) {
        s32 signed_value = value;
        u32 raw = (u32)base * 10 + (u32)signed_value * 3 + 60;
        s16 left;
        s16 right = raw;
        s32 step = (s16)raw;

        D_80085108 = index;
        D_8008B8CC = signed_value;
        if (step < 0) {
            step += 15;
        }
        step >>= 4;
        if ((s16)scale < 16) {
            left = right;
            right = step * scale;
        } else {
            left = step * (32 - scale);
        }
        if (D_80087B10[index] < 0) {
            audio_channel_process(index, left, right);
        }
    }
}
