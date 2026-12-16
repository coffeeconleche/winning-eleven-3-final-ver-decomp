#include "common.h"

/* The native path retains measured register and ordering constraints.
 * They contain no instructions and tie initialized values. The reference
 * path evaluates the same operations without those constraints; its adapter
 * supplies the scratch bytes, shared globals and callback side effects.
 * Word-view rendering callbacks reflect this caller's native argument words;
 * the reference adapter performs the callee's observed narrowing. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define NATIVE_MATCH 1
#define MATCH_REG(name) __asm__(name)
#define MATCH_ASM __asm__
#define MATCH_VOLATILE_ASM __asm__ volatile
#define RECORD_AT(base, index) (Record12 *)(((index) * 0xC) + (u32)(base))
#define SCRATCH_S8_2A2 (*(s8 *)0x1F8002A2)
#define SCRATCH_U8_2A2 (*(u8 *)0x1F8002A2)
#define SCRATCH_S8_330 (*(s8 *)0x1F800330)
#else
#define NATIVE_MATCH 0
#define MATCH_REG(name)
#define MATCH_ASM(...)
#define MATCH_VOLATILE_ASM(...)
#define RECORD_AT(base, index) (Record12 *)((base) + ((index) * 0xC))
#define SCRATCH_S8_2A2 (*(s8 *)(scratch + 0x2A2))
#define SCRATCH_U8_2A2 (*(u8 *)(scratch + 0x2A2))
#define SCRATCH_S8_330 (*(s8 *)(scratch + 0x330))
#endif

typedef struct { u16 halves[4]; u8 bytes[12]; } Fields20;
typedef struct { u8 prefix[8]; u16 x; u8 suffix[2]; } Record12;
extern u8 D_8010A5B1, D_801D4298, D_801D429C[];
extern u8 *D_801D5848[];
extern Fields20 D_801D8D78;
extern u8 *func_8001D004(u16);
extern void func_8018E538(u32), func_801C3888(s32);
#if NATIVE_MATCH
extern void func_80193FB4(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
#else
extern void reference_80193FB4(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
#define func_80193FB4 reference_80193FB4
#endif
extern void func_801941E0(u8, u32, Fields20 *, u8, u16, u8);
#if NATIVE_MATCH
extern void func_801942E0(u32, u8 *, s32, s32, s32, u32, u32, u32, u32, u32, u32, u32);
#else
extern void reference_801942E0(u32, u8 *, s32, s32, s32, u32, u32, u32, u32, u32, u32, u32);
#define func_801942E0 reference_801942E0
#endif
#if NATIVE_MATCH
extern s8 state_signed __asm__("D_801D429C+1");
extern s8 state_reload __asm__("D_801D429C+1");
extern volatile u8 state_unsigned __asm__("D_801D429C+1");
extern volatile u8 scratch_alpha __asm__("0x1F8002A2");
extern s8 selection_signed __asm__("D_801D4298");
#define STATE_STORE(value) (state_signed = (value))
#else
static s32 reference_signed_byte(u8 value) {
    return value < 0x80U ? (s32)value : (s32)value - 0x100;
}
#define state_signed reference_signed_byte(D_801D429C[1])
#define state_reload reference_signed_byte(D_801D429C[1])
#define state_unsigned (*(volatile u8 *)&D_801D429C[1])
#define scratch_alpha (*(volatile u8 *)(scratch + 0x2A2))
#define selection_signed reference_signed_byte(D_801D4298)
#define STATE_STORE(value) (D_801D429C[1] = (u8)(value))
#endif
#define STATE state_signed
#if NATIVE_MATCH
u8 func_801C405C(u32 arg0) {
#else
u8 func_801C405C_reference(u32 arg0, u8 *scratch) {
#endif
    register Fields20 *descriptor = &D_801D8D78;
    register u32 literal2;
    register u32 literal3 MATCH_REG("$3");
    register u32 position;
    register u32 offset MATCH_REG("$3");
    register u32 entry_flags;
    register s32 entry_state;
    volatile u8 sp48;
    u8 sp50;
    u8 sp58;
    register u32 var_s5 MATCH_REG("$21");
    register u32 var_s6 MATCH_REG("$22");
    u16 temp_v0;
    u16 temp_v0_3;
    u16 temp_v1_4;
    u16 temp_v1_6;
    register s32 temp_a0 MATCH_REG("$4");
    register s32 temp_a0_2;
    register u8 *last_record MATCH_REG("$2");
    s32 temp_s0;
    s32 temp_s0_3;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_v1_7;
    register s32 branch_state MATCH_REG("$3");
    register s32 fade_state MATCH_REG("$2");
    register s32 branch_test MATCH_REG("$2");
    register s32 negative_base MATCH_REG("$3");
    register s32 positive_base MATCH_REG("$2");
    register s32 var_s0 MATCH_REG("$16");
    register s32 var_s0_2 MATCH_REG("$16");
    register s32 var_s0_3 MATCH_REG("$16");
    register s32 var_s0_4 MATCH_REG("$16");
    s32 var_s0_5;
    register s32 var_s0_6;
    s32 var_s4;
    register s32 var_s4_2;
    register s32 frame_state;
    register s32 frame_width;
    register u8 var_v0_2;
    register u32 final_state MATCH_REG("$3");
    register u32 signed_bits MATCH_REG("$2");
    register u8 *temp_t0 MATCH_REG("$8");
    register u8 *temp_v0_2 MATCH_REG("$8");
    register Record12 *temp_v1 MATCH_REG("$3");
    register Record12 *temp_v1_2 MATCH_REG("$3");
    register Record12 *temp_v1_3 MATCH_REG("$3");
    register Record12 *temp_v1_5 MATCH_REG("$3");

    entry_flags = D_8010A5B1;
    entry_state = STATE;
    sp48 = arg0;
    MATCH_VOLATILE_ASM("" : "=r"(entry_flags), "=r"(entry_state)
                     : "0"(entry_flags), "1"(entry_state), "m"(sp48) : "memory");
    sp58 = 0;
    SCRATCH_S8_2A2 = 0;
    MATCH_ASM("" : "=r"(entry_flags) : "0"(entry_flags) : "memory");
    sp50 = (u8) ((u32) (entry_flags & 0xC) >> 2);
    if (entry_state == -1) {

        func_8018E538(0);
        SCRATCH_S8_330 = 0;
        func_80193FB4(0x36, 0x3003, 0, 0, 0x40, 0x18, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 5, 0);
        if (sp48 != 0) {
            STATE_STORE(0);
        } else {
            STATE_STORE(0x1E);
        }
        descriptor->halves[1] = 0x4E;
        descriptor->halves[2] = 2U;
        descriptor->halves[3] = 2U;
        descriptor->bytes[9] = 0x20;
        descriptor->bytes[6] = 0x20;
        descriptor->bytes[3] = 0x20;
        descriptor->bytes[0] = 0x20;
        descriptor->bytes[10] = 0x20;
        descriptor->bytes[7] = 0x20;
        descriptor->bytes[4] = 0x20;
        descriptor->bytes[1] = 0x20;
        descriptor->halves[0] = 0;
        descriptor->bytes[11] = 0x60;
        descriptor->bytes[8] = 0x60;
        descriptor->bytes[5] = 0x60;
        descriptor->bytes[2] = 0x60;
    }
    MATCH_ASM("" : "=r"(descriptor) : "0"(descriptor));
    if (STATE < 0x10) {
        var_s4 = 0x40 - (STATE * 4);
    } else {
        var_s4 = 0;
    }
    MATCH_ASM("" : "=r"(var_s4) : "0"(var_s4));
    temp_t0 = func_8001D004(0x7000);
    var_s0 = 0;
    do {
        temp_v1 = RECORD_AT(temp_t0, (var_s0 & 0xFF));
        var_s0 += 1;
        temp_v1->x = (u16) ((var_s4 & 0xFF) + 0x68);
    } while ((u32) (var_s0 & 0xFF) < 3U);
    var_s0_2 = 3;
    offset = var_s4 & 0xFF;
    literal2 = 0xFF80;

    position = literal2 - offset;
    do {
        temp_v1_2 = RECORD_AT(temp_t0, (var_s0_2 & 0xFF));
        var_s0_2 += 1;
        temp_v1_2->x = position;
    } while ((u32) (var_s0_2 & 0xFF) < 6U);
    var_s0_3 = 6;
    offset = var_s4 & 0xFF;
    literal2 = 0xFFA8;

    position = literal2 - offset;
    do {
        temp_v1_3 = RECORD_AT(temp_t0, (var_s0_3 & 0xFF));
        var_s0_3 += 1;
        temp_v1_3->x = position;
    } while ((u32) (var_s0_3 & 0xFF) < 9U);
    temp_a0 = var_s4 & 0xFF;

    literal3 = 0xFFA3;

    temp_v1_4 = literal3 - temp_a0;
    literal2 = 0xFFAB;

    temp_v0 = literal2 - temp_a0;
    var_s0_4 = 0xE;
    (*(u16 *)(temp_t0 + 0x8C)) = temp_v1_4;
    (*(u16 *)(temp_t0 + 0x74)) = temp_v1_4;
    (*(u16 *)(temp_t0 + 0xA4)) = temp_v0;
    (*(u16 *)(temp_t0 + 0x98)) = temp_v0;
    (*(u16 *)(temp_t0 + 0x80)) = temp_v0;
    position = temp_a0 + 0x65;
    do {
        temp_v1_5 = RECORD_AT(temp_t0, (var_s0_4 & 0xFF));
        var_s0_4 += 1;
        temp_v1_5->x = position;
    } while ((u32) (var_s0_4 & 0xFF) < 0x11U);
    func_80193FB4(2, 0x7000, 0, 0, 0, 9, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 4, 1);
    last_record = func_8001D004(0x7003);
    temp_v0_2 = last_record;
    temp_a0_2 = var_s4 & 0xFF;
    MATCH_VOLATILE_ASM("" : : "r"(last_record), "r"(temp_v0_2), "r"(temp_a0_2));
    literal2 = 0xFF9C;
    MATCH_ASM("" : "=r"(literal2) : "0"(literal2));
    temp_v0_3 = literal2 - temp_a0_2;
    literal3 = 0xFF94;

    temp_v1_6 = literal3 - temp_a0_2;
    (*(u16 *)(temp_v0_2 + 0x2C)) = temp_v0_3;
    (*(u16 *)(temp_v0_2 + 0x8)) = temp_v0_3;
    (*(u16 *)(temp_v0_2 + 0x20)) = temp_v1_6;
    (*(u16 *)(temp_v0_2 + 0x14)) = temp_v1_6;
    func_80193FB4(1, 0x7003, 0, 0, 0, 0x1A, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 4, 1);
    if (STATE >= 0x11) {
        var_s0_5 = 0x40;
    } else {
        var_s0_5 = -0x80 - (STATE * 4);
    }

    temp_s0 = var_s0_5 & 0xFF;
    temp_s3 = sp50 | 0xFC;
    func_80193FB4(0x37, 0x3000, 0x01000000, 0, 0, 0xD, temp_s3, 0x1000, 0x1000, 0, 0, temp_s0, temp_s0, temp_s0, 0, 6, 1);
    func_80193FB4(0x38, 0x3001, 0x01000000, 0, 0, 0xE, temp_s3, 0x1000, 0x1000, 0, 0, temp_s0, temp_s0, temp_s0, 0, 6, 1);
    func_80193FB4(0x39, 0x3002, 0x01000000, 0, 0, 0xF, temp_s3, 0x1000, 0x1000, 0, 0, temp_s0, temp_s0, temp_s0, 0, 6, 1);
    branch_state = STATE;
    MATCH_ASM("" : "=r"(branch_state) : "0"(branch_state));
    if (branch_state < 0x10) {
        var_s0_6 = branch_state * 0x10;
        if (sp50 == 1) {
            var_s5 = 0x70000000;
            var_s6 = 0x70000000;
        } else {
            var_s5 = 0x50000000;
            var_s6 = 0x50000000;
        }
        func_801C3888(0xA);
    } else {
        branch_test = branch_state < 0x17;

        if (branch_test) {
            SCRATCH_U8_2A2 = 0x80;
            if (sp50 == 1) {
                fade_state = state_reload;

                temp_v1_7 = (fade_state - 0x13) * 0x10;
                if (fade_state < 0x14) {
                    var_s0_6 = temp_v1_7 - 0x50;
                } else {
                    positive_base = 0xB0;

                    var_s0_6 = positive_base - temp_v1_7;
                }
            } else {
                negative_base = -0x10;
                MATCH_ASM("" : "=r"(negative_base) : "0"(negative_base));
                fade_state = state_reload;

                var_s0_6 = negative_base - ((fade_state - 0x10) * 0x10);
            }
            var_s6 = 0x40000000;
            var_s5 = 0;
            func_801C3888(selection_signed);
        } else {
            SCRATCH_U8_2A2 = 0x80;
            var_s0_6 = 0x80;
            var_s6 = 0x40000000;
            var_s5 = 0;
        }
    }
    {
        register u32 first_sprite  = 0xA;
        register u32 first_key  = 0x7002;
        register u32 first_word  = var_s5;
        register u32 first_origin  = 0;
        register u32 tile  = 12;
        register u32 scale  = 0x1000;
        register u32 color MATCH_REG("$16") = var_s0_6 & 0xFF;
        register u32 group MATCH_REG("$19") = 4;
        register u32 enabled MATCH_REG("$18") = 1;
        register u32 loop_scale;
        register u32 loop_color;
        register u32 loop_group MATCH_REG("$23");
        register u32 loop_enabled;
        MATCH_ASM("" : "=r"(first_sprite), "=r"(first_key), "=r"(first_word), "=r"(first_origin)
                : "0"(first_sprite), "1"(first_key), "2"(first_word), "3"(first_origin));
        MATCH_ASM("" : "=r"(tile), "=r"(scale), "=r"(color), "=r"(group), "=r"(enabled)
                : "0"(tile), "1"(scale), "2"(color), "3"(group), "4"(enabled));
        func_80193FB4(first_sprite, first_key, first_word, first_origin, 0, tile, 0, scale, scale, 0, 0, color, color, color, 0, group, enabled);
        func_80193FB4(0x14, 0x7001, var_s6, 0, 0, tile, 0, scale, scale, 0, 0, color, color, color, 0, group, enabled);
        var_s4_2 = 0;
        loop_scale = 0x1000;
        loop_color = color;
        loop_group = 4;
        loop_enabled = 1;
        MATCH_ASM("" : "=r"(loop_scale), "=r"(loop_color), "=r"(loop_group), "=r"(loop_enabled)
                : "0"(loop_scale), "1"(loop_color), "2"(loop_group), "3"(loop_enabled));
        do {
            temp_s0_3 = var_s4_2 & 0xFF;
            func_80193FB4(temp_s0_3 + 0xB, temp_s0_3 + 0x700C, var_s5, 0, 0, 0xC, 0, loop_scale, loop_scale, 0, 0, loop_color, loop_color, loop_color, 0, loop_group, loop_enabled);
            func_80193FB4(temp_s0_3 + 0x15, temp_s0_3 + 0x7004, var_s6, 0, 0, 0xC, 0, loop_scale, loop_scale, 0, 0, loop_color, loop_color, loop_color, 0, loop_group, loop_enabled);
            var_s4_2 += 1;
        } while ((u32) (var_s4_2 & 0xFF) < 8U);
    }
    frame_state = STATE;

    if (frame_state >= 0xE) {
        frame_state -= 0xE;
        descriptor->halves[2] = (u16) ((frame_state * 0x27) + 8);
        MATCH_VOLATILE_ASM("" : : : "memory");
        frame_state = state_reload;
    }
    if (frame_state >= 0x16) {
        frame_width = frame_state - 0x16;

        descriptor->halves[3] = (u16) ((frame_width * 4) + 2);
    }
    if ((u16) descriptor->halves[2] >= 0x140U) {
        descriptor->halves[2] = 0x140U;
    }
    if ((u16) descriptor->halves[3] >= 0x22U) {
        descriptor->halves[3] = 0x22U;
    }
    func_801941E0(0, 0, descriptor, 0, 2, STATE >= 0xE);
    if (sp48 != 0) {
        var_v0_2 = state_unsigned + 1;
    } else {
        var_v0_2 = state_unsigned - 1;
    }
    state_unsigned = var_v0_2;
    final_state = state_unsigned;
    if (final_state >= 0x1FU) {
        signed_bits = (u32)final_state << 24;

        {
        register u32 screen_index MATCH_REG("$4") = 0;
#if NATIVE_MATCH
        if ((s32)signed_bits < 0) {
#else
        if ((signed_bits & 0x80000000U) != 0) {
#endif
            MATCH_VOLATILE_ASM("" : "=r"(screen_index) : "0"(screen_index));
            screen_index = 0;
            func_8018E538(screen_index);
            temp_s4 = sp50 | 0xFC;
            func_80193FB4(0x37, 0x3000, 0x01000000, 0, 0, 0xD, temp_s4, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 6, 1);
            func_80193FB4(0x38, 0x3001, 0x01000000, 0, 0, 0xE, temp_s4, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 6, 1);
            func_80193FB4(0x39, 0x3002, 0x01000000, 0, 0, 0xF, temp_s4, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 6, 1);
        } else {
            register s32 coordinate;

            coordinate = -0x9C;
            MATCH_ASM("" : "=r"(coordinate) : "0"(coordinate));
            scratch_alpha = 0x80;
            MATCH_VOLATILE_ASM("" : : "m"(scratch_alpha) : "memory");
            func_801942E0(screen_index, D_801D5848[D_801D4298], coordinate, 0x3E, 0x138, 0, 0, 0, 0, 3, 1, 1);
        }
        }
        STATE_STORE(-1);
        sp58 = 1;
    }
    return sp58;
}
