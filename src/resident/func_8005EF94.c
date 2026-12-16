/* Resident update, 0x8005EF94..0x80062DFB (15976 code bytes).
 * Exact profile: gcc272-dos -quiet -O2 -G0; 120-byte frame.
 * Owns five words at jtbl_800123F8; the following alignment word is not owned.
 * Field names and helper prototypes describe observed accesses provisionally.
 * Guest pointers require valid aligned PS1 storage and the original helper ABI.
 *
 * Empty asm operands constrain initialized real values; no instruction text,
 * dummy stack objects or manually placed stack slots are used. Coordinate
 * identities and unsigned address subtraction preserve their original values;
 * their source shape also reproduces the old allocator's stack/register order.
 * This is a matching recovery, not a claim to reconstruct the historical source.
 *
 * The guarded scalar-union product view below deliberately relies on an old
 * GCC register-word-order quirk: its first scalar word selects hardware HI,
 * although a normal little-endian memory union would select LOW. Every such
 * read follows initialization of the complete signed 64-bit product. Do not
 * reuse that view on a native compiler. WE3_PORTABLE_DIVISION selects ordinary
 * signed /3 and %60 at those sites. Other PS1 bindings/guest memory accesses
 * still require a native backend; this switch alone is not a host port.
 *
 * Mathematical references for signed n (arithmetic right shifts):
 * /3:  h=floor(n*0x55555556/2^32); q=h-(n>>31).
 * /60: h=floor(n*(-2004318071)/2^32);
 *      q=((h+n)>>5)-(n>>31); r=n-60*q.
 * These identities cover the full signed 32-bit domain, including negatives.
 * The counter at scratch+0x290 is signed 32-bit, not an unsigned byte.
 * The result of func_800658D0 is also a full signed word without an invented
 * gameplay bound. Halfword absolute values remain 32-bit, including -32768.
 * BIOS trampoline callee-saved behavior remains an external ABI assumption.
 */
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_DIVISION)
#define WE3_LEGACY_PRODUCT_VIEW 1
#else
#define WE3_LEGACY_PRODUCT_VIEW 0
#endif
#define MATCHING_DELTA_COORDINATES 1
#define MATCHING_LAST_SIGN_REGISTER 1
#define MATCHING_SWITCH_SIGN 1
#define MATCHING_LIST_RESULT_REGISTER 1
#define MATCHING_LIST_RESULT_SIGN 1
#define MATCHING_FIRST_SIDE_CONTINUE 1
#define MATCHING_EARLY_SQUARES 1
#define MATCHING_LAST_ATTRIBUTE_ORDER 1
#define MATCHING_EARLY_STACK_BYTE 1
#define MATCHING_LAST_THRESHOLD_INPUTS 1
#define MATCHING_LAST_THRESHOLD_PRODUCT 1
#define MATCHING_LAST_655BC_RESULT 1
#define MATCHING_RETURN_STATE_POINTER 1
#define MATCHING_MIDDLE_ABSOLUTE_Z 1
#define MATCHING_POST_65440_SIDE 1
#define MATCHING_LATE_SELECTOR_AFTER_CALLBACK 1
#define MATCHING_LATE_MARK_PATH 1
#define MATCHING_LATE_ANGLE_INITIAL_INDEX 1
#define MATCHING_SHARED_SIDE_LIMIT 1
#define MATCHING_FAR_SIDE_STATE 1
#define MATCHING_MIDDLE_SELECTOR_REEVALUATION 1
#define MATCHING_FINAL_SIDE_RELOAD 1
#define MATCHING_LATE_FIRST_INPUTS 1
#define MATCHING_LATE_FIRST_TEST 1
#define MATCHING_LATE_FIRST_PRODUCT 1
#define MATCHING_LAST_ABSOLUTE_COORDINATE 1
#define MATCHING_FIRST_ABSOLUTE_COORDINATE 1
#define MATCHING_LATE_SELECTOR_SENTINEL 1
#define MATCHING_MIDDLE_SIDE_RELOAD 1
#define MATCHING_PHASE_TEN_PATH 1
#define MATCHING_EARLY_SAVED_SIGN 1
#define MATCHING_INITIAL_HELPER_ARGUMENTS 1
#define MATCHING_INITIAL_HELPER_LIMIT 1
#define MATCHING_NEAR_SIDE_MATCH_FLAG 1
#define MATCHING_LATE_LIST_CASE 1
#define MATCHING_LATE_SAVE_ORDER 1
#define MATCHING_LATE_LIST_COUNTER 1
#define MATCHING_MIDDLE_HELPER_RECORD 1
#define MATCHING_MIDDLE_HELPER_RESULT 1
#define MATCHING_MIDDLE_FALLBACK_SIDE 1
#define MATCHING_SECOND_FLAG_COORDINATE 1
#define MATCHING_SECOND_MIDDLE_RANGE 1
#define MATCHING_SECOND_MIDDLE_COORDINATE 1
#define MATCHING_MIDDLE_STATE_LIMIT 1
#define MATCHING_MIDDLE_HALF 1
#define MATCHING_MIDDLE_FIVE_FOUR 1
#define MATCHING_MIDDLE_SIX 1
#define MATCHING_MIDDLE_WIDTH 1
#define MATCHING_MIDDLE_RANGE 1
#define MATCHING_MIDDLE_COORDINATE 1
#define MATCHING_MIDDLE_TRUE_FLAG 1
#define MATCHING_EARLY_CALL_ARGUMENTS 1
#define MATCHING_EARLY_TRUE_FLAG 1
#define MATCHING_RANGE_COMPARISON 1
#define MATCHING_FINAL_CALL_ARGUMENTS 1
#define MATCHING_FINAL_STACK_ARGUMENT 1
#define MATCHING_LATE_WIDTH_CONSTANT 1
#define MATCHING_DISTANCE_THRESHOLD 1
#define MATCHING_SECOND_LIST_BANK 1
#define MATCHING_SECOND_LIST_SIGNED_BANK 1
#define MATCHING_FIRST_LIST_SIGNED_BANK 1
#define MATCHING_FIRST_LIST_BANK 1
#define MATCHING_POST_RNG_SELECTOR 1
#define MATCHING_EARLY_BANK_CALC 1
#define MATCHING_OTHER_ITERATOR_BASES 1
#define MATCHING_FIRST_ITERATOR_BASE 1
#define MATCHING_MODE_SELECTOR_REGISTER 1
#define MATCHING_MODE_WIDTH_BYTE 1
#define MATCHING_SECOND_DIRECTION_ANGLE 1
#define MATCHING_FIRST_MARK_ANGLE 1
#define MATCHING_LATE_SECOND_STORE 1
#define MATCHING_LATE_REVERSE_DELTA 1
#define MATCHING_LATE_ANGLE_NATIVE 1
#define MATCHING_SIGNED_HALFWORD 1
#define MATCHING_SIGNED_SHIFT 1
#define MATCHING_LATE_WIDTH_BYTE 1
#define MATCHING_COUNTER_WORD 1
#define MATCHING_LATE_FIRST_STORE 1
#define MATCHING_LATE_COUNTER2 1
#define MATCHING_LATE_LOOP_INDEX 1
#define MATCHING_LATE_STORE_INDEX 1
#define MATCHING_LATE_LOOP_COUNTER 1
#define MATCHING_LAST_HALF 1
#define MATCHING_LAST_DISTANCE 1
#define MATCHING_ANGLE_RESULT 1
#define MATCHING_RNG_ATTRIBUTE 1
#define MATCHING_RNG_ARGUMENT 1
#define MATCHING_PHASE_TEST 1
#define MATCHING_ATTRIBUTE_BASE 1
#define MATCHING_ATTRIBUTE_WORD 1
#define MATCHING_SECOND_STORE_INDEX 1
#define MATCHING_SECOND_MARK 1
#define MATCHING_WIDTH_TEST 1
#define MATCHING_LOOP_WIDTH 1
#define MATCHING_LOOP_COUNTER 1
#define MATCHING_LOOP_RADIUS 1
#define MATCHING_RETURN_MODE 1
#define MATCHING_INITIAL_WEIGHT 1
#define MATCHING_INITIAL_TEST 1
#define MATCHING_INITIAL_BANK 1
#define MATCHING_INITIAL_MODE 1
#define MATCHING_POINTER_REGISTERS 1
#define MATCHING_COUNTER_REGISTERS 1
#define MATCHING_DISTANCE_REGISTER 1
#define MATCHING_SELECTOR_REGISTER 1
#define MATCHING_WIDTH_REGISTER 1
/* The target compiler converts u32 to s32 by preserving its bits. A defined
 * reference for such a word x is x <= 0x7FFFFFFF ? (s32)x : -1-(s32)~x. */
#define M2C_FIELD(base, ty, offset) (*(ty)((u8 *)(base) + (offset)))
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
/* GCC 2.7 keeps the low 16 bits on signed narrowing. The other branch is
 * a defined reference that evaluates the input once. */
#ifdef MATCHING_SIGNED_HALFWORD
#define SIGNED_LOW_HALF(x) ((s32) (s16) (x))
#else
static s32 signed_low_half_reference(u32 input)
{
    u32 low = input & 0xFFFFU;
    return low < 0x8000U ? (s32) low : (s32) low - 0x10000;
}
#define SIGNED_LOW_HALF(x) signed_low_half_reference((u32) (x))
#endif
typedef struct ActorView {
    u8 gap0[2]; s16 x; u8 gap4[2]; s16 z;
    s32 field8; u8 gapc[4]; s32 field10;
    u8 gap14[0x379]; u8 field38d; u16 field38e;
    u8 field390, field391, field392; u8 gap393[3];
    u8 field396; u8 gap397; u8 field398, field399;
    u8 gap39a[6]; u32 field3a0; u8 gap3a4[6];
    u8 field3aa; u8 gap3ab[0x17]; u16 field3c2;
    u8 gap3c4[0x10]; u16 field3d4; u16 field3d6;
} ActorView;
void func_8005EF94(ActorView *record);
s32 func_8001E6B8(s32 divisor);
u32 func_80049398(u8 *record, u32 fallback, u32 limit);
s32 func_80054F1C(u8 *record);
s32 func_8005B36C(s32 x0, s32 z0, s32 x1, s32 z1);
u32 func_8005B7CC(u32 first, u32 second, u32 third);
s32 func_8005CE14(u32 value);
s32 func_8005CE30(u32 selector);
u32 func_8005E09C(u8 *record, u32 code, u32 flag);
void func_8005E634(u32 value);
void func_80064B44(u8 *actor);
s32 func_800652EC(u8 *record, u32 threshold);
u32 func_800653D4(u8 *list, u32 count, u32 threshold);
s32 func_80065440(u8 *record, u32 reference_arg, u32 width_arg, u32 limit_arg);
s32 func_800655BC(u8 *record, u32 a, u32 b, u32 c);
s32 func_800658D0(u8 *record, u32 a);
s32 func_80065CB8(u8 *input, u8 *otherInput);
s32 func_80066150(u8 *a, u8 *b);
s32 func_80066414(u8 *a, u8 *b);
void func_800666DC(u8 *record, u32 a, u32 b, u32 c);
void func_800669DC(u8 *record, u32 value);
s32 func_80067E7C(u8 *record);

extern u8 D_800C84A8[];
extern u8 D_800C84B0[];
extern u8 D_800C84B8[];
extern u8 D_800C84C0[];
extern u8 D_800C84C8[];
extern u8 D_800C84D0[];
extern u8 D_800C84D8[];
extern u8 D_800C84DC[];
extern u8 D_800C84E0[];
extern u8 D_800C84E8[];
extern u8 D_800C84F0[];
extern u8 D_800E6CB0;
extern u8 D_800E6CB1;
extern u8 D_800E6CB2;
extern u8 D_800FF748[];
extern u8 D_8010C1D8[];
extern u8 D_8010C328[];

/* These linker symbols identify overlapping bytes: 32A, 32B, 32C and 32E
 * are offsets 2, 3, 4 and 6 from 328. All accesses here are reads. Helpers
 * may still modify any underlying bytes and are followed by fresh reads. */
extern u8 D_8010C32A[], D_8010C32B[], D_8010C32C[], D_8010C32E[];
/* The helper return is a full signed word; negative remainders are possible.
 * Calculate the console address as a 32-bit word without assuming a bound on
 * the helper result or performing pointer arithmetic before the base array. */
