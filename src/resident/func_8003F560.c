#include "common.h"

extern s32 func_8001E730(s16);
extern u32 func_8005B36C(s32, s32, s32, s32);

extern volatile u8 enabled __asm__("0x1F8002A9");
extern const u8 *volatile referenceSlot __asm__("0x1F8002F4");

typedef const u8 *Reference;

#define M(type, base, offset) (*(type *)((base) + (offset)))
#define S(type, offset) M(volatile type, scratch, offset)
#define REG(name) __asm__(name)
/* Initialized constraints preserve the retail value lifetimes. */
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

s32 func_8003F560(u8 *actor)
{
    register u8 *scratch REG("$17");
    register Reference reference;
    register s32 signedX;
    register s32 tick;
    s32 rate;
    register s32 mode;
    register u32 heading;
    register u32 facing REG("$5");
    register u32 gap;
    register s32 inRange REG("$2");
    register u32 shiftedX;
    register u32 modeByte REG("$2");
    register u32 lastGap;
    register u32 orientationGap REG("$3");
    register s32 result;

    scratch = (u8 *)0x1F800000;
    if (!actor[0x39A])
        goto zero;
    KEEP(scratch);
    if (!enabled)
        return 0;
    reference = referenceSlot;
    if (M(const s16, reference, 4) < -160)
        return 0;

    {
        register u32 side = actor[0x399];
        register s32 x;
        KEEP(side);
        x = M(const s16, reference, 2);
        signedX = -x;
        if (!side)
            signedX = x;
    }

    /* GCC's signed reciprocal multiply implements division by five. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
    {
        register s32 magic REG("$2") = 0x66660000;
        register s32 sign REG("$2");
        register s32 high REG("$9");
        s32 hardwareHigh;
        long long product;
        register s32 quotient REG("$3");

        tick = S(s32, 0x290);
        magic |= 0x6667;
        product = (long long)tick * magic;
        /* The sign correction rounds negative quotients toward zero. */
        sign = tick >> 31;
        __asm__("" : "=h"(hardwareHigh) : "x"(product), "r"(sign));
        high = hardwareHigh;
        __asm__("" : : "r"(high));
        quotient = high >> 1;
        quotient -= sign;
        {
            register s32 multiple REG("$2") = quotient * 5;
            if (tick != multiple)
                return 0;
        }
    }
#else
    tick = S(s32, 0x290);
    if (tick % 5 != 0)
        return 0;
#endif

    modeByte = S(u8, 0x328);
    KEEP(modeByte);
    mode = (s32)(modeByte & 255U);
    if (mode == 1)
        goto modeOne;
    if (mode >= 2)
        goto otherMode;
    /* Preserve the original dispatch's separate zero case and shift. */
    shiftedX = (u32)signedX << 16;
    if (mode != 0)
        goto compareOther;
    return 0;

modeOne:
    shiftedX = (u32)signedX << 16;
    rate = ((s32)shiftedX >> 16) < -4096 ? 20 : 10;
draw:
    if ((u8)func_8001E730(rate) != 0)
        goto afterDraw;
failed:
    return 0;

otherMode:
    shiftedX = (u32)signedX << 16;
compareOther:
    rate = ((s32)shiftedX >> 16) < -4096 ? 40 : 20;
    goto draw;

afterDraw:
    reference = S(Reference, 0x2F4);
    {
        register s32 x = M(s16, actor, 2);
        register s32 referenceX = M(const s16, reference, 2);
        register s32 dx REG("$2") = x - referenceX;
        register u32 xSquared REG("$7");
        register s32 z;
        register s32 referenceZ;
        register s32 dz REG("$2");
        register u32 zSquared REG("$3");
        register s32 limit;

        /* These products and the sum wrap at word width in the original. */
        xSquared = (u32)dx * (u32)dx;
        z = M(s16, actor, 6);
        referenceZ = M(const s16, reference, 6);
        dz = z - referenceZ;
        zSquared = (u32)dz * (u32)dz;
        limit = 0x64000;
        if (limit < (s32)(xSquared + zSquared))
            return 0;
        heading = func_8005B36C(x, z, referenceX, referenceZ);
    }

    facing = actor[0x3AA];
    {
        register u32 difference REG("$2") = heading - facing;
        gap = difference & 255U;
    }
    if (gap >= 129U)
        inRange = (s32)((facing - heading) & 255U) < 33;
    else
        inRange = (s32)gap < 33;
    if (!inRange)
        goto failed;

    /* The helpers can change the reference and the scratch gate. */
    {
        register Reference next = S(Reference, 0x2F4);
        facing = M(const u8, next, 0x3A4);
    }
    gap = heading - facing;
    {
        register u32 distance = facing - heading;
        if ((u8)gap <= 128)
            distance = gap;
        orientationGap = distance;
    }
    {
        register u32 gate = S(u8, 0x2A9);
        if (!gate)
            goto inactive;
    }
    lastGap = (u8)orientationGap;
    if (lastGap <= 64)
        return 0;
    result = 1;
    goto apply;

inactive:
    lastGap = (u8)orientationGap;
    if (lastGap >= 96)
        return 0;
    {
        register Reference last = S(Reference, 0x2F4);
        register u32 field = M(const u32, last, 0x3A0);
        register u32 threshold;
        threshold = 0xA000;
        {
            register u32 above = threshold < field;
            if (!above)
                goto zero;
            result = 1;
        }
    }
apply:
    actor[0x396] = 13;
    actor[0x397] = 0;
    return result;
zero:
    return 0;
}
