#include "common.h"

/* Guest layout of the SPU voice request used by the resident callers. */
typedef struct {
    u32 voices, mask;
    s16 left, right, left_mode, right_mode;
    u16 current_left, current_right, pitch, note, sample_note, pad1a;
    u32 address, loop_address;
    s32 attack_mode, sustain_mode, release_mode;
    u16 attack, decay, sustain, release, level, adsr1, adsr2;
} VoiceRequest;

extern u16 D_800D5148[];
extern volatile u16 *D_800D558C;
extern u16 func_800C4B34(u16, u16, u16, u16);
extern u32 func_800C1C88(s32, u32);

void func_800C44A8(VoiceRequest *argument)
{
    register VoiceRequest *request asm("$16") = argument;
    struct {
        s32 count;
        volatile s32 value;
    } delay;
    s32 voice, pos;
    u32 mask, all;
    u32 value;
    u16 adsr;
    u16 left_mode, right_mode, left_value, right_value;

    /* Keep the request live in s0 across the voice update calls. */
    asm("" : "+r"(request));
    voice = 0;
    mask = request->mask;
    all = mask == 0;
    for (; voice < 24; voice++) {
        if ((request->voices & (1U << voice)) == 0) continue;
        pos = voice * 8;
        if (all || (mask & 0x10)) D_800D558C[pos + 2] = request->pitch;
        if (all || (mask & 0x40)) D_800D5148[voice] = request->sample_note;
        if (all || (mask & 0x20)) {
            u16 sample = D_800D5148[voice], note = request->note;
            D_800D558C[pos + 2] = func_800C4B34(sample >> 8, sample & 255, note >> 8, note & 255);
        }
        if (all || (mask & 1)) {
            left_value = request->left & 0x7fff;
            left_mode = 0;
            if (all || (mask & 4)) {
                switch ((s16)request->left_mode) {
                case 1: left_mode = 0x8000; break;
                case 2: left_mode = 0x9000; break;
                case 3: left_mode = 0xa000; break;
                case 4: left_mode = 0xb000; break;
                case 5: left_mode = 0xc000; break;
                case 6: left_mode = 0xd000; break;
                case 7: left_mode = 0xe000; break;
                }
            }
            if (left_mode) {
                if (request->left >= 128) left_value = 127;
                else if (request->left < 0) left_value = 0;
            }
            D_800D558C[pos] = left_value | left_mode;
        }
        if (all || (mask & 2)) {
            right_value = request->right & 0x7fff;
            right_mode = 0;
            if (all || (mask & 8)) {
                switch ((s16)request->right_mode) {
                case 1: right_mode = 0x8000; break;
                case 2: right_mode = 0x9000; break;
                case 3: right_mode = 0xa000; break;
                case 4: right_mode = 0xb000; break;
                case 5: right_mode = 0xc000; break;
                case 6: right_mode = 0xd000; break;
                case 7: right_mode = 0xe000; break;
                }
            }
            if (right_mode) {
                if (request->right >= 128) right_value = 127;
                else if (request->right < 0) right_value = 0;
            }
            D_800D558C[pos + 1] = right_value | right_mode;
        }
        if (all || (mask & 0x80)) func_800C1C88(pos | 3, request->address);
        if (all || (mask & 0x10000)) func_800C1C88(pos | 7, request->loop_address);
        if (all || (mask & 0x20000)) D_800D558C[pos + 4] = request->adsr1;
        if (all || (mask & 0x40000)) D_800D558C[pos + 5] = request->adsr2;
        if (all || (mask & 0x800)) {
            u32 mode;
            value = request->attack;
            if (value >= 128) value = 127;
            mode = 0;
            if (all || (mask & 0x100)) {
                if (request->attack_mode == 5) mode = 0x80;
            }
            adsr = D_800D558C[pos + 4];
            adsr &= 0xff;
            adsr |= (value | mode) << 8;
            D_800D558C[pos + 4] = adsr;
        }
        if (all || (mask & 0x1000)) {
            value = request->decay;
            if (value >= 16) value = 15;
            adsr = D_800D558C[pos + 4];
            D_800D558C[pos + 4] = (adsr & 0xff0f) | (value << 4);
        }
        if (all || (mask & 0x2000)) {
            u32 mode;
            value = request->sustain;
            if (value >= 128) value = 127;
            mode = 0x100;
            if (all || (mask & 0x200)) {
                switch (request->sustain_mode) {
                case 1: mode = 0; break;
                case 5: mode = 0x200; break;
                case 7: mode = 0x300; break;
                }
            }
            adsr = D_800D558C[pos + 5];
            adsr &= 0x3f;
            adsr |= (value | mode) << 6;
            D_800D558C[pos + 5] = adsr;
        }
        if (all || (mask & 0x4000)) {
            u32 mode;
            value = request->release;
            if (value >= 32) value = 31;
            mode = 0;
            if (all || (mask & 0x400)) {
                switch (request->release_mode) {
                case 3: break;
                case 7: mode = 0x20; break;
                }
            }
            adsr = D_800D558C[pos + 5];
            D_800D558C[pos + 5] = (adsr & 0xffc0) | (value | mode);
        }
        if (all || (mask & 0x8000)) {
            value = request->level;
            if (value >= 16) value = 15;
            adsr = D_800D558C[pos + 4];
            D_800D558C[pos + 4] = (adsr & 0xfff0) | value;
        }
    }
    /* The original delay loop stores its counter and accumulator on the stack.
     * The counter initialization can occupy the jump delay slot. */
    delay.value = 1;
    for (delay.count = 0; *(volatile s32 *)&delay.count < 2; ++*(volatile s32 *)&delay.count)
        delay.value *= 13;
}