void func_8005EF94(ActorView *record) {
#ifdef MATCHING_POINTER_REGISTERS
    register u8 *state __asm__("$23");
    register u8 *scratch;
    register u8 *other __asm__("$22");
#else
    u8 *state;
    u8 *scratch;
    u8 *other;
#endif
    u32 initial_offset;
#ifdef MATCHING_LAST_SIGN_REGISTER
    register s32 last_sign __asm__("$2");
#else
    s32 last_sign;
#endif
#ifdef MATCHING_SWITCH_SIGN
    register s32 switch_sign __asm__("$2");
#else
    s32 switch_sign;
#endif
#ifdef MATCHING_EARLY_SQUARES
    register u32 early_square_x __asm__("$5");
    register u32 early_square_z __asm__("$3");
    register s32 early_record_x __asm__("$2");
    register s32 early_other_x __asm__("$3");
    s32 early_record_z;
    register s32 early_other_z __asm__("$3");
#else
    u32 early_square_x, early_square_z;
    s32 early_record_x, early_other_x, early_record_z, early_other_z;
#endif
#ifdef MATCHING_LATE_FIRST_INPUTS
    register s32 late_first_attribute __asm__("$3");
    register s32 late_first_factor __asm__("$2");
#else
    s32 late_first_attribute, late_first_factor;
#endif
#ifdef MATCHING_LATE_FIRST_TEST
    register s32 late_first_test __asm__("$2");
#else
    s32 late_first_test;
#endif
#ifdef MATCHING_LATE_FIRST_PRODUCT
    register s32 late_first_product __asm__("$10");
#else
    s32 late_first_product;
#endif
#ifdef MATCHING_LATE_SELECTOR_SENTINEL
    register u32 late_selector_byte __asm__("$3");
    register u32 late_selector_none __asm__("$2");
#else
    u32 late_selector_byte, late_selector_none;
#endif
    u32 signed_list_offset;
#ifdef MATCHING_LIST_RESULT_REGISTER
    /* The initialized value is the complete signed helper result. */
    register s32 signed_list_result __asm__("$2");
#else
    s32 signed_list_result;
#endif
    s32 signed_list_sign;
    s32 mode_compare_1;
    s32 mode_compare_2;
    s32 mode_compare_3;
    s32 mode_compare_4;
    s32 mode_compare_5;
    s32 mode_compare_6;
    s32 mode_compare_7;
    s32 mode_compare_8;
    s32 state_phase;
#ifdef MATCHING_DISTANCE_REGISTER
    register u32 distance_squared __asm__("$19");
#else
    u32 distance_squared;
#endif
    s32 loop_index;
#ifdef MATCHING_WIDTH_REGISTER
    register s32 candidate_width __asm__("$18");
#else
    s32 candidate_width;
#endif
    u8 *pass_record;
    u32 pass_direction;
    u32 checked_selector;
    s32 callback_result;
#ifdef MATCHING_LAST_THRESHOLD_INPUTS
    register s32 last_threshold_attribute __asm__("$3");
    register s32 last_threshold_factor __asm__("$2");
    register s32 last_threshold_test __asm__("$2");
    register s32 last_threshold_state __asm__("$3");
#else
    s32 last_threshold_attribute, last_threshold_factor, last_threshold_test, last_threshold_state;
#endif
#ifdef MATCHING_LAST_ATTRIBUTE_ORDER
    u32 last_player;
    u32 last_team;
    register u32 last_player_offset __asm__("$3");
    register u32 last_team_offset __asm__("$2");
    u32 last_index;
#else
    u32 last_player, last_team, last_player_offset, last_team_offset, last_index;
#endif
#ifdef MATCHING_LAST_THRESHOLD_PRODUCT
    register s32 last_threshold_product __asm__("$10");
#else
    s32 last_threshold_product;
#endif
    u32 middle_scratch_index;
    s32 late_far_close;
#ifdef MATCHING_SHARED_SIDE_LIMIT
    register u32 shared_side_limit __asm__("$2");
#else
    u32 shared_side_limit;
#endif
    u32 shared_side_flag;
#ifdef MATCHING_EARLY_SAVED_SIGN
    register s32 early_saved_sign __asm__("$10");
#else
    s32 early_saved_sign;
#endif
#ifdef MATCHING_INITIAL_HELPER_ARGUMENTS
    register u8 *initial_helper_record __asm__("$4");
    register u32 initial_helper_direction __asm__("$5");
    register u32 initial_helper_width __asm__("$6");
#else
    u8 *initial_helper_record;
    u32 initial_helper_direction, initial_helper_width;
#endif
#ifdef MATCHING_INITIAL_HELPER_LIMIT
    register u32 initial_helper_limit __asm__("$7");
    register u32 initial_helper_base __asm__("$2");
#else
    u32 initial_helper_limit, initial_helper_base;
#endif
#ifdef MATCHING_NEAR_SIDE_MATCH_FLAG
    register u32 near_side_match_flag __asm__("$10");
#else
    u32 near_side_match_flag;
#endif
#ifdef MATCHING_LATE_LIST_CASE
    register s32 late_list_case_two __asm__("$10");
#else
    s32 late_list_case_two;
#endif
    s32 late_saved_sign;
    u32 selected_phase;
#ifdef MATCHING_MIDDLE_HELPER_RECORD
    register u8 *middle_helper_record __asm__("$4");
#else
    u8 *middle_helper_record;
#endif
#ifdef MATCHING_MIDDLE_FALLBACK_SIDE
    register u32 middle_fallback_side __asm__("$2");
#else
    u32 middle_fallback_side;
#endif
#ifdef MATCHING_SECOND_FLAG_COORDINATE
    register s32 second_flag_coordinate __asm__("$2");
#else
    s32 second_flag_coordinate;
#endif
#ifdef MATCHING_SECOND_MIDDLE_RANGE
    register s32 second_middle_range_below __asm__("$2");
#else
    s32 second_middle_range_below;
#endif
#ifdef MATCHING_MIDDLE_HALF
    register s32 middle_half_adjusted __asm__("$2");
#else
    s32 middle_half_adjusted;
#endif
#ifdef MATCHING_MIDDLE_FIVE_FOUR
    register s32 middle_attribute_small __asm__("$2");
    register s32 middle_attribute_quad __asm__("$3");
#else
    s32 middle_attribute_small;
    s32 middle_attribute_quad;
#endif
#ifdef MATCHING_MIDDLE_SIX
    register s32 middle_attribute_six __asm__("$3");
    register s32 middle_attribute_triple __asm__("$2");
#else
    s32 middle_attribute_six;
    s32 middle_attribute_triple;
#endif
#ifdef MATCHING_MIDDLE_RANGE
    register s32 middle_range_below __asm__("$2");
#else
    s32 middle_range_below;
#endif
#ifdef MATCHING_MIDDLE_TRUE_FLAG
    register u32 middle_true_flag __asm__("$10");
#else
    u32 middle_true_flag;
#endif
#ifdef MATCHING_EARLY_TRUE_FLAG
    register u32 early_true_flag __asm__("$10");
#else
    u32 early_true_flag;
#endif
#ifdef MATCHING_RANGE_COMPARISON
    register s32 range_below_17 __asm__("$2");
#else
    s32 range_below_17;
#endif
#ifdef MATCHING_FINAL_STACK_ARGUMENT
    register u32 final_stack_byte __asm__("$10");
#else
    u32 final_stack_byte;
#endif
    s32 middle_coordinate_test;
#ifdef MATCHING_DISTANCE_THRESHOLD
    register s32 initial_width_test __asm__("$2");
    s32 initial_width_sign;
    register s32 initial_width_half __asm__("$2");
    s32 initial_width_constant;
#else
    s32 initial_width_test;
    s32 initial_width_sign;
    s32 initial_width_half;
    s32 initial_width_constant;
#endif
#ifdef MATCHING_FIRST_LIST_BANK
    register u32 first_list_offset __asm__("$2");
    register u8 *first_list_base __asm__("$10");
#else
    u32 first_list_offset;
    u8 *first_list_base;
#endif
    u32 late_clear_index;
    u8 *late_clear_pointer;
/* Both fixed registers hold initialized values; the ordinary C declarations
 * in the other branch define the same bank-address calculation. */
#ifdef MATCHING_EARLY_BANK_CALC
    register u32 early_bank_offset __asm__("$3");
    register u8 *early_bank_base __asm__("$10");
#else
    u32 early_bank_offset;
    u8 *early_bank_base;
#endif
    s32 early_angle_x, early_angle_z;
    u32 early_angle_side;
    s32 first_coordinate_test;
#ifdef MATCHING_OTHER_ITERATOR_BASES
    register u8 *second_iterator_base __asm__("$10");
#else
    u8 *second_iterator_base;
#endif
#ifdef MATCHING_FIRST_ITERATOR_BASE
    register u32 first_iterator_offset __asm__("$3");
    u8 *first_iterator_base;
#else
    u32 first_iterator_offset;
    u8 *first_iterator_base;
#endif
#ifdef MATCHING_SECOND_DIRECTION_ANGLE
    register u32 second_direction __asm__("$2");
    register u32 second_angle_index __asm__("$2");
#else
    u32 second_direction;
    u32 second_angle_index;
#endif
#ifdef MATCHING_FIRST_MARK_ANGLE
    register u32 first_mark_index __asm__("$2");
    register u8 *first_mark_pointer __asm__("$2");
    register s32 first_mark_value __asm__("$10");
    register s32 first_mark_angle __asm__("$4");
#else
    u32 first_mark_index;
    u8 *first_mark_pointer;
    s32 first_mark_value;
    s32 first_mark_angle;
#endif
#ifdef MATCHING_LATE_SECOND_STORE
    register u32 late_second_index __asm__("$2");
    register u8 *late_second_pointer __asm__("$2");
    s32 late_second_value;
    register s32 late_second_angle __asm__("$4");
#else
    u32 late_second_index;
    u8 *late_second_pointer;
    s32 late_second_value;
    s32 late_second_angle;
#endif
#ifdef MATCHING_LATE_REVERSE_DELTA
    register u32 late_reverse_delta __asm__("$2");
#else
    u32 late_reverse_delta;
#endif
#ifdef MATCHING_LATE_ANGLE_NATIVE
    register u32 late_angle_direction __asm__("$2");
    register u32 late_angle_index __asm__("$2");
#else
    u32 late_angle_direction;
    u32 late_angle_index;
#endif
    u32 random_distance_term;
    s32 random_distance_constant;
    u32 random_distance_saved;
#ifdef MATCHING_EARLY_CALL_ARGUMENTS
    register u8 *early_call_record __asm__("$4");
    register u32 early_stack_byte __asm__("$10");
#else
    u8 *early_call_record;
    u32 early_stack_byte;
#endif
    u8 *middle_call_record;
#ifdef MATCHING_LATE_WIDTH_BYTE
    register u32 late_width_byte __asm__("$2");
    register s32 late_width_radius __asm__("$6");
#else
    u32 late_width_byte;
    s32 late_width_radius;
#endif
    u32 wrapped_counter;
#ifdef MATCHING_LATE_FIRST_STORE
    register s32 late_first_index __asm__("$2");
    register u8 *late_first_pointer __asm__("$2");
    register s32 late_first_value __asm__("$10");
#else
    s32 late_first_index;
    u8 *late_first_pointer;
    s32 late_first_value;
#endif
#ifdef MATCHING_LAST_HALF
    register s32 last_half __asm__("$2");
#else
    s32 last_half;
#endif
    s32 last_dividend;
#ifdef MATCHING_RNG_ATTRIBUTE
    register s32 rng_attribute __asm__("$2");
#else
    s32 rng_attribute;
#endif
#ifdef MATCHING_RNG_ARGUMENT
    register s32 rng_base __asm__("$2");
    register s32 rng_delta __asm__("$4");
#else
    s32 rng_base;
    s32 rng_delta;
#endif
#ifdef MATCHING_PHASE_TEST
    register s32 phase_test __asm__("$2");
#else
    s32 phase_test;
#endif
#ifdef MATCHING_ATTRIBUTE_BASE
    register s32 attribute_base __asm__("$3");
#else
    s32 attribute_base;
#endif
#ifdef MATCHING_ATTRIBUTE_WORD
    register s32 attribute_word __asm__("$2");
#else
    s32 attribute_word;
#endif
#ifdef MATCHING_SECOND_MARK
    register s32 second_mark __asm__("$7");
#else
    s32 second_mark;
#endif
#ifdef MATCHING_WIDTH_TEST
    register s32 width_test __asm__("$2");
#else
    s32 width_test;
#endif
#ifdef MATCHING_INITIAL_WEIGHT
    register s32 initial_weight __asm__("$3");
#else
    s32 initial_weight;
#endif
#ifdef MATCHING_INITIAL_TEST
    register s32 initial_test __asm__("$2");
#else
    s32 initial_test;
#endif
#ifdef MATCHING_INITIAL_BANK
    register u8 *initial_bank __asm__("$10");
#else
    u8 *initial_bank;
#endif
#ifdef MATCHING_INITIAL_MODE
    register s32 initial_mode __asm__("$4");
#else
    s32 initial_mode;
#endif
    s32 switch_mode;
    u8 sp10;
    s16 temp_a0_14;
    register s32 temp_a0_22 __asm__("$4");
    register s32 temp_a1_11 __asm__("$5");
    s16 temp_a1_9;
    s16 temp_a2;
    register s32 temp_a2_4 __asm__("$6");
    s16 temp_a3;
    register s32 temp_a3_2 __asm__("$7");
    s16 temp_a3_3;
#ifdef MATCHING_MIDDLE_COORDINATE
    register s32 temp_v0_6 __asm__("$2");
#else
    s32 temp_v0_6;
#endif
#ifdef MATCHING_SECOND_MIDDLE_COORDINATE
    register s32 temp_v0_7 __asm__("$2");
#else
    s32 temp_v0_7;
#endif
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_16;
    s32 temp_v1_17;
    s32 temp_v1_18;
    s32 temp_v1_19;
    s32 temp_v1_23;
    s32 temp_v1_39;
    s16 temp_v1_51;
    s32 temp_v1_52;
    s16 temp_v1_70;
    s32 temp_v1_9;
    s32 var_v0_10;
    s32 var_v0_12;
    s32 var_v0_14;
    s32 var_v0_15;
    s32 var_v0_17;
    s32 var_v0_18;
    s32 var_v0_19;
    s32 var_v0_21;
    s32 var_v0_22;
    s32 var_v0_23;
    s32 var_v0_24;
    s32 var_v0_25;
    s32 var_v0_26;
    s32 var_v0_27;
    s32 var_v0_28;
    s32 var_v0_2;
    s32 var_v0_31;
    s32 var_v0_32;
    s32 var_v0_33;
    s32 var_v0_34;
    s32 var_v0_35;
    s32 var_v0_3;
    s32 var_v0_42;
    s32 var_v0_43;
    s32 var_v0_44;
    s32 var_v0_45;
    s32 var_v0_46;
#ifdef MATCHING_FIRST_ABSOLUTE_COORDINATE
    register s32 var_v0_47 __asm__("$2");
#else
    s32 var_v0_47;
#endif
    s32 var_v0_48;
    s32 var_v0_50;
    s32 var_v0_59;
    s32 var_v0_5;
    s32 var_v0_60;
    s32 var_v0_61;
#ifdef MATCHING_MIDDLE_ABSOLUTE_Z
    register s32 var_v0_62 __asm__("$2");
#else
    s32 var_v0_62;
#endif
    s32 var_v0_63;
    s32 var_v0_64;
#ifdef MATCHING_LAST_ABSOLUTE_COORDINATE
    register s32 var_v0_65 __asm__("$2");
#else
    s32 var_v0_65;
#endif
    s32 var_v0_66;
    s32 var_v0_67;
    s32 var_v0_6;
    s32 var_v0_70;
    s32 var_v0_71;
    s32 var_v0_72;
    s32 var_v0_73;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
#ifdef MATCHING_MIDDLE_COORDINATE
    register s32 var_v1 __asm__("$3");
#else
    s32 var_v1;
#endif
#ifdef MATCHING_SECOND_MIDDLE_COORDINATE
    register s32 var_v1_2 __asm__("$3");
#else
    s32 var_v1_2;
#endif
    s32 temp_a0;
    s32 temp_a0_12;
#ifdef MATCHING_SECOND_DIRECTION_ANGLE
    register s32 temp_a0_16 __asm__("$4");
#else
    s32 temp_a0_16;
#endif
    s32 temp_a0_18;
    s32 temp_a0_19;
    s32 temp_a0_23;
#ifdef MATCHING_LATE_ANGLE_NATIVE
    register s32 temp_a0_24 __asm__("$4");
#else
    s32 temp_a0_24;
#endif
    s32 temp_a0_27;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_6;
    s32 temp_a0_9;
    s32 temp_a1_4;
#ifdef MATCHING_LOOP_RADIUS
    register s32 temp_a2_2 __asm__("$6");
#else
    s32 temp_a2_2;
#endif
#ifdef MATCHING_SECOND_DIRECTION_ANGLE
    register s32 temp_a2_3 __asm__("$6");
#else
    s32 temp_a2_3;
#endif
#ifdef MATCHING_LATE_ANGLE_NATIVE
    register s32 temp_a2_5 __asm__("$6");
#else
    s32 temp_a2_5;
#endif
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_4;
    s32 temp_s0_8;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_3;
    s32 temp_v0_4;
#ifdef MATCHING_ANGLE_RESULT
    register s32 temp_v0_5 __asm__("$21");
#else
    s32 temp_v0_5;
#endif
    s32 temp_v0_8;
    s32 temp_v1_11;
    s32 temp_v1_2;
    s32 temp_v1_42;
    s32 temp_v1_46;
    s32 temp_v1_58;
    s32 temp_v1_59;
    s32 temp_v1_60;
    s32 temp_v1_67;
    s32 temp_v1_71;
    s32 var_a0_2;
#ifdef MATCHING_LOOP_COUNTER
    register s32 var_a1_4 __asm__("$5");
#else
    s32 var_a1_4;
#endif
#ifdef MATCHING_SECOND_DIRECTION_ANGLE
    register s32 var_a1_5 __asm__("$5");
#else
    s32 var_a1_5;
#endif
#ifdef MATCHING_LATE_LOOP_COUNTER
    register s32 var_a1_8 __asm__("$5");
#else
    s32 var_a1_8;
#endif
#ifdef MATCHING_LATE_COUNTER2
    register s32 var_a1_9 __asm__("$5");
#else
    s32 var_a1_9;
#endif
    s32 var_a2_2;
    s32 var_s0_9;
#ifdef MATCHING_COUNTER_REGISTERS
    register s32 var_s3 __asm__("$19");
    register s32 var_s4 __asm__("$20");
#else
    s32 var_s3;
    s32 var_s4;
#endif
#ifdef MATCHING_MIDDLE_WIDTH
    register s32 var_s4_4 __asm__("$20");
#else
    s32 var_s4_4;
#endif
    s32 var_v0_11;
    s32 var_v0_13;
    s32 var_v0_16;
    s32 var_v0_20;
    s32 var_v0_29;
    s32 var_v0_30;
    s32 var_v0_36;
#ifdef MATCHING_LOOP_WIDTH
    register s32 var_v0_38 __asm__("$2");
#else
    s32 var_v0_38;
#endif
#ifdef MATCHING_SECOND_STORE_INDEX
    register s32 var_v0_41 __asm__("$2");
#else
    s32 var_v0_41;
#endif
    s32 var_v0_49;
    s32 var_v0_4;
    s32 var_v0_51;
    s32 var_v0_53;
#ifdef MATCHING_LATE_LOOP_INDEX
    register s32 var_v0_54 __asm__("$2");
#else
    s32 var_v0_54;
#endif
#ifdef MATCHING_LATE_STORE_INDEX
    register s32 var_v0_55 __asm__("$2");
#else
    s32 var_v0_55;
#endif
    s32 var_v1_3;
    s32 var_v1_4;
#ifdef MATCHING_MODE_SELECTOR_REGISTER
    register s32 var_v1_5 __asm__("$3");
#else
    s32 var_v1_5;
#endif
    s32 var_v1_6;
    u32 late_list_continue;
    u32 late_angle_continue;
#ifdef MATCHING_POST_65440_SIDE
    register u32 middle_side_after_callback __asm__("$2");
#else
    u32 middle_side_after_callback;
#endif
#ifdef MATCHING_FINAL_SIDE_RELOAD
    register u32 final_side_after_callback __asm__("$2");
#else
    u32 final_side_after_callback;
#endif
    s32 var_v1_8;
#ifdef MATCHING_RETURN_MODE
    register s32 var_v0 __asm__("$2");
#else
    s32 var_v0;
#endif
    u32 temp_a0_26;
    u32 temp_a0_5;
    u32 temp_s0_3;
    u32 temp_v0_12;
    u32 temp_v0_2;
#ifdef MATCHING_MIDDLE_HELPER_RESULT
    register u32 temp_v0_9 __asm__("$18");
#else
    u32 temp_v0_9;
#endif
    u32 temp_v1_15;
    u32 temp_v1_22;
    u32 temp_v1_30;
    u32 temp_v1_31;
    u32 temp_v1_32;
    u32 temp_v1_33;
    u32 temp_v1_38;
    u32 temp_v1_40;
    u32 temp_v1_43;
    u32 temp_v1_44;
    u32 temp_v1_50;
    u32 temp_v1_53;
    u32 temp_v1_54;
    u32 temp_v1_55;
    u32 temp_v1_5;
    u32 temp_v1_61;
    u32 temp_v1_63;
    u32 temp_v1_64;
    u32 temp_v1_6;
    u32 temp_v1_72;
    u32 temp_v1_73;
    u32 temp_v1_74;
    u32 temp_v1_7;
    u32 temp_v1_8;
    u32 var_a0_10;
    u32 late_b7cc_direction;
    u32 var_a0_11;
    u32 final_b7cc_direction;
#ifdef MATCHING_EARLY_CALL_ARGUMENTS
    register u32 var_a1 __asm__("$5");
#else
    u32 var_a1;
#endif
    u32 var_a1_10;
    u32 var_a1_6;
    u32 var_a1_7;
    u32 var_a2_4;
    u32 var_a2_5;
    u32 var_a2_6;
    u32 var_s0_6;
#ifdef MATCHING_LAST_DISTANCE
    register s32 var_s4_5 __asm__("$20");
#else
    s32 var_s4_5;
#endif
#ifdef MATCHING_SELECTOR_REGISTER
    register u32 var_s5 __asm__("$21");
#else
    u32 var_s5;
#endif
    u8 *var_a0;
    u8 *var_a0_3;
    u8 *var_a0_4;
    u8 *var_a0_5;
    u8 *var_a0_6;
    u8 *var_a0_7;
    u8 *var_a0_8;
    u8 *var_a0_9;
    u8 temp_a0_10;
    u8 temp_a0_11;
    u8 temp_a0_13;
    u8 temp_a0_17;
    u8 temp_a0_20;
    u8 temp_a0_21;
    u8 temp_a0_28;
    u8 temp_a0_29;
    u8 temp_a0_4;
    u8 temp_a0_7;
    u8 temp_a0_8;
    u8 temp_a1;
    s32 temp_a1_10;
    u8 temp_a1_12;
    u8 temp_a1_13;
    u8 temp_a1_2;
    u8 temp_a1_3;
    u8 temp_a1_5;
    u8 temp_a1_6;
    u8 temp_a1_7;
    u8 temp_a1_8;
    u8 temp_v0;
    s32 temp_v1;
    u8 temp_v1_10;
    s32 temp_v1_20;
    u8 temp_v1_21;
    u8 temp_v1_24;
    s32 temp_v1_25;
    u8 temp_v1_26;
    u8 temp_v1_27;
    u8 temp_v1_28;
    u8 temp_v1_29;
    u8 temp_v1_34;
    u8 temp_v1_35;
    u8 temp_v1_36;
    s32 temp_v1_37;
    u8 temp_v1_3;
    u8 temp_v1_41;
    u8 temp_v1_45;
    s32 temp_v1_47;
    u8 temp_v1_48;
    u8 temp_v1_49;
    u8 temp_v1_4;
    u8 temp_v1_56;
    u8 temp_v1_57;
    u8 temp_v1_65;
    u8 temp_v1_66;
    u8 temp_v1_68;
    u8 temp_v1_69;
    u8 temp_v1_75;
#ifdef MATCHING_FINAL_CALL_ARGUMENTS
    register u8 *final_call_record __asm__("$4");
    register u32 var_a1_2 __asm__("$5");
#else
    u8 *final_call_record;
    u32 var_a1_2;
#endif
    u8 var_a1_3;
#ifdef MATCHING_EARLY_CALL_ARGUMENTS
    register u32 var_a2 __asm__("$6");
#else
    u32 var_a2;
#endif
#ifdef MATCHING_FINAL_CALL_ARGUMENTS
    register u32 var_a2_3 __asm__("$6");
#else
    u32 var_a2_3;
#endif
    u8 var_v0_68;
#ifdef MATCHING_LATE_STORE_INDEX
    register void *temp_v1_62 __asm__("$3");
    register s32 late_mark __asm__("$10");
#else
    void *temp_v1_62;
    s32 late_mark;
#endif

    initial_bank = D_800FF748;
    state = D_8010C1D8;
    scratch = (u8 *) 0x1F800000;
    initial_offset = ((M2C_FIELD((((record->field399 ^ 1) * 2) + ((u32)scratch + 0x0)), u8 *, 0x31E) % 24) & 0xFF) * 0x3E8;
    other = initial_bank + initial_offset;
    temp_v1 = M2C_FIELD(other, u8 *, 0x396);
    if ((s32) temp_v1 < 0xC) {
        goto block_9;
    }
    if ((s32) temp_v1 < 0xE) {
        goto block_3;
    }
    if (temp_v1 != 0xF) {
        goto block_9;
    }
block_3:
    callback_result = func_8005B36C((s32) record->x, (s32) record->z, (s32) M2C_FIELD(other, s16 *, 2), (s32) M2C_FIELD(other, s16 *, 6));
    if ((u32) ((callback_result - record->field3aa) & 0xFF) < 0x81U) {
        goto block_6;
    }
    callback_result = func_8005B36C((s32) record->x, (s32) record->z, (s32) M2C_FIELD(other, s16 *, 2), (s32) M2C_FIELD(other, s16 *, 6));
    if (((record->field3aa - callback_result) & 0xFF) >= 0x41) {
        goto block_7;
    }
    goto block_9;
block_6:
    callback_result = func_8005B36C((s32) record->x, (s32) record->z, (s32) M2C_FIELD(other, s16 *, 2), (s32) M2C_FIELD(other, s16 *, 6));
    if (((callback_result - record->field3aa) & 0xFF) < 0x41) {
        goto block_9;
    }
block_7:
    if (M2C_FIELD(state, s32 *, 0x28) == 0) {
        goto block_9;
    }
    M2C_FIELD(state, u32 *, 0x28) = M2C_FIELD(state, u32 *, 0x28) - 1U;
block_9:
    if (M2C_FIELD((state + record->field398), u8 *, 0xD) != 6) {
        goto block_12;
    }
    if (func_8001E6B8(3) != 0) {
        goto block_12;
    }
    M2C_FIELD(state, u32 *, 0x28) = M2C_FIELD(state, u32 *, 0x28) + 1U;
block_12:
    if (M2C_FIELD(state, s32 *, 0x28) < 0x169) {
        goto block_14;
    }
    if (func_8001E6B8(0xA) == 0) {
        var_v0 = 2;
        goto block_537;
    }
block_14:
    temp_v1_2 = *(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF;
    if (temp_v1_2 == 7) {
        goto block_22;
    }
    if (temp_v1_2 >= 8) {
        goto block_18;
    }
    var_s4 = 0x14;
    if (temp_v1_2 == 6) {
        goto block_23;
    }
    var_s4 = 0x64;
    goto block_23;
block_18:
    if (temp_v1_2 == 8) {
        goto block_21;
    }
    var_s4 = 0x64;
    if (temp_v1_2 != 9) {
        goto block_23;
    }
    var_s4 = 2;
    goto block_23;
block_21:
    var_s4 = 5;
    goto block_23;
block_22:
    var_s4 = 0xA;
block_23:
    initial_mode = D_800E6CB2;
    var_s3 = 0;
    if (initial_mode == 1) {
        goto block_26;
    }
    if (initial_mode < 2) {
        goto block_26;
    }
    initial_weight = 0xC4000;
    initial_test = initial_mode == 2;
    var_s3 = -initial_test & initial_weight;
block_26:
    temp_v1_3 = record->field399;
    if (temp_v1_3 != 0) {
        goto block_28;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0) {
        goto block_30;
    }
block_28:
    if (temp_v1_3 != 1) {
        goto block_31;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) <= 0) {
        goto block_31;
    }
block_30:
    var_s3 += 0x100000;
block_31:
    if (func_8001E6B8(var_s4) != 0) {
        goto block_46;
    }
    var_v0_2 = record->x;
    if (var_v0_2 >= 0) {
        goto block_34;
    }
    var_v0_2 = -var_v0_2;
block_34:
    if (var_v0_2 >= 0x23E2) {
        goto block_46;
    }
    temp_v1_4 = record->field399;
    if (temp_v1_4 != 0) {
        goto block_37;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < -0xBC0) {
        goto block_46;
    }
block_37:
    if (temp_v1_4 != 1) {
        goto block_39;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0xBC1) {
        goto block_46;
    }
block_39:
    temp_a1 = record->field3aa;
    temp_a0 = temp_v1_4 << 7;
    temp_v1_5 = (temp_a0 - temp_a1) & 0xFF;
    if (temp_v1_5 < 0x81U) {
        goto block_42;
    }
    if (((temp_a1 - temp_a0) & 0xFF) < 0x10) {
        goto block_43;
    }
    goto block_46;
block_42:
    if ((s32) temp_v1_5 >= 0x10) {
        goto block_46;
    }
block_43:
    initial_helper_record = (u8 *) record;
    initial_helper_width = 0x28U;
    initial_helper_direction = record->field399;
#ifdef MATCHING_INITIAL_HELPER_ARGUMENTS
    /* The operands are the initialized values used by the helper call. */
    __asm__("" : "=r"(var_s4) : "0"(var_s4), "r"(initial_helper_record), "r"(initial_helper_direction), "r"(initial_helper_width));
#endif
    initial_helper_limit = (u32) var_s4 << 10;
    initial_helper_base = 0x790000U;
#ifdef MATCHING_INITIAL_HELPER_LIMIT
    /* The initialized shift and base retain their ordinary unsigned-C values. */
    __asm__("" : "=r"(initial_helper_limit), "=r"(initial_helper_base) : "0"(initial_helper_limit), "1"(initial_helper_base));
#endif
    initial_helper_limit += initial_helper_base;
    initial_helper_limit = (u32) var_s3 + initial_helper_limit;
    if (func_80065440(initial_helper_record, initial_helper_direction << 7, initial_helper_width, initial_helper_limit) == 0) {
        goto block_46;
    }
    if (func_800652EC((u8 *)record, 0x200U) != 0) {
        goto block_46;
    }
    D_800E6CB1 = 1;
    func_8005E09C((u8 *)record, (record->field399 << 7) & 0x80, 1U);
block_46:
    if (D_800E6CB1 == 0) {
        goto block_80;
    }
    func_8005E09C((u8 *)record, (record->field399 << 7) & 0x80, 0U);
    var_v0_3 = record->z;
    if (var_v0_3 >= 0) {
        goto block_49;
    }
    var_v0_3 = -var_v0_3;
block_49:
    if (var_v0_3 >= 0x1900) {
        goto block_53;
    }
    temp_a1_2 = record->field3aa;
    temp_a0_2 = record->field399 << 7;
    temp_v1_6 = (temp_a1_2 - temp_a0_2) & 0xFF;
    if (temp_v1_6 < 0x81U) {
        var_v0_4 = (s32) temp_v1_6 < 0x30;
        goto block_56;
    }
    if (((temp_a0_2 - temp_a1_2) & 0xFF) >= 0x30) {
        goto block_58;
    }
    goto block_57;
block_53:
    temp_a1_3 = record->field3aa;
    temp_a0_3 = record->field399 << 7;
    temp_v1_7 = (temp_a1_3 - temp_a0_3) & 0xFF;
    if (temp_v1_7 < 0x81U) {
        var_v0_4 = (s32) temp_v1_7 < 0x18;
        goto block_56;
    }
    if (((temp_a0_3 - temp_a1_3) & 0xFF) >= 0x18) {
        goto block_58;
    }
    goto block_57;
block_56:
    if (var_v0_4 == 0) {
        goto block_58;
    }
block_57:
    record->field3d4 |= M2C_FIELD(((record->field398 * 2) + ((u32)scratch + 0x0)), u16 *, 0x22);
block_58:
    temp_v0 = D_800E6CB1 + 1;
    D_800E6CB1 = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 9U) {
        goto block_60;
    }
    D_800E6CB1 = 0;
