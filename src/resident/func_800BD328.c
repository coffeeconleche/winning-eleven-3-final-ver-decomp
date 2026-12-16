#include "common.h"

typedef struct {
    u32 voices, mask;
    s16 left, right, left_mode, right_mode;
    u16 current_left, current_right, pitch, note, sample_note, pad1a;
    u32 address, loop_address;
    s32 attack_mode, sustain_mode, release_mode;
    u16 attack, decay, sustain, release, level, adsr1, adsr2;
} VoiceRequest;

extern void func_800C44A8(VoiceRequest *);
extern void func_800BFD18(u32);
extern s8 D_800FB578;
extern u32 D_800D4F0C;
extern u16 D_8010A3E2;
extern u8 D_800E78DA[], D_800E78DE[], D_800E78E8[];
extern u8 D_800E78EA[], D_800E78EC[], D_800E78EE[];

/* The native shift masks its count to five bits. */
#if defined(__mips__)
#define CHANNEL_BIT(bit, one, index) \
    __asm__ volatile("sllv %0,%1,%2" : "=r"(bit) : "r"(one), "r"(index))
#else
#define CHANNEL_BIT(bit, one, index) \
    ((bit) = (one) << ((u32)(index) & 31U))
#endif

#define FIELD(sym, offset) (*(u16 *)((sym) + (offset)))

void func_800BD328(void)
{
    VoiceRequest request;
    u32 channel;
    s32 limit = D_800FB578;
    u32 mask = 0x60093;

    /* Initialize the fields selected by the voice update mask. */
    channel = 0;
    request.mask = mask;
    request.pitch = 0x1000;
    request.address = 0x1000;
    request.adsr1 = 0x80FF;
    request.left = 0;
    request.right = 0;
    request.adsr2 = 0x4000;

    if (limit <= 0)
        return;
    {
        u32 one = 1;
        u32 start = 0x18;
        u32 maximum = 0xFF;
        u32 next;
        do {
            s32 index = (s16)channel;
            u32 bit;
            u32 disabled = D_800D4F0C;

            CHANNEL_BIT(bit, one, index);

            if (!(disabled & bit)) {
                s32 offset = index * 54;
                FIELD(D_800E78DA, offset) = start;
                FIELD(D_800E78DE, offset) = 0;
                FIELD(D_800E78E8, offset) = maximum;
                FIELD(D_800E78EA, offset) = 0;
                FIELD(D_800E78EC, offset) = 0;
                FIELD(D_800E78EE, offset) = maximum;
                request.voices = bit;
                func_800C44A8(&request);
                D_8010A3E2 = channel;
                func_800BFD18(1);
            }
            next = channel + 1;
            channel = next;
            /* Keep the next loop index separate from the limit test. */
            __asm__("" : "=r"(channel) : "0"(channel));
        } while ((s16)next < D_800FB578);
    }
}
