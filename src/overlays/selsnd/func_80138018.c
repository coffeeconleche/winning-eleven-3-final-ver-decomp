#include "common.h"

/* PsyQ GCC binds these registers to the native entry context. SavedAbi
 * preserves the caller's words while the body uses those same registers.
 * On the reference path the two words that can affect behavior are explicit
 * parameters; other native register bookkeeping is unnecessary. The empty
 * asm expressions only tie already initialized values to their input.
 * Reference helper adapters must preserve their own native volatile-register
 * context: func_8006EC80 can use its incoming a1 and t5 when given an
 * unsupported value. The adapter also maps guest memory and callbacks. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define NATIVE_ABI 1
#define MATCH_REG(name) __asm__(name)
#define MATCH_ASM __asm__
#define MATCH_VOLATILE_ASM __asm__ volatile
typedef u32 GuestAddress;
#else
#define NATIVE_ABI 0
#define MATCH_REG(name)
#define MATCH_ASM(...)
#define MATCH_VOLATILE_ASM(...)
typedef unsigned long long GuestAddress;
#endif
typedef struct { u8 pad0; u8 unk1; u8 pad2[8]; u8 unkA; u8 padB[2]; u8 unkD; u8 padE[8]; u8 unk16; u8 pad17[2]; u8 unk19; } Node;
typedef struct { u8 pad[2]; u8 unk2, unk3, unk4, unk5, unk6; } Settings;
#if NATIVE_ABI
extern u16 D_800AD638, D_8010A5A4;
extern u8 D_8010A320, D_8010A321, D_8010A322, D_8010A368, D_8010A369;
extern Settings D_8010A5A8;
extern u8 D_8010A5AA, D_8010A5AB, D_8010A5AC;
extern u8 D_800FF748[];
#else
/* The reference memory adapter must expose the same overlapping objects. */
extern u16 D_800AD638;
struct ReferenceMemory {
    u8 prefix[0xABD8];
    u8 state0, state, state2;
    u8 before_368[0xAC20 - 0xABDB];
    u8 flag368, flag369;
    u8 before_event[0xAE5C - 0xAC22];
    u16 event;
    u8 before_settings[2];
    Settings settings;
};
extern struct ReferenceMemory reference_memory;
#define D_800FF748 ((u8 *)&reference_memory)
#define D_8010A320 (reference_memory.state0)
#define D_8010A321 (reference_memory.state)
#define D_8010A322 (reference_memory.state2)
#define D_8010A368 (reference_memory.flag368)
#define D_8010A369 (reference_memory.flag369)
#define D_8010A5A4 (reference_memory.event)
#define D_8010A5A8 (reference_memory.settings)
#define D_8010A5AA (D_8010A5A8.unk2)
#define D_8010A5AB (D_8010A5A8.unk3)
#define D_8010A5AC (D_8010A5A8.unk4)
#endif
#if NATIVE_ABI
extern u16 scratch_timer __asm__("0x1F800294");
#else
#define scratch_timer (*(u16 *)0x1F800294)
#endif
extern void func_800171C4(u32), func_800171FC(u32), func_8004FD14(u32);
extern s32 func_800174E0(u32, s32, s32), func_8004FB68(u32), func_8004FBC4(u32);
extern void func_8001CEE0(u32, u32, u32, s32, s32, u32, u32, u32);
extern Node *func_8001D004(u32);
extern u32 func_8006EC80(u32);
extern void func_8006FA60(s32, s32), func_8006FAA8(s32, s32), func_8006FAF4(s32, s32, s32);
extern void func_8006FEA8(void), func_8006FF48(u32);
extern s32 func_8006FFC4(void);
extern void func_800A97A0(u32), func_800A984C(u32), func_800AB1A8(u32), func_800AB620(u32);
#if NATIVE_ABI
/* Native incoming preserved-register context. */
register u32 incoming_s3 MATCH_REG("$19");
register u32 incoming_s4 MATCH_REG("$20");
register u32 incoming_s5 MATCH_REG("$21");
register u32 incoming_s6 MATCH_REG("$22");
register u32 incoming_s7 MATCH_REG("$23");
register u32 incoming_fp MATCH_REG("$30");
register u32 incoming_ra MATCH_REG("$31");
register u32 incoming_s0 MATCH_REG("$16");
register u32 incoming_s1 MATCH_REG("$17");
register u32 incoming_s2 MATCH_REG("$18");
#endif