block_60:
    var_v0_5 = record->x;
    if (var_v0_5 >= 0) {
        goto block_62;
    }
    var_v0_5 = -var_v0_5;
block_62:
    if (var_v0_5 < 0x23E3) {
        goto block_64;
    }
    D_800E6CB1 = 0;
block_64:
    if (M2C_FIELD(state, u8 *, 0) == 0) {
        goto block_69;
    }
    var_v0_6 = record->x;
    if (var_v0_6 >= 0) {
        goto block_67;
    }
    var_v0_6 = -var_v0_6;
block_67:
    if (var_v0_6 < 0x20E3) {
        goto block_69;
    }
    D_800E6CB1 = 0;
block_69:
    mode_compare_8 = D_800E6CB2;
    if (mode_compare_8 < 0) {
        goto block_78;
    }
    if (mode_compare_8 < 2) {
        goto block_78;
    }
    if (mode_compare_8 != 2) {
        goto block_78;
    }
    if (D_800E6CB1 == 0) {
        goto block_78;
    }
    temp_a0_4 = record->field3aa;
    temp_a1_4 = record->field399 << 7;
    temp_v1_8 = (temp_a1_4 - temp_a0_4) & 0xFF;
    if (temp_v1_8 < 0x81U) {
        goto block_76;
    }
    if (((temp_a0_4 - temp_a1_4) & 0xFF) >= 0x15) {
        goto block_77;
    }
    goto block_78;
block_76:
    if ((s32) temp_v1_8 < 0x15) {
        goto block_78;
    }
block_77:
    D_800E6CB1 += 1;
block_78:
    if (M2C_FIELD(state, u8 *, 0x13) == 0) {
        goto block_876;
    }
    D_800E6CB1 = 0;
    return;
block_80:
    if (M2C_FIELD(state, u8 *, 0x13) == 0) {
        goto block_82;
    }
    M2C_FIELD(state, u32 *, 0x28) = M2C_FIELD(state, u32 *, 0x28) + 1U;
block_82:
    (*(volatile u8 *)&sp10) = 0;
    M2C_FIELD(state, u32 *, 0x28) = M2C_FIELD(state, u32 *, 0x28) + 1U;
    if (M2C_FIELD(state, u32 *, 0x24) == 0) {
        goto block_89;
    }
    temp_v0_2 = M2C_FIELD(state, u32 *, 0x24) + 1;
    M2C_FIELD(state, u32 *, 0x24) = temp_v0_2;
    if (temp_v0_2 < 0xB5U) {
        goto block_85;
    }
    M2C_FIELD(state, u32 *, 0x24) = 0U;
block_85:
    var_v0_7 = record->z;
    if (var_v0_7 >= 0) {
        goto block_87;
    }
    var_v0_7 = -var_v0_7;
block_87:
    if (var_v0_7 >= 0x400) {
        goto block_89;
    }
    M2C_FIELD(state, u32 *, 0x24) = 0U;
block_89:
    var_v0_8 = record->z;
    if (var_v0_8 >= 0) {
        goto block_91;
    }
    var_v0_8 = -var_v0_8;
block_91:
    if (var_v0_8 < 0x1D01) {
        goto block_93;
    }
    M2C_FIELD(state, u32 *, 0x24) = 1U;
block_93:
    callback_result = func_8001E6B8(0xC8);
    if (callback_result >= (*(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF)) {
        goto block_101;
    }
    var_v0_9 = record->z;
    if (var_v0_9 >= 0) {
        goto block_96;
    }
    var_v0_9 = -var_v0_9;
block_96:
    if (var_v0_9 >= 0x9B6) {
        goto block_101;
    }
    temp_v1_9 = record->x;
    if (record->field399 == 0) {
        goto block_100;
    }
    first_coordinate_test = -temp_v1_9 < 0x22E3;
    if (first_coordinate_test == 0) {
        var_v0 = 4;
        goto block_537;
    }
#ifdef MATCHING_FIRST_SIDE_CONTINUE
    /* This initialized state pointer is used on the continuation path. */
    __asm__("" : "=r"(state) : "0"(state));
#endif
    goto block_101;
block_100:
    if (temp_v1_9 >= 0x22E3) {
        var_v0 = 4;
        goto block_537;
    }
block_101:
    temp_v1_10 = record->field399;
    if (temp_v1_10 != 0) {
        goto block_103;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0x21E3) {
        goto block_105;
    }
block_103:
    if (temp_v1_10 != 1) {
        goto block_111;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= -0x21E2) {
        goto block_111;
    }
block_105:
    if ((*(u8 *)((u32)scratch + 0x30B) & 0xFF) == 4) {
        goto block_111;
    }
    callback_result = func_8001E6B8(0x64);
    if (callback_result >= (*(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF)) {
        goto block_111;
    }
    temp_a1_5 = M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8);
    temp_v1_11 = record->field399 << 7;
    temp_a0_5 = (temp_v1_11 - temp_a1_5) & 0xFF;
    if (temp_a0_5 < 0x81U) goto early_angle_near;
    if (((temp_a1_5 - temp_v1_11) & 0xFF) < 0x30) goto early_angle_return;
    goto block_111;
early_angle_near:
    if ((s32) temp_a0_5 >= 0x30) goto block_111;
early_angle_return:
    var_v0 = 4;
    goto block_537;
block_111:
    early_bank_offset = ((((u32) func_8005CE30((u32) record->field38d) & 0xFFU) % 24U) & 0xFFU) * 0x3E8U;
    early_bank_base = D_800FF748;
#ifdef MATCHING_EARLY_BANK_CALC
    /* Both operands retain their initialized ordinary C values. */
    __asm__("" : "=r"(early_bank_base) : "0"(early_bank_base), "r"(early_bank_offset));
#endif
    other = early_bank_base + early_bank_offset;
#ifdef MATCHING_EARLY_SQUARES
    /* This initialized pointer supplies the actual following coordinate reads. */
    __asm__("" : "=r"(other) : "0"(other) : "memory");
#endif
    early_record_x = record->x;
    early_other_x = M2C_FIELD(other, s16 *, 2);
    temp_v0_3 = early_record_x - early_other_x;
    early_square_x = (u32) ((s64) temp_v0_3 * temp_v0_3);
    early_record_z = record->z;
    early_other_z = M2C_FIELD(other, s16 *, 6);
#ifdef MATCHING_EARLY_SQUARES
    __asm__("" : "=r"(early_record_z), "=r"(early_other_z) : "0"(early_record_z), "1"(early_other_z));
#endif
    temp_v0_4 = early_record_z - early_other_z;
    early_square_z = (u32) ((s64) temp_v0_4 * temp_v0_4);
#ifdef MATCHING_EARLY_SQUARES
    __asm__("" : "=r"(early_square_z) : "0"(early_square_z));
#endif
    distance_squared = early_square_x + early_square_z;
    if (func_8001E6B8(0xF - (D_800E6CB2 * 3)) != 0) {
        goto block_120;
    }
    if (distance_squared > 0x8FFFFFU) {
        goto block_120;
    }
    var_v0_10 = record->z;
    if (var_v0_10 >= 0) {
        goto block_115;
    }
    var_v0_10 = -var_v0_10;
block_115:
    if (var_v0_10 >= 0xDF4) {
        goto block_120;
    }
    temp_v1_12 = record->x;
    if (record->field399 == 0) {
        goto block_118;
    }
    var_v0_11 = -temp_v1_12 < 0x21E3;
    goto block_119;
block_118:
    var_v0_11 = temp_v1_12 < 0x21E3;
block_119:
    if (var_v0_11 == 0) {
        goto block_579;
    }
block_120:
    if (distance_squared > 0x23FFFFU) {
        goto block_128;
    }
    var_v0_12 = record->z;
    if (var_v0_12 >= 0) {
        goto block_123;
    }
    var_v0_12 = -var_v0_12;
block_123:
    if (var_v0_12 >= 0xDF4) {
        goto block_580;
    }
    temp_v1_13 = record->x;
    if (record->field399 == 0) {
        goto block_126;
    }
    var_v0_13 = -temp_v1_13 < 0x21E3;
    goto block_127;
block_126:
    var_v0_13 = temp_v1_13 < 0x21E3;
block_127:
    if (var_v0_13 != 0) {
        goto block_580;
    }
block_128:
    var_v0_14 = record->z;
    if (var_v0_14 >= 0) {
        goto block_130;
    }
    var_v0_14 = -var_v0_14;
block_130:
    if (var_v0_14 >= 0xCF4) {
        goto block_175;
    }
    temp_v1_14 = record->x;
    if (record->field399 == 0) {
        goto block_134;
    }
    if (-temp_v1_14 >= 0x1CE3) {
        goto block_135;
    }
    goto block_175;
block_134:
    if (temp_v1_14 < 0x1CE3) {
        goto block_175;
    }
block_135:
    if (*(u8 *)((u32)scratch + 0x3D0) != 0) {
        goto block_175;
    }
    temp_a1_6 = record->field3aa;
    temp_a0_6 = record->field399 << 7;
    temp_v1_15 = (temp_a0_6 - temp_a1_6) & 0xFF;
    if (temp_v1_15 < 0x81U) {
        goto block_139;
    }
    if (((temp_a1_6 - temp_a0_6) & 0xFF) < 0x20) {
        goto block_140;
    }
    goto block_166;
block_139:
    if ((s32) temp_v1_15 >= 0x20) {
        goto block_166;
    }
block_140:
    if (func_80065440((u8 *)record, record->field399 << 7, 8U, 0x240000U) == 0) {
        goto block_148;
    }
    var_v0_15 = record->z;
    if (var_v0_15 >= 0) {
        goto block_143;
    }
    var_v0_15 = -var_v0_15;
block_143:
    if (var_v0_15 >= 0xDF4) {
        goto block_148;
    }
    temp_v1_16 = record->x;
    if (record->field399 == 0) {
        goto block_146;
    }
    var_v0_16 = -temp_v1_16 < 0x21E3;
    goto block_147;
block_146:
    var_v0_16 = temp_v1_16 < 0x21E3;
block_147:
    if (var_v0_16 == 0) {
        goto block_580;
    }
block_148:
    callback_result = func_8001E6B8(0xC8);
    if (callback_result >= ((*(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF) * 2)) {
        goto block_155;
    }
    var_v0_17 = record->x;
    if (var_v0_17 >= 0) {
        goto block_151;
    }
    var_v0_17 = -var_v0_17;
block_151:
    if (var_v0_17 < 0x22E3) {
        goto block_155;
    }
    var_v0_18 = record->z;
    if (var_v0_18 >= 0) {
        goto block_154;
    }
    var_v0_18 = -var_v0_18;
block_154:
    if (var_v0_18 < 0xFF4) {
        goto block_580;
    }
block_155:
    rng_attribute = *(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC)));
    rng_delta = (rng_attribute & 0xF) * 5;
    rng_base = 0x64;
    if (func_8001E6B8(rng_base - rng_delta) != 0) {
        goto block_157;
    }
    if ((u8) record->field391 >= 6U) {
        goto block_580;
    }
block_157:
    temp_a0_7 = record->field398;
    if (M2C_FIELD((state + temp_a0_7), u8 *, 0x11) == 0) {
        goto block_166;
    }
    /* D_8010C32C aliases D_8010C328 + 4; unsigned address arithmetic
     * computes the same machine address without forming a preceding pointer. */
    rng_attribute = *(s32 *)((u32) D_8010C32C + (u32) ((temp_a0_7 * 0x108) + (record->field392 * 0xC)) - 4U);
    rng_delta = (rng_attribute & 0xF) * 5;
    rng_base = 0x64;
    if (func_8001E6B8(rng_base - rng_delta) != 0) {
        goto block_166;
    }
    var_v0_19 = record->z;
    if (var_v0_19 >= 0) {
        goto block_161;
    }
    var_v0_19 = -var_v0_19;
block_161:
    if (var_v0_19 >= 0xCF4) {
        goto block_166;
    }
    temp_v1_17 = record->x;
    if (record->field399 == 0) {
        goto block_164;
    }
    var_v0_20 = -temp_v1_17 < 0x1CE3;
    goto block_165;
block_164:
    var_v0_20 = temp_v1_17 < 0x1CE3;
block_165:
    if (var_v0_20 == 0) {
        goto block_580;
    }
block_166:
    var_v0_21 = record->z;
    if (var_v0_21 >= 0) {
        goto block_168;
    }
    var_v0_21 = -var_v0_21;
