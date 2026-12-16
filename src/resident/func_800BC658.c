#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#define MEM() __asm__ __volatile__("" : : : "memory")

typedef struct {
    u32 mask;
    u32 untouched[4];
    s32 cdReverb;
    s32 cdMix;
    u32 untouched2;
    s32 externalReverb;
    s32 externalMix;
} SoundAttribute;

extern void func_800C3FC8(SoundAttribute *record);

void func_800BC658(u32 bank, u32 channel, u32 value)
{
    register u32 rawBank __asm__("$7") = bank;
    register u32 rawChannel __asm__("$9") = channel;
    register u32 rawValue __asm__("$8") = value;
    SoundAttribute record;
    register u32 firstBank __asm__("$4") = bank;
    register s32 side __asm__("$3");
    register u32 shiftBank __asm__("$2");
    register s32 secondBank __asm__("$4");

    /* Keep the original argument copies live at the first low-byte test. */
    KEEP(rawBank);
    __asm__("" : "=r"(firstBank) : "0"(firstBank), "r"(rawChannel));
    firstBank <<= 24;
    if (!firstBank) {
        {
            register u32 shiftChannel __asm__("$2") = channel << 24;
            KEEP(shiftChannel);
            side = (s32)shiftChannel >> 24;
        }
        if (side == 0) {
            record.mask = 0x200;
            record.cdMix = (s8)value;
        }
        {
            register s32 one __asm__("$2") = 1;
            if (side != one) {
                shiftBank = rawBank << 24;
                goto second;
            }
        }
        record.mask = 0x100;
        record.cdReverb = (s8)value;
    }
    shiftBank = rawBank << 24;
second:
    KEEP(shiftBank);
    secondBank = (s32)shiftBank >> 24;
    if (secondBank == 1) {
        {
            register u32 shiftChannel __asm__("$2") = rawChannel << 24;
            KEEP(shiftChannel);
            side = (s32)shiftChannel >> 24;
        }
        if (side == 0) {
            record.mask = 0x2000;
            record.externalMix = (s8)rawValue;
        }
        if (side == secondBank) {
            record.mask = 0x1000;
            MEM();
            {
                register s32 narrowed __asm__("$2") = (s8)rawValue;
                KEEP(narrowed);
                record.externalReverb = narrowed;
            }
        }
    }
    /* The mask selects the one field initialized on a supported selector pair. */
    func_800C3FC8(&record);
}
