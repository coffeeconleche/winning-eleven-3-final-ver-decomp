#include "common.h"

extern u16 D_800E6B76, D_800E6B4C;
extern volatile u16 D_800E6B34;
extern u8 D_800CE868[], D_800CE86A[], D_800CE86C[];
extern s16 D_800EF898[];
extern void func_800BCEB8(s16, s16);
extern void func_800BCEF8(s16, s16, u16, u16);
extern void func_800AAB74(void);

#define FIRST(offset) (*(s16 *)(D_800CE868 + (offset)))
#define SECOND(offset) (*(s16 *)(D_800CE86A + (offset)))
#define GROUP(offset) ((D_800CE86C + 3)[offset])
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))

void func_800ABE7C(s32 command)
{
    u32 current = D_800E6B76;
    u32 offset;
    u32 group;
    s16 *active;
    if (current == 0x204)
        return;

    /* The stored index is a halfword. Read it again before each lookup. */
    offset = (u32)command - 0x500U;
    D_800E6B34 = offset;
    if (command < 0x800) {
        if (command >= 0x5DC)
            return;
        offset = D_800E6B34 * 8U;
        group = GROUP(offset);
        if (group != 0) {
            s32 previous;
            active = D_800EF898;
            previous = D_800EF898[group];
            if (previous != 9999) {
                offset = (u32)(previous * 8);
                func_800BCEB8(FIRST(offset), SECOND(offset));
            }
            offset = D_800E6B34 * 8U;
            func_800BCEF8(FIRST(offset), SECOND(offset),
                         D_800CE86C[offset], (D_800CE86C + 1)[offset]);
            {
                u16 id = D_800E6B34;
                offset = id * 8U;
                active[GROUP(offset)] = id;
            }
        } else {
            func_800BCEB8(FIRST(offset), SECOND(offset));
            offset = D_800E6B34 * 8U;
            func_800BCEF8(FIRST(offset), SECOND(offset),
                         D_800CE86C[offset], (D_800CE86C + 1)[offset]);
        }
        return;
    }
    if (current == 0x14E8)
        return;
    /* Keep the second state comparison after the first branch. */
    KEEP(current);
    if (current == 0x201)
        return;
    D_800E6B4C = 0;
    D_800E6B76 = 0;
    func_800AAB74();
}