block_168:
    if (var_v0_21 >= 0x8B6) {
        goto block_175;
    }
    temp_v1_18 = record->x;
    if (record->field399 == 0) {
        goto block_172;
    }
    if (-temp_v1_18 >= 0x18E3) {
        goto block_173;
    }
    goto block_175;
block_172:
    if (temp_v1_18 < 0x18E3) {
        goto block_175;
    }
block_173:
    if (func_8001E6B8(0x64 - ((*(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF) * 5)) == 0) {
        var_v0 = 4;
        goto block_537;
    }
    if (func_8001E6B8(0x64 - ((*(s32 *)((u8 *)D_8010C32C + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF) * 5)) == 0) {
        var_v0 = 4;
        goto block_537;
    }
block_175:
    temp_v1_19 = record->x;
    if (record->field399 == 0) goto signed_coordinate_near;
    if (-temp_v1_19 < -0x1CE2) goto signed_coordinate_return;
    goto block_179;
signed_coordinate_near:
    if (temp_v1_19 >= -0x1CE2) goto block_179;
signed_coordinate_return:
    var_v0 = 3;
    goto block_537;
block_179:
    temp_v1_20 = *(D_800C84F0 + ((M2C_FIELD((((u32)scratch + 0x0) + record->field398), u8 *, 0x2DD) / 10) & 0xFF));
    if (temp_v1_20 == 0xA) {
        goto block_185;
    }
    if ((s32) temp_v1_20 >= 0xB) {
        goto block_183;
    }
    var_s4 = 9;
    if (temp_v1_20 == 0) {
        goto block_186;
    }
    var_s4 = 5;
    goto block_186;
block_183:
    var_s4 = 7;
    if (temp_v1_20 == 0x14) {
        goto block_186;
    }
    var_s4 = 5;
    goto block_186;
block_185:
    var_s4 = 5;
#ifdef MATCHING_PHASE_TEN_PATH
    /* This is the initialized phase actually used after the branch joins. */
    __asm__("" : "=r"(var_s4) : "0"(var_s4));
#endif
block_186:
    phase_test = var_s4 < (s32) M2C_FIELD(state, u8 *, 3);
    if (!phase_test) {
        goto block_192;
    }
    temp_v1_21 = record->field399;
    if (temp_v1_21 != 0) {
        goto block_189;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0) {
        goto block_191;
    }
block_189:
    if (temp_v1_21 != 1) {
        goto block_192;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) <= 0) {
        goto block_192;
    }
block_191:
    var_v0 = 5;
    goto block_537;
block_192:
    attribute_word = *(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC)));
    attribute_base = 0x14;
    var_s4 = attribute_base - ((attribute_word & 0xF) * 2);
    if (func_8001E6B8(var_s4) != 0) {
        goto block_225;
    }
    early_call_record = (u8 *) record;
    if (M2C_FIELD(state, u8 *, 0) == 0) {
        goto block_225;
    }
    if (func_80065440(early_call_record, record->field399 << 7, 0x20U, 0x640000U) == 0) {
        goto block_202;
    }
    var_v0_22 = record->x;
    if (var_v0_22 >= 0) {
        goto block_197;
    }
    var_v0_22 = -var_v0_22;
block_197:
    if (var_v0_22 >= 0x1DE2) {
        goto block_202;
    }
    var_v0_23 = record->z;
    if (var_v0_23 >= 0) {
        goto block_200;
    }
    var_v0_23 = -var_v0_23;
block_200:
    if (var_v0_23 >= 0xDF4) {
        goto block_202;
    }
    early_call_record = (u8 *) record;
    var_a1 = ((ActorView *) early_call_record)->field399;
    var_a2 = 1;
    var_a1 = (var_a1 << 7) & 0x80;
    goto block_215;
block_202:
    early_angle_x = record->x;
    early_angle_side = record->field399;
    early_angle_z = record->z;
    var_a2_2 = -0x3320;
    if (early_angle_side != 0) {
        goto block_204;
    }
    var_a2_2 = 0x3320;
block_204:
    temp_v0_5 = func_8005B36C(early_angle_x, early_angle_z, var_a2_2, 0);
    if (func_80065440((u8 *)record, temp_v0_5 & 0xFF, 0x28U, (D_800E6CB2 << 0x10) + 0x790000) == 0) {
        goto block_216;
    }
    var_v0_24 = record->x;
    if (var_v0_24 >= 0) {
        goto block_207;
    }
    var_v0_24 = -var_v0_24;
block_207:
    if (var_v0_24 >= 0x21E2) {
        goto block_216;
    }
    temp_a0_8 = record->field3aa;
    temp_v1_22 = (temp_a0_8 - temp_v0_5) & 0xFF;
    if (temp_v1_22 < 0x81U) {
        goto block_211;
    }
    early_true_flag = 1;
    if (((temp_v0_5 - temp_a0_8) & 0xFF) < 0x20) {
        goto block_212;
    }
    sp10 = 0;
    goto block_214;
block_211:
    early_true_flag = 1;
    if ((s32) temp_v1_22 >= 0x20) {
        goto block_213;
    }
block_212:
#ifdef MATCHING_EARLY_TRUE_FLAG
    /* The flag is initialized on each incoming path and remains one. */
    __asm__("" : "=r"(early_true_flag) : "0"(early_true_flag));
#endif
    sp10 = early_true_flag;
    goto block_214;
block_213:
    sp10 = 0;
block_214:
    early_call_record = (u8 *) record;
    __asm__("" : : "r"(sp10));
    var_a1 = temp_v0_5 & 0xFF;
    /* The real LBU zero-extends this byte. Ordinary reference: var_a2=(u32)sp10. */
    __asm__("" : "=r"(var_a2) : "0"(sp10));
block_215:
    func_8005E09C(early_call_record, var_a1, (u32) var_a2);
    D_800E6CB1 = 5;
    return;
block_216:
    var_v0_25 = record->z;
    if (var_v0_25 >= 0) {
        goto block_218;
    }
    var_v0_25 = -var_v0_25;
block_218:
    if (var_v0_25 >= 0xFF4) {
        goto block_225;
    }
    temp_v1_23 = record->x;
    if (record->field399 == 0) {
        goto block_222;
    }
    if (-temp_v1_23 >= 0x23E3) {
        goto block_223;
    }
    goto block_225;
block_222:
    if (temp_v1_23 < 0x23E3) {
        goto block_225;
    }
block_223:
    if (func_8001E6B8(0x64 - ((*(D_8010C32B + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF) * 0xA)) == 0) {
        var_v0 = 4;
        goto block_537;
    }
    if (func_8001E6B8(0x64 - ((*(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF) * 5)) == 0) {
        var_v0 = 4;
        goto block_537;
    }
block_225:
    var_v0_26 = record->z;
    if (var_v0_26 >= 0) {
        goto block_227;
    }
    var_v0_26 = -var_v0_26;
block_227:
    if (var_v0_26 < 0x8B7) {
        goto block_243;
    }
    var_v0_27 = record->x;
    if (var_v0_27 >= 0) {
        goto block_230;
    }
    var_v0_27 = -var_v0_27;
block_230:
    if (var_v0_27 >= 0x2E08) {
        goto block_243;
    }
    temp_v1_24 = record->field399;
    if (temp_v1_24 != 0) {
        goto block_233;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0x1781) {
        goto block_235;
    }
block_233:
    if (temp_v1_24 != 1) {
        goto block_243;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= -0x1780) {
        goto block_243;
    }
block_235:
    callback_result = func_80065440((u8 *)record, (u32) M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8), (D_800E6CB2 * 4) + 0x40, 0xA90000U);
    final_call_record = (u8 *) record;
    if (callback_result == 0) {
        goto block_241;
    }
    var_v0_28 = record->x;
    if (var_v0_28 >= 0) {
        goto block_238;
    }
    var_v0_28 = -var_v0_28;
block_238:
    var_a2_3 = 0;
    if (var_v0_28 < 0x2C09) {
        goto block_240;
    }
    var_a1_2 = M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8);
    goto block_875;
block_240:
    var_a1_2 = M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8);
    var_a2_3 = 1;
    goto block_875;
block_241:
    callback_result = func_80065440((u8 *)record, (u32) M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8), 0x30U, 0x640000U);
    final_call_record = (u8 *) record;
    if (callback_result == 0) {
        goto block_243;
    }
    var_a1_2 = M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8);
    var_a2_3 = 0;
    goto block_875;
block_243:
    func_80064B44((u8 *)record);
    if (M2C_FIELD(state, u32 *, 0x24) == 0) {
        goto block_251;
    }
    if (record->z <= 0) {
        goto block_247;
    }
    var_a0 = D_800C84B8;
    if (record->field399 == 0) {
        goto block_250;
    }
    var_a0 = D_800C84C8;
    goto block_249;
block_247:
    var_a0 = D_800C84C0;
    if (record->field399 == 0) {
        goto block_250;
    }
    var_a0 = D_800C84D0;
block_249:
block_250:
    func_800653D4(var_a0, 4U, 2U);
block_251:
    if (M2C_FIELD(state, u8 *, 0) != 0) {
        goto block_270;
    }
    temp_v1_25 = record->field391;
    var_s4 = 0;
    if ((s32) temp_v1_25 >= 0x1A) {
        goto block_254;
    }
    range_below_17 = (s32) temp_v1_25 < 0x11;
#ifdef MATCHING_RANGE_COMPARISON
    /* The initialized comparison result has the same value in ordinary C. */
    __asm__("" : "=r"(range_below_17) : "0"(range_below_17));
#endif
    var_s4 = range_below_17 ^ 1;
block_254:
    temp_v1_26 = record->field399;
    if (temp_v1_26 != 0) {
        goto block_257;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < -0xBC0) {
        goto block_260;
    }
block_257:
    if (temp_v1_26 != 1) {
        goto block_263;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0xBC1) {
        goto block_263;
    }
block_260:
    if (func_800652EC((u8 *)record, (var_s4 * 0x240000) | 0x600) == 0) {
        goto block_263;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 3U, 0x38U);
    temp_s0 = var_a0_2 & 0xFF;
    if (temp_s0 != 0xFF) {
        goto block_731;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 1U, 0x20U);
    if ((var_a0_2 & 0xFF) != temp_s0) {
        goto block_731;
    }
block_263:
    temp_v1_27 = record->field399;
    if (temp_v1_27 != 0) {
        goto block_265;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0) {
        goto block_267;
    }
block_265:
    if (temp_v1_27 != 1) {
        goto block_270;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) <= 0) {
        goto block_270;
    }
block_267:
    if (var_s4 == 0) {
        goto block_270;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 1U, 0x20U);
    temp_s0_2 = var_a0_2 & 0xFF;
    if (temp_s0_2 != 0xFF) {
        goto block_731;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 1U, 0x30U);
    if ((var_a0_2 & 0xFF) != temp_s0_2) {
        goto block_731;
    }
block_270:
    temp_v1_28 = record->field399;
    if (temp_v1_28 != 0) {
        goto block_272;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0x1781) {
        goto block_279;
    }
block_272:
    if (temp_v1_28 != 1) {
        goto block_274;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < -0x1780) {
        goto block_279;
    }
block_274:
    if (func_8001E6B8(0xA) != 0) {
        goto block_322;
    }
    temp_v1_29 = record->field399;
    if (temp_v1_29 != 0) {
        goto block_277;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0xBC1) {
        goto block_279;
    }
block_277:
    if (temp_v1_29 != 1) {
        goto block_322;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= -0xBC0) {
        goto block_322;
    }
block_279:
    if (record->field396 == 3) {
        goto block_322;
    }
    temp_v1_30 = 4 - (*(u16 *)((u8 *)D_8010C32E + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF);
    if (temp_v1_30 >= 5U) {
        goto block_287;
    }
    switch (temp_v1_30) {
case 4:
    var_s4 = 2;
    goto block_288;
case 3:
    var_s4 = 3;
    goto block_288;
case 2:
    var_s4 = 5;
    goto block_288;
case 1:
    var_s4 = 8;
    goto block_288;
case 0:
    var_s4 = 0xC;
    goto block_288;
}
block_287:
    var_s4 = 0x10;
block_288:
    switch_mode = D_800E6CB2;
    if (switch_mode == 1) {
        goto block_296;
    }
    if (switch_mode >= 2) {
        goto block_292;
    }
    if (switch_mode == 0) {
        goto block_294;
    }
    goto block_296;
block_292:
    if (switch_mode == 2) {
        goto block_295;
    }
    goto block_296;
block_294:
    var_s4 *= 2;
    goto block_296;
block_295:
    switch_sign = var_s4 >> 31;
#ifdef MATCHING_SWITCH_SIGN
    /* This initialized value is the actual signed dividend's sign. */
    __asm__("" : : "r"(switch_sign));
#endif
#if WE3_LEGACY_PRODUCT_VIEW
    {
        union { s64 full; struct { s32 high; } words; } product;
        register s32 high __asm__("$10");
        product.full = (s64)var_s4 * 0x55555556LL;
        __asm__("" : : "x"(product.full));
        high = product.words.high;
        __asm__("" : : "r"(high));
        var_s4 = high - switch_sign;
    }
#else
    var_s4 /= 3;
#endif
block_296:
    if (func_8001E6B8(var_s4) != 0) {
        goto block_300;
    }
    loop_index = 0;
    first_iterator_offset = ((func_8005CE14((u32) record->field38d) & 0xFF) * 0x3E8) + 0x2710;
    {
    /* a-(0U-b) == a+b modulo 2^32; initialized base/address operands
     * constrain allocation without adding an access or an incoming value. */
    u8 *local_bank=D_800FF748;
    __asm__("" : "=r"(first_iterator_offset) : "0"(first_iterator_offset));
    other=(u8*)((u32)local_bank-(0U-first_iterator_offset));
    __asm__ __volatile__("" : : "r"(local_bank),"r"(other) : "$2","$4","$5","$6","$7","$8","$10","$11","$12","$13","$14","$15","$24","$25");
    }
loop_298:
    callback_result = func_80065CB8((u8 *)record, other);
    loop_index += 1;
    if (callback_result != 0) {
        goto block_864;
    }
    other -= 0x3E8;
    if ((u32) (loop_index & 0xFF) < 0xAU) {
        goto loop_298;
    }
block_300:
    if (func_8001E6B8(var_s4) != 0) {
        goto block_308;
    }
    temp_a1_7 = record->field3aa;
    temp_a0_9 = record->field399 << 7;
    temp_v1_31 = (temp_a0_9 - temp_a1_7) & 0xFF;
    if (temp_v1_31 < 0x81U) {
        goto block_304;
    }
    if (((temp_a1_7 - temp_a0_9) & 0xFF) < 0x20) goto block_305;
    goto block_308;
block_304:
    if ((s32) temp_v1_31 < 0x20) goto block_305;
    goto block_308;
block_305:
    loop_index = 0;
    first_iterator_offset = ((func_8005CE14((u32) record->field38d) & 0xFF) * 0x3E8) + 0x3E8;
    second_iterator_base = D_800FF748;
#ifdef MATCHING_OTHER_ITERATOR_BASES
    __asm__("" : "=r"(second_iterator_base) : "0"(second_iterator_base), "r"(first_iterator_offset));
#endif
    other = second_iterator_base + first_iterator_offset;
loop_306:
    callback_result = func_80066414((u8 *)record, other);
    loop_index += 1;
    if (callback_result != 0) {
        goto block_863;
    }
    other += 0x3E8;
    if ((u32) (loop_index & 0xFF) < 0xAU) {
        goto loop_306;
    }
block_308:
    loop_index = 0;
    first_iterator_offset = ((func_8005CE14((u32) record->field38d) & 0xFF) * 0x3E8) + 0x3E8;
    {
    /* a-(0U-b) == a+b modulo 2^32; initialized base/address operands
     * constrain allocation without adding an access or an incoming value. */
    u8 *local_bank=D_800FF748;
    __asm__("" : "=r"(first_iterator_offset) : "0"(first_iterator_offset));
    other=(u8*)((u32)local_bank-(0U-first_iterator_offset));
    __asm__ __volatile__("" : : "r"(local_bank),"r"(other) : "$2","$4","$5","$6","$7","$8","$10","$11","$12","$13","$14","$15","$24","$25");
    }
loop_309:
    callback_result = func_80066150((u8 *)record, other);
    loop_index += 1;
    if (callback_result != 0) {
        goto block_864;
    }
    other += 0x3E8;
    if ((u32) (loop_index & 0xFF) < 0xAU) {
        goto loop_309;
    }
    if (func_8001E6B8(var_s4) != 0) {
        goto block_322;
    }
    if (record->z < 0x1081) {
        goto block_317;
    }
    temp_a0_10 = record->field3aa;
    temp_v1_32 = (0xC0 - temp_a0_10) & 0xFF;
    if (temp_v1_32 < 0x81U) {
        goto block_315;
    }
    var_v0_29 = ((temp_a0_10 + 0x40) & 0xFF) < 0x20;
    goto block_316;
block_315:
    var_v0_29 = (s32) temp_v1_32 < 0x20;
block_316:
    if (var_v0_29 != 0) {
        goto block_526;
    }
block_317:
    if (record->z >= -0x1080) {
        goto block_322;
    }
    temp_a0_11 = record->field3aa;
    temp_v1_33 = (0x40 - temp_a0_11) & 0xFF;
    if (temp_v1_33 < 0x81U) {
        goto block_320;
    }
    var_v0_30 = ((temp_a0_11 - 0x40) & 0xFF) < 0x20;
    goto block_321;
block_320:
    var_v0_30 = (s32) temp_v1_33 < 0x20;
block_321:
    if (var_v0_30 != 0) {
        goto block_526;
    }
block_322:
    var_v0_31 = record->x;
    if (var_v0_31 >= 0) {
        goto block_324;
    }
    var_v0_31 = -var_v0_31;
block_324:
    if (var_v0_31 < 0x2E09) {
        goto block_338;
    }
    var_v0_32 = record->z;
    if (var_v0_32 >= 0) {
        goto block_327;
    }
    var_v0_32 = -var_v0_32;
block_327:
    if (var_v0_32 >= 0x12F4) {
        goto block_338;
    }
    var_a0_2 = func_800655BC((u8 *)record, (u32) M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8), 0U, 0x20U);
    if ((var_a0_2 & 0xFF) != 0xFF) {
        goto block_731;
    }
    var_v0_33 = record->x;
    if (var_v0_33 >= 0) {
        goto block_331;
    }
    var_v0_33 = -var_v0_33;
block_331:
    if (var_v0_33 < 0x2E09) {
        goto block_335;
    }
    var_a1_3 = 0xC0;
    if (record->z >= 0) {
        goto block_334;
    }
    var_a1_3 = 0x40;
block_334:
    middle_call_record = (u8 *) record;
    goto block_336;
block_335:
    middle_call_record = (u8 *) record;
    var_a1_3 = M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8);
block_336:
    func_8005E09C(middle_call_record, (u32) var_a1_3, 0U);
    if (func_800652EC((u8 *)record, (D_800E6CB2 * 0xC0) + 0x200) == 0) {
        goto block_876;
    }
    M2C_FIELD(state, s8 *, 0x14) = 4;
    goto block_538;
