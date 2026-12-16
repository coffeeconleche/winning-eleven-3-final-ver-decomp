#include "common.h"
extern u8 D_800FF748[];
extern u8 D_8010C328[];
extern s32 func_8001E6B8(s32);
/* final_x is a widened signed half; abs cannot receive INT_MIN. */
extern s32 abs(s32);
extern s16 func_8005A76C(s32, s32, s16);
extern s16 func_8005A7E4(s32, s32, s32);

/* Existing scratch30B writers publish0..5; each branch below assigns the
 * actual distance in that valid native domain. No incoming S0/default is used. */
void func_800A0F30(u8 *input, u32 identifier, u8 *inputX, u8 *inputZ)
{
    /* These are the three actual, initialized entry pointer objects. GCC2
     * keeps their declaration backing after register binding, reproducing the
     * native reservation without runtime local-slot accesses. Historical
     * source declarations are unknown; no padding object is introduced. */
    register u8 *volatile record __asm__("$18") = input;
    register u8 *volatile outX __asm__("$20") = inputX;
    register u8 *volatile outZ __asm__("$21") = inputZ;
    u8 *bank = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *other;
    u8 special;
    s16 direction;
    s32 distance;
    s32 z;
    register s32 signed_delta __asm__("$2");
    s32 blend_distance;
    s32 z_magnitude;
    s32 branch_other_z;
    s32 final_x;
    s32 final_value;
    u32 offset;

    __asm__("" : : "r"(record), "r"(outX), "r"(outZ));
    special = 0;
    direction = -1;
    if (record[0x399] == 0) direction = 1;
    other = bank + (u8)(record[0x3E1] % 24U) * 1000;
    switch (other[0x396]) {
    case 11:
    case 29:
        special = 1;
    case 1:
        switch (scratch[0x30B] & 0xFF) {
        case 4:
        case 5: distance = 0x120; break;
        case 3: distance = 0x220; break;
        case 0: distance = 0x480; break;
        case 2: distance = 0x280; break;
        case 1: distance = 0x380; break;
        }
        break;
    case 3:
        switch (scratch[0x30B]) {
        case 2: distance = 0x400; break;
        case 0:
        case 1: distance = 0x500; break;
        case 4:
        case 5: distance = 0x280; break;
        case 3: distance = 0x380; break;
        }
        break;
    default:
        switch (scratch[0x30B] & 0xFF) {
        case 4:
        case 5: distance = 0x100; break;
        case 3: distance = 0x200; break;
        case 2: distance = 0x280; break;
        case 0:
        case 1: distance = 0x380; break;
        }
        break;
    }
    offset = record[0x392] * 12 + record[0x398] * 264;
    distance += (*(u32 *)(D_8010C328 + offset) >> 28) * 40;
    if (special & 0xFF) {
        *(u16 *)outX = *(u16 *)(scratch + 0xFE) - (u16)distance * direction;
        *(u16 *)outZ = *(u16 *)(scratch + 0x100);
    } else {
        switch (scratch[0x30B] & 0xFF) {
        case 2:
        case 3:
        case 5: special = 0; break;
        case 0:
        case 1: special = 1; break;
        }
        offset = record[0x392] * 12 + record[0x398] * 264;
        if (func_8001E6B8(10 - (s32)(*(u32 *)(D_8010C328 + offset) >> 28)) == 0 ||
            (special & 0xFF) || (scratch[0x328] & 0xFF) == 2) {
            *(u16 *)outX = *(u16 *)(other + 0x3BC) - (u16)distance * direction;
        } else {
            *(u16 *)outX = *(u16 *)(other + 2) - (u16)distance * direction;
        }
        *(u16 *)outZ = *(u16 *)(other + 0x3BE);
    }
    if ((scratch[0x29A] & 0xFF) == 1) {
        *(u16 *)outX = func_8005A76C(*(s16 *)outX,
            *(s32 *)(scratch + record[0x399] * 4 + 0x314), 5);
        if (other[0x38D] == scratch[0x2A9]) {
            record[0x3E2] = 0;
            record[0x3E3] = 0;
            record[0x3E1] = 0;
        }
        switch (scratch[0x30B] & 0xFF) {
        case 5:
            signed_delta = *(s16 *)(record + 2);
            signed_delta -= *(s16 *)(other + 2);
            blend_distance = abs(signed_delta);

            *(u16 *)outZ = func_8005A7E4(*(s16 *)outZ,
                *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6), blend_distance / 128);
            break;
        case 3:
            z = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6);
            z_magnitude = abs(z);
            if (z_magnitude < 0x8B6) *(u16 *)outZ = func_8005A76C(*(s16 *)outZ, z, 2);
            break;
        case 2:
            z = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6);
            z_magnitude = abs(z);
            if (z_magnitude < 0x8B6) *(u16 *)outZ = func_8005A76C(*(s16 *)outZ, z, 1);
            break;
        case 0:
            record[0x3E1] = 0;
            break;
        case 1:
        case 4:
            break;
        }
        if (record[0x399] != 0) {
            register s32 reference_x __asm__("$3") = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2);
            s32 current_x = *(s16 *)outX;
            register s32 saved_x __asm__("$4") = reference_x;
            register s32 limit __asm__("$3") = reference_x + 0x500;

            if (current_x < limit) {
                register s32 stored_x __asm__("$2") = saved_x + 0x500;
                *(u16 *)outX = stored_x;
            }
        } else {
            register s32 reference_x __asm__("$2") = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2);
            s32 current_x = *(s16 *)outX;
            register s32 saved_x __asm__("$4") = reference_x;
            register s32 limit __asm__("$2") = reference_x - 0x500;

            if (current_x > limit) {
                register s32 stored_x __asm__("$2") = saved_x - 0x500;
                *(u16 *)outX = stored_x;
            }
        }
    } else if ((scratch[0x29A] & 0xFF) == 4) {
        *(u16 *)outX = *(u16 *)(other + 0x3BC);
        {
            u8 *reference_point = *(u8 **)(scratch + 0x2F4);
            s32 other_current_z = *(s16 *)(other + 6);
            signed_delta = *(s16 *)(reference_point + 6);
            signed_delta -= other_current_z;
        }
        branch_other_z = *(s16 *)(other + 0x3BE);
        if (signed_delta < 0) {
            signed_delta = branch_other_z - 0x80;
        } else {
            signed_delta = branch_other_z + 0x80;
        }
        *(u16 *)outZ = signed_delta;
    }
    final_x = *(s16 *)outX;
    final_value = abs(final_x);
    if (final_value >= 0x2E09) {
        final_value = 0x2E08;
        if (final_x < 0) final_value = -0x2E08;
        *(u16 *)outX = final_value;
    }
}
