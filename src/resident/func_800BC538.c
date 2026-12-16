#include "common.h"

extern u16 D_800D4F18[8];
extern u16 D_800D4F28[16];
extern s32 D_8010C540[32 * 16];
extern s32 D_8010C1BC;
extern s32 D_800FF72C;
extern s32 D_800F1014;
extern void func_800BE938(s32 voices);

void func_800BC538(void)
{
    volatile u16 *hardware = (volatile u16 *)0x1F801C00;
    u16 *defaults;
    s32 voice;
    s32 word;
    s32 *block;
    u32 entry;
    register u16 *preset __asm__("$7");

    /* Load eight SPU halfwords for each of the 24 voices. */
    voice = 0;
    preset = D_800D4F18;
    do {
        word = 0;
        defaults = preset;
        do {
            *hardware++ = *defaults++;
            word++;
        } while (word < 8);
        voice++;
    } while (voice < 24);

    /* The next 16 halfwords initialize the common SPU registers. */
    hardware = (volatile u16 *)0x1F801D80;
    voice = 0;
    defaults = D_800D4F28;
    do {
        *hardware++ = *defaults++;
        voice++;
    } while (voice < 16);
    func_800BE938(24);

    /* Clear the 16 words in each software slot from highest to lowest. */
    word = 0;
    block = D_8010C540;
    do {
        voice = 15;
        entry = (u32)(block + 15);
        do {
            *(s32 *)entry = 0;
            entry -= 4;
            voice--;
        } while (voice >= 0);
        word++;
        block += 16;
    } while (word < 32);
    D_8010C1BC = 60;
    D_800FF72C = 0;
    D_800F1014 = 0;
}