block_338:
    state_phase = M2C_FIELD(state, u8 *, 0x15);
    if (state_phase == 2) {
        goto block_426;
    }
    if (state_phase >= 3) {
        goto block_342;
    }
    if (state_phase == 0) {
        goto block_344;
    }
    goto block_615;
block_342:
    if (state_phase == 4) {
        goto block_545;
    }
    goto block_615;
block_344:
    if (record->field38e != 0xC) {
        goto block_347;
    }
    if ((u8) record->field390 < 0xAU) {
        goto block_347;
    }
    var_a0_2 = func_800655BC((u8 *)record, (u32) record->field3aa, 2U, 0x18U);
    if ((var_a0_2 & 0xFF) != 0xFF) {
        goto block_731;
    }
block_347:
    var_a0_3 = D_800C84B0;
    if (record->field399 != 0) {
        goto block_349;
    }
    var_a0_3 = D_800C84A8;
block_349:
    var_s5 = func_800653D4(var_a0_3, 2U, 0U);
    if ((var_s5 & 0xFF) != 0xFF) {
        goto block_353;
    }
    var_a0_4 = D_800C84B0;
    if (record->field399 != 0) {
        goto block_352;
    }
    var_a0_4 = D_800C84A8;
block_352:
    var_s5 = func_800653D4(var_a0_4, 8U, 1U);
    goto block_362;
block_353:
    temp_v1_34 = record->field396;
    if (temp_v1_34 == 0) {
        goto block_362;
    }
    if (temp_v1_34 == 2) {
        goto block_362;
    }
    temp_v1_35 = record->field399;
    if (temp_v1_35 != 0) {
        goto block_358;
    }
    middle_true_flag = 1;
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) > 0) {
        goto block_361;
    }
block_358:
    if (temp_v1_35 != 1) {
        goto block_362;
    }
    second_flag_coordinate = M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2);
    if (second_flag_coordinate >= 0) {
        goto block_362;
    }
#ifdef MATCHING_SECOND_FLAG_COORDINATE
    /* This is the initialized halfword already used by the branch. */
    __asm__("" : : "r"(second_flag_coordinate));
#endif
    middle_true_flag = 1;
block_361:
#ifdef MATCHING_MIDDLE_TRUE_FLAG
    /* Both incoming paths initialize the actual value written to (*(volatile u8 *)&sp10). */
    __asm__("" : "=r"(middle_true_flag) : "0"(middle_true_flag));
#endif
    (*(volatile u8 *)&sp10) = middle_true_flag;
block_362:
    if ((var_s5 & 0xFF) != (record->field399 << 7)) {
        goto block_365;
    }
    if (M2C_FIELD(state, s32 *, 0x28) == 0) {
        goto block_365;
    }
    M2C_FIELD(state, u32 *, 0x28) = M2C_FIELD(state, u32 *, 0x28) - 1U;
block_365:
    temp_v1_36 = record->field399;
    var_s4_4 = 0;
    if (temp_v1_36 != 0) {
        goto block_367;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0) {
        goto block_369;
    }
block_367:
    if (temp_v1_36 != 1) {
        goto block_385;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) <= 0) {
        goto block_385;
    }
block_369:
    temp_v0_6 = record->x;
#ifdef MATCHING_MIDDLE_COORDINATE
    /* This initialized signed halfword has the same value in ordinary C. */
    __asm__("" : "=r"(temp_v0_6) : "0"(temp_v0_6));
#endif
    var_v1 = temp_v0_6;
    if (temp_v0_6 >= 0) {
        goto block_371;
    }
    var_v1 = -var_v1;
block_371:
    if (var_v1 < 0x1991) {
        goto block_373;
    }
    var_s4_4 = -0x1E;
    goto block_375;
block_373:
    middle_range_below = var_v1 < 0x110B;
#ifdef MATCHING_MIDDLE_RANGE
    /* The comparison result is initialized and unchanged by this aid. */
    __asm__("" : "=r"(middle_range_below) : "0"(middle_range_below));
#endif
    if (middle_range_below) {
        goto block_375;
    }
    var_s4_4 = -0x14;
block_375:
    temp_v1_37 = record->field391;
    if ((s32) temp_v1_37 >= 0x1A) {
        goto block_379;
    }
    if ((s32) temp_v1_37 < 0x11) {
        goto block_379;
    }
    if (func_800652EC((u8 *)record, 0x500U) == 0) {
        goto block_379;
    }
    var_s4_4 = -0x28;
block_379:
    temp_a1_8 = record->field3aa;
    temp_a0_12 = record->field399 << 7;
    temp_v1_38 = (temp_a0_12 - temp_a1_8) & 0xFF;
    if (temp_v1_38 < 0x81U) {
        goto block_382;
    }
    if (((temp_a1_8 - temp_a0_12) & 0xFF) >= 0x51) {
        goto block_383;
    }
    goto block_392;
block_382:
    if ((s32) temp_v1_38 < 0x51) {
        goto block_392;
    }
block_383:
    if (func_800652EC((u8 *)record, 0x300U) == 0) {
        goto block_392;
    }
    var_v0 = 2;
    goto block_537;
block_385:
    temp_v0_7 = record->x;
#ifdef MATCHING_SECOND_MIDDLE_COORDINATE
    /* This initialized sign-extended halfword is unchanged by the aid. */
    __asm__("" : "=r"(temp_v0_7) : "0"(temp_v0_7));
#endif
    var_v1_2 = temp_v0_7;
    if (temp_v0_7 >= 0) {
        goto block_387;
    }
    var_v1_2 = -var_v1_2;
block_387:
    if (var_v1_2 < 0x1991) {
        goto block_389;
    }
    middle_attribute_six = *(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF;
#ifdef MATCHING_MIDDLE_SIX
    /* The masked attribute is initialized and is the actual calculation input. */
    __asm__("" : "=r"(middle_attribute_six) : "0"(middle_attribute_six));
#endif
    middle_attribute_triple = middle_attribute_six * 3;
#ifdef MATCHING_MIDDLE_SIX
    /* This intermediate retains its ordinary-C value. */
    __asm__("" : "=r"(middle_attribute_triple) : "0"(middle_attribute_triple));
#endif
    var_s4_4 = middle_attribute_triple * 2;
    goto block_392;
block_389:
    second_middle_range_below = var_v1_2 < 0x110B;
#ifdef MATCHING_SECOND_MIDDLE_RANGE
    /* The initialized comparison value is unchanged by the dependency. */
    __asm__("" : "=r"(second_middle_range_below) : "0"(second_middle_range_below));
#endif
    if (second_middle_range_below) {
        goto block_391;
    }
    middle_attribute_small = *(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF;
#ifdef MATCHING_MIDDLE_FIVE_FOUR
    __asm__("" : "=r"(middle_attribute_small) : "0"(middle_attribute_small));
#endif
    middle_attribute_quad = middle_attribute_small * 4;
#ifdef MATCHING_MIDDLE_FIVE_FOUR
    __asm__("" : "=r"(middle_attribute_quad) : "0"(middle_attribute_quad), "r"(middle_attribute_small));
#endif
    var_s4_4 = middle_attribute_quad + middle_attribute_small;
    goto block_392;
block_391:
    middle_attribute_small = *(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF;
#ifdef MATCHING_MIDDLE_FIVE_FOUR
    /* Both values are real, initialized arithmetic inputs. */
    __asm__("" : "=r"(middle_attribute_small) : "0"(middle_attribute_small));
#endif
    var_s4_4 = middle_attribute_small * 4;
block_392:
    mode_compare_1 = D_800E6CB2;
    if (mode_compare_1 == 1) {
        goto block_395;
    }
    if (mode_compare_1 < 2) {
        goto block_395;
    }
    if (mode_compare_1 != 2) {
        goto block_395;
    }
#ifdef MATCHING_MIDDLE_HALF
    /* On this compiler signed right shift is arithmetic; the C reference
     * below defines truncation toward zero for every signed word. */
    middle_half_adjusted = var_s4_4 + (s32) ((u32) var_s4_4 >> 31);
    __asm__("" : "=r"(middle_half_adjusted) : "0"(middle_half_adjusted));
    var_s4_4 = middle_half_adjusted >> 1;
#else
    var_s4_4 = var_s4_4 / 2;
#endif
block_395:
    {
#ifdef MATCHING_MIDDLE_STATE_LIMIT
    register s32 middle_state_limit __asm__("$2");
    register s32 middle_state_counter __asm__("$3");
#else
    s32 middle_state_limit, middle_state_counter;
#endif
    s32 middle_state_flag;
    middle_state_limit = M2C_FIELD(state, u8 *, 0);
    if (middle_state_limit != 0) {
        goto block_400;
    }
    middle_state_limit = var_s4_4 + 0x1E;
    middle_state_counter = M2C_FIELD(state, s32 *, 0x28);
#ifdef MATCHING_MIDDLE_STATE_LIMIT
    /* The initialized comparison operands retain their ordinary C values. */
    __asm__("" : "=r"(middle_state_limit) : "0"(middle_state_limit), "r"(middle_state_counter));
#endif
    middle_state_flag = 2;
    if (middle_state_limit >= middle_state_counter) {
        goto block_400;
    }
    M2C_FIELD(state, s8 *, 0x14) = middle_state_flag;
    M2C_FIELD(state, u8 *, 0x15) = 0U;
    wrapped_counter = M2C_FIELD(state, u32 *, 0x28) - 0x10U;
#ifdef MATCHING_COUNTER_WORD
    temp_v0_8 = (s32) wrapped_counter;
#else
    temp_v0_8 = wrapped_counter <= 0x7FFFFFFFU ? (s32) wrapped_counter : -1 - (s32) ~wrapped_counter;
#endif
    M2C_FIELD(state, u32 *, 0x28) = wrapped_counter;
    if (temp_v0_8 < 0x3D) {
        goto block_876;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 0U, 0x20U);
    if ((var_a0_2 & 0xFF) == 0xFF) {
        goto block_876;
    }
    selected_phase = 1;
    M2C_FIELD(state, s8 *, 0x14) = middle_state_flag;
    goto block_732;
    }
block_400:
    if ((*(u8 *)((u32)scratch + 0x30B) & 0xFF) != 4) {
        goto block_402;
    }
    M2C_FIELD(state, s8 *, 0x14) = 1;
    M2C_FIELD(state, u8 *, 0x15) = 4U;
    return;
block_402:
    if ((var_s5 & 0xFF) == 0xFF) {
        goto block_404;
    }
    if (func_80054F1C((u8 *)record) == 0) {
        goto block_774;
    }
block_404:
    callback_result = func_8001E6B8(2);
#ifdef MATCHING_POST_RNG_SELECTOR
    /* The initialized local selector is unchanged by this empty dependency. */
    __asm__("" : "=r"(var_s5) : "0"(var_s5));
#endif
    var_v1_3 = var_s5 & 0xFF;
    if (callback_result == 0) {
        goto block_413;
    }
    var_v0_34 = record->z;
    if (var_v0_34 >= 0) {
        goto block_407;
    }
    var_v0_34 = -var_v0_34;
block_407:
    if (var_v0_34 >= 0xDF4) {
        goto block_414;
    }
    temp_v1_39 = record->x;
#ifdef MATCHING_MIDDLE_SIDE_RELOAD
    /* The initialized local selector is consumed after the side tests. */
    __asm__("" : "=r"(var_s5) : "0"(var_s5));
#endif
    if (record->field399 == 0) goto middle_side_zero;
    middle_coordinate_test = -temp_v1_39 < 0x21E3;
    if (middle_coordinate_test == 0) {
        var_v0 = 4;
        goto block_537;
    }
    var_v1_3 = var_s5 & 0xFF;
    goto block_413;
middle_side_zero:
    if (temp_v1_39 >= 0x21E3) {
        var_v0 = 4;
        goto block_537;
    }
    var_v1_3 = var_s5 & 0xFF;
block_413:
block_414:
    middle_helper_record = (u8 *) record;
    if (var_v1_3 != 0xFF) {
        goto block_416;
    }
    middle_fallback_side = record->field399;
#ifdef MATCHING_MIDDLE_FALLBACK_SIDE
    /* This initialized byte is the real selector input. */
    __asm__("" : "=r"(middle_fallback_side) : "0"(middle_fallback_side));
#endif
    var_s5 = middle_fallback_side << 7;
block_416:
    temp_s0_3 = var_s5 & 0xFF;
    temp_v0_9 = func_80049398(middle_helper_record, temp_s0_3, 0x100000U);
    if (temp_s0_3 == (temp_v0_9 & 0xFF)) {
        goto block_774;
    }
    var_v0_35 = record->z;
    if (var_v0_35 >= 0) {
        goto block_419;
    }
    var_v0_35 = -var_v0_35;
block_419:
    if (var_v0_35 < 0x1D01) {
        goto block_421;
    }
    if (record->field3a0 != 0) {
        goto block_876;
    }
block_421:
    temp_a0_13 = record->field3aa;
    var_s5 = temp_v0_9;
    temp_v1_40 = (temp_a0_13 - var_s5) & 0xFF;
    if (temp_v1_40 < 0x81U) {
        goto block_423;
    }
    var_v0_36 = (s32) ((var_s5 - temp_a0_13) & 0xFF) < 0x10;
    goto block_424;
block_423:
    var_v0_36 = (s32) temp_v1_40 < 0x10;
block_424:
    final_call_record = (u8 *) record;
    if (var_v0_36 != 0) {
        goto block_876;
    }
    var_a1_2 = var_s5 & 0xFF;
    var_a2_3 = 0;
    goto block_875;
block_426:
    mode_compare_2 = D_800E6CB2;
    M2C_FIELD(state, u32 *, 0x24) = 0U;
    if (mode_compare_2 == 1) {
        goto block_430;
    }
    if (mode_compare_2 >= 2) {
        goto block_432;
    }
    var_s4 = 0x40000;
    if (D_800E6CB2 != 0) {
        goto block_433;
    }
    var_s4 = -0x40000;
    goto block_433;
block_430:
    if ((*(s32 *)((u32)scratch + 0x290) % 240) >= 0x78) {
        goto block_433;
    }
    var_s4 = -0x10000;
    goto block_433;
block_432:
    var_s4 = 0x40000;
block_433:
    temp_v1_41 = record->field399;
    if (((temp_v1_41 == 0) && (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0)) ||
        ((temp_v1_41 == 1) && (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) > 0))) {
        var_s4 += 0x90000;
    }
    loop_index = 0;
    do {
        M2C_FIELD((state + (loop_index & 0xFF)), s8 *, 0x16) = 0;
        loop_index += 1;
    } while ((u32) (loop_index & 0xFF) < 8U);
    loop_index = 0;
    {
#ifdef MATCHING_FIRST_SPILL
    volatile s32 sp18;
#else
    s32 sp18;
#endif
#ifdef MATCHING_SIGNED_SHIFT
    early_saved_sign = var_s4 >> 0x1F;
#else
    early_saved_sign = var_s4 < 0 ? -1 : 0;
#endif
#ifdef MATCHING_EARLY_SAVED_SIGN
    /* The initialized sign is the actual word saved for this loop. */
    __asm__("" : : "r"(early_saved_sign));
#endif
    sp18 = early_saved_sign;
loop_441:
    var_v1_4 = loop_index & 0xFF;
    if (var_v1_4 < 0) {
        goto block_447;
    }
    if (var_v1_4 < 2) {
        goto block_445;
    }
    if (var_v1_4 == 2) {
        goto block_446;
    }
    goto block_447;
block_445:
    first_list_offset = (((M2C_FIELD((((record->field399 ^ 1) * 2) + ((u32)scratch + 0x0) + var_v1_4), u8 *, 0x31E) % 24) & 0xFF) * 0x3E8);
    first_list_base = D_800FF748;
#ifdef MATCHING_FIRST_LIST_BANK
    /* Both actual address operands retain their initialized C values. */
    __asm__("" : "=r"(first_list_base) : "0"(first_list_base), "r"(first_list_offset));
#endif
    other = first_list_base + first_list_offset;
    goto block_447;
block_446:
    signed_list_result = func_800658D0((u8 *)record, 1U);
    signed_list_sign = signed_list_result >> 31;
#ifdef MATCHING_LIST_RESULT_SIGN
    /* This is the initialized sign of the full signed helper result. */
    __asm__("" : : "r"(signed_list_sign));
#endif
    signed_list_offset = (u32) ((signed_list_result % 24) * 0x3E8);
    first_list_base = D_800FF748;
#ifdef MATCHING_FIRST_LIST_SIGNED_BANK
    /* This empty dependency preserves both initialized C address operands. */
    __asm__("" : "=r"(first_list_base) : "0"(first_list_base), "r"(signed_list_offset));
#endif
    other = (u8 *) ((u32) first_list_base + signed_list_offset);
block_447:
    {
    register s32 difference __asm__("$2");
    register u32 first_square __asm__("$3"), second_square __asm__("$8");
    temp_a0_14=record->x;
    temp_a2=M2C_FIELD(other,s16*,2);
    difference=temp_a0_14-temp_a2;
    first_square=(u32)((s64)difference*difference);
    temp_a1_9=record->z;
    temp_a3=M2C_FIELD(other,s16*,6);
    difference=temp_a1_9-temp_a3;
    second_square=(u32)((s64)difference*difference);
    distance_squared=first_square+second_square;
    }
#ifdef MATCHING_DELTA_COORDINATES
    /* The already computed differences and actual coordinates reconstruct
     * the same four halfword values; direct arguments below are the reference. */
    var_s5 = func_8005B36C(
        SIGNED_LOW_HALF((u32) ((s32) temp_a0_14 - (s32) temp_a2) + (u32) temp_a2),
        SIGNED_LOW_HALF((u32) ((s32) temp_a1_9 - (s32) temp_a3) + (u32) temp_a3),
        SIGNED_LOW_HALF((u32) temp_a0_14 - (u32) ((s32) temp_a0_14 - (s32) temp_a2)),
        SIGNED_LOW_HALF((u32) temp_a1_9 - (u32) ((s32) temp_a1_9 - (s32) temp_a3)));
#else
    var_s5 = func_8005B36C((s32) temp_a0_14, (s32) temp_a1_9, (s32) temp_a2, (s32) temp_a3);
#endif
    initial_width_test = distance_squared < (u32) (var_s4 + 0x100000);
#ifdef MATCHING_DISTANCE_THRESHOLD
    /* The initialized comparison retains its ordinary C value. */
    __asm__("" : "=r"(initial_width_test) : "0"(initial_width_test));
#endif
    candidate_width = initial_width_test;
#ifdef MATCHING_SIGNED_SHIFT
    initial_width_constant = 0x90000;
    initial_width_half = (s32) (var_s4 - sp18) >> 1;
    initial_width_half += initial_width_constant;
    if (distance_squared >= (u32) initial_width_half) {
#else
    if (distance_squared >= (u32) ((var_s4 / 2) + 0x90000)) {
#endif
        goto block_449;
    }
    candidate_width = 8;
block_449:
#if WE3_LEGACY_PRODUCT_VIEW
    {
      union {s64 full;struct {s32 high;} words;} product;
      register s32 high __asm__("$10");
      register s32 q __asm__("$3");
      register u32 threshold __asm__("$2");
      product.full=(s64)var_s4*0x55555556LL;
      __asm__("" : : "x"(product.full),"r"(sp18));
      threshold=0x40000;
      high=product.words.high;
      __asm__("" : : "r"(high));
      q=high-sp18;
      __asm__("" : "=r"(q) : "0"(q));
      temp_v1_42=q;
      if (distance_squared >= (u32)q+threshold) goto block_451;
      candidate_width=0x10;
    }
#else
    temp_v1_42 = var_s4 / 3;
    if (distance_squared >= (u32) temp_v1_42 + 0x40000U) goto block_451;
    candidate_width = 0x10;
#endif
block_451:
    width_test = distance_squared < (u32) (temp_v1_42 + 0x10000);
    if (!width_test) {
        goto block_453;
    }
    candidate_width = 0x28;
block_453:
    var_v0_38 = candidate_width & 0xFF;
    if (var_v0_38 == 0) {
        goto block_462;
    }
    var_a1_4 = 0;
    temp_a2_2 = var_v0_38 + 0x20;
first_mark_loop:
    first_mark_index = (u32) var_a1_4 & 0xFFU;
    first_mark_angle = (s32) (first_mark_index << 5);
    temp_v1_43 = (var_s5 - first_mark_angle) & 0xFF;
    if (temp_v1_43 < 0x81U) goto first_mark_near;
    late_reverse_delta = (u32) (first_mark_angle - var_s5) & 0xFFU;
    if ((s32) late_reverse_delta < temp_a2_2) goto first_mark_store;
    var_a1_4 += 1;
    goto first_mark_next;
first_mark_near:
    if ((s32) temp_v1_43 < temp_a2_2) goto first_mark_store;
    goto first_mark_increment;
first_mark_store:
    first_mark_index = (u32) var_a1_4 & 0xFFU;
    first_mark_pointer = state + first_mark_index;
    first_mark_value = 1;
    M2C_FIELD(first_mark_pointer, s8 *, 0x16) = first_mark_value;
first_mark_increment:
    var_a1_4 += 1;
first_mark_next:
    if ((u32) (var_a1_4 & 0xFF) < 8U) goto first_mark_loop;
block_462:
    loop_index += 1;
    if ((u32) (loop_index & 0xFF) < 3U) {
        goto loop_441;
    }
    func_800669DC((u8 *)record, 1U);
    if (record->field396 == 0) {
        goto block_472;
    }
    var_a1_5 = 0;
    second_mark = 1;
loop_465:
    second_direction = record->field3aa;
    temp_a2_3 = second_direction + 0x80;
    second_angle_index = (u32) var_a1_5 & 0xFFU;
    temp_a0_16 = (s32) (second_angle_index << 5);
#ifdef MATCHING_SECOND_DIRECTION_ANGLE
    /* This initialized counter is unchanged by the empty dependency. */
    __asm__("" : "=r"(var_a1_5) : "0"(var_a1_5));
#endif
    temp_v1_44 = (temp_a2_3 - temp_a0_16) & 0xFF;
    if (temp_v1_44 < 0x81U) {
        goto block_468;
    }
    late_reverse_delta = (u32) (temp_a0_16 - temp_a2_3) & 0xFFU;
    if ((s32) late_reverse_delta < 0x20) {
        var_v0_41 = var_a1_5 & 0xFF;
        goto block_469;
    }
    var_a1_5 += 1;
    goto block_471;
block_468:
    if ((s32) temp_v1_44 >= 0x20) {
        goto block_470;
    }
    var_v0_41 = var_a1_5 & 0xFF;
block_469:
    M2C_FIELD((state + var_v0_41), s8 *, 0x16) = second_mark;
block_470:
    var_a1_5 += 1;
block_471:
    if ((u32) (var_a1_5 & 0xFF) < 8U) {
        goto loop_465;
    }
block_472:
    var_a0_5 = D_800C84B0;
    if (record->field399 != 0) {
        goto block_474;
    }
    var_a0_5 = D_800C84A8;
block_474:
    temp_v0_12 = func_800653D4(var_a0_5, 8U, 0U);
    M2C_FIELD(state, u32 *, 0x24) = 0U;
    temp_v1_45 = record->field399;
    var_s5 = temp_v0_12;
    if (temp_v1_45 != 0) {
        goto block_476;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0) {
        goto block_478;
    }
block_476:
    if (temp_v1_45 != 1) {
        goto block_484;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) <= 0) {
        goto block_484;
    }
block_478:
    var_v0_42 = record->x;
    if (var_v0_42 >= 0) {
        goto block_480;
    }
    var_v0_42 = -var_v0_42;
block_480:
    var_s0_6 = 0x2D;
    if (var_v0_42 < 0x110B) {
        goto block_482;
    }
    var_s0_6 = 0x1E;
block_482:
    if (func_800652EC((u8 *)record, 0x300U) == 0) {
        goto block_490;
    }
    var_s0_6 = 8;
    goto block_490;
block_484:
    temp_v1_46 = *(u16 *)((u8 *)D_8010C32A + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF;
    if (temp_v1_46 == 7) {
        goto block_489;
    }
    if (temp_v1_46 >= 8) {
        goto block_488;
    }
    var_s0_6 = 0x2D;
    if (temp_v1_46 == 6) {
        goto block_490;
    }
    var_s0_6 = 0x1E;
    goto block_490;
block_488:
    var_s0_6 = 0x1E;
    if (temp_v1_46 >= 0xA) {
        goto block_490;
    }
block_489:
    var_s0_6 = 0x32;
block_490:
#ifdef MATCHING_MODE_WIDTH_BYTE
    /* The initialized width is unchanged by this empty dependency. */
    __asm__("" : "=r"(var_s0_6) : "0"(var_s0_6));
#endif
    mode_compare_3 = D_800E6CB2;
    if (mode_compare_3 == 1) {
        goto block_494;
    }
    if (mode_compare_3 < 2) {
        goto block_494;
    }
    if (D_800E6CB2 != 2) {
        goto block_494;
    }
    var_s0_6 = (u32) (var_s0_6 & 0xFF) >> 1;
block_494:
    if ((s32) (var_s0_6 & 0xFF) >= M2C_FIELD(state, s32 *, 0x28)) {
        var_v1_5 = var_s5 & 0xFF;
        goto block_528;
    }
    temp_v1_47 = *(D_800C84F0 + ((M2C_FIELD((((u32)scratch + 0x0) + record->field398), u8 *, 0x2DD) / 10) & 0xFF));
    if (temp_v1_47 == 0xA) {
        goto block_503;
    }
    if ((s32) temp_v1_47 >= 0xB) {
        goto block_499;
    }
    if (temp_v1_47 == 0) {
        goto block_501;
    }
    goto block_504;
block_499:
    if (temp_v1_47 == 0x14) {
        goto block_502;
    }
    goto block_504;
block_501:
    var_s0_6 = 9;
    goto block_504;
block_502:
    var_s0_6 = 7;
    goto block_504;
block_503:
    var_s0_6 = 5;
block_504:
    if ((u32) (var_s0_6 & 0xFF) >= (u8) M2C_FIELD(state, u8 *, 3)) {
        goto block_506;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 2U, 0x3CU);
    if ((var_a0_2 & 0xFF) != 0xFF) {
        goto block_731;
    }
block_506:
    temp_v1_48 = record->field399;
    if (temp_v1_48 != 0) {
        goto block_508;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0) {
        goto block_510;
    }
block_508:
    if (temp_v1_48 != 1) {
        goto block_515;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) <= 0) {
        goto block_515;
    }
block_510:
    var_v0_43 = record->x;
    if (var_v0_43 >= 0) {
        goto block_512;
    }
    var_v0_43 = -var_v0_43;
block_512:
    pass_record = (u8 *) record;
    if (var_v0_43 < 0x110B) {
        goto block_514;
    }
    pass_direction = record->field3aa;
    var_a2_4 = 3;
    goto block_516;
block_514:
    pass_direction = record->field3aa;
    var_a2_4 = 2;
    goto block_516;
block_515:
    pass_record = (u8 *) record;
    pass_direction = record->field3aa;
    var_a2_4 = 0;
block_516:
    var_a0_2 = func_800655BC(pass_record, pass_direction, var_a2_4, 0x3CU);
    if ((var_a0_2 & 0xFF) != 0xFF) {
        goto block_731;
    }
    var_v0_44 = record->z;
    if (var_v0_44 >= 0) {
        goto block_519;
    }
    var_v0_44 = -var_v0_44;
block_519:
    var_v1_5 = var_s5 & 0xFF;
    if (var_v0_44 < 0x1601) {
        goto block_528;
    }
    temp_v1_49 = record->field399;
    if (temp_v1_49 != 0) {
        goto block_523;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) > 0) {
        goto block_526;
    }
block_523:
    if (temp_v1_49 != 1) {
        goto block_527;
    }
#ifdef MATCHING_MIDDLE_SELECTOR_REEVALUATION
    /* This initialized selector has the same value in the C reference. */
    __asm__("" : "=r"(var_s5) : "0"(var_s5));
#endif
    var_v1_5 = var_s5 & 0xFF;
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0) {
        goto block_528;
    }
block_526:
    M2C_FIELD(state, s8 *, 0x14) = 2;
    M2C_FIELD(state, u8 *, 0x15) = 0x20U;
    return;
block_527:
#ifdef MATCHING_MIDDLE_SELECTOR_REEVALUATION
    /* This initialized selector has the same value in the C reference. */
    __asm__("" : "=r"(var_s5) : "0"(var_s5));
#endif
    var_v1_5 = var_s5 & 0xFF;
block_528:
    if (var_v1_5 != 0xFF) {
        goto block_539;
    }
    var_v0_45 = record->x;
    if (var_v0_45 >= 0) {
        goto block_531;
    }
    var_v0_45 = -var_v0_45;
block_531:
    if (var_v0_45 >= 0x2F08) {
        goto block_539;
    }
    func_8005E09C((u8 *)record, func_80049398((u8 *)record, (record->field399 << 7) & 0x80, 0x90000U) & 0xFF, 0U);
    temp_a0_17 = record->field399;
    if (temp_a0_17 != 0) {
        goto block_534;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0) {
        goto block_536;
    }
block_534:
    if (temp_a0_17 != 1) {
        goto block_876;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) <= 0) {
        goto block_876;
    }
