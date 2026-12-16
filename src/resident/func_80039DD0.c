#include "common.h"

/* Byte-offset views preserve the native accesses; complete record and table
 * layouts, guest address validity and the helpers' historical APIs are unknown. */
extern u8 D_8010C32F[], D_8010C330[];
/* These register bindings and the empty identity retain measured allocation. */
#if defined(__mips__) && defined(_PSYQ)
#define BIND(r) __asm__(r)
#define ID(x) __asm__("" : "=r"(x) : "0"(x))
#define REFERENCE (*(u8 **)(SCRATCH + 0x2F4))
/* Equivalent labels preserve the observed reloads after helper calls. */
extern u8 tableByte2[] __asm__("D_8010C32F");
extern u8 tableWord2[] __asm__("D_8010C330");
extern s16 vF0 __asm__("0x1F8000F0");
extern u16 uvF0 __asm__("0x1F8000F0");
extern s16 vF2 __asm__("0x1F8000F2");
extern u16 uvF2 __asm__("0x1F8000F2");
extern s16 vF4 __asm__("0x1F8000F4");
extern u16 uvF4 __asm__("0x1F8000F4");
extern s16 v46 __asm__("0x1F800046");
extern s16 v5E __asm__("0x1F80005E");
extern s16 v76 __asm__("0x1F800076");
#else
#define BIND(r)
#define ID(x) ((void)(x))
#define REFERENCE reference_39DD0
/* The portable reference uses typed fields for the same scratch values. */
extern u8 *reference_39DD0;
extern s16 refF0, refF2, refF4, ref46, ref5E, ref76;
#define vF0 refF0
#define vF2 refF2
#define vF4 refF4
#define v46 ref46
#define v5E ref5E
#define v76 ref76
#define uvF0 (*(u16 *)&refF0)
#define uvF2 (*(u16 *)&refF2)
#define uvF4 (*(u16 *)&refF4)
#define tableByte2 D_8010C32F
#define tableWord2 D_8010C330
#endif
extern u32 func_80052A68(u8 *, u32, u32);
extern u32 func_8003D4E8(u8 *, u32);
extern void func_8005C2AC(u8 *, u32, u32, u32, u32);
extern u32 func_800B1128(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern s32 func_8005C454(s16 *, s32, s32);
extern u32 func_8003CEE4(u8 *, u32, u32, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);

#define HALF(p,o) (*(s16 *)((p)+(o)))
#define UHALF(p,o) (*(u16 *)((p)+(o)))
#define INDEX(p) ((u32)(p)[0x398] * 264 + (u32)(p)[0x392] * 12)
#define SCRATCH ((u8 *)0x1F800000)
/* A signed halfword difference can square beyond INT_MAX. */
#define SQUARE(x) ((u32)((long long)(x) * (x)))

u32 func_80039DD0(u8 *actor_arg)
{
    register u8 *actor BIND("$17") = actor_arg;
    register u32 facing;
    register u32 facingByte BIND("$20");
    register u32 angle;
    register u32 distance;
    register u32 six;
    u32 limit, word;

    if (*(s32 *)(REFERENCE + 0xC) < 0xB80)
        return 0;
    if ((u8)func_80052A68(actor, 8, 0x24000))
        return 0;
    facing = func_8003D4E8(actor, 9) - 0x80;
    ID(facing);
    facingByte = (u8)facing;
    word = *(u32 *)(D_8010C330 + INDEX(actor));
    func_8005C2AC(actor, 0x2C, 0, facingByte, (word >> 4) & 1);
    {
        register u32 first BIND("$4"), second BIND("$3");
        {
            register s32 left BIND("$2") = vF0;
            register s32 right = v46;
            left -= right;
            first = SQUARE(left);
        }
        {
            register s32 left = vF4;
            register s32 right BIND("$3") = v76;
            left -= right;
            second = SQUARE(left);
        }
        distance = func_800B1128(first + second);
    }
    six = 6;
    distance /= six;
    limit = (D_8010C32F[INDEX(actor)] & 15) + 0x20;
    if (distance > limit)
        distance = limit;
    angle = (u8)func_8005B36C(vF0, vF4, v46, v76);
    UHALF(actor, 0x3CA) = func_8001E694(angle, distance);
    HALF(actor, 0x3CC) = (v5E - vF2) / (s32)six;
    {
        register s32 value = tableByte2[INDEX(actor)] & 15;
        value >>= 1;
        func_8005C454((s16 *)(actor + 0x3CC), 12, -4 - value);
    }
    UHALF(actor, 0x3CE) = func_8001E5A4(angle, distance);
    {
        register s32 value BIND("$3") = HALF(actor, 0x3CA);
        register s32 product BIND("$8");

        product = value * (s32)six;
        uvF0 += product;
    }
    {
        register s32 value BIND("$2") = HALF(actor, 0x3CC);
        register s32 product BIND("$8");
        product = value * (s32)six;
        uvF2 += product;
    }
    {
        register s32 value BIND("$2") = HALF(actor, 0x3CE);
        register s32 product BIND("$8");
        product = value * (s32)six;
        uvF4 += product;
    }
    if ((u8)func_8003CEE4(actor, 8, 1, 1, 0x14400)) {
        func_8005BA30(actor, 0x2C, 0);
        actor[0x3D1] = 0;
        word = *(u32 *)(tableWord2 + INDEX(actor));
        actor[0x3AC] = (word >> 4) & 1;
        {
            u32 result = func_8005B7CC(facingByte, actor[0x3AA], 0x28);
            actor[0x3AA] = result;
            UHALF(actor, 0x26) = ((0x1C0 - (s32)(u8)result) % 256) * 16;
        }
        actor[0x3AB] = facing;
        return 1;
    }
    return 0;
}