#if NATIVE_ABI
void func_80138018(void)
#else
void func_80138018_reference(u32 incoming_s1, u32 incoming_s2)
#endif
{
    s32 entry_state = D_8010A321;
#if NATIVE_ABI
    struct SavedAbi {
        u32 s0;
        volatile u32 s1, s2, s3, s4, s5, s6, s7, fp, ra;
    } saved;
#else
    u32 incoming_s0, incoming_s3, incoming_s4, incoming_s5, incoming_s7;
#endif
    register u8 *base MATCH_REG("$30");
    register Settings *settings MATCH_REG("$22");
    register u32 draw_arg0 MATCH_REG("$4");
    register u32 draw_arg1;
    register u32 draw_arg2;
    register s32 draw_arg3 MATCH_REG("$7");
    s32 var_a0_2;
    s32 var_a0_4;
    register s32 var_a1_2;
    register u32 switch_selection MATCH_REG("$4");
    s32 var_a2;
    register u32 decrement_byte_11;
    s32 temp_v0_11;
    register u32 decrement_byte_12;
    s32 temp_v0_12;
    register u32 decrement_byte_13;
    s32 temp_v0_13;
    s32 temp_v0_7;
    s32 temp_v1_3;
    s32 var_a0;
    register s32 var_a1_3 MATCH_REG("$5");
    register u32 var_s1 MATCH_REG("$17");
    register u32 var_s1_2 MATCH_REG("$17");
    register u32 active_colour MATCH_REG("$19");
    register u32 inactive_colour MATCH_REG("$18");
    register u32 var_s1_3 MATCH_REG("$17");
    register u32 normal_colour;
    register u32 choice_arg;
    register u32 var_s2 MATCH_REG("$18");
    u16 temp_v0;
    u16 temp_v0_3;
    u16 var_a1;
    register u32 draw_id;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    u32 var_a0_6;
    register u32 var_a0_7;
    s32 pressed;
    u8 temp_a0_4;
    u8 temp_a0_5;
    u8 temp_a0_6;
    u8 temp_a0_7;
    u8 temp_a0_8;
    u8 temp_a0_9;
    register u32 temp_v0_5;
    register u32 temp_v0_6 MATCH_REG("$2");
    register u32 var_v0;
    register u32 old_volume;
    register u32 incremented MATCH_REG("$2");
    register u32 increment_arg;
    register u32 wrapped_selection;
    register s32 toggle_value;
    register s32 adjustment_selection;
    register s32 adjustment_one;
    register s32 four;
    u32 state_after;
    register u32 stride3 MATCH_REG("$16");
    register u32 index3;
    register u32 next_key;
    Node *temp_node;
    register Node *temp_s0 MATCH_REG("$16");
    register Node *temp_s0_2 MATCH_REG("$16");
    register Node *temp_s0_3 MATCH_REG("$16");
    register Node *temp_s0_4 MATCH_REG("$16");
    register Node *temp_v0_14 MATCH_REG("$16");
    register Node *temp_v0_2 MATCH_REG("$16");
    register u32 first_value;
    Node *raw_pointer;
    register Node *temp_v0_4 MATCH_REG("$16");

#if NATIVE_ABI
    saved.s6 = incoming_s6;
    settings = &D_8010A5A8;
    saved.fp = incoming_fp;
    base = D_800FF748;
    saved.s7 = incoming_s7;
    incoming_s7 = 1;
    saved.ra = incoming_ra;
    saved.s5 = incoming_s5;
    saved.s4 = incoming_s4;
    saved.s3 = incoming_s3;
    saved.s2 = incoming_s2;
    saved.s1 = incoming_s1;
    saved.s0 = incoming_s0;
#else
    settings = &D_8010A5A8;
    base = D_800FF748;
    incoming_s7 = 1;
#endif
    if (entry_state == incoming_s7) goto block_10;
    if (entry_state < 2) {
        if (entry_state == 0) goto block_7;
        goto native_restore;
    }
    if (entry_state == 2) goto block_26;
    if (entry_state == 3) goto block_124;
    goto native_restore;
block_7:
    if (*(u8 *)0x1F800298 != 5) {
        goto block_9;
    }
    D_8010A369 = 0;
    D_8010A368 = 0;
block_9:
    D_800AD638 = 0;
    scratch_timer = 0;
    func_800AB620(0x11);
    var_v0 = D_8010A321 + 1;
    goto block_130;
block_10:
    if (*(u8 *)0x1F800298 != 4) {
        goto block_12;
    }
    temp_v0 = scratch_timer;
    scratch_timer = (u16) (temp_v0 + 1);
    if (temp_v0 < 0xAU) {
        goto block_131;
    }
block_12:
    draw_arg0 = 1;
    draw_arg1 = 0x2006;
    draw_arg2 = 0;
    draw_arg3 = -4;
    MATCH_ASM("" : "=r"(draw_arg0), "=r"(draw_arg1), "=r"(draw_arg2), "=r"(draw_arg3) : "0"(draw_arg0), "1"(draw_arg1), "2"(draw_arg2), "3"(draw_arg3));
    incoming_s2 = 7;
    func_8001CEE0(draw_arg0, draw_arg1, draw_arg2, draw_arg3, 0, incoming_s2, 0, incoming_s7);
    func_8001CEE0(2, 0x2007, 0, -4, incoming_s2, incoming_s2, 0, incoming_s7);
    draw_arg0 = 3;
    draw_arg1 = 0x2008;
    draw_arg2 = 0;
    draw_arg3 = -4;
    MATCH_ASM("" : "=r"(draw_arg0), "=r"(draw_arg1), "=r"(draw_arg2), "=r"(draw_arg3) : "0"(draw_arg0), "1"(draw_arg1), "2"(draw_arg2), "3"(draw_arg3));
    incoming_s5 = 0xE;
    func_8001CEE0(draw_arg0, draw_arg1, draw_arg2, draw_arg3, incoming_s5, incoming_s2, 0, incoming_s7);
    draw_arg0 = 4;
    draw_arg1 = 0x2009;
    draw_arg2 = 0;
    draw_arg3 = -4;
    MATCH_ASM("" : "=r"(draw_arg0), "=r"(draw_arg1), "=r"(draw_arg2), "=r"(draw_arg3) : "0"(draw_arg0), "1"(draw_arg1), "2"(draw_arg2), "3"(draw_arg3));
    incoming_s4 = 0x15;
    func_8001CEE0(draw_arg0, draw_arg1, draw_arg2, draw_arg3, incoming_s4, incoming_s2, 0, incoming_s7);
    draw_arg0 = 5;
    draw_arg1 = 0x200A;
    draw_arg2 = 0;
    draw_arg3 = -4;
    MATCH_ASM("" : "=r"(draw_arg0), "=r"(draw_arg1), "=r"(draw_arg2), "=r"(draw_arg3) : "0"(draw_arg0), "1"(draw_arg1), "2"(draw_arg2), "3"(draw_arg3));
    incoming_s3 = 0x1C;
    func_8001CEE0(draw_arg0, draw_arg1, draw_arg2, draw_arg3, incoming_s3, incoming_s2, 0, incoming_s7);
    func_8001CEE0(6, 0x200B, 0, -4, 0, incoming_s2, 0, 0);
    draw_arg0 = 0xA;
    draw_arg1 = 0x2001;
    draw_arg2 = 0;
    draw_arg3 = 0;
    MATCH_ASM("" : "=r"(draw_arg0), "=r"(draw_arg1), "=r"(draw_arg2), "=r"(draw_arg3) : "0"(draw_arg0), "1"(draw_arg1), "2"(draw_arg2), "3"(draw_arg3));
    incoming_s0 = 8;
    func_8001CEE0(draw_arg0, draw_arg1, draw_arg2, draw_arg3, 0, incoming_s0, 0, incoming_s7);
    draw_arg0 = 0xB;
    draw_arg1 = 0x2002;
    draw_arg2 = 0;
    draw_arg3 = 0;
    MATCH_ASM("" : "=r"(draw_arg0), "=r"(draw_arg1), "=r"(draw_arg2), "=r"(draw_arg3) : "0"(draw_arg0), "1"(draw_arg1), "2"(draw_arg2), "3"(draw_arg3));
    incoming_s1 = 0x85;
    func_8001CEE0(draw_arg0, draw_arg1, draw_arg2, draw_arg3, incoming_s4, incoming_s0, incoming_s1, incoming_s7);
    func_8001CEE0(0xC, 0x2004, 0, 0, incoming_s3, incoming_s0, incoming_s1, incoming_s7);
    func_8001CEE0(0xD, 0x2013, 0, 0, 0, incoming_s0, incoming_s0, 0);
    draw_arg0 = 0x10;
    draw_arg1 = 0x200D;
    draw_arg2 = 0;
    draw_arg3 = 0;
    MATCH_ASM("" : "=r"(draw_arg0), "=r"(draw_arg1), "=r"(draw_arg2), "=r"(draw_arg3) : "0"(draw_arg0), "1"(draw_arg1), "2"(draw_arg2), "3"(draw_arg3));
    incoming_s1 = 0x81;
    func_8001CEE0(draw_arg0, draw_arg1, draw_arg2, draw_arg3, 0, incoming_s0, incoming_s1, incoming_s7);
    func_8001CEE0(0x11, 0x200E, 0, 0, incoming_s2, incoming_s0, incoming_s1, incoming_s7);
    func_8001CEE0(0x12, 0x200F, 0, 0, incoming_s5, incoming_s0, incoming_s1, incoming_s7);
    func_8001CEE0(0x13, 0x2010, 0, 0, incoming_s4, incoming_s0, incoming_s1, incoming_s7);
    func_8001CEE0(0x14, 0x2011, 0, 0, incoming_s3, incoming_s0, incoming_s1, incoming_s7);
    func_8001CEE0(0x15, 0x2012, 0, 0, 0, incoming_s0, incoming_s1, 0);
    func_8001CEE0(0x20, 0x200C, 0, 0, 0, incoming_s0, 0, incoming_s7);
    func_8001CEE0(0x25, 0x2000, 0, 0, 0, incoming_s0, 0, incoming_s7);
    func_8001CEE0(0x26, 0x2019, 0, 0, 0, 9, 0, incoming_s7);
    raw_pointer = func_8001D004(0x2001);
    first_value = D_8010A5AA;
    MATCH_ASM("" : "=r"(first_value) : "0"(first_value));
    temp_v0_2 = raw_pointer;
    temp_v0_2->unk1 = (s8) ((s32) (first_value * 0xB) / 4);
    temp_v0_2->unkD = (s8) ((s32) (D_8010A5AB * 0xB) / 4);
    temp_v0_2->unk19 = (s8) ((s32) (D_8010A5AC * 0xB) / 4);
    var_s1_2 = 0;
    if ((u16) D_800AD638 >= 3U) {
        goto block_19;
    }
    active_colour = 0x80;
    inactive_colour = 0x81;
loop_14:
    if ((var_s1_2 & 0xFF) != D_800AD638) {
        goto block_16;
    }
    temp_node = func_8001D004(0x2001);
    next_key = 0x2000;
    MATCH_ASM("" : "=r"(next_key) : "0"(next_key));
    index3 = var_s1_2 & 0xFF;
    stride3 = index3 << 1;
    stride3 += index3;
    ((Node *)((stride3 << 2) + (GuestAddress)temp_node))->unkA = 0x70;
    temp_node = func_8001D004(next_key);
    stride3 <<= 3;
    temp_s0 = (Node *)(stride3 + (GuestAddress)temp_node);
    temp_s0->unkA = active_colour;
    temp_s0->unk16 = active_colour;
    goto block_17;
block_16:
    temp_node = func_8001D004(0x2001);
    next_key = 0x2000;
    MATCH_ASM("" : "=r"(next_key) : "0"(next_key));
    index3 = var_s1_2 & 0xFF;
    stride3 = index3 << 1;
    stride3 += index3;
    ((Node *)((stride3 << 2) + (GuestAddress)temp_node))->unkA = 0x71;
    temp_node = func_8001D004(next_key);
    stride3 <<= 3;
    temp_s0_2 = (Node *)(stride3 + (GuestAddress)temp_node);
    temp_s0_2->unkA = inactive_colour;
    temp_s0_2->unk16 = inactive_colour;
block_17:
    var_s1_2 += 1;
    normal_colour = 0x82;
    if ((u32) (var_s1_2 & 0xFF) < 3U) {
        goto loop_14;
    }
    goto block_20;
block_19:
    func_8006FA60(D_800AD638 + 8, 0x84);
    normal_colour = 0x82;
block_20:
    choice_arg = D_800AD638;
    var_s1_3 = 0;
    func_8006FA60(choice_arg + 1, normal_colour);
    func_8006FA60(D_800AD638 + 0x10, 0x80);
loop_21:
    draw_id = 0x20;
    if ((var_s1_3 & 0xFF) != D_800AD638) {
        goto block_23;
    }
    var_a1 = var_s1_3 & 0xFF;
    var_a2 = 0x86;
    goto block_24;
block_23:
    var_a1 = var_s1_3 & 0xFF;
    var_a2 = 0x87;
block_24:
    MATCH_ASM("" : "=r"(draw_id) : "0"(draw_id));
    var_s1_3 += 1;
    func_8006FAF4(draw_id, var_a1, var_a2);
    if ((u32) (var_s1_3 & 0xFF) < 6U) {
        goto loop_21;
    }
    func_8006FAA8(0xB, (settings->unk5 ^ 1) + 0x2002);
    func_8006FAA8(0xC, settings->unk6 + 0x2004);
    state_after = *(volatile u8 *)(base + 0xABD9);
    D_800AD638 = 0;
    base[0xABD9] = (u8) (state_after + 1);
    goto native_restore;
block_26:
    var_s1 = incoming_s1;
    var_s2 = incoming_s2;
    if (func_8004FB68(0) == 0) {
        goto block_131;
    }
    temp_v0_3 = func_8006EC80(func_8006FFC4());
    D_8010A5A4 = temp_v0_3;
    temp_v1_3 = temp_v0_3 & 0xFFFF;
    if (temp_v1_3 == 0x1000) {
        goto block_29;
    }
    if (temp_v1_3 != 0x4000) {
        goto block_36;
    }
block_29:
    if ((u16) D_800AD638 >= 6U) {
        goto block_35;
    }
    switch (D_800AD638) {
case 0:
case 1:
case 2:
    ((Node *)((u8 *)func_8001D004(0x2001) + (D_800AD638 * 0xC)))->unkA = 0x71;
    temp_v0_4 = func_8001D004(0x2000);
    ((Node *)((D_800AD638 * 0x18) + (GuestAddress)temp_v0_4))->unkA = 0x81;
    ((Node *)((D_800AD638 * 0x18) + (GuestAddress)temp_v0_4))->unk16 = 0x81;
    goto block_35;
case 3:
case 4:
    switch_selection = D_800AD638;
    var_a1_2 = 0x85;
    var_a0 = switch_selection + 8;
    goto block_34;
case 5:
    var_a0 = 0xD;
    var_a1_2 = 8;
    goto block_34;
    }
block_34:
    func_8006FA60(var_a0, var_a1_2);
block_35:
    func_8006FA60(D_800AD638 + 1, 0x83);
    func_8006FA60(D_800AD638 + 0x10, 0x81);
    func_8006FAF4(0x20, D_800AD638, 0x87);
block_36:
    switch (D_8010A5A4) {
    case 0x1000: goto block_47;
    case 0x4000: goto block_50;
    case 0x20: goto block_64;
    case 0x40: var_a0_2 = 0x529; goto block_65;
    case 0x2000: case 0x8000: goto block_53;
    default: goto block_66;
    }
block_47:
    if (D_800AD638 == 0) {
        goto block_49;
    }
    D_800AD638 -= 1;
    goto block_63;
block_49:
    D_800AD638 = 4;
    goto block_63;
block_50:
    if ((u16) D_800AD638 >= 4U) {
        goto block_52;
    }
    D_800AD638 += 1;
    goto block_63;
block_52:
    wrapped_selection = 0;
    MATCH_ASM("" : "=r"(wrapped_selection) : "0"(wrapped_selection));
    D_800AD638 = wrapped_selection;
    goto block_63;
block_53:
    toggle_value = D_800AD638;
    four = 4;
    if (toggle_value == four) {
        goto block_59;
    }
    if (toggle_value >= 5) {
        goto block_66;
    }
    if (toggle_value != 3) {
        goto block_66;
    }
    temp_v0_5 = settings->unk5 ^ 1;
    settings->unk5 = temp_v0_5;
    if (temp_v0_5 != 0) {
        func_800AB620(0xC);
    } else {
        func_800AB620(0xD);
    }
    var_a0_4 = 0xB;
    var_a1_3 = settings->unk5 ^ 1;
    var_a1_3 += 0x2002;
    goto block_62;
block_59:
    MATCH_ASM("" : "=r"(toggle_value) : "0"(toggle_value));
    temp_v0_6 = settings->unk6 ^ 1;
    settings->unk6 = temp_v0_6;
    if (temp_v0_6 != 0) {
        func_800AB620(4);
    } else {
        func_800AB620(5);
    }
    var_a1_3 = settings->unk6;
    var_a0_4 = 0xC;
    var_a1_3 += 0x2004;
block_62:
    func_8006FAA8(var_a0_4, var_a1_3);
block_63:
    func_800AB620(0x50D);
    goto block_66;
block_64:
    var_a0_2 = 0x528;
block_65:
    func_800AB620(var_a0_2);
    base[0xABD9] = (u8) (base[0xABD9] + 1);
block_66:
    temp_v0_7 = func_8006FFC4();
    if (temp_v0_7 == 1) {
        goto block_73;
    }
    if (temp_v0_7 >= 2) {
        goto block_70;
    }
    var_a0_6 = incoming_s1 & 0xFF;
    if (temp_v0_7 == 0) {
        goto block_72;
    }
    goto block_117;
block_70:
    var_a0_6 = incoming_s1 & 0xFF;
    if (temp_v0_7 == 2) {
        goto block_74;
    }
    goto block_117;
block_72:
    var_s1 = 0;
    var_s2 = 1;
    goto block_116;
block_73:
    var_s1 = 1;
    goto block_75;
block_74:
    var_s1 = 0;
block_75:
    var_s2 = 2;
    goto block_116;
block_76:
    pressed = func_800174E0(var_a0_6, 1, 0x2000);
    var_a0_7 = var_s1 & 0xFF;
    if (pressed == 0) {
        goto block_93;
    }
    temp_s0_3 = func_8001D004(0x2001);
    adjustment_selection = D_800AD638;
    adjustment_one = 1;
    if (adjustment_selection == adjustment_one) {
        goto block_86;
    }
    if (adjustment_selection >= 2) {
        goto block_81;
    }
    var_a0_7 = var_s1 & 0xFF;
    if (adjustment_selection == 0) {
        goto block_83;
    }
    goto block_93;
block_81:
    var_a0_7 = var_s1 & 0xFF;
    if (adjustment_selection == 2) {
        goto block_89;
    }
    goto block_93;
block_83:
    old_volume = settings->unk2;
    if (old_volume >= 0x20U) {
        goto block_92;
    }
    incremented = old_volume + 1;
    settings->unk2 = incremented;
    increment_arg = incremented & 0xFF;
    temp_a0 = increment_arg;
    if (temp_a0 >= 0x20U) {
        goto block_92;
    }
    func_800A97A0(temp_a0 >> 1);
    temp_s0_3->unk1 = (s8) ((s32) (settings->unk2 * 0xB) / 4);
    goto block_92;
block_86:
    old_volume = settings->unk3;
    if (old_volume >= 0x20U) {
        goto block_92;
    }
    incremented = old_volume + 1;
    settings->unk3 = incremented;
    increment_arg = incremented & 0xFF;
    temp_a0_2 = increment_arg;
    if (temp_a0_2 >= 0x20U) {
        goto block_92;
    }
    func_800AB1A8(temp_a0_2 >> 1);
    temp_s0_3->unkD = (s8) ((s32) (settings->unk3 * 0xB) / 4);
    goto block_92;
block_89:
    old_volume = settings->unk4;
    if (old_volume >= 0x20U) {
        goto block_92;
    }
    incremented = old_volume + 1;
    settings->unk4 = incremented;
    increment_arg = incremented & 0xFF;
    temp_a0_3 = increment_arg;
    if (temp_a0_3 >= 0x20U) {
        goto block_92;
    }
    func_800A984C(temp_a0_3 >> 1);
    temp_s0_3->unk19 = (s8) ((s32) (settings->unk4 * 0xB) / 4);
block_92:
    var_a0_7 = var_s1 & 0xFF;
block_93:
    MATCH_VOLATILE_ASM("");
    if (func_800174E0(var_a0_7, 1, 0x8000) == 0) {
        goto block_115;
    }
    temp_s0_4 = func_8001D004(0x2001);
    adjustment_selection = D_800AD638;
    adjustment_one = 1;
    if (adjustment_selection == adjustment_one) {
        goto block_105;
    }
    if (adjustment_selection >= 2) {
        goto block_98;
    }
    if (adjustment_selection == 0) {
        goto block_100;
    }
    var_s1 += 1;
    goto block_116;
block_98:
    if (adjustment_selection == 2) {
        goto block_110;
    }
    var_s1 += 1;
    goto block_116;
block_100:
    decrement_byte_11 = settings->unk2;
    temp_v0_11 = decrement_byte_11 & 0xFF;
    if (temp_v0_11 == 0) {
        goto block_104;
    }
    if ((temp_v0_11 - 1) & 7) {
        goto block_103;
    }
    temp_a0_4 = decrement_byte_11 - 1;
    settings->unk2 = temp_a0_4;
    func_800A97A0((u32) (temp_a0_4 & 0xFF) >> 1);
    var_s1 += 1;
    goto block_116;
block_103:
    temp_a0_5 = decrement_byte_11 - 1;
    settings->unk2 = temp_a0_5;
    func_800A97A0((u32) (temp_a0_5 & 0xFF) >> 1);
block_104:
    temp_s0_4->unk1 = (s8) ((s32) (settings->unk2 * 0xB) / 4);
    goto block_115;
block_105:
    decrement_byte_12 = settings->unk3;
    temp_v0_12 = decrement_byte_12 & 0xFF;
    if (temp_v0_12 == 0) {
        goto block_109;
    }
    if ((temp_v0_12 - 1) & 7) {
        goto block_108;
    }
    temp_a0_6 = decrement_byte_12 - 1;
    settings->unk3 = temp_a0_6;
    func_800AB1A8((u32) (temp_a0_6 & 0xFF) >> 1);
    var_s1 += 1;
    goto block_116;
block_108:
    temp_a0_7 = decrement_byte_12 - 1;
    settings->unk3 = temp_a0_7;
    func_800AB1A8((u32) (temp_a0_7 & 0xFF) >> 1);
block_109:
    temp_s0_4->unkD = (s8) ((s32) (settings->unk3 * 0xB) / 4);
    goto block_115;
block_110:
    decrement_byte_13 = settings->unk4;
    temp_v0_13 = decrement_byte_13 & 0xFF;
    if (temp_v0_13 == 0) {
        goto block_114;
    }
    if ((temp_v0_13 - 1) & 7) {
        goto block_113;
    }
    temp_a0_8 = decrement_byte_13 - 1;
    settings->unk4 = temp_a0_8;
    func_800A984C((u32) (temp_a0_8 & 0xFF) >> 1);
    var_s1 += 1;
    goto block_116;
block_113:
    temp_a0_9 = decrement_byte_13 - 1;
    settings->unk4 = temp_a0_9;
    func_800A984C((u32) (temp_a0_9 & 0xFF) >> 1);
block_114:
    temp_s0_4->unk19 = (s8) ((s32) (settings->unk4 * 0xB) / 4);
block_115:
    var_s1 += 1;
block_116:
    var_a0_6 = var_s1 & 0xFF;
block_117:
    MATCH_VOLATILE_ASM("");
    if (var_a0_6 < (u32) (var_s2 & 0xFF)) {
        goto block_76;
    }
    if (D_8010A5A4 == 0x1000) {
        goto block_120;
    }
    if (D_8010A5A4 != 0x4000) {
        goto block_131;
    }
block_120:
    choice_arg = D_800AD638;
    incremented = choice_arg < 3U;
    choice_arg += 8;
    if (!incremented) {
        goto block_122;
    }
    ((Node *)((u8 *)func_8001D004(0x2001) + (D_800AD638 * 0xC)))->unkA = 0x70;
    temp_v0_14 = func_8001D004(0x2000);
    ((Node *)((D_800AD638 * 0x18) + (GuestAddress)temp_v0_14))->unkA = 0x80;
    ((Node *)((D_800AD638 * 0x18) + (GuestAddress)temp_v0_14))->unk16 = 0x80;
    goto block_123;
block_122:
    func_8006FA60(choice_arg, 0x84);
block_123:
    func_8006FA60(D_800AD638 + 1, 0x82);
    func_8006FA60(D_800AD638 + 0x10, 0x80);
    func_8006FAF4(0x20, D_800AD638, 0x86);
    goto native_restore;
block_124:
    if (func_8004FBC4(0) == 0) {
        goto block_131;
    }
    func_8004FD14(1);
    if (*(u8 *)0x1F800298 != 4) {
        goto block_127;
    }
    *(s8 *)0x1F800330 = 0;
    func_800171C4(0x10);
    func_800171FC(0);
    D_8010A322 = 0;
    goto native_restore;
block_127:
    func_8006FEA8();
    if (*(u8 *)0x1F8002A1 != incoming_s7) {
        goto block_128;
    }
    func_8006FF48(0xC);
block_128:
    var_v0 = 1;
    D_8010A320 = 0;
block_130:
    D_8010A321 = var_v0;
block_131:
    goto native_restore;
native_restore:
#if NATIVE_ABI
    incoming_ra = saved.ra;
    incoming_fp = saved.fp;
    incoming_s7 = saved.s7;
    incoming_s6 = saved.s6;
    incoming_s5 = saved.s5;
    incoming_s4 = saved.s4;
    incoming_s3 = saved.s3;
    incoming_s2 = saved.s2;
    incoming_s1 = saved.s1;
    incoming_s0 = saved.s0;
#endif
    return;
}
