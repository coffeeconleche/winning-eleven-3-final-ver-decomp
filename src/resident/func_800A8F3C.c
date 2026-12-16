#include "common.h"

extern u8 *volatile current __asm__("0x1F8002F4");
extern u8 modeByte __asm__("0x1F8002E3");

typedef u8 *Record;

#define M(type, pointer, offset) (*(type *)((pointer) + (offset)))
#define S(type, offset) M(volatile type, scratch, offset)
#define REG(name) __asm__(name)

void func_800A8F3C(void)
{
    u8 *record = current;
    u8 *scratch;
    register s32 x REG("$8");
    register s32 z REG("$4");
    register s32 targetX REG("$11");
    register s32 targetZ REG("$10");
    u32 mode;
    s32 middle;
    register s32 rawX REG("$3");
    register s32 rawTargetX REG("$3");
    register s32 rawTargetZ REG("$2");

    rawX = M(s16, record, 2);
    z = M(s16, record, 6);
    x = rawX;
    if (rawX < 0)
        x = -x;
    if (z < 0)
        z = -z;
    rawTargetX = M(s16, record, 0x3C2);
    rawTargetZ = M(s16, record, 0x3C6);
    targetX = rawTargetX;
    if (rawTargetX < 0)
        targetX = -targetX;
    mode = modeByte;
    targetZ = rawTargetZ;
    if (rawTargetZ < 0)
        targetZ = -targetZ;

    scratch = (u8 *)0x1F800000;
    /* This case order retains the retail dispatch labels. */
    switch (mode) {
    case 0:
    case 2:
        middle = 0x2A20;
        goto check;
    case 4:
        middle = 0x2710;
        goto check;
    case 1:
        middle = 0x28A0;
        goto check;
    case 3:
    case 5:
        middle = 0x2580;
        break;
    default:
        return;
    }
check:
    {
        u8 *point = S(Record, 0x2F4);
        s32 bound;
        register s32 depth REG("$3");
        register s32 newZ REG("$2");
        register u32 targetDepth REG("$2");
        register u8 *out REG("$3");
        if (M(s16, point, 4) < -256)
            return;
        if ((u16)x >= 0x3AA1U)
            goto alongX;
        depth = (u16)z;
        middle = (u16)middle;
        bound = middle + 160;
        if (depth >= bound)
            goto alongX;
        middle -= 160;
        if (middle >= depth)
            goto alongX;
        targetDepth = (u16)targetZ;
        if (targetDepth < (u32)depth) {
            out = point;
            if (M(s16, point, 6) < 0)
                newZ = -middle;
            else
                newZ = middle;
        } else {
            s32 priorZ;
            out = point;
            priorZ = M(s16, point, 6);
            /* Keep the store base ready before the signed Z branch. */
            __asm__("" : "=r"(out), "=r"(priorZ) : "0"(out), "1"(priorZ));
            if (priorZ < 0)
                newZ = -bound;
            else
                newZ = bound;
        }
        M(u16, out, 6) = newZ;
        out = S(Record, 0x2F4);
        out[0x3A4] = 0U - out[0x3A4];
        goto slow;
    }
alongX:
    {
        register u32 depth REG("$2") = (u16)z;
        if (depth >= 0x248DU || (u16)(x - 0x39F1) >= 0x13FU)
            return;
    }
    {
        register u8 *out REG("$4");
        s32 newX;
        register u32 oldX REG("$3") = (u16)x;
        register u32 desiredX REG("$2") = (u16)targetX;
        if (desiredX < oldX) {
            out = S(Record, 0x2F4);
            newX = 0x39F0;
            if (M(s16, out, 2) < 0)
                newX = -0x39F0;
        } else {
            out = S(Record, 0x2F4);
            newX = 0x3B30;
            if (M(s16, out, 2) < 0)
                newX = -0x3B30;
        }
        M(u16, out, 2) = newX;
        out = S(Record, 0x2F4);
        out[0x3A4] = 128U - out[0x3A4];
    }
slow:
    {
        u8 *out = S(Record, 0x2F4);
        M(u32, out, 0x3A0) >>= 1;
    }
}
