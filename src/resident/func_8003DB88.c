#include "common.h"

/* Partial guest access views, not recovered original backing structures.
 * Coordinate differences fit signed32; squared products, distance sums and
 * word-valued speed/radius expressions deliberately wrap modulo2^32 before
 * the native signed/unsigned comparisons. Helpers use only the listed ABI.
 * Fixed-register captures, empty constraints and a qualified team-byte load
 * are matching-only aids on initialized, consumed values, not hardware-
 * volatility claims. Byte angle views retain low8 wrapping; halfword stores
 * retain low16 bits, including the table-minus4 and maximum-speed-minus2. */

extern u8 D_800FF748[];
extern u8 D_8010C328[], D_8010C330[], D_800C6D00[];
extern u32 func_80052D90(u8 *);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_800B1128(u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);

#define SH(p,o) (*(s16 *)((p) + (o)))
#define UH(p,o) (*(u16 *)((p) + (o)))
#define W(p,o) (*(u32 *)((p) + (o)))
#define B(o) (*(u8 *)(scratch + (o)))
#define H(o) ((s16)*(u16 *)(scratch + (o)))
#define REF (*(u8 * *)(scratch + 0x2F4))
#define SQ(v) ((u32)(v) * (u32)(v))
#define ATTR(p,base) (*(u32 *)((base) + (p)[0x392] * 12U + (p)[0x398] * 264U))

s32 func_8003DB88(u8 *actor)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *base;
    register u32 team __asm__("$2");
    u8 *selected;
    u8 *reference;
    u32 index;
    u32 direction;
    u32 selectedDistance;
    u32 delta;
    u32 a;
    u32 difference;
    s32 allowed, slow;
    register u32 speed __asm__("$4");
    u32 distance;
    u32 factor;
    register u32 rawDifference __asm__("$2");
    register s32 biasedDirection __asm__("$5");
    register s32 tableValue __asm__("$2");

    team = *(volatile u8 *)(actor + 0x398);
    base = D_800FF748;
    __asm__("" : : "r"(team), "r"(base));
    if (!B(0x2CF + team)) goto no;
    index = B(0x2A9);
    if (!index) return 0;
    if (SH(REF,4) < -0x74) return 0;
    {
        u32 quotient = index / 24U;
        u32 remainder;
        u32 offset;
        remainder = (u8)(index - quotient * 24U);
        offset = remainder * 1000U;
        selected = base + offset;
    }
    if ((u8)func_80052D90(selected)) return 0;
    direction = func_8005B36C(SH(actor,2), SH(actor,6), SH(scratch,0x36), SH(scratch,0x66));
    {
        u8 *ref = REF;
        s32 rx = SH(ref,2);
        s32 rz;
        s32 d;
        register u32 actorX2 __asm__("$8");
        register u32 actorZ2 __asm__("$7");
        register u32 selectedX2 __asm__("$5");
        register u32 selectedZ2 __asm__("$3");
        reference = ref;
        d = SH(actor,2) - rx;
        actorX2 = SQ(d);
        rz = SH(ref,6);
        d = SH(actor,6) - rz;
        actorZ2 = SQ(d);
        d = SH(selected,2) - rx;
        selectedX2 = SQ(d);
        d = SH(selected,6) - rz;
        selectedZ2 = SQ(d);
        distance = actorX2 + actorZ2;
        selectedDistance = selectedX2 + selectedZ2;
    }
    {
        u32 farther = distance + 0x4000U < selectedDistance;
        if (farther) return 0;
    }
    rawDifference = reference[0x3A4] - direction;
    difference = rawDifference;
    __asm__("" : "=r"(rawDifference) : "0"(rawDifference));
    if (((rawDifference - 0x48U) & 255U) >= 0x71U && W(selected,0x3A0) >= 0x29U) {
        a = reference[0x3A8];
        delta = (a - direction) & 255U;
        if (delta >= 0x81U) {
            u32 backwards = (direction - a) & 255U;
            if ((s32)backwards >= 0x60) goto standard;
            goto alternate;
        }
        if ((s32)delta < 0x60) goto alternate;
    }