block_536:
    var_v0 = 2;
block_537:
#ifdef MATCHING_RETURN_STATE_POINTER
    /* The initialized state pointer is used by the real return stores. */
    __asm__("" : "=r"(state) : "0"(state));
#endif
    M2C_FIELD(state, s8 *, 0x14) = var_v0;
block_538:
    M2C_FIELD(state, u8 *, 0x15) = 0U;
    return;
block_539:
    temp_a0_18 = record->field399 << 7;
    temp_v1_50 = (temp_a0_18 - var_s5) & 0xFF;
    if (temp_v1_50 < 0x81U) {
        goto block_542;
    }
    if ((s32) ((var_s5 - temp_a0_18) & 0xFF) >= 0x51) {
        goto block_543;
    }
    goto block_774;
block_542:
    if ((s32) temp_v1_50 < 0x51) {
        goto block_774;
    }
block_543:
    if (func_80065440((u8 *)record, var_s5 & 0xFF, 0x20U, 0x90000U) == 0) {
        goto block_774;
    }
    var_s5 = 0xFF;
    goto block_774;
block_545:
    M2C_FIELD(state, s32 *, 0x20) = 0;
    M2C_FIELD(state, u32 *, 0x24) = 0U;
    var_v0_46 = record->x;
    if (var_v0_46 >= 0) {
        goto block_547;
    }
    var_v0_46 = -var_v0_46;
block_547:
    var_s5 = 0xFF;
    if (var_v0_46 < 0x23E3) {
        goto block_554;
    }
    temp_v1_51 = record->z;
    var_v0_47 = temp_v1_51;
    if (temp_v1_51 >= 0) {
        goto block_550;
    }
    var_v0_47 = -var_v0_47;
block_550:
    if (var_v0_47 < 0xCB7) {
        goto block_554;
    }
    var_a0_6 = D_800C84D8;
    if (temp_v1_51 <= 0) {
        goto block_553;
    }
    var_a0_6 = D_800C84DC;
block_553:
    var_s5 = func_800653D4(var_a0_6, 3U, 1U);
block_554:
    if ((var_s5 & 0xFF) != 0xFF) {
        goto block_566;
    }
    if (record->z <= 0) {
        goto block_558;
    }
    var_a0_7 = D_800C84B8;
    if (record->field399 == 0) {
        goto block_561;
    }
    var_a0_7 = D_800C84C8;
    goto block_560;
block_558:
    var_a0_7 = D_800C84C0;
    if (record->field399 == 0) {
        goto block_561;
    }
    var_a0_7 = D_800C84D0;
block_560:
block_561:
    var_s5 = func_800653D4(var_a0_7, 5U, 1U);
    if ((var_s5 & 0xFF) != 0xFF) {
        goto block_566;
    }
    var_a0_8 = D_800C84B0;
    if (record->field399 != 0) {
        goto block_564;
    }
    var_a0_8 = D_800C84A8;
block_564:
    var_s5 = func_800653D4(var_a0_8, 8U, 2U);
    late_selector_byte = var_s5 & 0xFFU;
    late_selector_none = 0xFFU;
    if (late_selector_byte != late_selector_none) {
        goto block_566;
    }
    M2C_FIELD(state, s32 *, 0x20) = 1;
block_566:
    if ((*(u8 *)((u32)scratch + 0x30B) & 0xFF) == 4) {
        goto block_568;
    }
    M2C_FIELD(state, s8 *, 0x14) = 0;
    M2C_FIELD(state, u8 *, 0x15) = 0U;
block_568:
    var_v0_48 = record->z;
    if (var_v0_48 >= 0) {
        goto block_570;
    }
    var_v0_48 = -var_v0_48;
block_570:
    if (var_v0_48 >= 0xCB6) {
        goto block_581;
    }
    temp_v1_52 = record->x;
    if (record->field399 == 0) {
        goto block_574;
    }
    if (-temp_v1_52 >= 0x1FE3) {
        goto block_575;
    }
    goto block_581;
block_574:
    if (temp_v1_52 < 0x1FE3) {
        goto block_581;
    }
block_575:
    temp_a1_10 = record->field3aa;
    temp_a0_19 = record->field399 << 7;
    temp_v1_53 = (temp_a0_19 - temp_a1_10) & 0xFF;
    if (temp_v1_53 < 0x81U) {
        goto block_578;
    }
    if (((temp_a1_10 - temp_a0_19) & 0xFF) < 0x10) {
        goto block_580;
    }
    goto block_581;
block_578:
    if ((s32) temp_v1_53 >= 0x10) {
        goto block_581;
    }
block_579:
block_580:
    M2C_FIELD(state, s8 *, 0x14) = 4;
    M2C_FIELD(state, u8 *, 0x15) = 1U;
    return;
block_581:
    temp_a0_20 = M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8);
    temp_v1_54 = (0x40 - temp_a0_20) & 0xFF;
    if (temp_v1_54 < 0x81U) {
        goto block_583;
    }
    var_v0_49 = ((temp_a0_20 - 0x40) & 0xFF) < 0x18;
    goto block_584;
block_583:
    var_v0_49 = (s32) temp_v1_54 < 0x18;
block_584:
    if (var_v0_49 != 0) {
        goto block_589;
    }
    temp_a0_21 = M2C_FIELD(*(void **)((u32)scratch + 0x2F4), u8 *, 0x3A8);
    temp_v1_55 = (0xC0 - temp_a0_21) & 0xFF;
    if (temp_v1_55 < 0x81U) {
        goto block_588;
    }
    if (((temp_a0_21 + 0x40) & 0xFF) < 0x18) {
        goto block_589;
    }
    goto block_594;
block_588:
    if ((s32) temp_v1_55 >= 0x18) {
        goto block_594;
    }
block_589:
    if (M2C_FIELD(state, s32 *, 0x28) >= 0xB5) {
        goto block_593;
    }
    var_a1_6 = 0xC0;
    if (record->z >= 0) {
        goto block_592;
    }
    var_a1_6 = 0x40;
block_592:
    if (func_80065440((u8 *)record, var_a1_6, 0x18U, 0x100000U) == 0) {
        goto block_594;
    }
block_593:
    if (func_80067E7C((u8 *)record) != 0) {
        goto block_773;
    }
block_594:
    if (func_80065440((u8 *)record, record->field399 << 7, 0x40U, 0x240000U) == 0) {
        goto block_599;
    }
    temp_v1_56 = record->field399;
    if (temp_v1_56 != 0) {
        goto block_597;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0xBC1) {
        goto block_606;
    }
block_597:
    if (temp_v1_56 != 1) {
        goto block_599;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < -0xBC0) {
        goto block_607;
    }
block_599:
    if (record->field396 == 3) {
        goto block_607;
    }
    if (M2C_FIELD(state, s32 *, 0x28) < 0xB5) {
        goto block_607;
    }
    if (func_8001E6B8(0x14) != 0) {
        goto block_607;
    }
    var_a1_7 = 0xC0;
    if (record->z >= 0) {
        goto block_604;
    }
    var_a1_7 = 0x40;
block_604:
    var_a0_2 = func_800655BC((u8 *)record, var_a1_7, 3U, 0x18U);
    temp_s0_4 = var_a0_2 & 0xFF;
    if (temp_s0_4 != 0xFF) {
        goto block_731;
    }
    var_a0_2 = func_800655BC((u8 *)record, (record->field399 ^ 1) << 7, 1U, 0x18U);
    if ((var_a0_2 & 0xFF) != temp_s0_4) {
        goto block_731;
    }
block_606:
block_607:
    if (
#if WE3_LEGACY_PRODUCT_VIEW
({
 register s32 n __asm__("$4");
 register u32 factor __asm__("$2");
 union { s64 full; struct { s32 high; } words; } product;
 register s32 high __asm__("$10");
 register s32 q __asm__("$3");
 register s32 sign __asm__("$2");
 factor=0x88880000U;
 __asm__("" : "=r"(factor) : "0"(factor) : "memory");
 n=*(s32 *)((u32)scratch+0x290);
 factor|=0x8889U;
 product.full=(s64)n * (s32)factor;
 sign=n>>31;
 __asm__("" : : "x"(product.full), "r"(sign));
 high=product.words.high;
 __asm__("" : : "r"(high));
 q=(s32)((u32)high+(u32)n)>>5;
 q-=sign;
 __asm__("" : "=r"(q) : "0"(q));
 n-q*60;
})
#else
(*(s32 *)((u32) scratch + 0x290) % 60)
#endif
 != 0) {
        goto block_774;
    }
    var_v0_50 = record->x;
    if (var_v0_50 >= 0) {
        goto block_610;
    }
    var_v0_50 = -var_v0_50;
block_610:
    if (var_v0_50 < 0x2909) {
        goto block_774;
    }
    if (func_8001E6B8(2) == 0) {
        goto block_774;
    }
    if (record->field399 == 0) {
        goto block_614;
    }
    func_8005E634(3U);
    goto block_774;
block_614:
    func_8005E634(2U);
    goto block_774;
