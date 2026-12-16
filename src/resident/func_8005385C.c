#include "common.h"

extern u32 func_8004968C(u8 *actor);
extern u32 func_8005B36C(s32 x, s32 z, s32 targetX, s32 targetZ);
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define MATCHING_PS1 1
extern volatile u8 modeSlot __asm__("0x1F80029A");
extern volatile u8 blockedSlot __asm__("0x1F8002FC");
extern volatile u8 currentActorSlot __asm__("0x1F8002A9");
extern u8 *volatile referenceSlot __asm__("0x1F8002F4");

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#define LO(v) __asm__("" : "=l"(v) : "0"(v))
#define REG(name) __asm__(name)
#else
#define MATCHING_PS1 0
#define modeSlot (*(volatile u8 *)0x1F80029A)
#define blockedSlot (*(volatile u8 *)0x1F8002FC)
#define currentActorSlot (*(volatile u8 *)0x1F8002A9)
#define referenceSlot ((u8 *)(unsigned long)(*(volatile u32 *)0x1F8002F4))
#define KEEP(v) ((void)(v))
#define LO(v) ((void)(v))
#define REG(name)
#endif

#define AT(type, base, offset) (*(type *)((base) + (offset)))
#define SP(type, offset) AT(volatile type, scratch, offset)

