#include "common.h"

/* Resident actor/related-record update, 0x80040DD4..0x80041898 (2756 bytes).
 * The three known calls pass an actor and mode 0, 1 or 2; the implementation
 * retains the complete incoming word and the observed low-byte dispatch.
 * Actor/record field meanings remain provisional. Guest pointers designate
 * valid aligned game storage; no full record layout or ownership is implied.
 *
 * Matching profile: GCC 2.7.2.SN16.3.7.0003, -quiet -O2 -G0.
 * Fixed registers, empty initialized-value handoffs and scheduling fences
 * preserve measured allocation/load/callback order. They emit no instructions
 * and are matching aids, not a claim of recovered original source.
 * Wide signed products are narrowed to their low word, then added unsigned;
 * distance comparisons interpret that wrapping sum as a signed word.
 *
 * Only the marked /736 block uses the previously documented old-CC1 scalar
 * union workaround. With its initialized HI/LO handoff, words.low projects
 * hardware HI in this pinned compiler; ordinary C would read the LOW word.
 * The correct reciprocal reference for every signed word n is:
 *   h = (s32)(((long long)n * (s32)0xB21642C9u) >> 32);
 *   q = ((h + n) >> 9) - (n >> 31);
 * WE3_PORTABLE_DIVISION and other compilers use ordinary n / 736 instead.
 * A future native backend must also replace PS1 register constraints/accesses.
 */

#define SQUARE_SUM(a,b) ((s32)((u32)((long long)(a)*(a))+(u32)((long long)(b)*(b))))
#define SCRATCH_DISTANCE(page) ({ register u32 first __asm__("$2"); \
    register u32 second __asm__("$3"); \
    register s32 delta __asm__("$2"); \
    register u32 x2; \
    register u32 z2; \
    register s32 sum __asm__("$2"); \
    first=FIELD(page,u16 *,0xF0); \
    second=FIELD(page,u16 *,0x36); \
    __asm__("" : : "r"(first), "r"(second)); \
    delta=(s16)first-(s16)second; \
    x2=(u32)((long long)delta*delta); \
    first=FIELD(page,u16 *,0xF4); \
    second=FIELD(page,u16 *,0x66); \
    __asm__("" : : "r"(first), "r"(second)); \
    delta=(s16)first-(s16)second; \
    __asm__("" : : "r"(delta)); \
    z2=(u32)((long long)delta*delta); \
    __asm__("" : : "r"(x2), "r"(z2)); \
    sum=(s32)(x2+z2); \
    sum; \
    })
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr)+(offset)))

