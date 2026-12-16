#include "common.h"

/* Native partial record/scratch views; no backing storage is introduced. */
extern s32 func_8001E6B8(s32);
extern s32 func_8005A76C(s32, s32, s32);
extern u8 D_800FF748[];
extern u8 D_8010C328[];
extern u16 D_1F8000F8;
#define U16(p,o) (*(u16 *)((p)+(o)))
#define S16(p,o) (*(s16 *)((p)+(o)))
#define U32(p,o) (*(u32 *)((p)+(o)))
#define PTR(p,o) (*(u8 **)((p)+(o)))

void func_800691A8(u8 *record)
{
    /* Every nonzero side byte selects -1, not merely side==1. */
    s16 sign = -1;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *players = D_800FF748;
    u8 *other;
    s32 absolute;
    register s32 x __asm__("$3");
    s32 z;
    s32 zSign;
    u32 formation;
    u32 position;
    u32 team;
    register s32 returned __asm__("$2");
    u8 owner;
    u32 delta;
    register s32 signedDirection __asm__("$2");
    if (record[0x399] == 0) sign = 1;
    switch ((s32)scratch[record[0x398]+0x2FF]) {
    case 2:
        switch ((s32)scratch[0x30B]) {
        case 0: case 1: case 2: case 3:
            signedDirection = sign;
            delta = (u32)(signedDirection*3);
            returned = D_1F8000F8;
            delta <<= 9;
            goto add;
        case 4: case 5:
            signedDirection = sign;
            delta = (u32)(signedDirection*7);
            goto scale;
        }
        break;
    case 0: case 1:
        switch ((s32)scratch[0x30B]) {
        case 0: case 1: case 2: case 3:
            signedDirection = sign;
            delta = (u32)(signedDirection*2);
            goto addsign;
        case 4: case 5:
            signedDirection = sign;
            delta = (u32)(signedDirection*4);
addsign:
            delta += (u32)signedDirection;
scale:
            returned = D_1F8000F8;
            delta <<= 8;
add:
            D_1F8000F8 = (u32)returned + delta;
            break;
        }
        break;
    }
    switch (scratch[0x30B] & 255) {
    case 0: case 1:
        U16(record,0x3DE) = 0;
        U16(record,0x3DC) = 0;
        break;
    case 2: case 3:
        if (!(record[0x3DA] & 3)) {
            /* Defined low-word shifts/products retain the native bit patterns. */
            U16(record,0x3DC) = (u32)func_8001E6B8(4) * (u32)((s32)((u32)(s32)sign<<16)>>8);
            U16(record,0x3DE) = ((u32)func_8001E6B8(7) << 8) - 0x300U;
        }
        if ((scratch[0x2E1] & 255) != 5) {
            position = record[0x392]*12;
            team = record[0x398]*264;
            formation = U32(D_8010C328,position + team);
            if (func_8001E6B8(20 - (s32)((formation & 15)*2)) == 0) {
                U16(record,0x3DC) = U32(scratch,((record[0x399]^1)*4)+0x314)
                    - U16(record,2) + (u32)((s32)sign*1024);
            }
        }
        U16(scratch,0xF8) += U16(record,0x3DC);
        U16(scratch,0xFC) += U16(record,0x3DE);
        break;
    case 4:
        U16(scratch,0xFC) = S16(scratch,0xFC) / 2;
        if (!((record[0x3DA] % 3) & 255)) {
            U16(record,0x3DC) = (u32)func_8001E6B8(5) * (u32)((s32)((u32)(s32)sign<<16)>>8);
            U16(record,0x3DE) = ((u32)func_8001E6B8(9) << 8) - 0x400U;
        }
        U16(scratch,0xF8) += U16(record,0x3DC);
        U16(scratch,0xFC) += U16(record,0x3DE);
        returned = func_8005A76C(S16(scratch,0xF8),S16(PTR(scratch,0x2F4),2)+0x800,4);
        U16(scratch,0xF8) = returned;
        __asm__("" : "=r"(returned) : "0"(returned)); /* aid_return */
        x = (s16)returned;
        absolute = x;
        if (x < 0) absolute = -absolute;
        if (absolute >= 0x2E09) {
            S16(scratch,0xF8) = x < 0 ? -0x2E08 : 0x2E08;
        }
        returned = U16(scratch,0xF8);
        __asm__("" : : "r"(returned)); /* aid_reload */
        x = (s16)returned;
        goto minimum;
    case 5:
        U16(scratch,0xF8) = func_8005A76C(S16(scratch,0xF8),S16(PTR(scratch,0x2F4),2),3);
        owner = scratch[0x2A9];
        if ((owner & 255) != 0) {
            other = players + ((((u32)(owner & 255)) % 24) & 255)*1000;
            if ((u32)(other[0x391]-1) < 2U) {
                zSign = 1;
                if (S16(scratch,0xFC) < 0) zSign = -1;
                if (S16(other,6) < 0) {
                    if (zSign == -1) goto reverse;
                } else if (zSign == 1) {
reverse:
                    z = S16(scratch,0xFC);
                    U16(scratch,0xFC) = -z;
                }
            }
        }
        z = S16(scratch,0xFC);
        x = S16(scratch,0xF8);
        U16(scratch,0xFC) = (z*2)/3;
minimum:
        absolute = x;
        if (x < 0) absolute = -absolute;
        if (absolute < 0x28E2) {
            S16(scratch,0xF8) = x < 0 ? -0x28E2 : 0x28E2;
        }
        break;
    }
}
