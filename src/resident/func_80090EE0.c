#include "common.h"

extern u8 D_8010C32F[];
extern u8 D_8010C330[];
extern s32 func_8001E6B8(s32);
extern u32 func_8005B36C(s32, s32, s32, s32);

/* Native record/scratch access views; these are not portable object APIs. */
#define F(p,t,o) (*(t *)((u8 *)(p) + (o)))
#define LOAD_STAT(n) { s32 metaA, localIndex; s32 metaB; \
    metaA = F(record,u8,0x392); \
    metaB = F(record,u8,0x398); \
    localIndex = metaA * 12 + metaB * 264; \
    n = (s32)(((*(u32 *)(D_8010C330 + localIndex) >> 11) & 127U) + 100U); \
}
/* Each stat is 100..227. Both /180 truncations are significant;
 * the largest intermediate product is 168757248, within signed 32 bits.
 * All left-shifted operands below are positive and fit signed 32 bits. */
#define R512(n) ((((n << 9) / 180) * (n << 9)) / 180)
#define R768(n) ((((n * 3 << 8) / 180) * (n * 3 << 8)) / 180)
#define R576(n) ((((n * 9 << 6) / 180) * (n * 9 << 6)) / 180)
#define R240(n) ((((n * 15 << 4) / 180) * (n * 15 << 4)) / 180)

s32 func_80090EE0(u8 *record, u32 distance, u32 otherDistance,
                  u32 heading, u8 otherHeading)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 index, stat, height, lower, stat1, stat2, stat3, stat4;
    u32 toward;
    u32 difference;
    u32 angle, answer;
    u32 forward;
    u16 copiedZ;
    index = F(record,u8,0x392) * 12 + F(record,u8,0x398) * 264;
    stat = (s32)(((*(u32 *)(D_8010C330 + index) >> 11) & 127U) + 100U);
    height = F(scratch,s16,0x60);
    if (height > -(stat * 608) / 180) goto reject;
    lower = -(stat * 736) / 180 + 6;
    if (height < lower - (*(D_8010C32F + index) & 15)) return 0;
    if (F(scratch,s16,0x31C) < 31 - ((F(record,u8,0x3B9) / 10) & 255)) return 0;
    if ((u32)R768(stat) < distance) return 0;
    if (otherDistance < distance + 0x40000U && distance < (u32)R576(stat)) {
        if (((u32)R512(stat) >= distance && F(scratch,s32,0x2B0) != 4 &&
             func_8001E6B8(3) == 0) || otherDistance < distance) {
            F(record,u8,0x396) = 0x90;
            F(record,u8,0x397) = 0;
            F(record,u16,0x3C2) = F(scratch,u16,0x48);
            F(record,u16,0x3C4) = F(scratch,u16,0x60);
            copiedZ = F(scratch,u16,0x78);
            F(record,u8,0x3D1) = 0;
            F(record,u16,0x3C6) = copiedZ;
            return 1;
        }
    }
    if (distance < otherDistance) {
        LOAD_STAT(stat1);
        if ((u32)R512(stat1) < distance) {
        reject:
            return 0;
        }
    }
    {
        s32 metaA, localIndex;
        s32 metaB;
        u16 copiedX, copiedFinalZ;
        F(record,u8,0x3D1) = 0;
        copiedX = F(scratch,u16,0x48);
        metaB = F(record,u8,0x398);
        F(record,u16,0x3C2) = copiedX;
        F(record,u16,0x3C4) = F(scratch,u16,0x60);
        copiedFinalZ = F(scratch,u16,0x78);
        metaA = F(record,u8,0x392);
        F(record,u16,0x3C6) = copiedFinalZ;
        localIndex = metaA * 12 + metaB * 264;
        stat2 = (s32)(((*(u32 *)(D_8010C330 + localIndex) >> 11) & 127U) + 100U);
    }
    if (distance >= (u32)R512(stat2)) {
        F(record,u8,0x396) = 0x90;
        F(record,u8,0x397) = 0;
        return 1;
    }
    toward = F(F(scratch,u8 *,0x2F4),u8,0x3A4);
    difference = toward - heading;
    forward = (difference & 255U) < 129U;
    /* Keep this initialized heading-window decision available to the branch. */
    __asm__("" : : "r"(forward));
    angle = difference;
    if (!forward) angle = heading - toward;
    LOAD_STAT(stat3);
    if ((u32)R240(stat3) < distance) {
        if (distance >= (u32)R512(stat3)) goto compute_heading;
        if (((angle - 33U) & 255U) < 63U) {
            u32 finalToward;
            F(record,u8,0x3AC) = ((heading - otherHeading) & 255U) < 129U;
            finalToward = F(F(scratch,u8 *,0x2F4),u8,0x3A4);
            F(record,u8,0x396) = 0x9A;
            F(record,u8,0x397) = 0;
            finalToward += 128;
            F(record,u8,0x3AB) = finalToward;
            goto success;
        }
    }
    LOAD_STAT(stat4);
    if (distance < (u32)R512(stat4)) {
        answer = F(F(scratch,u8 *,0x2F4),u8,0x3A4) + 128;
    } else {
    compute_heading:
        answer = func_8005B36C(F(record,s16,2), F(record,s16,6),
                              (s16)F(scratch,u16,0x48), (s16)F(scratch,u16,0x78));
    }
    F(record,u8,0x3AB) = answer;
    F(record,u8,0x396) = 0x8C;
    F(record,u8,0x397) = 0;
success:
    return 1;
}