standard:
    a = actor[0x3AA];
    delta = (direction - a) & 255U;
    if (delta >= 0x81U) {
        u32 backwards = (a - direction) & 255U;
        allowed = (s32)backwards < 0x31;
    }
    else allowed = (s32)delta < 0x31;
    if (!allowed) return 0;
    a = actor[0x3A4];
    {
        register u32 current __asm__("$3") = a - direction;
        if ((current & 255U) >= 0x81U) difference = direction - a;
        else difference = current;
    }
    factor = 40;
    if (W(actor,0x3A0) >= 0x31U) {
        factor = 50;
        slow = 0;
    } else slow = 1;
    {
        register u32 heading __asm__("$2") = actor[0x3A4];
        heading -= direction;
        biasedDirection = heading - 128U;
    }
    delta = (u32)biasedDirection & 255U;
    if (delta >= 0x81U) {
        register u32 backwards __asm__("$2") = (0U - (u32)biasedDirection) & 255U;
        factor = (factor * backwards) >> 7;
    }
    else factor = (factor * delta) >> 7;
    {
        s32 raw;
        register s32 d __asm__("$2");
        register u32 x2 __asm__("$5");
        register u32 z2 __asm__("$3");
        raw = H(0x3C);
        d = SH(actor,2) - raw;
        x2 = SQ(d);
        raw = H(0x6C);
        d = SH(actor,6) - raw;
        z2 = SQ(d);
        {
            u32 scaledFactor = factor * 4U;
            selectedDistance = scaledFactor + 160U;
        }
        distance = func_800B1128(x2 + z2);
    }
    if (distance >= selectedDistance) {
        register s32 d __asm__("$2");
        register u32 x2 __asm__("$4");
        register u32 z2 __asm__("$3");
        d = SH(actor,2);
        d -= SH(selected,2);
        x2 = SQ(d);
        d = SH(actor,6);
        d -= SH(selected,6);
        z2 = SQ(d);
        if ((s32)(x2 + z2) > 0x8FFF) return 0;
    }
    {
        register u32 stage __asm__("$3");
        register u32 attribute __asm__("$4");
        actor[0x3D1] = 0;
        stage = B(0x2A9);
        attribute = actor[0x392];
        __asm__("" : : "r"(stage), "r"(attribute));
        UH(actor,0x3C4) = 1;
        UH(actor,0x3C8) = 0;
        UH(actor,0x3C2) = stage;
        {
            register u32 offset __asm__("$3") = attribute * 12U;
            attribute = actor[0x398];
            offset += attribute * 264U;
            actor[0x3AC] = (*(u32 *)(D_8010C330 + offset) >> 4) & 1U;
        }
    }
    if ((s32)(difference & 255U) >= 0x7D || selected[0x396] == 10) actor[0x3AB] = direction;
    else actor[0x3AB] = func_8005B36C(SH(actor,2), SH(actor,6), H(0x3E), H(0x6E));
    func_8005BA30(actor,11,0);
    speed = 0;
    if (distance >= 160U) {
        register u32 adjustedDistance __asm__("$2") = distance - 160U;
        speed = adjustedDistance >> 2;
        if (speed >= 51U) speed = 50;
    }
    UH(actor,0x3C6) = speed;
    W(actor,0x3A0) = speed;
    if (!slow) {
        actor[0x3AA] = func_8005B7CC(actor[0x3AB],actor[0x3AA],12);
        tableValue = D_800C6D00[ATTR(actor,D_8010C328) >> 28] - 4;
    } else {
        actor[0x3AA] = func_8005B7CC(actor[0x3AB],actor[0x3AA],6);
        tableValue = D_800C6D00[ATTR(actor,D_8010C328) >> 28];
    }
    UH(actor,0x3CA) = tableValue;
    {
        register s32 result __asm__("$2") = 1;
        u32 state = 12;
        __asm__("" : : "r"(result));
        actor[0x396] = state;
        state = 32;
        UH(actor,0x3CC) = 0;
        actor[0x397] = state;
        return result;
    }

alternate:
    if (selectedDistance > 0x40000U) return 0;
    {
        register s32 d __asm__("$2");
        register u32 x2 __asm__("$5"), z2 __asm__("$4");
        u32 selectedSpeed;
        u32 ownSpeed;
        u32 correction;
        register u32 separation __asm__("$3");
        register u32 radiusSquared __asm__("$8");
        d = SH(actor,2);
        d -= SH(selected,2);
        x2 = SQ(d);
        d = SH(actor,6);
        d -= SH(selected,6);
        z2 = SQ(d);
        selectedSpeed = W(selected,0x3A0);
        ownSpeed = W(actor,0x3A0);
        selectedSpeed -= 0x90U;
        ownSpeed -= selectedSpeed;
        correction = difference & 0x7FU;
        selectedDistance = ownSpeed + correction;
        radiusSquared = SQ(selectedDistance);
        separation = x2 + z2;
        {
            register u32 outside __asm__("$2") = radiusSquared < separation;
            if (outside && (s32)separation > 0xC400) return 0;
        }
    }
    a = actor[0x3AA];
    delta = (direction - a) & 255U;
    if (delta >= 0x81U) {
        u32 backwards = (a - direction) & 255U;
        if ((s32)backwards >= 0x49) return 0;
        __asm__("" : : "r"(actor));
        goto action;
    }
    if ((s32)delta < 0x49) goto action;
no:
    return 0;

action:
    {
        register s32 actorX __asm__("$4") = SH(actor,2);
        register s32 actorZ __asm__("$5") = SH(actor,6);
        u32 stage;
        u32 angleDifference;
        register u32 rawSpeed __asm__("$3");
        u32 maximumSpeed;
        actor[0x3D1] = 0;
        stage = B(0x2A9);
        UH(actor,0x3C4) = 1;
        UH(actor,0x3C8) = 0;
        actor[0x396] = 12;
        UH(actor,0x3C2) = stage;
        angleDifference = direction - func_8005B36C(actorX, actorZ, SH(selected,2), SH(selected,6));
        rawSpeed = W(actor,0x3A0);
        maximumSpeed = actor[0x3B4];
        actor[0x3AC] = (angleDifference & 255U) >= 0x81U;
        UH(actor,0x3C6) = rawSpeed;
        rawSpeed = (u32)(s32)(s16)rawSpeed;
        {
        s32 exceeds = (s32)maximumSpeed - 2 < (s32)rawSpeed;
        if (exceeds) {
            u32 limitedSpeed = maximumSpeed - 2;
            UH(actor,0x3C6) = limitedSpeed;
        }
        }
    }
    func_8005BA30(actor,24,0);
    actor[0x397] = 16;
    UH(actor,0x3CC) = 0;
    return 1;
}
