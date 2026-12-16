#include "types.h"

typedef struct {
    u32 voices, mask;
    s16 left, right, left_mode, right_mode;
    u16 current_left, current_right, pitch, note, sample_note, pad1a;
    u32 address, loop_address;
    s32 attack_mode, sustain_mode, release_mode;
    u16 attack, decay, sustain, release, level, adsr1, adsr2;
} VoiceRequest;

typedef struct {
    u32 a, b;
    u16 c, d;
} VoiceState;

extern void func_800C3F88(s32);
extern void func_800C1EA8(s32, void *);
extern void func_800C44A8(VoiceRequest *);
extern void func_800BFD18(s32);
extern void func_800BE4A8(void);
extern u8 D_800E7220[];
extern u16 D_800EF980, D_8010A418[], D_8010CDD8;
extern u8 D_800E81E0[], D_8010A3F0[];
extern s8 D_800FB578;
extern u16 D_800E78DA[], D_800E78D8[], D_800E78DC[], D_800E78DE[];
extern u16 D_800E78E8[], D_800E78EA[], D_800E78EC[], D_800E78EE[];
extern u16 D_800E78E0[], D_800E78E4[], D_800E78F6[], D_800E78F8[];
extern u16 D_800E78FA[], D_800E78FC[], D_800E7902[], D_800E7904[];
extern u16 D_800E7906[], D_800E7908[], D_800E790A[], D_800E78FE[];
extern u8 D_800E78F5[], D_800E78E2[];
extern u16 D_8010A3E2;
extern VoiceState D_800E81B8;
extern u16 D_800E75F8, D_800E75FA, D_8010CE6C, D_800E75FC;
extern u16 D_800E75FE, D_800E7600, D_800E764C, D_800F0F70, D_800F106C;
extern u8 D_8010A5A0;

void func_800BE938(s32 raw_count)
{
    u16 i;
    VoiceRequest req;
    s32 count;

    func_800C3F88(0);
    D_800EF980 = 0;
    func_800C1EA8(32, D_800E7220);
    for (i = 0; i < 192; i++)
        D_8010A418[i] = 0;
    for (i = 0; i < 24; i++)
        D_800E81E0[i] = 0;
    D_8010CDD8 = 0;
    for (i = 0; i < 16; i++)
        D_8010A3F0[i] = 0;
    count = (s8)raw_count;
    {
        u32 mask;

        if ((u32)count >= 24) {
            register u32 pre __asm__("$2") = 0x60000;

            /* This is the upper part of the request mask used below. */
            __asm__("" : : "r"(pre));
            D_800FB578 = 24;
            mask = pre | 0x93;
        } else {
            D_800FB578 = count;
            mask = 0x60093;
        }
        req.mask = mask;
    }
    i = 0;
    req.pitch = 0x1000;
    req.address = 0x1000;
    req.adsr1 = 0x80ff;
    req.left = 0;
    req.right = 0;
    req.adsr2 = 0x4000;
    if (D_800FB578 > 0) {
        s32 default_count = 24;
        s32 max_value = 255;
        s32 empty = -1;
        s32 center = 64;
        s32 one = 1;

        do {
            u32 index = i;
            u32 offset = index * 54;
            u32 bits;

            /* The count expression equals index & 31 for every unsigned word.
             * It keeps the shift defined while matching the native variable shift. */
            bits = (u32)one << (((index | 32u) ^ 32u) & 63u);
            (*(u16 *)((u8 *)D_800E78DA + offset)) = default_count;
            (*(u16 *)((u8 *)D_800E78D8 + offset)) = max_value;
            (*(u8 *)(D_800E78F5 + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78DC + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78DE + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78E8 + offset)) = empty;
            (*(u16 *)((u8 *)D_800E78EA + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78EC + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78EE + offset)) = max_value;
            (*(u16 *)((u8 *)D_800E78E0 + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78E4 + offset)) = 0;
            (*(u8 *)(D_800E78E2 + offset)) = center;
            (*(u16 *)((u8 *)D_800E78F6 + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78F8 + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78FA + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78FC + offset)) = 0;
            (*(u16 *)((u8 *)D_800E7902 + offset)) = 0;
            (*(u16 *)((u8 *)D_800E7904 + offset)) = 0;
            (*(u16 *)((u8 *)D_800E7906 + offset)) = 0;
            (*(u16 *)((u8 *)D_800E7908 + offset)) = 0;
            (*(u16 *)((u8 *)D_800E790A + offset)) = 0;
            (*(u16 *)((u8 *)D_800E78FE + offset)) = 0;
            req.voices = bits;
            func_800C44A8(&req);
            D_8010A3E2 = i;
            func_800BFD18(1);
            i++;
        } while (i < D_800FB578);
    }
    {
        VoiceState *state = &D_800E81B8;

        /* Capture the actual state pointer for these ordered stores. */
        __asm__("" : "=r"(state) : "0"(state));
        state->a = 0;
        state->c = 0x3fff;
        state->d = 0x3fff;
        state->b = 0;
    }
    {
        u32 value = 128;

        D_800E75F8 = 0;
        D_800E75FA = 0;
        D_8010CE6C = 0;
        D_800E75FC = 0;
        D_800E75FE = 0;
        D_800E7600 = 0;
        D_800E764C = 0;
        D_8010A5A0 = 0;
        D_800F0F70 = 0;
        D_800F106C = value;
        func_800BE4A8();
    }
}
