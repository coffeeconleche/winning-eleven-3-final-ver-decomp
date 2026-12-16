#include "common.h"

/* Call-site prototype views; the helpers' complete contracts remain unknown. */
extern void func_8003DB08(u16 *record);
extern void func_800498AC(u8 *object);
extern s32 func_8009568C(void);

/* Partial native guest-memory views, not recovered complete record layouts.
 * Each target is a signed halfword snapshot; object stores retain low 16 bits.
 * All arithmetic fits s32 over the full s16/u16 domains.
 *
 * Matching-only register lifetimes: the nine volatile register values below
 * are initialized before use and consumed by comparisons or corrections.
 * GCC 2.7.2.SN reserves their scalar slots before honoring the fixed registers:
 * 36 bytes round to 40, plus 16 outgoing and 16 rounded save bytes = 72.
 * The generated function never accesses those local slots. This is an
 * observed compiler allocation effect, not evidence of original volatile
 * declarations or an unknown stack object. Removing any remaining qualifier
 * shrinks the frame; no unused local, padding array or fake argument is used.
 * Initialized empty outputs preserve the measured value copies and scratch
 * base lifetime. They emit no instructions and assert no memory/MMIO contract.
 */
void func_800954E8(u8 *object)
{
    u8 *scratch;
    s32 value;
    s32 specialTarget;
    register volatile s32 specialAmount __asm__("$3");
    register volatile s32 negativeTarget __asm__("$2");
    register volatile s32 negativeAmount __asm__("$3");
    register volatile s32 positiveTarget __asm__("$2");
    register volatile s32 positiveAmount __asm__("$3");
    register volatile s32 depthTarget __asm__("$4");
    register volatile s32 depthAmount __asm__("$3");
    register volatile s32 outerTarget __asm__("$4");
    register volatile s32 outerAmount __asm__("$3");

    func_8003DB08((u16 *)object);
    if (object[0x38D] != *(u8 *)0x1F8002A8) {
        func_800498AC(object);
        return;
    }
    scratch = (u8 *)0x1F800000;
    __asm__ ("" : "=r"(scratch) : "0"(scratch));
    if ((u8)func_8009568C()) {

        specialTarget = *(s16 *)(*(u8 **)0x1F8002F4 + 2);
        specialAmount = specialTarget;
        __asm__ ("" : "=r"(specialAmount) : "0"(specialAmount));
        if (specialTarget >= -0x23E1) {
            value = *(u16 *)(object + 2);
            value += 0x23E2;
            value -= specialAmount;
            *(u16 *)(object + 2) = (u16)value;
        }
    } else if (object[0x399] == 0) {

        negativeTarget = *(s16 *)(*(u8 **)0x1F8002F4 + 2);
        negativeAmount = negativeTarget;
        __asm__ ("" : "=r"(negativeAmount) : "0"(negativeAmount));
        if (negativeTarget >= -0x2461) {
            value = *(u16 *)(object + 2);
            value -= 0x2462;
            value -= negativeAmount;
            *(u16 *)(object + 2) = (u16)value;
        }
    } else {

        positiveTarget = *(s16 *)(*(u8 **)0x1F8002F4 + 2);
        positiveAmount = positiveTarget;
        __asm__ ("" : "=r"(positiveAmount) : "0"(positiveAmount));
        if (positiveTarget < 0x2462) {
            value = *(u16 *)(object + 2);
            value += 0x2462;
            value -= positiveAmount;
            *(u16 *)(object + 2) = (u16)value;
        }
    }
    {
        depthTarget = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6);
        if (depthTarget >= 0x12F5) {
            depthAmount = depthTarget;
            __asm__ ("" : "=r"(depthAmount) : "0"(depthAmount));
            value = *(u16 *)(object + 6);
            value += 0x12F4;
            value -= depthAmount;
            *(u16 *)(object + 6) = (u16)value;
        } else if (depthTarget < -0x12F4) {
            depthAmount = depthTarget;
            __asm__ ("" : "=r"(depthAmount) : "0"(depthAmount));
            value = *(u16 *)(object + 6);
            value -= 0x12F4;
            value -= depthAmount;
            *(u16 *)(object + 6) = (u16)value;
        }
    }
    {
        outerTarget = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2);
        if (outerTarget >= 0x32E0) {
            outerAmount = outerTarget;
            __asm__ ("" : "=r"(outerAmount) : "0"(outerAmount));
            value = *(u16 *)(object + 2);
            value += 0x32E0;
            value -= outerAmount;
            *(u16 *)(object + 2) = (u16)value;
        } else if (outerTarget < -0x32DF) {
            outerAmount = outerTarget;
            __asm__ ("" : "=r"(outerAmount) : "0"(outerAmount));
            value = *(u16 *)(object + 2);
            value -= 0x32E0;
            value -= outerAmount;
            *(u16 *)(object + 2) = (u16)value;
        }
    }
}
