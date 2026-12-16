#include "common.h"

extern u16 D_800C7D72[];
extern u16 D_800C7D7C[];
extern s32 func_8001E6B8(s32);
extern void func_8005A1F0(u32, u32);
extern void func_800AB620(s32);

#define SCRATCH_BYTE(index, offset) \
    ({ register u32 p __asm__("$2")=(u32)(index); \
       __asm__("" : "=r"(p) : "0"(p)); \
       p = (u32)scratch+p; \
        *(u8 *)(p+(offset)); })

#define SCRATCH_SELECTED(index, offset) \
    ({ register u32 p __asm__("$2")=(u32)scratch+(u32)(index); \
        *(u8 *)(p+(offset)); })

void func_80058FCC(u8 *record, u32 extra)
{
    /* The retail frame leaves eight bytes between the argument area
     * and saved registers. Their original purpose is unknown. */
    struct {
        u32 reserved[2];
    } frame;
    register u32 side = record[0x398];
    register s32 own;
    s32 difference;
    register u8 *scratch = (u8 *)0x1F800000;
    u8 mode;
    register s32 selected __asm__("$18");
    register u32 current;
    register u32 opponent __asm__("$6");
    u8 after;
    register u32 score;
    register s32 i;
    register s32 amount;
    s32 value;

    own = side & 0xFF;
    difference = (((u8 *)0x1F800000)[own + 0x2D1] -
                ((u8 *)0x1F800000)[(side ^ 1) + 0x2D1]) + (s32)(extra & 0xFF);
    if (difference >= 0) {
        mode = *(u8 *)0x1F8002E2;
        if (mode == 1 || (selected = 0, mode == 4)) {
            selected = own;
        }
        current = record[0x398];
        if (*(u8 *)((current | (u32)scratch) + 0x2D1) + (s32)(extra & 0xFF) < 8 &&
            (opponent = SCRATCH_BYTE((current ^ 1), 0x2D1), i = 0, opponent < 8U)) {
            amount = 0;
            if (opponent != 0) {
                register s32 bound __asm__("$4")=opponent;
                do {
                    register s32 next = amount+8;

                    amount = next-i;
                    i++;
                } while (i < bound);
            }
            {
                register s32 base = difference+0xE4B;

                func_800AB620(amount+base);
            }
            if (difference != 0) {
                after = record[0x398];
                if (selected != after) {
                    func_8005A1F0(SCRATCH_BYTE((after ^ 1), 0x2DD), 0xFD6);
                    if (difference >= 4) {
                        value = func_8001E6B8(2) + 0xE93;
                    } else if (func_8001E6B8(2) != 0) {
                        value = D_800C7D72[difference];
                    } else {
                        value = 0xE90;
                    }
                } else if (difference >= 4) {
                    func_8005A1F0(SCRATCH_SELECTED(selected, 0x2DD), 0x1006);
                    value = func_8001E6B8(3) + 0xE85;
                } else if (func_8001E6B8(2) != 0) {
                    if (difference == 0) {
                        value = 0xE8F;
                    } else if (difference == 3) {
                        func_800AB620(0xE8C);
                        func_8005A1F0(SCRATCH_BYTE(record[0x398], 0x2DD), 0xFD6);
                        value = 0xE8D;
                    } else {
                        func_8005A1F0(SCRATCH_BYTE(record[0x398], 0x2DD), 0xFD6);
                        value = difference + 0xE89;
                    }
                } else {
                    func_800AB620(0xE88);
                    func_8005A1F0(SCRATCH_BYTE(record[0x398], 0x2DD), 0xFD6);
                    value = 0xE89;
                }
                goto submit;
            }
        } else {
            score = SCRATCH_BYTE(record[0x398], 0x2D1);
            {
                register s32 lowExtra = extra&0xFF;
                if ((s32)score + lowExtra < 0x10) {
                    register s32 base = lowExtra+0xE6F;

                    func_800AB620(score + base);
                    value = *(u16 *)((u32)D_800C7D7C + (u32)func_8001E6B8(5) * 2U);
submit:
                    func_800AB620(value);
                }
            }
        }
    }

    /* Reserve the measured space without emitting a stack access. */
    __asm__ volatile ("" : "=m"(frame));
}
