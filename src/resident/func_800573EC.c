#include "common.h"

extern s16 D_800E6B84;
extern u8 D_8010A3AE;
extern u8 D_8010A323, D_800FF748[], D_8010C330[];
extern u16 D_800C7D64[], D_800C7D68[];
extern s32 func_8001E6B8(s32);
extern void func_800AB620(s32);

/* s0 is live caller state, not an ordinary argument.  s1, s2, and ra
 * are real incoming values restored after this function's work and calls.
 * The portable byte-addressed reference treats s0 as explicit machine state. */
register u32 native_s0 __asm__("$16");
register u32 native_s1 __asm__("$17");
register u32 native_s2 __asm__("$18");
register u32 native_ra __asm__("$31");

#define BYTE(p, off) (*(u8 *)((p) + (off)))
#define scratch ((u8 *)native_s1)
#define base ((u8 *)native_s2)
#define ACTOR_BYTE(off) (*(u8 *)(native_s0 + (off)))
#define STATE_BYTE(off) (*(u8 *)(base + (off)))
#define LOOKUP_BIT() ((*(u32 *)(D_8010C330 + ACTOR_BYTE(0x392) * 12 + ACTOR_BYTE(0x398) * 264) >> 4) & 1)

void func_800573EC(void)
{
    s32 early_mode = D_800E6B84;
    /* These four words are the native saved register values, not padding. */
    struct {
        u32 s0;
        u32 s1;
        u32 s2;
        u32 ra;
    } saved;
    register u32 side __asm__("$2");
    register u32 own_address;
    saved.s2 = native_s2;
    native_s2 = (u32)D_800FF748;
    saved.s1 = native_s1;
    native_s1 = 0x1f800000;
    saved.ra = native_ra;
    saved.s0 = native_s0;
    if (early_mode == 0) {
        if (D_8010A323 != 0) {
            func_800AB620(0xd23);
            goto restore_s0;
        }
        {
            s32 draw = func_8001E6B8(4);
            register s32 sound __asm__("$4") = 0xd23;
            if (draw == 0)
                sound = (D_8010A3AE & 3) | 0xd24;
            func_800AB620(sound);
        }
    }
    side = ACTOR_BYTE(0x398);
    own_address = side | (u32)scratch;
    side = (u32)scratch + (side ^ 1);
    if ((s32)BYTE((u8 *)own_address, 0x2d1) -
        (s32)BYTE((u8 *)side, 0x2d1) >= 0) {
        switch (STATE_BYTE(0xac4f)) {
        case 12:
            if (func_8001E6B8(3) != 0)
                func_800AB620(0xcd3);
            break;
        case 4: case 6:
            if (func_8001E6B8(4) == 0) {
                if (LOOKUP_BIT() == 0 && ACTOR_BYTE(0x3ac) == 0) {
                    func_800AB620(0xcda);
                } else {
                    u32 raw = *(u32 *)(D_8010C330 +
                        ACTOR_BYTE(0x392) * 12 + ACTOR_BYTE(0x398) * 264);
                    u32 flag;
                    flag = (raw >> 4) & 1;
                    if (flag == 1 && ACTOR_BYTE(0x3ac) == 1)
                        func_800AB620(0xcde);
                }
            }
            break;
        case 7:
            if (func_8001E6B8(4) == 0) {
                if (LOOKUP_BIT() == 0 && ACTOR_BYTE(0x3ac) == 0) {
                    func_800AB620(0xcdb);
                } else {
                    u32 raw = *(u32 *)(D_8010C330 +
                        ACTOR_BYTE(0x392) * 12 + ACTOR_BYTE(0x398) * 264);
                    u32 flag;
                    flag = (raw >> 4) & 1;
                    if (flag == 1 && ACTOR_BYTE(0x3ac) == 1)
                        func_800AB620(0xcdc);
                }
            } else if (func_8001E6B8(2) == 0) {
                func_800AB620(0xcdd);
            }
            break;
        case 10:
            if (func_8001E6B8(2) == 0) {
                s32 value = func_8001E6B8(2);
                func_800AB620(*(u16 *)((u32)D_800C7D64 + ((u32)value << 1)));
                goto restore_s0;
            }
            break;
        case 11:
            if (func_8001E6B8(2) == 0) {
                func_800AB620(0xcec);
                goto restore_s0;
            }
            break;
        case 0:
            if (func_8001E6B8(8) == 0) {
                s32 value = func_8001E6B8(2);
                func_800AB620(*(u16 *)((u32)D_800C7D68 + ((u32)value << 1)));
                goto restore_s0;
            }
            break;
        }
    }
    STATE_BYTE(0xac66)++;
restore_s0:
    native_ra = saved.ra;
    native_s2 = saved.s2;
    native_s1 = saved.s1;
    native_s0 = saved.s0;
}