block_615:
    mode_compare_4 = D_800E6CB2;
    if (mode_compare_4 == 1) {
        goto block_619;
    }
    if (mode_compare_4 >= 2) {
        goto block_621;
    }
    var_s4 = 0x90000;
    if (D_800E6CB2 != 0) {
        goto block_622;
    }
    var_s4 = -0x90000;
    goto block_622;
block_619:
    if ((*(s32 *)((u32)scratch + 0x290) % 240) >= 0x78) {
        goto block_622;
    }
    var_s4 = -0x90000;
    goto block_622;
block_621:
    var_s4 = 0x90000;
block_622:
    temp_v1_57 = record->field399;
    if (temp_v1_57 != 0) {
        goto block_624;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0) {
        goto block_626;
    }
block_624:
    if (temp_v1_57 != 1) {
        goto block_627;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) <= 0) {
        goto block_627;
    }
block_626:
    var_v0_51 = 0x90000;
    goto block_639;
block_627:
    if (M2C_FIELD(state, u8 *, 0) == 0) {
        goto block_629;
    }
    var_s4 = 0;
block_629:
    temp_v1_58 = *(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF;
    if (temp_v1_58 == 8) {
        goto block_636;
    }
    if (temp_v1_58 >= 9) {
        goto block_633;
    }
    if (temp_v1_58 == 7) {
        goto block_638;
    }
    loop_index = 0;
    goto block_641;
block_633:
    loop_index = 0;
    if (temp_v1_58 != 9) {
        goto block_641;
    }
    if (
#if WE3_LEGACY_PRODUCT_VIEW
({
 register s32 n __asm__("$4");
 register u32 factor __asm__("$2");
 union { s64 full; struct { s32 high; } words; } product;
 register s32 high __asm__("$10");
 register s32 q __asm__("$3");
 register s32 sign __asm__("$2");
 factor=0x88880000U;
 __asm__("" : "=r"(factor) : "0"(factor) : "memory");
 n=*(s32 *)((u32)scratch+0x290);
 factor|=0x8889U;
 product.full=(s64)n * (s32)factor;
 sign=n>>31;
 __asm__("" : : "x"(product.full), "r"(sign));
 high=product.words.high;
 __asm__("" : : "r"(high));
 q=(s32)((u32)high+(u32)n)>>5;
 q-=sign;
 __asm__("" : "=r"(q) : "0"(q));
 n-q*60;
})
#else
(*(s32 *)((u32) scratch + 0x290) % 60)
#endif
 >= 0x1E) {
        goto block_641;
    }
    var_s4 += 0xFFFC0000;
    goto block_641;
block_636:
    if ((*(s32 *)((u32)scratch + 0x290) % 60) >= 0x1E) {
        goto block_640;
    }
    var_v0_51 = 0xFFFDC000;
    goto block_639;
block_638:
    if (
#if WE3_LEGACY_PRODUCT_VIEW
({
 register s32 n __asm__("$4");
 register u32 factor __asm__("$2");
 union { s64 full; struct { s32 high; } words; } product;
 register s32 high __asm__("$10");
 register s32 q __asm__("$3");
 register s32 sign __asm__("$2");
 factor=0x88880000U;
 __asm__("" : "=r"(factor) : "0"(factor) : "memory");
 n=*(s32 *)((u32)scratch+0x290);
 factor|=0x8889U;
 product.full=(s64)n * (s32)factor;
 sign=n>>31;
 __asm__("" : : "x"(product.full), "r"(sign));
 high=product.words.high;
 __asm__("" : : "r"(high));
 q=(s32)((u32)high+(u32)n)>>5;
 q-=sign;
 __asm__("" : "=r"(q) : "0"(q));
 n-q*60;
})
#else
(*(s32 *)((u32) scratch + 0x290) % 60)
#endif
 >= 0x1E) {
        goto block_640;
    }
    var_v0_51 = 0xFFFF0000;
block_639:
    var_s4 += var_v0_51;
block_640:
    loop_index = 0;
block_641:
late_clear_loop:
    late_clear_index = (u32) loop_index & 0xFFU;
    late_clear_pointer = state + late_clear_index;
    M2C_FIELD(late_clear_pointer, s8 *, 0x16) = 0;
    loop_index += 1;
    if ((u32) (loop_index & 0xFF) < 8U) goto late_clear_loop;
    loop_index = 0;
block_645:
    {
#ifdef MATCHING_SPILL_WORDS
    volatile s32 sp40;
#else
    s32 sp40;
#endif
#ifdef MATCHING_SPILL_WORD
    volatile s32 sp48;
#else
    s32 sp48;
#endif
    sp40 = (var_s4 < 0 ? -var_s4 : var_s4) * 2;
#ifdef MATCHING_LATE_SAVE_ORDER
    /* Preserve the initialized width and the ordering of the real spill. */
    __asm__("" : "=r"(var_s4) : "0"(var_s4) : "memory");
#endif
#ifdef MATCHING_SIGNED_SHIFT
    late_saved_sign = var_s4 >> 0x1F;
#else
    late_saved_sign = var_s4 < 0 ? -1 : 0;
#endif
    sp48 = late_saved_sign;
#ifdef MATCHING_LATE_LIST_COUNTER
    /* The initialized counter is used by the real three-item loop. */
    __asm__("" : "=r"(loop_index) : "0"(loop_index) : "memory");
#endif
    var_v1_6 = loop_index & 0xFF;
loop_646:
    if (var_v1_6 < 0) {
        goto block_652;
    }
    if (var_v1_6 < 2) {
        goto block_650;
    }
    late_list_case_two = 2;
#ifdef MATCHING_LATE_LIST_CASE
    /* This initialized case value is the actual comparison operand. */
    __asm__("" : "=r"(late_list_case_two) : "0"(late_list_case_two));
#endif
    if (var_v1_6 == late_list_case_two) {
        goto block_651;
    }
    goto block_652;
block_650:
    first_list_offset = (((M2C_FIELD((((record->field399 ^ 1) * 2) + ((u32)scratch + 0x0) + var_v1_6), u8 *, 0x31E) % 24) & 0xFF) * 0x3E8);
    first_list_base = D_800FF748;
#ifdef MATCHING_SECOND_LIST_BANK
    /* Both address operands retain their initialized ordinary C values. */
    __asm__("" : "=r"(first_list_base) : "0"(first_list_base), "r"(first_list_offset));
#endif
    other = first_list_base + first_list_offset;
    goto block_652;
block_651:
    signed_list_result = func_800658D0((u8 *)record, 1U);
    signed_list_sign = signed_list_result >> 31;
#ifdef MATCHING_LIST_RESULT_SIGN
    /* This is the initialized sign of the full signed helper result. */
    __asm__("" : : "r"(signed_list_sign));
#endif
    signed_list_offset = (u32) ((signed_list_result % 24) * 0x3E8);
    first_list_base = D_800FF748;
#ifdef MATCHING_SECOND_LIST_SIGNED_BANK
    __asm__("" : "=r"(first_list_base) : "0"(first_list_base), "r"(signed_list_offset));
#endif
    other = (u8 *) ((u32) first_list_base + signed_list_offset);
block_652:
    {
    register s32 difference __asm__("$2");
    register u32 first_square __asm__("$8"), second_square __asm__("$11");
    temp_a2_4=M2C_FIELD(other,s16*,2);
    __asm__("" : : "r"(temp_a2_4) : "memory");
    temp_a0_22=record->x;
    temp_v1_59=record->field8;
    difference=(s32)((u32)(temp_a2_4-temp_a0_22)+(u32)temp_v1_59);
    first_square=(u32)((s64)difference*difference);
    temp_a3_2=M2C_FIELD(other,s16*,6);
    __asm__("" : : "r"(temp_a3_2) : "memory");
    temp_a1_11=record->z;
    temp_a0_22=SIGNED_LOW_HALF((u32)temp_a0_22+(u32)temp_v1_59);
    temp_v1_60=record->field10;
    difference=(s32)((u32)(temp_a3_2-temp_a1_11)+(u32)temp_v1_60);
    second_square=(u32)((s64)difference*difference);
    distance_squared=first_square+second_square;
    }
    candidate_width = 0;
    var_s5 = func_8005B36C(temp_a0_22, SIGNED_LOW_HALF((u32) temp_a1_11 + (u32) temp_v1_60), SIGNED_LOW_HALF((u32) temp_a2_4 + M2C_FIELD(other, u32 *, 8)), SIGNED_LOW_HALF((u32) temp_a3_2 + M2C_FIELD(other, u32 *, 0x10)));
    callback_result = func_8001E6B8(*(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF);
    random_distance_term = (u32) callback_result << 0xE;
    random_distance_constant = -0x640000;
    random_distance_saved = (u32) sp40;
    random_distance_term += (u32) random_distance_constant;
    random_distance_term = random_distance_saved - random_distance_term;
    if (distance_squared >= random_distance_term) {
        goto block_686;
    }
    var_a1_8 = 0;
#ifdef MATCHING_LATE_ANGLE_INITIAL_INDEX
    /* The initialized counter is the real source of the first index. */
    __asm__("" : "=r"(var_a1_8) : "0"(var_a1_8));
#endif
    var_v0_54 = var_a1_8 & 0xFF;
loop_654:
    temp_a0_23 = var_v0_54 << 5;
    temp_v1_61 = (var_s5 - temp_a0_23) & 0xFF;
    if (temp_v1_61 < 0x81U) {
        goto block_657;
    }
    if ((s32) ((temp_a0_23 - var_s5) & 0xFF) < 0x30) {
        var_v0_55 = var_a1_8 & 0xFF;
        goto block_658;
    }
    var_a1_8 += 1;
    goto block_661;
block_657:
    if ((s32) temp_v1_61 >= 0x30) {
        goto block_660;
    }
    var_v0_55 = var_a1_8 & 0xFF;
block_658:
    temp_v1_62 = state + var_v0_55;
    if (M2C_FIELD(temp_v1_62, u8 *, 0x16) != 0) {
        goto block_660;
    }
#ifdef MATCHING_LATE_MARK_PATH
    /* GCC's empty scheduling barrier emits no instructions. The ordinary
     * C reference has no statement here. */
    __asm__("" : : );
#endif
    late_mark = 1;
    M2C_FIELD(temp_v1_62, u8 *, 0x16) = late_mark;
block_660:
    var_a1_8 += 1;
block_661:
    late_angle_continue = (u32) (var_a1_8 & 0xFF) < 8U;
    if (late_angle_continue) {
        var_v0_54 = var_a1_8 & 0xFF;
        goto loop_654;
    }
#ifdef MATCHING_LATE_WIDTH_CONSTANT
    initial_width_constant = 0xC0000;
#else
    initial_width_constant = 0xC4000;
#endif
    if (distance_squared >= (u32) (var_s4 + 0x190000)) {
        goto block_664;
    }
    candidate_width = 0;
block_664:
#ifdef MATCHING_SIGNED_SHIFT
    initial_width_sign = sp48;
#ifdef MATCHING_LATE_WIDTH_CONSTANT
    /* This initialized high portion is unchanged by the dependency; OR
     * forms the same C4000 constant as the ordinary-C reference. */
    __asm__("" : "=r"(initial_width_constant) : "0"(initial_width_constant));
    initial_width_constant |= 0x4000;
#endif
    initial_width_half = (s32) (var_s4 - initial_width_sign) >> 1;
    initial_width_half += initial_width_constant;
    if (distance_squared >= (u32) initial_width_half) {
#else
    if (distance_squared >= (u32) ((var_s4 / 2) + 0xC4000)) {
#endif
        goto block_666;
    }
    candidate_width = 8;
block_666:
#if WE3_LEGACY_PRODUCT_VIEW
    {
      union {s64 full;struct {s32 high;} words;} product;
      register s32 high __asm__("$10");
      register s32 q __asm__("$2");
      register u32 threshold __asm__("$3");
      product.full=(s64)var_s4*0x55555556LL;
      __asm__("" : : "x"(product.full),"r"(sp48));
      threshold=0x40000;
      high=product.words.high;
      __asm__("" : : "r"(high));
      q=high-sp48;
      __asm__("" : : "r"(q));
      if (distance_squared >= (u32)q+threshold) goto block_668;
      candidate_width=0x10;
    }
#else
    if (distance_squared >= (u32) (var_s4 / 3) + 0x40000U) goto block_668;
    candidate_width = 0x10;
#endif
block_668:
    var_a1_9 = 0;
    if (distance_squared <= 0x23FFFU) {
        candidate_width = 0x18;
late_first_loop:
        late_angle_direction = record->field3aa;
        temp_a2_5 = late_angle_direction + 0x80;
        late_angle_index = (u32) var_a1_9 & 0xFFU;
        temp_a0_24 = (s32) (late_angle_index << 5);
#ifdef MATCHING_LATE_ANGLE_NATIVE
        /* Empty barrier on the initialized real counter; the defined C
         * reference leaves it unchanged and emits no instructions. */
        __asm__("" : "=r"(var_a1_9) : "0"(var_a1_9));
#endif
        temp_v1_63 = (temp_a2_5 - temp_a0_24) & 0xFF;
        if (temp_v1_63 < 0x81U) goto late_first_near;
        late_reverse_delta = (u32) (temp_a0_24 - temp_a2_5) & 0xFFU;
        if ((s32) late_reverse_delta < 0x20) goto late_first_mark;
        var_a1_9 += 1;
        goto late_first_next;
late_first_near:
        if ((s32) temp_v1_63 < 0x20) goto late_first_mark;
        goto late_first_increment;
late_first_mark:
        late_first_index = var_a1_9 & 0xFF;
late_first_store:
        late_first_pointer = state + late_first_index;
        late_first_value = 2;
        M2C_FIELD(late_first_pointer, s8 *, 0x16) = late_first_value;
late_first_increment:
        var_a1_9 += 1;
late_first_next:
        if ((u32) (var_a1_9 & 0xFF) < 8U) goto late_first_loop;
        var_a1_9 = 0;
    }
    late_width_byte = candidate_width & 0xFF;
    late_width_radius = late_width_byte + 0x20;
late_second_loop:
    late_second_index = (u32) var_a1_9 & 0xFFU;
    late_second_angle = (s32) (late_second_index << 5);
    temp_v1_64 = (var_s5 - late_second_angle) & 0xFF;
    if (temp_v1_64 < 0x81U) goto late_second_near;
    late_reverse_delta = (u32) (late_second_angle - var_s5) & 0xFFU;
    if ((s32) late_reverse_delta < late_width_radius) goto late_second_mark;
    var_a1_9 += 1;
    goto late_second_next;
late_second_near:
    if ((s32) temp_v1_64 < late_width_radius) goto late_second_mark;
    goto late_second_increment;
late_second_mark:
    late_second_index = (u32) var_a1_9 & 0xFFU;
    late_second_pointer = state + late_second_index;
    __asm__("" : "=r"(M2C_FIELD(late_second_pointer,s8*,0x16)) : "0"((s8)2));
late_second_increment:
    var_a1_9 += 1;
late_second_next:
    if ((u32) (var_a1_9 & 0xFF) < 8U) goto late_second_loop;
block_686:
    loop_index += 1;
    late_list_continue = (u32) (loop_index & 0xFF) < 3U;
    var_v1_6 = loop_index & 0xFF;
    if (late_list_continue) {
        goto loop_646;
    }
    }
    }
    func_800669DC((u8 *)record, 2U);
    var_v0_59 = record->z;
    if (var_v0_59 < 0) {
        var_v0_59 = -var_v0_59;
    }
    if (var_v0_59 < 0x16F4) {
        if (record->field399 == 0) {
            var_s5 = func_800653D4(D_800C84E0, 8U, 1U);
            checked_selector = func_800653D4(D_800C84E0, 3U, 0U);
            loop_index = var_s5 & 0xFF;
            near_side_match_flag = 1;
            if (loop_index != checked_selector) goto block_704;
#ifdef MATCHING_NEAR_SIDE_MATCH_FLAG
            /* This initialized value is the flag written on the match path. */
            __asm__("" : "=r"(near_side_match_flag) : "0"(near_side_match_flag));
#endif
            sp10 = near_side_match_flag;
            if (loop_index != 0) goto block_704;
            goto block_702;
        } else {
            var_s5 = func_800653D4(D_800C84E8, 8U, 1U);
            var_a0_9 = D_800C84E0;
            goto shared_nonzero_selector;
        }
    } else {
        if (record->field399 == 0) {
            var_s5 = func_800653D4(D_800C84A8, 8U, 1U);
            checked_selector = func_800653D4(D_800C84A8, 3U, 0U);
            loop_index = var_s5 & 0xFF;
            near_side_match_flag = 1;
            if (loop_index != checked_selector) goto block_704;
#ifdef MATCHING_NEAR_SIDE_MATCH_FLAG
            /* The initialized flag is the value actually stored on a match. */
            __asm__("" : "=r"(near_side_match_flag) : "0"(near_side_match_flag));
#endif
            sp10 = near_side_match_flag;
            if (loop_index != 0) goto block_704;
#ifdef MATCHING_FAR_SIDE_STATE
            /* The initialized state pointer is used by the decrement path. */
            __asm__("" : "=r"(state) : "0"(state));
#endif
            goto block_702;
        } else {
            var_s5 = func_800653D4(D_800C84B0, 8U, 1U);
            var_a0_9 = D_800C84A8;
            goto shared_nonzero_selector;
        }
    }
    goto block_704;
shared_nonzero_selector:
    checked_selector = func_800653D4(var_a0_9, 3U, 0U);
    loop_index = var_s5 & 0xFF;
    if (loop_index != checked_selector) goto block_704;
    shared_side_limit = 0x80;
    /* Character alias of the existing byte; ordinary reference: sp10=1. */
    __asm__("" : "=r"(*(s8 *)&sp10) : "0"((s8)1));
    if (loop_index != shared_side_limit) goto block_704;
    goto block_702;
block_702:
    if (M2C_FIELD(state, s32 *, 0x28) != 0) {
        M2C_FIELD(state, u32 *, 0x28) = M2C_FIELD(state, u32 *, 0x28) - 1U;
    }
block_704:
    temp_v1_65 = record->field399;
    if (temp_v1_65 != 0) {
        goto block_706;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < 0) {
        goto block_708;
    }
block_706:
    if (temp_v1_65 != 1) {
        goto block_709;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) <= 0) {
        goto block_709;
    }
block_708:
    (*(volatile u8 *)&sp10) = 0;
block_709:
    var_v0_60 = record->z;
    if (var_v0_60 >= 0) {
        goto block_711;
    }
    var_v0_60 = -var_v0_60;
block_711:
    if (var_v0_60 < 0x18F5) {
        goto block_713;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 2U, 0x30U);
    if ((var_a0_2 & 0xFF) != 0xFF) {
        goto block_731;
    }
block_713:
    var_s0_9 = var_s5 & 0xFF;
    if (M2C_FIELD(state, u8 *, 0) != 0) {
        goto block_729;
    }
    if (func_80065440((u8 *)record, record->field399 << 7, 0x40U, 0x240000U) != 0) {
        goto block_719;
    }
    temp_v1_66 = record->field399;
    if (temp_v1_66 != 0) {
        goto block_717;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0xBC1) {
        goto block_728;
    }
block_717:
    if (temp_v1_66 != 1) {
        goto block_719;
    }
#ifdef MATCHING_LATE_SELECTOR_AFTER_CALLBACK
    /* The initialized selector retains its value across the helper call. */
    __asm__("" : "=r"(var_s5) : "0"(var_s5));
#endif
    var_s0_9 = var_s5 & 0xFF;
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < -0xBC0) {
        goto block_729;
    }