s32 func_8005385C(u8 *actor, u32 side)
{
    register u8 *object REG("$16") = actor;
    register u8 *scratch REG("$8");
    register u32 mode REG("$9");
    register u32 currentActor REG("$7");
    register u8 *target REG("$17");
    register u32 radius REG("$18");
    register s32 result REG("$2");
    register s32 dx REG("$2"), dz REG("$2");
    register u32 xSquare REG("$6");
    register u32 zSquare REG("$3");

    KEEP(object);
    scratch = (u8 *)0x1F800000;
    mode = modeSlot;
    if (mode == 7)
        goto reject;
    if (blockedSlot)
        goto reject;
    {
        register u32 ownNumber REG("$2") = object[0x38D];
        KEEP(ownNumber);
        currentActor = currentActorSlot;
        if (ownNumber == currentActor) {
            register u8 *reference REG("$4") = referenceSlot;
            register s32 x REG("$2") = AT(s16, object, 2);
            register s32 refX REG("$3") = AT(s16, reference, 2);
            register s32 z REG("$2");
            register s32 refZ REG("$3");
            dx = x - refX;
            xSquare = (u32)dx * (u32)dx;
            z = AT(s16, object, 6);
            refZ = AT(s16, reference, 6);
            dz = z - refZ;
            zSquare = (u32)dz * (u32)dz;
            if ((s32)(xSquare + zSquare) <= 0x190000)
                goto near;
        }
    }
    /* The absolute-coordinate guards only run outside the reference radius. */
    dx = AT(s16, object, 2);
    if (dx < 0)
        dx = -dx;
    if (dx >= 0x3421)
        goto reject;
    dz = AT(s16, object, 6);
    if (dz < 0)
        dz = -dz;
    if (dz >= 0x2101 || currentActor || mode != 1) {
reject:
        object[0x396] = 0x18;
        object[0x397] = 0;
        return 0;
    }

near:
    {
        register u32 oneValue REG("$3");
        register u32 centerActor REG("$3") = SP(u8, 0x2A8);
        if (object[0x38D] == centerActor)
            goto one;
        oneValue = 1;
        KEEP(oneValue);
        {
            register u32 newMode REG("$2") = SP(u8, 0x29A);
            KEEP(newMode);
            if ((u8)newMode != oneValue) {
                register u32 centerSquareX REG("$4");
                register u32 centerSquareZ REG("$3");
                register u32 centerX REG("$3") = SP(u16, 0x36);
                register s32 x REG("$2") = AT(s16, object, 2);
                register u32 centerZ REG("$3");
                register s32 z REG("$2");
                centerX = (u32)centerX << 16;
                dx = x - ((s32)centerX >> 16);
                centerSquareX = (u32)dx * (u32)dx;
                centerZ = SP(u16, 0x66);
                z = AT(s16, object, 6);
                centerZ = (u32)centerZ << 16;
                dz = z - ((s32)centerZ >> 16);
                centerSquareZ = (u32)dz * (u32)dz;
                {
                    register s32 distance REG("$2") = centerSquareX + centerSquareZ;
                    if (distance < 0x4000)
                        goto centerPass;
                }
            }
        }
    }
    {
        register u32 index REG("$2");
        register u32 scale REG("$3") = object[0x3B4];
        KEEP(scale);
        index = (u8)side;
        scale *= index;
        LO(scale);
        radius = scale + 0xA0;
        radius *= radius;
        {
            register u32 offset REG("$2") = index << 1;
#if MATCHING_PS1
            target = (u8 *)(offset + (u32)scratch);
#else
            target = scratch + offset;
#endif
        }
        {
            s32 bad = AT(s16, target, 0x4E) < -0x80;
#if MATCHING_PS1
            __asm__("" : "=l"(radius) : "0"(radius), "r"(bad));
#endif
            if (bad)
                return 0;
        }
#if MATCHING_PS1
        if (SP(u8 *, 0x2F4)[0x3B0])
#else
        if (referenceSlot[0x3B0])
#endif
            return 0;
    }
    {
        register s32 x REG("$2") = AT(s16, object, 2);
        register s32 centerX REG("$5") = AT(s16, target, 0x36);
        register s32 centerZ REG("$6");
        register s32 z REG("$2");
        register u32 targetSquareX REG("$3");
        register u32 targetSquareZ REG("$8");
        register u32 distance REG("$2");

        dx = x - centerX;
        targetSquareX = (u32)dx * (u32)dx;
        centerZ = AT(s16, target, 0x66);
        z = AT(s16, object, 6);
        dz = z - centerZ;
        targetSquareZ = (u32)dz * (u32)dz;
        distance = targetSquareX + targetSquareZ;
        if (distance >= radius)
            return 0;
    }
    /* The helper can update fields used by the later angular checks. */
    if (func_8004968C(object) <= radius)
        return 0;
    {
        u32 angle = func_8005B36C(AT(s16, object, 2), AT(s16, object, 6),
                                  AT(s16, target, 0x36), AT(s16, target, 0x66));
        register u32 difference REG("$2") = (u8)(angle - object[0x3AA]);
        if (difference <= 0x80)
            goto forward;
        angle = func_8005B36C(AT(s16, object, 2), AT(s16, object, 6),
                             AT(s16, target, 0x36), AT(s16, target, 0x66));
        {
            register s32 gap REG("$3") = (u8)(object[0x3AA] - angle);
            gap = gap < 0x21;
            result = 1;
            if (gap)
                goto finish;
#if MATCHING_PS1
            __asm__ __volatile__("" : : : "$2", "$3");
#endif
            result = 0;
            goto finish;
        }
forward:
        angle = func_8005B36C(AT(s16, object, 2), AT(s16, object, 6),
                             AT(s16, target, 0x36), AT(s16, target, 0x66));
        difference = (u8)(angle - object[0x3AA]);
        difference = (s32)difference < 0x21;
#if MATCHING_PS1
        /* Clear the result in the branch delay slot. The common success
         * entry supplies one on the fallthrough. */
        __asm__ __volatile__(".set\tnoreorder\n\t"
                             "beq\t%0,$0,1f\n\t"
                             "addu\t%0,$0,$0\n\t"
                             ".set\treorder"
                             : "=r"(result) : "0"(difference));
        goto one;
#else
        if (!difference) {
            result = 0;
            goto finish;
        }
        goto one;
#endif
    }
centerPass:
    result = 1;
    goto finish;
one:
#if MATCHING_PS1
    /* The earlier actor-number shortcut also enters here. */
    __asm__ __volatile__("addiu\t%0,$0,1\n1:"
                         : "=r"(result));
#else
    result = 1;
#endif
finish:
    return result;
}
