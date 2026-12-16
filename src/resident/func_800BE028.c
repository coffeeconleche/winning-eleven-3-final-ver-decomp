#include "types.h"

extern u8 D_8010A3D7;
extern s8 D_800FB578;
extern u32 D_800D4F0C;
extern s8 D_800E78F5[][1];
extern u16 D_800E78DE[][1];
extern s16 D_800E78F2[][1];
extern u16 priority_raw[][1] __asm__("D_800E78F2");
extern u16 D_800E78DA[][1];
/* Each row spans 54 bytes; pre_row[i][1] aliases age_row[i][0]. */
extern u16 age_row[][27] __asm__("D_800E78DA");
extern u16 pre_row[][27] __asm__("D_800E78D8");
extern s16 age_signed[][1] __asm__("D_800E78DA");
extern u16 D_800E7902[][1];
extern u16 D_800E78F6[][1];

u32 func_800BE028(void)
{
    u32 result = 99;
    u32 time = 65535;
    u32 count = 0;
    s32 age = 0;
    u32 best = 99;
    u32 i = 0;
    u32 initial = D_8010A3D7;
    s32 priority;
    s32 initialN;
    initialN = D_800FB578;
    /* Preserve the byte read before its signed interpretation. */
    __asm__("" : "=r"(initial) : "0"(initial) : "memory");
    priority = (s8)initial;
    if (initialN > 0) {
        s32 n;
        u32 one = 1;
        u32 mask = D_800D4F0C;
        n = initialN;
        do {
            u32 idx = (u8)i;
            /* This count is idx & 31 for every unsigned idx. */
            if (!(mask & (one << (((idx | 32u) ^ 32u) & 63u)))) {
                u32 pos = idx * 27;
                if (D_800E78F5[idx * 54][0] == 0 && D_800E78DE[pos][0] == 0) {
                    result = i;
                    break;
                }
                pos = (u8)i * 54;
                /* pos is the byte offset of the current record. */
                {
                    s32 limit = (u16)priority;
                    s32 score;
                    u32 rawscore;
                    score = D_800E78F2[pos >> 1][0];
                    rawscore = priority_raw[pos >> 1][0];
                    if (score < limit) {
                        priority = rawscore;
                        best = i;
                        time = D_800E78DE[pos >> 1][0];
                        age = D_800E78DA[pos >> 1][0];
                        count = 1;
                    } else if (score == limit) {
                        u32 v = D_800E78DE[pos >> 1][0];
                        count++;
                        if ((u16)v < (u16)time) {
                            age = D_800E78DA[pos >> 1][0];
                            time = v;
                            best = i;
                        } else if ((u16)v == (u16)time) {
                            s32 signedage = age_signed[pos >> 1][0];
                            u32 rawage = D_800E78DA[pos >> 1][0];
                            if (age < signedage) {
                                age = rawage;
                                best = i;
                            }
                        }
                    }
                }
            }
            i++;
        } while ((u8)i < n);
    }
    if ((u8)result == 99) {
        result = best;
        {
            u32 q = (u8)count;
            if (q == 0)
                result = (u8)D_800FB578;
        }
    }
    {
        s32 n = D_800FB578;
        if ((u8)result < n) {
            i = 0;
            if (n > 0) {
                u32 one = 1;
                u32 mask;
                s32 limit;
                mask = D_800D4F0C;
                limit = n;
                do {
                    u32 idx = (u8)i;
                    if (!(mask & (one << (((idx | 32u) ^ 32u) & 63u))))
                        pre_row[idx][1] = age_row[idx][0] + 1;
                    i++;
                } while ((u8)i < limit);
            }
            {
                u32 raw;
                D_800E78DA[(u8)result * 27][0] = 0;
                /* The next global read follows the age reset. */
                __asm__("" : : : "memory");
                raw = D_8010A3D7;
                D_800E7902[(u8)result * 27][0] = 0;
                D_800E78F6[(u8)result * 27][0] = 0;
                D_800E78F2[(u8)result * 27][0] = (s8)raw;
            }
        }
    }
    return (u8)result;
}
