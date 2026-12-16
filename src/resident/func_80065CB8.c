#include "common.h"
/* Partial aligned PS1 record views; complete historical layouts are unknown.
 * Ordinary arithmetic retains the full byte/nibble domains and helper APIs.
 * Empty input captures and initialized identities constrain real values used
 * by later ordinary C consumers. The page1 values are actual table addresses,
 * consumed immediately before any implicit-AT address macro or helper call.
 * The record-pointer object qualifier models old GCC's declaration backing
 * reservation before its explicit GPR rebind; no runtime local-data accesses
 * or padding objects are introduced. See the measured plain-object control.
 */

extern u8 D_800FF748[];
extern u8 D_8010C1D8;
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_80065440(u8 *, u32, u32, u32);
extern s32 func_8005CE30(u32);
extern s32 func_8001E6B8(s32);


s32 func_80065CB8(u8 *input, u8 *otherInput)
{
    register u8 * volatile record __asm__("$17") = input;
    u8 *other = otherInput;
    register u8 *row __asm__("$20");
    s32 otherZ;
    s32 firstX;
    s32 deltaZ;
    s32 absoluteZ;
    s32 firstOtherX;
    s32 absoluteX;
    s32 recordX, otherX;
    register s32 magnitude __asm__("$2");
    register s32 dx __asm__("$2");
    register u32 distance __asm__("$18");
    s16 sign;
    s32 bias;
    s32 nine;
    s32 angle;
    s32 width;
    s32 offset;
    s32 index;
    s32 loopSign;

    __asm__("" :  : "r"(other));
    row = D_800FF748;
    if (record == other) goto reject;
    if (D_8010C1D8 != 0) return 0;
    otherZ = *(s16 *)(other + 6);
    magnitude = __builtin_abs(otherZ);
    if (magnitude >= 0x1E01) return 0;
    firstX = *(s16 *)(record + 2);
    magnitude = __builtin_abs(firstX);
    if (magnitude >= 0x23E3) return 0;
    deltaZ = *(s16 *)(record + 6) - otherZ;
    absoluteZ = __builtin_abs(deltaZ);
    if (absoluteZ >= 0x1081) return 0;
    firstOtherX = *(s16 *)(other + 2);
    absoluteX = __builtin_abs(firstOtherX);
    if (absoluteX >= 0x27E3) goto reject;
    dx = firstX - firstOtherX;
    dx *= dx;
    deltaZ *= deltaZ;
    distance = dx + deltaZ;
    if (distance > 0x04000000U) return 0;
    magnitude = absoluteX < 0x24E3;
    if (!magnitude) {
        if (distance > 0x400000U) return 0;
        magnitude = absoluteZ < 0x601;
        if (!magnitude) goto reject;
    }
    if (distance <= 0x8FFFFU) return 0;
    sign = -1;
    if (record[0x399] == 0) sign = 1;
    {
        s32 leftZ = *(s16 *)(record + 6);
        s32 rightZ = *(s16 *)(other + 6);
        s32 difference = leftZ - rightZ;
        bias = __builtin_abs(difference);
    }
    if (bias >= 0xB01) bias /= 8;
    else bias = 0;
    recordX = *(s16 *)(record + 2);
    otherX = *(s16 *)(other + 2);
    if (sign * otherX < sign * recordX + bias) return 0;
    {
        u32 heading = func_8005B36C(recordX, *(s16 *)(record + 6), otherX, *(s16 *)(other + 6));
        nine = 9;
        width = nine - (({
            u32 player = (record)[0x392];
            u32 group = (record)[0x398];
            u32 offset;
            register u32 page __asm__("$1");
            u32 value;
            u32 playerPart;
            u32 groupPart;
            playerPart = player * 12U;
            groupPart = group * 264U;
            offset = playerPart + groupPart;
            __asm__ __volatile__("" : : "r"(offset));
            page = 0x80110000U;
            __asm__("" : "=r"(page) : "0"(page));
            page += offset;
            value = *(u16 *)(page - 0x3CD2U);
            value;
        }) & 15);
        if ((func_80065440(record, heading & 0xFF, (4 - width / 4) & 0xFF, distance) & 0xFF) == 0) return 0;
    }
    bias = 0;
    {
        register u32 selector __asm__("$2") = func_8005CE30(record[0x38D]) & 0xFF;
        offset = selector * 1000 + 1000;
    }
    __asm__("" : : "r"(offset));
    magnitude = *(s16 *)(record + 6);
    if (magnitude < 0) magnitude = -magnitude;
    row += offset;
    if (magnitude < 0x8B6) {
        bias = (func_8001E6B8(nine - (({
            u32 player = (record)[0x392];
            u32 group = (record)[0x398];
            u32 offset;
            register u32 page __asm__("$1");
            u32 value;
            u32 playerPart;
            u32 groupPart;
            playerPart = player * 12U;
            groupPart = group * 264U;
            offset = playerPart + groupPart;
            __asm__ __volatile__("" : : "r"(offset));
            page = 0x80110000U;
            __asm__("" : "=r"(page) : "0"(page));
            page += offset;
            value = *(u16 *)(page - 0x3CD2U);
            value;
        }) & 15)) == 0) << 9;
    }
    {
        s32 postZ = *(s16 *)(record + 6);
        s32 postOtherZ = *(s16 *)(other + 6);
        s32 postDelta = postZ - postOtherZ;
        s32 postAbs = __builtin_abs(postDelta);
        magnitude = postAbs < 0xB01;
        if (!magnitude) {
            bias = 0;
        } else if ((magnitude = postAbs < 0x841) == 0) {
            bias /= 3;
        } else if ((magnitude = postAbs < 0x69A) == 0) {
            bias /= 2;
        } else {
            magnitude = __builtin_abs(postZ);
            if (magnitude < 0x8B6) {
                if (func_8001E6B8((({
                    u32 player = (record)[0x392];
                    u32 group = (record)[0x398];
                    u32 offset;
                    register u32 page __asm__("$1");
                    u32 value;
                    u32 playerPart;
                    u32 groupPart;
                    playerPart = player * 12U;
                    groupPart = group * 264U;
                    offset = playerPart + groupPart;
                    __asm__ __volatile__("" : : "r"(offset));
                    page = 0x80110000U;
                    __asm__("" : "=r"(page) : "0"(page));
                    page += offset;
                    value = *(u16 *)(page - 0x3CD2U);
                    value;
                }) & 15) + 2) == 0) bias = -512;
            }
        }
    }
    index = 0;
    record = row + 6;
    {
        u32 signBits = (u32)(u16)sign << 16;
        loopSign = (s32)signBits >> 16;
    }
    bias *= loopSign;
    do {
        if (*row != 0) {
            s32 candidateX = *(s16 *)(record - 4);
            s32 candidateProduct = loopSign * candidateX;
            register s32 otherCurrentX __asm__("$2") = *(s16 *)(other + 2);
            register s32 workingX __asm__("$4") = otherCurrentX;
            magnitude = candidateProduct < loopSign * otherCurrentX;
            if (!magnitude) {
                s32 reference;
                u32 difference;
                angle = func_8005B36C((s16)(workingX - bias), *(s16 *)(other + 6), candidateX, *(s16 *)record);
                reference = other[0x399] << 7;
                magnitude = reference - angle;
                difference = magnitude & 0xFF;
                if (difference >= 0x81U) {
                    magnitude = (angle - reference) & 0xFF;
                    magnitude = magnitude < 0x20;
                    if (magnitude) return 0;
                    index++;
                    goto advance;
                }
                magnitude = (s32)difference < 0x20;
                if (magnitude) {
                reject:
                    return 0;
                }
            }
        }
        index++;
    advance:
        record += 1000;
        row += 1000;
    } while ((u32)(index & 0xFF) < 10);
    return 1;
}
