#include "common.h"

/* The union holds the dispatch byte and, later, the input halfword: their
 * lifetimes do not overlap. PsyQ GCC 2.7.2 allocates the native frame for
 * this form. Empty asm ties initialized values to their original registers;
 * the reference path removes those ties and implements the same operations.
 * The reference adapter supplies the scratch bytes, the overlapping Fields20
 * object, and callbacks with their native side effects. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define NATIVE_MATCH 1
#define MATCH_REG(name) __asm__(name)
#define MATCH_ASM __asm__
#else
#define NATIVE_MATCH 0
#define MATCH_REG(name)
#define MATCH_ASM(...)
#endif

typedef struct { u16 halves[4]; u8 bytes[12]; } Fields20;

extern void func_800171C4(u32), func_800171DC(void), func_800171FC(u32);
extern void func_8005C49C(void), func_80096050(void), func_800AB620(u32);
extern u32 func_8006EE60(u32);
extern s32 func_8006F07C(u32), func_8006F0DC(u32, u32);
extern void func_8018EC3C(u8, s32);
extern void func_80193FB4(u8, u16, u32, u16, u16, u8, u8, u16, u16,
                          u16, u16, u8, u8, u8, u32, u8, u8);
extern void func_801940EC(u8, u32, Fields20 *, u8, u16, u8);
extern u32 func_801C6B34(void);
extern void func_801C84E8(void), func_801C88BC(u8, u8), func_801C98F8(u8);
#if NATIVE_MATCH
extern volatile u8 scratch_state __asm__("0x1F80029B");
#else
#define scratch_state (*(volatile u8 *)(scratch + 0x29B))
#endif
extern u16 D_800AD638;
extern u8 D_8010865C;
extern s8 D_8010A322;
extern s8 D_8010A368;
extern s8 D_8010A369;
extern s16 D_8010A370;
extern s16 D_8010A374;
extern s16 D_8010A378;
extern s16 D_8010A37C;
extern s16 D_8010A37E;
extern s16 D_8010A380;
extern s16 D_8010A38C;
extern s16 D_8010A5A4;
extern u8 D_801D8B15;
extern s8 D_801D8B17;
#if NATIVE_MATCH
extern s16 D_801D8DA8;
extern s16 D_801D8DAA;
extern s16 D_801D8DAC;
extern s16 D_801D8DAE;
extern s8 D_801D8DB0;
extern s8 D_801D8DB1;
extern s8 D_801D8DB2;
extern s8 D_801D8DB3;
extern s8 D_801D8DB4;
extern s8 D_801D8DB5;
extern s8 D_801D8DB6;
extern s8 D_801D8DB7;
extern s8 D_801D8DB8;
extern s8 D_801D8DB9;
extern s8 D_801D8DBA;
extern s8 D_801D8DBB;
#else
extern Fields20 reference_descriptor;
#define D_801D8DA8 (*(s16 *)&reference_descriptor.halves[0])
#define D_801D8DAA (*(s16 *)&reference_descriptor.halves[1])
#define D_801D8DAC (*(s16 *)&reference_descriptor.halves[2])
#define D_801D8DAE (*(s16 *)&reference_descriptor.halves[3])
#define D_801D8DB0 (*(s8 *)&reference_descriptor.bytes[0])
#define D_801D8DB1 (*(s8 *)&reference_descriptor.bytes[1])
#define D_801D8DB2 (*(s8 *)&reference_descriptor.bytes[2])
#define D_801D8DB3 (*(s8 *)&reference_descriptor.bytes[3])
#define D_801D8DB4 (*(s8 *)&reference_descriptor.bytes[4])
#define D_801D8DB5 (*(s8 *)&reference_descriptor.bytes[5])
#define D_801D8DB6 (*(s8 *)&reference_descriptor.bytes[6])
#define D_801D8DB7 (*(s8 *)&reference_descriptor.bytes[7])
#define D_801D8DB8 (*(s8 *)&reference_descriptor.bytes[8])
#define D_801D8DB9 (*(s8 *)&reference_descriptor.bytes[9])
#define D_801D8DBA (*(s8 *)&reference_descriptor.bytes[10])
#define D_801D8DBB (*(s8 *)&reference_descriptor.bytes[11])
#endif
extern s32 D_801DA058;
extern s32 D_801DA060;
extern s32 D_801DA064;
extern s8 D_801DA068;
extern s8 D_801DA069;
extern s8 D_801DA06A;
extern s8 D_801DA06B;
extern u8 D_801DA330;
#if NATIVE_MATCH
extern volatile u8 animation_reload __asm__("D_801DA330");
#else
#define animation_reload (*(volatile u8 *)&D_801DA330)
#endif
extern s8 D_801DA5C8;
extern s16 D_801DA5D0;
extern s16 D_801DA5D2;
extern s16 D_801DA5D4;
extern s16 D_801DA5D6;

#if NATIVE_MATCH
void func_801C62E0(void) {
    u8 *scratch = (u8 *)0x1F800000;
#else
static s16 reference_s16(u32 value) {
    u16 bits = (u16)value;
    return bits < 0x8000U ? (s16)bits : (s16)((s32)bits - 0x10000);
}
void func_801C62E0_reference(u8 *scratch) {
#endif
    s16 *descriptor = &D_801D8DA8;
    s32 var_a0;
    register union { u8 state; u16 input; } dispatch;
    s32 temp_v1_3;
    s32 temp_v1_4;
    register s32 var_v0_2;
    register u32 initial_frame;
    register u32 current_frame;
    register s32 direction MATCH_REG("$2");
    s32 var_v0_4;
    s32 var_v1;
    register u32 temp_v1_2;
    register u32 one;
    register u8 var_v0 MATCH_REG("$2");
    register u32 cursor;
    register volatile u32 sound MATCH_REG("$4");
    register s16 *scroll_down MATCH_REG("$5");
    register s16 *scroll_up MATCH_REG("$6");
    register s32 scroll_old MATCH_REG("$2");
    register s32 scroll_copy MATCH_REG("$5");
    register s32 limit MATCH_REG("$4");
    register s32 bound;
    register s16 *reset_scroll;
    register u32 var_v0_3;
    u8 var_v1_2;

    dispatch.state = *(scratch + 0x29B);
    switch (dispatch.state) {                              /* switch 1; irregular */
    case 0x0:                                       /* switch 1 */
        one = 1;
        temp_v1_2 = D_800AD638;
        MATCH_ASM("" : "=r"(one), "=r"(temp_v1_2) : "0"(one), "1"(temp_v1_2));
        D_801DA5D4 = 1;
        D_801DA5D6 = 0xB;
        D_801D8B17 = 0;
        D_801DA5C8 = one;
        D_801DA06B = 0;
        D_801DA069 = 0;
        D_801DA06A = 0;
        D_801DA068 = 0;
        D_801DA5D0 = 0;
        D_801DA5D2 = 0;
        *(u8 *)(scratch + 0x330) = one;
        *(u8 *)(scratch + 0x2A2) = 0x81;
        *(s8 *)(scratch + 0x1EC) = 0;
        D_800AD638 = 0;
        D_801D8B15 = 0;
        D_801DA060 = 0;
        D_801DA058 = 0;
        D_8010A5A4 = 0;
        D_801DA064 = (s32) temp_v1_2;
        func_801C98F8(1);
        func_80096050();
        func_8005C49C();
        D_8010A370 = -0x134;
        D_8010A374 = -0xC4;
        D_8010A378 = 0x76C;
        D_8010A368 = one;
        D_8010A380 = 0;
        D_8010A37E = 0;
        D_8010A37C = 0;
        D_8010A38C = 0x1000;
        D_8010A369 = 0;
        func_80193FB4(5, 0x9001, 0, 0, 0, 0x16, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
        func_80193FB4(6, 0x9002, 0, 0, 0, 0x16, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
        func_801C88BC(0, 0);
        *descriptor = -0x43;
        D_801D8DAA = -0x47;
        D_801D8DAC = 0xE9;
        D_801D8DAE = 0x7B;
        D_801D8DB2 = 0;
        D_801D8DB1 = 0;
        D_801D8DB0 = 0;
        D_801D8DB5 = 0;
        D_801D8DB4 = 0;
        D_801D8DB3 = 0;
        D_801D8DB8 = 0;
        D_801D8DB7 = 0;
        D_801D8DB6 = 0;
        D_801D8DBB = 0;
        D_801D8DBA = 0;
        D_801D8DB9 = 0;
        func_801940EC(2, 0x40000000, (Fields20 *)descriptor, 0, 5, 1);
        D_801D8DAA = 0x3D;
        D_801D8DAE = 0x28;
        func_801940EC(1, 0x40000000, (Fields20 *)descriptor, 0, 5, 1);
        func_80193FB4(0xC, 0x9004, 0, 0, 0, 9, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 6, 1);
        func_800171DC();
        return;
    case 0x1:                                       /* switch 1 */
        if (func_8006F07C(0x40) != 0) {
            func_800171DC();
            return;
        }
        return;
    case 0x2:                                       /* switch 1 */
#if NATIVE_MATCH
        dispatch.input = func_8006EE60(0);
#else
        dispatch.input = (u16)func_8006EE60(0);
#endif
#if NATIVE_MATCH
        D_8010A5A4 = dispatch.input;
#else
        D_8010A5A4 = reference_s16(dispatch.input);
#endif
#if NATIVE_MATCH
        temp_v1_3 = dispatch.input & 0xFFFF;
#else
        temp_v1_3 = (u16)dispatch.input;
#endif
        switch (temp_v1_3) {                        /* switch 2; irregular */
        case 0x1:                                   /* switch 2 */
            var_v0 = scratch_state;
            var_v1 = -0xA;
            goto block_35;
        case 0x2:                                   /* switch 2 */
            var_v0 = scratch_state;
            var_v1 = 0xA;
            goto block_35;
        case 0x8:                                   /* switch 2 */
            var_v0 = scratch_state;
            var_v1 = 1;
            goto block_35;
        case 0x4:                                   /* switch 2 */
            var_v0 = scratch_state;
            var_v1 = -1;
block_35:
            D_801DA058 = var_v1;
            MATCH_ASM("" : "=r"(var_v0) : "0"(var_v0) : "memory");
            scratch_state = (u8) (var_v0 + 1);
            break;
        case 0x1000:                                /* switch 2 */
            cursor = D_800AD638;
            sound = 0x50D;
            if (cursor != 0) {
                cursor -= 1;
                MATCH_ASM("" : "=r"(cursor) : "0"(cursor));
                var_v0 = D_801D8B15 - 1;
                D_800AD638 = cursor;
                goto block_45;
            }
            MATCH_ASM("" : "=r"(sound) : "0"(sound));
            scroll_down = &D_801DA5D2;
            scroll_old = *scroll_down;
            cursor = scroll_old;
            if (scroll_old != 0) {
                cursor -= 1;
                var_v0 = D_801D8B15;
                sound = 0x50D;
#if NATIVE_MATCH
                *scroll_down = cursor;
#else
                *scroll_down = reference_s16(cursor);
#endif
                var_v0 -= 1;
                goto block_45;
            }
            break;
        case 0x4000:                                /* switch 2 */
            cursor = D_800AD638;
            if (cursor < 0xAU) {
                cursor += 1;
                var_v0 = D_801D8B15;
                D_800AD638 = cursor;
                sound = 0x50D;
                goto block_44;
            }
            scroll_up = &D_801DA5D2;
            bound = 0x16;
            scroll_old = *scroll_up;
            limit = D_801DA5D6;
            scroll_copy = scroll_old;
            MATCH_ASM("" : "=r"(bound), "=r"(scroll_old), "=r"(limit), "=r"(scroll_copy)
                    : "0"(bound), "1"(scroll_old), "2"(limit), "3"(scroll_copy));
            bound -= limit;
            if (scroll_old < bound) {
                cursor = scroll_copy + 1;
                var_v0 = D_801D8B15;
                sound = 0x50D;
#if NATIVE_MATCH
                *scroll_up = cursor;
#else
                *scroll_up = reference_s16(cursor);
#endif
block_44:
                var_v0 += 1;
block_45:
                D_801D8B15 = var_v0;
                func_800AB620(sound);
            }
            break;
        case 0x2000:                                /* switch 2 */
            if ((u8) D_801D8B15 < 0xBU) {
                D_800AD638 = 0xA;
                D_801D8B15 = 0x15;
                D_801DA5D2 = 0xB;
                func_800AB620(0x50D);
            }
            break;
        case 0x8000:                                /* switch 2 */
            reset_scroll = &D_801DA5D2;
            if (*reset_scroll != 0) {
                *reset_scroll = 0;
                D_801D8B15 = 0;
                D_800AD638 = 0;
                func_800AB620(0x50D);
            }
            break;
        case 0x20:                                  /* switch 2 */
            func_800AB620(0x528);
            D_8010A322 = 0;
            var_a0 = 0xA;
            goto block_52;
        case 0x40:                                  /* switch 2 */
            func_800AB620(0x529);
            var_a0 = 0x63;
block_52:
            func_800171FC(var_a0);
            break;
        }
        func_801C84E8();
        return;
    case 0x3:
        initial_frame = D_801DA330;
        if (initial_frame != 0) {
            var_v0_2 = initial_frame < 0x27U;
            goto block_57;
        }
        direction = D_801DA058;
        if (direction < 0) {
            var_v0_3 = 0x27;
            goto block_63;
        }
        var_v0_2 = animation_reload < 0x27U;
block_57:
        if (var_v0_2 == 0) {
            direction = D_801DA058;
            if (direction > 0) {
                D_801DA330 = 0;
                goto block_64;
            }
        } else {
            direction = D_801DA058;
        }
        current_frame = D_801DA330;
        if (direction < 0) {
            var_v0_3 = current_frame - 1;
        } else {
            var_v0_3 = current_frame + 1;
        }
block_63:
        D_801DA330 = var_v0_3;
block_64:
        if (D_801DA330 == 0x23) {
            var_v1_2 = 0x24;
            if (D_801DA058 < 0) {
                var_v1_2 = 0x22;
            }
            D_801DA330 = var_v1_2;
        }
        func_801C98F8(0);
        if (D_801DA058 != 0) {
            if (D_801DA058 < 0) {
                var_v0_4 = D_801DA058 + 1;
            } else {
                var_v0_4 = D_801DA058 - 1;
            }
            D_801DA058 = var_v0_4;
            if (var_v0_4 == 0) {
                goto block_73;
            }
        } else {
block_73:
            *(scratch + 0x29B) = (u8) (*(scratch + 0x29B) - 1);
            return;
        }
        break;
    case 0xA:                                       /* switch 1 */
        temp_v1_4 = func_801C6B34() & 0xFF;
        if (temp_v1_4 != 1) {
            if ((temp_v1_4 >= 2) && (temp_v1_4 == 2)) {
                D_8010865C |= 2;
                goto block_78;
            }
        } else {
block_78:
            func_801C88BC(0, 0);
            D_801D8B17 = 0;
            func_8018EC3C(0x1F, 0);
            func_801C84E8();
            func_800171FC(2);
            return;
        }
        break;
    case 0x63:                                      /* switch 1 */
        if (func_8006F0DC(0x40, 1) != 0) {
            *(scratch + 0x2A2) = 0;
            *(scratch + 0x330) = 0;
            func_800171C4(0x10);
            func_800171FC(0);
            D_8010A322 = 0;
        }
        break;
    }
}
