#include "types.h"
extern s32 func_80053EB8(u8 *);
extern u8 D_800FF748[], D_8010C330[];

/* The empty asms preserve their tied inputs and emit no instructions.  They
 * constrain the original compiler's allocation and scheduling; the
 * corresponding ordinary-C operations are identities. */
u32 func_80052EBC(u8 *arg0)
{
    u32 holder = *(u8 *)0x1F8002A9;
    {
        register u8 *record __asm__("$16") = arg0;
        u32 result;
        u8 *bank = D_800FF748;
        u8 *scratch;
        s32 targetX;
        s32 targetZ;
        s32 coordinate;
        u32 nearSquare;
        u32 fieldSquare;
        register u32 rivalSquare __asm__("$3");
        register u32 bits __asm__("$3");
        u32 squareZ;
        u32 distance;
        register u32 rivalDistance __asm__("$2");
        register u8 *rival __asm__("$5");
        u32 index;
        u32 scale;
        s32 limit;
        register u32 offset __asm__("$2");
        register s32 fieldDx __asm__("$2");
        s32 fieldDz;
        u32 q;

        scratch = (u8 *)0x1F800000;
        if (holder == 0) {
            __asm__("" : "=r"(bank) : "0"(bank));
            __asm__("" : "=r"(scratch) : "0"(scratch));
            if ((u32)(*(u8 *)0x1F8002E2 - 2) < 2U) {
                if (record[0x38D] != *(u8 *)(0x1F80031EU + record[0x399] * 2))
                    goto zero;
            }
            __asm__("" : "=r"(record) : "0"(record));
            if ((func_80053EB8(record) & 255) == 0)
                goto zero;
            index = record[0x392] * 12 + record[0x398] * 264;
            scale = ((*(u32 *)((u32)D_8010C330 + index) >> 11) & 127) + 100;
            limit = -(s32)(scale * 352U) / 180;
            bits = *(u16 *)(scratch + 0x4E);
            __asm__("" : "=r"(bits) : "0"(bits));
            if ((s16)bits < limit)
                goto zero;
            bits = *(u16 *)(scratch + 0xF8);
            coordinate = *(s16 *)(record + 2);
            __asm__("" : "=r"(bits), "=r"(coordinate) : "0"(bits), "1"(coordinate));
            targetX = (s16)bits;
            coordinate -= targetX;
            nearSquare = (u32)coordinate * (u32)coordinate;
            bits = *(u16 *)(scratch + 0xFC);
            coordinate = *(s16 *)(record + 6);
            __asm__("" : "=r"(bits), "=r"(coordinate) : "0"(bits), "1"(coordinate));
            targetZ = (s16)bits;
            coordinate -= targetZ;
            squareZ = (u32)coordinate * (u32)coordinate;
            distance = nearSquare + squareZ;
            {
                u8 *slot = scratch + ((record[0x399] ^ 1) * 2);
                offset = (u8)(slot[0x31E] % 24U) * 1000;
            }
            rival = (u8 *)((u32)bank + offset);
            {
                u32 who = scratch[0x2AA];
                u32 id = record[0x38D];
                if (id == who)
                    goto one;
            }
            if (distance <= 0x8FFFFU)
                goto one;
            coordinate = *(s16 *)(rival + 2) - targetX;
            rivalSquare = (u32)coordinate * (u32)coordinate;
            coordinate = *(s16 *)(rival + 6) - targetZ;
            {
                register u32 zz __asm__("$5") = (u32)coordinate * (u32)coordinate;
                rivalDistance = rivalSquare + zz;
            }
            if (distance < rivalDistance)
                goto one;
            goto zero;
        }
        if (record[0x38D] == holder)
            goto one;
        if (*(u8 *)(0x1F8002CFU + record[0x398]) == 0)
            goto zero;
        q = holder / 24U;
        fieldDx = *(s16 *)(record + 2);
        targetX = *(s16 *)0x1F800036;
        fieldDx -= targetX;
        fieldSquare = (u32)fieldDx * (u32)fieldDx;
        targetZ = *(s16 *)0x1F800066;
        fieldDz = *(s16 *)(record + 6);
        __asm__("" : "=r"(fieldDz) : "0"(fieldDz), "r"(fieldSquare) : "$4");
        {
            u32 preCap = q;
            __asm__("" : : "r"(fieldDz), "r"(preCap));
            fieldDz -= targetZ;
            {
                u32 zsq = (u32)fieldDz * (u32)fieldDz;
                {
                    u32 cap = preCap;
                    u32 ri;
                    register u32 off __asm__("$2");
                    {
                        u32 scaled = cap * 24U;
                        ri = (u8)(holder - scaled);
                    }
                    off = ri * 1000U;
                    rival = bank + off;
                }
                distance = fieldSquare + zsq;
            }
        }
        if (distance <= 256U)
            goto one;
        coordinate = *(s16 *)(rival + 2) - targetX;
        rivalSquare = (u32)coordinate * (u32)coordinate;
        coordinate = *(s16 *)(rival + 6) - targetZ;
        {
            register u32 zz __asm__("$5") = (u32)coordinate * (u32)coordinate;
            rivalDistance = rivalSquare + zz + 0x1000U;
        }
        if (rivalDistance < distance) {
            result = 0;
            goto out;
        }
    one:
        result = 1;
        goto out;
    zero:
        result = 0;
    out:
        return result;
    }
}