/* Same storage-free partial view used by func_80052D90. */
typedef struct {
    u8 unknown000[0x38D];
    u8 byte38D;
    u8 unknown38E[0xB];
    u8 byte399;
    u8 unknown39A;
    u8 byte39B;
    u8 unknown39C[4];
    u32 word3A0;
    u8 unknown3A4[0x24];
    s16 half3C8;
} Resident3EF94View;
extern void func_800171C4(u32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E6B8(s32);
extern void func_800492FC(u8 *);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_800512B8(u8 *, u32);
extern u32 func_80052720(u8 *, u8 *);
extern u8 func_80052D90(Resident3EF94View *);
extern void func_80056240(u8 *);
extern void func_80057370(void);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern s32 func_8005C7A0(u32);
extern void func_80089D00(u8 *, u32, s32, s32);
extern s32 func_8009462C(u8 *, u32, u32, s32, s32);
extern u8 D_800FF748[];

void func_80040DD4(u8 *actor, s32 mode) {
    register s32 related_z;
    s32 related_x;
    register s32 companion_z;
    register s32 companion_x;
    register s32 z_raw __asm__("$2");
    s32 actor_x;
    s32 final_actor_x;
    s32 goal_x;
    s32 x_magnitude;
    s32 related_magnitude;
    s32 z_limit_check;
    s32 final_z_magnitude;
    s32 z_magnitude;
    s32 saved_heading;
    register s32 value __asm__("$2");
    register s32 loaded __asm__("$3");
    register s32 bound __asm__("$4");
    register u32 call_a0 __asm__("$4");
    register u32 call_a1 __asm__("$5");
    register u32 call_a2 __asm__("$6");
    register s32 call_a3 __asm__("$7");
    register u32 index_raw;
    register s32 index_shifted;
    register s32 index_signed;
    register s32 record_index;
    register u32 record_offset __asm__("$2");
    register s32 reciprocal __asm__("$3");
    union { long long full; struct { u32 low; s32 product_high; } words; } reciprocal_product;
    s32 product_high;
    s32 heading_x;
    s32 heading_z;
    register u32 side;
    s32 dx_companion;
    s32 dz_companion;
    s32 x_offset;
    s32 dx_reference;
    s32 dz_reference;
    s32 dx_actor;
    s32 dz_actor;
    register s32 level_coordinate;
    register s32 work __asm__("$16");
    register s32 adjustment;
    s32 updated;
    s32 goal_gap;
    register s32 dispatch_mode;
    s32 random_offset;
    register s32 updated_byte;
    register u32 next_state;
    register u8 *scratch;
    register u32 heading_difference;
    register u32 half_heading;
    register u32 heading __asm__("$19");
    register u8 *address __asm__("$2");
    register u8 *counter;
    register u8 *bank;
    u8 association;
    register u32 current_heading;
    register u32 other_heading;
    void *related;

    register u32 entry_guard;
    entry_guard = *(u8 *)0x1F8002FC;
    bank = D_800FF748;
    scratch = (u8 *)0x1F800000;
    if (entry_guard != 0) {
        goto block_95;
    }
    x_magnitude = *(s16 *)0x1F800036;
    if (x_magnitude >= 0) {
        goto block_3;
    }
    x_magnitude = -x_magnitude;
block_3:
    if (x_magnitude < 0x3350) {
        goto block_13;
    }
    if (*(u8 *)0x1F80029A != 1) {
        goto block_13;
    }
    z_raw = *(s16 *)0x1F800066;
    z_magnitude = z_raw;
    if (z_raw >= 0) {
        goto block_7;
    }
    z_magnitude = -z_magnitude;
block_7:
    goal_gap = z_magnitude - 0x3C0;
    if (goal_gap >= 0) {
        goto block_9;
    }
    goal_gap = -goal_gap;
block_9:
    if (goal_gap >= 0x81) {
        goto block_13;
    }
    related_magnitude = FIELD(*(void **)0x1F8002F4, s16 *, 6);
    if (related_magnitude >= 0) {
        goto block_12;
    }
    related_magnitude = -related_magnitude;
block_12:
    if (z_magnitude < related_magnitude) {
        goto block_95;
    }
block_13:
    func_8005C2AC(actor, FIELD(actor, u8 *, 0x38E), FIELD(actor, u8 *, 0x390), FIELD(actor, u8 *, 0x3AA), (s32) FIELD(actor, u8 *, 0x3AC));
    updated = 0;
    if (FIELD(actor, s16 *, 0x3C8) == 0) {
        goto block_62;
    }
    if (SCRATCH_DISTANCE(scratch) >= 0x4000) {
        goto block_53;
    }
    if ((s16) FIELD(scratch, u16 *, 0x04E) < -0x9F) {
        goto block_53;
    }
    FIELD(actor, s16 *, 0x3C4) = 0;
    func_80056240(actor);
    if (FIELD(scratch, u8 *, 0x2A9) != 0) {
        goto block_20;
    }
    if ((s16) FIELD(scratch, u16 *, 0x31C) >= 0xF) {
        goto block_20;
    }
    if (FIELD(actor, u8 *, 0x38D) == FIELD(scratch, u8 *, 0x2AA)) {
        goto block_20;
    }
    mode = 0;
block_20:
    dispatch_mode = mode & 0xFF;
    if (dispatch_mode == 0) {
        goto block_24;
    }
    if (dispatch_mode < 0) {
        goto block_52;
    }
    updated = 1;
    if (dispatch_mode >= 3) {
        goto block_62;
    }
    goto block_46;
block_24:
    FIELD(actor, s16 *, 0x3C8) = 0;
    FIELD(FIELD(scratch, u8 **, 0x2F4), s16 *, 2) = (s16) ((s32) ((s16) (u16) FIELD(scratch, u16 *, 0x036) + (s16) FIELD(scratch, u16 *, 0x0F0)) >> 1);
    FIELD(FIELD(scratch, u8 **, 0x2F4), s16 *, 4) = (s16) ((s32) ((s16) FIELD(scratch, u16 *, 0x04E) + (s16) FIELD(scratch, u16 *, 0x0F2)) >> 1);
    FIELD(FIELD(scratch, u8 **, 0x2F4), s16 *, 6) = (s16) ((s32) ((s16) (u16) FIELD(scratch, u16 *, 0x066) + (s16) FIELD(scratch, u16 *, 0x0F4)) >> 1);
    if (FIELD(scratch, u8 *, 0x2A9) != 0) {
        goto block_37;
    }
    if ((s16) FIELD(scratch, u16 *, 0x31C) < 0x10) {
        goto block_36;
    }
    actor_x = FIELD(actor, s16 *, 2);
    if (FIELD(actor, u8 *, 0x399) == 0) {
        goto block_29;
    }
    if (-actor_x >= 0x1FE3) {
        goto block_30;
    }
    goto block_36;
block_29:
    if (actor_x < 0x1FE3) {
        goto block_36;
    }
block_30:
    z_limit_check = FIELD(actor, s16 *, 6);
    if (z_limit_check >= 0) {
        goto block_32;
    }
    z_limit_check = -z_limit_check;
block_32:
    if (z_limit_check >= 0x16F4) {
        goto block_36;
    }
    related = FIELD(scratch, u8 **, 0x2F4);
    heading_x = FIELD(related, s16 *, 2);
    heading_z = FIELD(related, s16 *, 6);
    goal_x = -0x33A0;
    if (FIELD(actor, u8 *, 0x399) != 0) {
        goto block_35;
    }
    goal_x = 0x33A0;
block_35:
    value = (s32)func_8005B36C(heading_x, heading_z, goal_x, 0);
    bound = 0x10;
    __asm__("" : : "r"(bound));
    work = value;
    heading = work + func_8005C7A0(bound);
    heading = func_8005B7CC(heading & 0xFF, (u32) FIELD(actor, u8 *, 0x3AA), 0x18U);
    value = func_8001E6B8(8);
    bound = 4;
    __asm__("" : : "r"(bound));
    loaded = FIELD(actor, s16 *, 0x3CA);
    value += 0x60;
    adjustment = (s32)((u32)loaded + (u32)value);
    func_8004B0F0(actor, heading & 0xFF, adjustment, func_8001E6B8(bound) + 3);
    loaded = FIELD(actor, u8 *, 0x398);
    value = 0x8EC8;
    counter = bank + loaded + value;

    *counter += 1;
    loaded = FIELD(actor, u8 *, 0x398);
    side = FIELD(actor, u8 *, 0x392);
    address = (u8 *)((u32)(loaded * 0x16) + (u32)bank);

    address += 0x88D1;

    address += side;
    *address += 1;
    loaded = FIELD(actor, u8 *, 0x38D);
    FIELD(scratch, u32 *, 0x2B0) = 4;
    FIELD(bank, u8 *, 0xAC4F) = 0xFF;
    FIELD(bank, u8 *, 0xAC4E) = loaded;
    goto block_45;
block_36:
    if (FIELD(scratch, u8 *, 0x2A9) == 0) {
        goto block_39;
    }
block_37:
    if (FIELD(((u32)scratch + FIELD(actor, u8 *, 0x398)), u8 *, 0x2CF) != 1) {
        goto block_39;
    }
    FIELD(actor, u16 *, 0x3C2) = (s16) FIELD(scratch, u8 *, 0x2A9);
block_39:
    value = func_8005C7A0(0x10);
    loaded = FIELD(actor, u8 *, 0x3AA);
    heading = loaded + value;
    if (FIELD(actor, s16 *, 0x3C2) == 0) {
        goto block_41;
    }
    adjustment = func_8001E6B8(4) + 0x48;
    random_offset = 0;
    goto block_44;
block_41:
    value = func_8001E6B8(4);
    loaded = FIELD(actor, s32 *, 0x3A0);
    value += 8;
    adjustment = (s32)((u32)loaded + (u32)value);
    if (adjustment >= 0x48) {
        goto block_43;
    }
    adjustment = 0x48;
block_43:
    random_offset = func_8001E6B8(3);
block_44:
    call_a0 = (u32)actor;

    work = heading & 0xFF;
    __asm__("" : "=r"(work) : "0"(work));
    func_8004B0F0((u8 *)call_a0, work, adjustment, random_offset);
    x_offset = func_8001E694(work, 0x200);
    saved_heading = work;
    work = (s32) (u16) FIELD(FIELD(scratch, u8 **, 0x2F4), s16 *, 2);
    work += x_offset;
    work = (s16)(u16)work;
    func_80089D00(actor, 0, (s16) work, (s16) ((u16) FIELD(FIELD(scratch, u8 **, 0x2F4), s16 *, 6) + func_8001E694(saved_heading, 0x200)));
    FIELD(scratch, u32 *, 0x2B0) = 0xA;
    loaded = 1;
    FIELD(((u32)scratch + FIELD(actor, u8 *, 0x398)), u8 *, 0x2CF) = loaded;
block_45:
    FIELD(FIELD(scratch, u8 **, 0x2F4), s8 *, 0x396) = 4;
    FIELD(scratch, u16 *, 0x31C) = (FIELD(actor, u8 *, 0x399) ^ 1) & 0xFF;
    goto block_52;
block_46:
    if (FIELD(actor, s16 *, 0x3C2) != 0) {
        goto block_51;
    }
    association = FIELD(scratch, u8 *, 0x2A9);
    if (association == 0) {
        goto block_50;
    }
    if (FIELD(((u32)scratch + FIELD(actor, u8 *, 0x398)), u8 *, 0x2CF) != 1) {
        goto block_50;
    }
    FIELD(actor, u16 *, 0x3C2) = (s16) association;
block_50:
block_51:
    FIELD(scratch, u8 *, 0x2A8) = (u8) FIELD(actor, u8 *, 0x38D);
    FIELD(FIELD(scratch, u8 **, 0x2F4), s8 *, 0x396) = 3;
    FIELD(FIELD(scratch, u8 **, 0x2F4), s8 *, 0x3B1) = 2;
    func_800512B8(actor, 1);
    FIELD(actor, s16 *, 0x3C8) = 0;
block_52:
    updated = 1;
    goto block_62;
block_53:
    current_heading = FIELD(actor, u8 *, 0x3AA);
    other_heading = FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
    __asm__("" : "=r"(current_heading) : "0"(current_heading), "r"(other_heading));
    call_a0 = current_heading & 0xFF;
    __asm__("" : "=r"(other_heading) : "0"(other_heading));
    value = other_heading - current_heading;
    heading_difference = value & 0xFF;
    call_a1 = other_heading & 0xFF;
    if (heading_difference < 0x81U) {
        goto block_55;
    }
    value = current_heading - other_heading;
    value &= 0xFF;
    half_heading = (u32)value >> 1;
    goto block_56;
block_55:
    __asm__("" : : "r"(heading_difference));
    half_heading = heading_difference >> 1;
block_56:

    heading = func_8005B7CC(call_a0, call_a1, half_heading);
    heading += func_8005C7A0(0x10);
    if (FIELD(scratch, u32 *, 0x2B0) != 4) {
        adjustment = 0;
        goto block_58;
    }
    adjustment = func_8001E6B8(0x14) - 0x18;
block_58:
    address = FIELD(scratch, u8 **, 0x2F4);

    reciprocal = (s32)0xB2160000u;
    level_coordinate = FIELD(address, s32 *, 0xC);
    __asm__("" : : "r"(reciprocal), "r"(level_coordinate));
    reciprocal |= 0x42C9;
    __asm__("" : : "r"(reciprocal));
    if (level_coordinate >= 0) {
        goto block_60;
    }
    level_coordinate = (s32)(0u-(u32)level_coordinate);
block_60:
    __asm__("" : "=r"(level_coordinate) : "0"(level_coordinate));
/* Matching-only scalar-union projection; ordinary reference follows. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
    reciprocal_product.full = (long long)level_coordinate * reciprocal;
    __asm__("" : : "x"(reciprocal_product.full));
    product_high = (s32)reciprocal_product.words.low;
    value = product_high + level_coordinate;
    value >>= 9;
    level_coordinate >>= 31;
    level_coordinate = value - level_coordinate;
    value = func_8001E6B8(level_coordinate);
#else
    value = func_8001E6B8(level_coordinate / 736);
#endif
    bound = 8;
    __asm__("" : : "r"(bound));
    work = value;
    value = func_8005C7A0(bound);

    call_a0 = (u32)actor;
    call_a1 = 0xC;
    heading &= 0xFF;
    call_a2 = heading;
    call_a3 = adjustment;
    __asm__("" : :  "r"(call_a1));
    if (!(func_8009462C((u8 *)call_a0, call_a1, call_a2, call_a3, (s16)value - work) & 0xFF)) {
        goto block_62;
    }
    value = func_8001E694((s32) heading, 0x200);
    call_a0 = heading;

    related = FIELD(scratch, u8 **, 0x2F4);
    __asm__ volatile ("");
    call_a1 = 0x200;
    __asm__("" : : "r"(call_a1));
    work = FIELD(related, u16 *, 2);

    updated = 1;
    work += value;
    work = (s16)(u16)work;
    func_80089D00(actor, 0, (s16) work, (s16) ((u16) FIELD(FIELD(scratch, u8 **, 0x2F4), s16 *, 6) + func_8001E694(call_a0, call_a1)));
    value = 0xA;
    call_a0 = (u32)actor;

    FIELD(scratch, u32 *, 0x2B0) = value;
    value = FIELD(actor, u8 *, 0x398);
    __asm__ volatile ("");
    loaded = 1;
    __asm__("" : "=r"(value) : "0"(value));
    address = (u8 *)((u32)scratch + (u32)value);

    FIELD(address, u8 *, 0x2CF) = loaded;
    FIELD(actor, s16 *, 0x3C4) = 0;
    func_80056240((u8 *)call_a0);
block_62:
    index_raw = FIELD(actor, u16 *, 0x3C2);
    index_shifted = (s32)(index_raw << 16);
    index_signed = index_shifted >> 16;
    if (index_signed == 0) {
        goto block_95;
    }
    value = FIELD(scratch, u8 *, 0x29A);
    __asm__("" : : "r"(value));
    adjustment = value & 0xFF;
    if (adjustment != 1) {
        goto block_95;
    }
    value = index_signed / 24;

    record_index = (s16)(index_signed - value * 24);

    record_offset = (u32)record_index * 0x3E8u;

    work = (s32)((u32)bank + record_offset);
    if (func_80052D90((Resident3EF94View *)work) & 0xFF) {
        goto block_95;
    }
    value = mode & 0xFF;

    updated_byte = updated & 0xFF;
    if (value == adjustment) {
        goto block_81;
    }
    related_x = FIELD(work, s16 *, 2);
    dx_reference = related_x - (s16) FIELD(scratch, u16 *, 0x0F0);
    related_z = FIELD(work, s16 *, 6);
    dz_reference = related_z - (s16) FIELD(scratch, u16 *, 0x0F4);
    if (SQUARE_SUM(dx_reference,dz_reference) < 0x2400) {
        goto block_68;
    }
    dx_actor = FIELD(actor, s16 *, 2) - related_x;
    dz_actor = FIELD(actor, s16 *, 6) - related_z;
    value = SQUARE_SUM(dx_actor,dz_actor) < 0x2400;
    __asm__("" : "=r"(updated) : "0"(updated), "r"(value));
    updated_byte = updated & 0xFF;
    if (value == 0) {
        goto block_81;
    }
block_68:
    FIELD(actor, u16 *, 0x3C2) = 0;
    FIELD(work, s8 *, 0x3D1) = 0;
    if ((u32) (((s32)func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), FIELD(work, s16 *, 2), FIELD(work, s16 *, 6)) - FIELD(actor, u8 *, 0x3AA)) & 0xFF) < 0x81U) {
        goto block_71;
    }
    if (((FIELD(actor, u8 *, 0x3AA) - (s32)func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), FIELD(work, s16 *, 2), FIELD(work, s16 *, 6))) & 0xFF) >= 0x40) {
        goto block_95;
    }
    goto block_72;
block_71:
    if ((((s32)func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), FIELD(work, s16 *, 2), FIELD(work, s16 *, 6)) - FIELD(actor, u8 *, 0x3AA)) & 0xFF) >= 0x40) {
        goto block_95;
    }
block_72:
    if (FIELD(actor, s16 *, 0x3CC) == 0) {
        goto block_74;
    }
    FIELD(scratch, u8 *, 0x2AF) = func_80052720(actor, (u8 *)work);
    goto block_75;
block_74:
    FIELD(scratch, u8 *, 0x2AF) = 1U;
block_75:
    if (FIELD(scratch, u8 *, 0x2AF) == 0) {
        goto block_77;
    }
    FIELD(scratch, u8 *, 0x2AD) = (u8) FIELD(actor, u8 *, 0x38D);
    FIELD(scratch, u8 *, 0x2AE) = (u8) FIELD(work, u8 *, 0x38D);
    func_800492FC((u8 *)work);
    func_800171C4(6);
    return;
block_77:
    FIELD(work, s8 *, 0x3D1) = 0;
    if (func_8001E6B8(3) == 0) {
        goto block_79;
    }
    FIELD(work, s8 *, 0x396) = 0x10;
    FIELD(work, s8 *, 0x397) = 0;
    goto block_80;
block_79:
    func_800492FC((u8 *)work);
block_80:
    func_80057370();
    return;
block_81:
    if (updated_byte != 1) {
        goto block_95;
    }
    final_actor_x = FIELD(actor, s16 *, 2);
    if (FIELD(actor, u8 *, 0x399) == 0) {
        goto block_85;
    }
    if (-final_actor_x >= 0x23E3) {
        goto block_86;
    }
    goto block_90;
block_85:
    if (final_actor_x < 0x23E3) {
        goto block_90;
    }
block_86:
    final_z_magnitude = FIELD(actor, s16 *, 6);
    if (final_z_magnitude >= 0) {
        goto block_88;
    }
    final_z_magnitude = -final_z_magnitude;
block_88:
    if (final_z_magnitude >= 0x12F4) {
        goto block_90;
    }
    FIELD(scratch, u8 *, 0x2AD) = (u8) FIELD(actor, u8 *, 0x38D);
    FIELD(scratch, u8 *, 0x2AE) = (u8) FIELD(work, u8 *, 0x38D);
    func_800492FC((u8 *)work);
    func_800171C4(6);
    FIELD(scratch, u8 *, 0x2AF) = 1U;
    func_800492FC((u8 *)work);
    return;
block_90:
    {
        register u8 *peer;
        register s32 peer_word __asm__("$2");
        register s32 delta;
        register u32 x_square __asm__("$4");
        register u32 z_square __asm__("$3");
        register s32 distance;
        register s32 limit;
        peer = FIELD(scratch, u8 **, 0x2F4);
        companion_x = FIELD(work, s16 *, 2);
        peer_word = FIELD(peer, s16 *, 2);

        delta = companion_x - peer_word;

        x_square = (u32)((long long)delta * delta);
        companion_z = FIELD(work, s16 *, 6);
        peer_word = FIELD(peer, s16 *, 6);

        delta = companion_z - peer_word;

        z_square = (u32)((long long)delta * delta);
        limit = 0x143FF;

        distance = (s32)(x_square + z_square);

        limit = limit < distance;

        if (limit == 0) {
            goto block_92;
        }
    }
    dx_companion = FIELD(actor, s16 *, 2) - companion_x;
    dz_companion = FIELD(actor, s16 *, 6) - companion_z;
    if (SQUARE_SUM(dx_companion,dz_companion) > 0xFFFF) {
        next_state = 0x18;
        goto block_94;
    }
block_92:
    if (func_8001E6B8(8) != 0) {
        next_state = 0x10;
        goto block_94;
    }
    func_800492FC((u8 *)work);
    FIELD(work, s8 *, 0x3D1) = 0;
    return;
block_94:
    FIELD(work, s8 *, 0x396) = next_state;
    FIELD(work, s8 *, 0x397) = 0;
    FIELD(work, s8 *, 0x3D1) = 0;
block_95:
    return;
}