block_719:
    if (record->field396 == 3) {
        goto block_728;
    }
    if (func_800652EC((u8 *)record, 0x600U) == 0) {
        goto block_723;
    }
    late_first_attribute = *(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC)));
#ifdef MATCHING_LATE_FIRST_INPUTS
    /* The initialized attribute is read after the helper. */
    __asm__("" : "=r"(late_first_attribute) : "0"(late_first_attribute));
#endif
    late_first_factor = 3 - D_800E6CB2;
    late_first_product = (late_first_attribute & 0xF) * late_first_factor;
    late_first_test = late_first_product < M2C_FIELD(state, s32 *, 0x28);
    if (!late_first_test) {
        goto block_723;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 2U, 0x20U);
    if ((var_a0_2 & 0xFF) != 0xFF) {
        goto block_731;
    }
block_723:
    if ((((*(s32 *)((u8 *)D_8010C328 + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF) * (4 - D_800E6CB2)) + 0x1E) >= M2C_FIELD(state, s32 *, 0x28)) {
        goto block_728;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 1U, 0x30U);
    temp_s0_8 = var_a0_2 & 0xFF;
    if (temp_s0_8 != 0xFF) {
        goto block_731;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 0U, 0x40U);
    candidate_width = var_a0_2 & 0xFF;
    if (candidate_width != temp_s0_8) {
        goto block_731;
    }
#ifdef MATCHING_LAST_655BC_RESULT
    /* This initialized helper result is compared again after the next call. */
    __asm__("" : "=r"(candidate_width) : "0"(candidate_width));
#endif
    last_player = record->field392;
    last_team = record->field398;
    last_player_offset = last_player * 0xCU;
    last_team_offset = last_team * 0x108U;
    last_index = last_player_offset + last_team_offset;
    last_threshold_factor = 9;
    /* This real global alias and unsigned adjustment name the same address. */
    last_threshold_attribute = *(s32 *)((u32) D_8010C32A + last_index - 2U);
#ifdef MATCHING_LAST_THRESHOLD_INPUTS
    /* This attribute is freshly read after the prior helper call. */
    __asm__("" : "=r"(last_threshold_attribute) : "0"(last_threshold_attribute));
#endif
    last_threshold_factor -= D_800E6CB2;
    last_threshold_product = (last_threshold_attribute & 0xF) * last_threshold_factor;
    last_threshold_state = M2C_FIELD(state, s32 *, 0x28);
    last_threshold_test = (last_threshold_product + 0x1E) < last_threshold_state;
    if (!last_threshold_test) {
        goto block_728;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 0xFFU, 0x60U);
    if ((var_a0_2 & 0xFF) != candidate_width) {
        goto block_731;
    }
block_728:
    var_s0_9 = var_s5 & 0xFF;
block_729:
    if (var_s0_9 != 0xFF) {
        goto block_755;
    }
    var_a0_2 = func_800655BC((u8 *)record, record->field399 << 7, 0U, 0x30U);
    if ((var_a0_2 & 0xFF) == var_s0_9) {
        goto block_733;
    }
block_731:
    M2C_FIELD(state, s8 *, 0x14) = 2;
    selected_phase = 1;
block_732:
    M2C_FIELD(state, u8 *, 0x15) = selected_phase;
    M2C_FIELD(state, u8 *, 2) = (u8) var_a0_2;
    return;
block_733:
    var_v0_61 = record->x;
    if (var_v0_61 >= 0) {
        goto block_735;
    }
    var_v0_61 = -var_v0_61;
block_735:
    if (var_v0_61 >= 0x2F20) {
        goto block_738;
    }
    if (func_80065440((u8 *)record, record->field399 << 7, 0x20U, 0x190000U) == 0) {
        goto block_738;
    }
    /* The byte is freshly loaded after the callback. */
    middle_side_after_callback = record->field399;
    var_s5 = middle_side_after_callback << 7;
block_738:
    temp_a3_3 = record->z;
    var_v0_62 = temp_a3_3;
    if (temp_a3_3 >= 0) {
        goto block_740;
    }
    var_v0_62 = -var_v0_62;
block_740:
    if (var_v0_62 >= 0x1D00) {
        goto block_746;
    }
    middle_scratch_index = (record->field399 ^ 1) * 2;
    initial_offset = (((M2C_FIELD(((u32)scratch + middle_scratch_index), u8 *, 0x31E) % 24) & 0xFF) * 0x3E8);
    initial_bank = D_800FF748;
#ifdef MATCHING_INITIAL_BANK
    /* Preserve the actual initialized base through this dependency. */
    __asm__("" : "=r"(initial_bank) : "0"(initial_bank));
#endif
    other = initial_bank + initial_offset;
    var_s5 = func_8005B36C((s32) M2C_FIELD(other, s16 *, 2), (s32) M2C_FIELD(other, s16 *, 6), (s32) record->x, (s32) temp_a3_3);
    temp_v1_67 = (record->field399 << 7) + 0x80;
    temp_a0_26 = (temp_v1_67 - var_s5) & 0xFF;
    if (temp_a0_26 < 0x81U) {
        goto block_744;
    }
    if ((s32) ((var_s5 - temp_v1_67) & 0xFF) < 0x30) {
        var_s5 = 0xFF;
        goto block_746;
    }
    goto block_746;
block_744:
    if ((s32) temp_a0_26 >= 0x30) {
        goto block_746;
    }
    var_s5 = 0xFF;
block_746:
    if ((*(u8 *)((u32)scratch + 0x30B) & 0xFF) == 4) {
        goto block_754;
    }
    temp_v1_68 = record->field399;
    if (temp_v1_68 != 0) {
        goto block_749;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0x21E3) {
        goto block_751;
    }
block_749:
    if (temp_v1_68 != 1) {
        goto block_755;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= -0x21E2) {
        goto block_755;
    }
block_751:
    var_v0_63 = record->z;
    if (var_v0_63 >= 0) {
        goto block_753;
    }
    var_v0_63 = -var_v0_63;
block_753:
    if (var_v0_63 < 0x8B7) {
        goto block_755;
    }
block_754:
    if (func_80067E7C((u8 *)record) != 0) {
        goto block_773;
    }
block_755:
    if (record->field396 != 2) {
        goto block_757;
    }
    M2C_FIELD(state, u32 *, 0x28) = M2C_FIELD(state, u32 *, 0x28) + 3U;
block_757:
    if ((*(u8 *)((u32)scratch + 0x30B) & 0xFF) == 4) {
        goto block_765;
    }
    temp_v1_69 = record->field399;
    if (temp_v1_69 != 0) {
        goto block_760;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0x21E3) {
        goto block_762;
    }
block_760:
    if (temp_v1_69 != 1) {
        goto block_774;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= -0x21E2) {
        goto block_774;
    }
block_762:
    var_v0_64 = record->z;
    if (var_v0_64 >= 0) {
        goto block_764;
    }
    var_v0_64 = -var_v0_64;
block_764:
    if (var_v0_64 < 0x8B7) {
        goto block_774;
    }
block_765:
    temp_v1_70 = record->z;
    var_v0_65 = temp_v1_70;
    if (temp_v1_70 >= 0) {
        goto block_767;
    }
    var_v0_65 = -var_v0_65;
block_767:
    if (var_v0_65 < 0x6B7) {
        goto block_774;
    }
    if (M2C_FIELD(state, s32 *, 0x28) >= 0x79) {
        goto block_772;
    }
    var_a1_10 = 0xC0;
    if (temp_v1_70 >= 0) {
        goto block_771;
    }
    var_a1_10 = 0x40;
block_771:
    if (func_80065440((u8 *)record, var_a1_10, 0x18U, 0x100000U) == 0) {
        goto block_774;
    }
block_772:
    if (func_80067E7C((u8 *)record) == 0) {
        goto block_774;
    }
block_773:
    record->field3c2 = 0;
    record->field3d6 = M2C_FIELD(((record->field398 * 2) + ((u32)scratch + 0x0)), u16 *, 0x1A);
    return;
block_774:
    var_v0_66 = record->z;
    if (var_v0_66 >= 0) {
        goto block_776;
    }
    var_v0_66 = -var_v0_66;
block_776:
    if (var_v0_66 >= 0x1C80) {
        goto block_826;
    }
    var_v0_67 = record->x;
    if (var_v0_67 >= 0) {
        goto block_779;
    }
    var_v0_67 = -var_v0_67;
block_779:
    if (var_v0_67 >= 0x2EA0) {
        goto block_826;
    }
    if (D_800E6CB0 == 0) {
        goto block_806;
    }
    mode_compare_5 = D_800E6CB2;
    if (mode_compare_5 == 1) {
        goto block_785;
    }
    if (mode_compare_5 >= 2) {
        goto block_786;
    }
    var_a2_5 = 0x10;
    if (D_800E6CB2 != 0) {
        goto block_786;
    }
    late_b7cc_direction = record->field3aa;
    var_a0_10 = var_s5 & 0xFF;
    goto block_789;
block_785:
    var_a0_10 = var_s5 & 0xFF;
    late_b7cc_direction = record->field3aa;
    var_a2_5 = 0x18;
    goto block_789;
block_786:
    callback_result = func_800652EC((u8 *)record, 0x300U);
    var_a0_10 = var_s5 & 0xFF;
    if (callback_result == 0) {
        goto block_788;
    }
    late_b7cc_direction = record->field3aa;
    var_a2_5 = 0x40;
    goto block_789;
block_788:
    late_b7cc_direction = record->field3aa;
    var_a2_5 = 0x20;
block_789:
    func_8005E09C((u8 *)record, func_8005B7CC(var_a0_10, late_b7cc_direction, var_a2_5) & 0xFF, 0U);
    if (record->field38e != 0xC) {
        goto block_792;
    }
    if (D_800E6CB0 == 0) {
        goto block_794;
    }
    var_v0_68 = D_800E6CB0 - 1;
    goto block_793;
block_792:
    var_v0_68 = D_800E6CB0 + 1;
block_793:
    D_800E6CB0 = var_v0_68;
block_794:
    mode_compare_6 = D_800E6CB2;
    if (mode_compare_6 == 1) {
        goto block_801;
    }
    if (mode_compare_6 >= 2) {
        goto block_798;
    }
    if (D_800E6CB2 == 0) {
        goto block_800;
    }
    return;
block_798:
    if (D_800E6CB2 == 2) {
        goto block_804;
    }
    return;
block_800:
    if ((0x32 - ((*(u16 *)(D_8010C32A + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF) * 2)) >= (s32) D_800E6CB0) {
        goto block_876;
    }
    D_800E6CB0 = 0;
    return;
block_801:
    if ((0x1E - ((*(u16 *)(D_8010C32A + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF) * 2)) >= (s32) D_800E6CB0) {
        goto block_876;
    }
    D_800E6CB0 = 0;
    return;
block_804:
    if ((u8) D_800E6CB0 < 4U) {
        goto block_876;
    }
    D_800E6CB0 = 0;
    return;
block_806:
    temp_v1_71 = *(u16 *)((u8 *)D_8010C32A + ((record->field398 * 0x108) + (record->field392 * 0xC))) & 0xF;
    if (temp_v1_71 == 7) {
        goto block_814;
    }
    if (temp_v1_71 >= 8) {
        goto block_810;
    }
    var_s4_5 = 5;
    if (temp_v1_71 == 6) {
        goto block_815;
    }
    var_s4_5 = 2;
    goto block_815;
block_810:
    if (temp_v1_71 == 8) {
        goto block_813;
    }
    var_s4_5 = 2;
    if (temp_v1_71 != 9) {
        goto block_815;
    }
    var_s4_5 = 0x14;
    goto block_815;
block_813:
    var_s4_5 = 0xF;
    goto block_815;
block_814:
    var_s4_5 = 0xA;
block_815:
    mode_compare_7 = D_800E6CB2;
    if (mode_compare_7 == 1) {
        goto block_819;
    }
    if (mode_compare_7 >= 2) {
        goto block_820;
    }
    if (D_800E6CB2 != 0) {
        goto block_820;
    }
#ifdef MATCHING_LAST_HALF
    last_half = var_s4_5 + (s32) ((u32) var_s4_5 >> 31);
    var_s4_5 = last_half >> 1;
#else
    var_s4_5 = var_s4_5 / 2;
#endif
    goto block_820;
block_819:
    last_dividend = var_s4_5 * 2;
    last_sign = last_dividend >> 31;
#ifdef MATCHING_LAST_SIGN_REGISTER
    /* The initialized sign belongs to the real signed dividend. */
    __asm__("" : : "r"(last_sign));
#endif
    var_s4_5 = last_dividend / 3;
block_820:
    if (func_8001E6B8((s32) var_s4_5) != 0) {
        goto block_826;
    }
    temp_a1_12 = record->field3aa;
    temp_a0_27 = record->field399 << 7;
    temp_v1_72 = (temp_a1_12 - temp_a0_27) & 0xFF;
    if (temp_v1_72 < 0x81U) {
        goto block_824;
    }
    if (((temp_a0_27 - temp_a1_12) & 0xFF) < 0x30) {
        goto block_825;
    }
    goto block_826;
block_824:
    if ((s32) temp_v1_72 >= 0x30) {
        goto block_826;
    }
block_825:
    D_800E6CB0 = 1;
block_826:
    temp_a0_28 = record->field3aa;
    temp_v1_73 = (temp_a0_28 - var_s5) & 0xFF;
    if (temp_v1_73 < 0x81U) {
        goto block_829;
    }
    if ((s32) ((var_s5 - temp_a0_28) & 0xFF) >= 9) {
        goto block_830;
    }
    goto block_831;
block_829:
    if ((s32) temp_v1_73 < 9) {
        goto block_831;
    }
block_830:
    (*(volatile u8 *)&sp10) = 0;
block_831:
    temp_a1_13 = record->field399;
    if (temp_a1_13 != 0) {
        goto block_833;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0x1781) {
        goto block_838;
    }
block_833:
    if (temp_a1_13 != 1) {
        goto block_835;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < -0x1780) {
        goto block_838;
    }
block_835:
    if ((*(volatile u8 *)&sp10) != 0) {
        goto block_838;
    }
    if (func_80065440((u8 *)record, temp_a1_13 << 7, 0x40U, 0x190000U) == 0) {
        goto block_838;
    }
    final_side_after_callback = record->field399;
    /* The unsigned byte is freshly read after the callback. */
    var_s5 = final_side_after_callback << 7;
block_838:
    var_v1_8 = var_s5 & 0xFF;
block_839:
    if (var_v1_8 != 0xFF) {
        goto block_854;
    }
    var_s5 = func_80049398((u8 *)record, (record->field399 << 7) & 0x80, 0x90000U);
    temp_a0_29 = record->field3aa;
    temp_v1_74 = (var_s5 - temp_a0_29) & 0xFF;
    if (temp_v1_74 < 0x81U) {
        goto block_843;
    }
    late_far_close = (s32) ((temp_a0_29 - var_s5) & 0xFF) < 0x20;
    if (late_far_close == 0) {
        goto block_847;
    }
    goto block_844;
block_843:
    if ((s32) temp_v1_74 >= 0x20) {
        goto block_847;
    }
block_844:
    if (M2C_FIELD(state, u8 *, 0x13) == 0) {
        goto block_876;
    }
    final_call_record = (u8 *) record;
    if ((*(u8 *)((u32)scratch + 0x30B) & 0xFF) != 4) {
        goto block_876;
    }
    var_a1_2 = ((ActorView *) final_call_record)->field399;
    var_a2_3 = 0;
    var_a1_2 = ((var_a1_2 ^ 1) << 7) & 0x80;
    goto block_875;
block_847:
    var_v0_70 = record->z;
    if (var_v0_70 >= 0) {
        goto block_849;
    }
    var_v0_70 = -var_v0_70;
block_849:
    if (var_v0_70 >= 0x1E01) {
        goto block_853;
    }
    var_v0_71 = record->x;
    if (var_v0_71 >= 0) {
        goto block_852;
    }
    var_v0_71 = -var_v0_71;
block_852:
    if (var_v0_71 < 0x3021) {
        goto block_854;
    }
block_853:
    if (record->field3a0 != 0) {
        goto block_876;
    }
block_854:
    var_v0_72 = record->z;
    if (var_v0_72 >= 0) {
        goto block_856;
    }
    var_v0_72 = -var_v0_72;
block_856:
    final_call_record = (u8 *) record;
    if (var_v0_72 >= 0x1D00) {
        goto block_874_args;
    }
    var_v0_73 = record->x;
    if (var_v0_73 >= 0) {
        goto block_859;
    }
    var_v0_73 = -var_v0_73;
block_859:
    if (var_v0_73 >= 0x2F20) {
        goto block_874_args;
    }
    if (record->field3a0 == 0) {
        goto block_862;
    }
    if (func_800652EC(final_call_record, 0x500U) != 0) {
        goto block_865;
    }
block_862:
    var_a0_11 = var_s5 & 0xFF;
    final_b7cc_direction = record->field3aa;
    var_a2_6 = 0x20;
    goto block_872;
block_863:
    func_800666DC((u8 *)record, (u32) M2C_FIELD(other, u8 *, 0x38D), 0xFFU, (u32) M2C_FIELD(((record->field398 * 2) + ((u32)scratch + 0x0)), u16 *, 0x1A));
    return;
block_864:
    func_800666DC((u8 *)record, (u32) M2C_FIELD(other, u8 *, 0x38D), 1U, (u32) M2C_FIELD(((record->field398 * 2) + ((u32)scratch + 0x0)), u16 *, 0x1E));
    return;
block_865:
    if (D_800E6CB2 == 2) {
        goto block_874;
    }
    temp_v1_75 = record->field399;
    if (temp_v1_75 != 0) {
        goto block_868;
    }
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) >= 0xBC1) {
        goto block_874;
    }
block_868:
    if (temp_v1_75 != 1) {
        goto block_870;
    }
    final_call_record = (u8 *) record;
    if (M2C_FIELD(*(void **)((u32)scratch + 0x2F4), s16 *, 2) < -0xBC0) {
        goto block_874_args;
    }
block_870:
    var_a0_11 = var_s5 & 0xFF;
    if (M2C_FIELD(state, u8 *, 0x13) == 0) {
        goto block_873;
    }
    final_b7cc_direction = record->field3aa;
    var_a2_6 = 0x30;
block_872:
    var_s5 = func_8005B7CC(var_a0_11, final_b7cc_direction, var_a2_6);
block_873:
block_874:
    final_call_record = (u8 *) record;
block_874_args:
    final_stack_byte = (*(volatile u8 *)&sp10);
#ifdef MATCHING_FINAL_STACK_ARGUMENT
    /* The initialized stack-byte value is unchanged by the dependency. */
    __asm__("" : "=r"(final_stack_byte) : "0"(final_stack_byte));
#endif
    var_a1_2 = var_s5 & 0xFF;
    var_a2_3 = final_stack_byte;
block_875:
    func_8005E09C(final_call_record, (u32) var_a1_2, (u32) var_a2_3);
block_876:
    return;
}
