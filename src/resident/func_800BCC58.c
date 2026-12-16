#include "common.h"

typedef struct {
    u32 mask;
    u32 preserved0[3];
    s16 cdLeft, cdRight;
    u32 preserved1[2];
    s16 externalLeft, externalRight;
    u32 preserved2;
} SoundAttribute;
extern void func_800C3FC8(SoundAttribute *);

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define VOLUME(value) ((u32)(s32)(s16)(value) * 258U)

void func_800BCC58(u32 bank, u32 left, u32 right)
{
    /* The record layout leaves fields untouched unless selected by the mask. */
    SoundAttribute record;
    register u32 originalBank __asm__("$9");
    register u32 firstBank __asm__("$4") = bank;
    register u32 levelLeft __asm__("$7") = left;
    register u32 levelRight __asm__("$8");
    register u32 shifted __asm__("$2");
    register s32 signedLevel __asm__("$3");

    /* Pin the incoming copies before testing the low bank byte. */
    KEEP(levelLeft);
    originalBank = bank;
    firstBank <<= 24;
    levelRight = right;
    if (firstBank != 0)
        goto bankOne;
    {
        record.mask = 0xC0;
        shifted = left << 16;
        KEEP(shifted);
        if (((s32)shifted >> 16) >= 0x80)
            levelLeft = 0x7F;
        shifted = right << 16;
        KEEP(shifted);
        if (((s32)shifted >> 16) >= 0x80)
            levelRight = 0x7F;
        record.cdLeft = VOLUME(levelLeft);
        record.cdRight = VOLUME(levelRight);
    }
bankOne:
    KEEP(originalBank);
    shifted = originalBank << 24;
    KEEP(shifted);
    if (((s32)shifted >> 24) == 1) {
        record.mask = 0xC00;
        shifted = levelLeft << 16;
        KEEP(shifted);
        if (((s32)shifted >> 16) >= 0x80)
            levelLeft = 0x7F;
        shifted = levelRight << 16;
        KEEP(shifted);
        if (((s32)shifted >> 16) >= 0x80)
            levelRight = 0x7F;
        signedLevel = (u32)levelLeft << 16;
        KEEP(signedLevel);
        record.externalLeft = VOLUME((s32)signedLevel >> 16);
        signedLevel = (u32)levelRight << 16;
        KEEP(signedLevel);
        record.externalRight = VOLUME((s32)signedLevel >> 16);
    }
    /* Unsupported bank values also reach the call with the record untouched. */
    func_800C3FC8(&record);
}
