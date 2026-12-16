#include "common.h"
/* GCC 2 identities constrain the scheduling of actual values. */
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_REFERENCE)
typedef u32 Address;
#define BIND(r) __asm__(r)
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define USE(x) __asm__ __volatile__("" : : "r"(x))
#define KEEP_WITH(x, y) __asm__("" : "=r"(x) : "0"(x), "r"(y))
#define SYNC() __asm__ __volatile__("" : : : "memory")
/* R3000 SLLV uses the low five bits of the count. */
#define SHIFT_COUNT(n) (n)
#define HEAD_INPUT(type, p) (*(type *)(p))
#else
#include <stdint.h>
typedef uintptr_t Address;
#define BIND(r)
#define KEEP(x) ((void)0)
#define USE(x) ((void)(x))
#define KEEP_WITH(x, y) ((void)(x), (void)(y))
#define SYNC() ((void)0)
#define SHIFT_COUNT(n) ((n) & 31U)
#define HEAD_INPUT(type, p) (*(volatile type *)(p))
#endif

extern u8 D_800E8208[];
extern u8 D_800F3560[];
extern u8 D_800FF748[];
extern void func_8005C1CC(u8 *, s32);
extern void func_80019E90(void *, void *);

/* Build four rendering packets and link them into the ordering table.
 * The record and the aligned guest buffers must be mapped by the caller.
 */
void func_8001A968(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    register s32 strip BIND("$22") = 0;
    u32 mask = 0xFFFFFFU;
    s32 packetStep = 0;
    s32 baseAngle = 0x20;
    u8 *packetBank = D_800E8208 + 15040 * *(u8 *)0x1F80029D;
    register Address vertexOrPacketWord BIND("$4");
    register u8 bufferIndex BIND("$2");
    register u32 bucketShiftOrHeadWord BIND("$3");
    register Address headAddress BIND("$2");
    u8 *packetTag;
    s32 slot = record[0x38D] - 1;
    s32 targetAngle;
    s32 blendedAngle;
    u8 *packet;

    while (strip < 4) {
        if (record[0x39C] == 1) {
            func_8005C1CC(record, 1);
            *(s32 *)(scratch + 0x13C) = *(s16 *)(record + 2);
            *(s32 *)(scratch + 0x140) = 0;
            *(s32 *)(scratch + 0x144) = *(s16 *)(record + 6);
            if ((s16)*(u16 *)(scratch + 0xF2) < -0xF0) {
                blendedAngle = baseAngle;
                goto fade;
            }
            if ((s16)*(u16 *)(scratch + 0xF2) >= -0x5F) {
                *(u16 *)(scratch + 0xF2) = 0;
            } else {
                *(u16 *)(scratch + 0xF2) = *(u16 *)(scratch + 0xF2) + 0x60;
            }
            switch (*(u16 *)(record + 0x38E)) {
            case 0x1E:
            case 0x2C:
            case 0x4C:
            case 0x4D:
                targetAngle = 0x40 - record[0x3AA];
                break;
            case 0x5C:
            case 0x5D:
            case 0x62:
            case 0x63:
            case 0x65:
            case 0x67:
            case 0x6B:
            case 0x71:
            case 0x75:
            case 0x77:
                targetAngle = 0x1C0 - record[0x3AA];
                if (record[0x3AC] == 0) {
                    targetAngle += 0x40;
                } else {
                    targetAngle -= 0x40;
                }
                break;
            case 0x27:
            case 0x2E:
                targetAngle = 0x1C0 - record[0x3AA];
                if (record[0x3AC] == 0) {
                    targetAngle -= 0x40;
                } else {
                    targetAngle += 0x40;
                }
                break;
            default:
                targetAngle = 0xC0 - record[0x3AA];
                break;
            }
            {
                register s32 phase BIND("$3") = (s16)*(u16 *)(scratch + 0xF2);
                register s32 direction BIND("$4") = (u8)targetAngle;
                register s32 scale BIND("$2") = phase + 144;
                register s32 product BIND("$2") = direction * scale;
                register s32 oldProduct BIND("$7") = baseAngle * phase;
                register s32 numerator BIND("$2") = product - oldProduct;
                blendedAngle = numerator / 144;
            }
fade:
            *(u16 *)(scratch + 0x124) = 0;
            *(u16 *)(scratch + 0x126) = (blendedAngle & 0xFF) << 4;
            *(u16 *)(scratch + 0x128) = 0;
        } else if (record[0x39C] != 0) {
            return;
        } else {
            s32 coordinateZ;
            *(s32 *)(scratch + 0x13C) = *(s16 *)(record + 2);
            *(s32 *)(scratch + 0x140) = 0;
            coordinateZ = *(s16 *)(record + 6);
            *(u16 *)(scratch + 0x124) = 0;
            *(u16 *)(scratch + 0x126) = baseAngle << 4;
            *(u16 *)(scratch + 0x128) = 0;
            *(s32 *)(scratch + 0x144) = coordinateZ;
        }
        {
            register Address vertexBank;
            register Address packetBankAddress;
            register Address vertexOffset;
            register Address vertexStart;
            vertexBank = (Address)D_800FF748;
            vertexOffset = (u32)slot * 128U + 0x7424U;
            KEEP(vertexOffset);
            /* Unsigned addition expressed via subtraction keeps GCC's
             * vertex-bank operand first in the generated address sum.
             */
            vertexStart = vertexBank - (0U - vertexOffset);
            vertexOrPacketWord = vertexStart + ((u32)strip << 5);
            packetBankAddress = (Address)packetBank;
            packet = (u8 *)packetBankAddress + (160 * slot + 0x50) + packetStep;
            func_80019E90((void *)vertexOrPacketWord, packet);
        }
        baseAngle += 0x40;
        strip++;
        /* The repeated mask keeps this value resident across the loop in GCC 2. */
        packet = (u8 *)(((Address)packet & mask) & mask);
        {
            register Address offset BIND("$16") = slot * 160;
            register Address packetBase = (Address)packetBank;
            bucketShiftOrHeadWord = HEAD_INPUT(u32, scratch);
            bufferIndex = HEAD_INPUT(u8, scratch + 0x29D);
            offset += packetBase;
            offset = packetStep + offset;
            packetTag = (u8 *)(offset + 0x50);
            USE(packetBase);
        }
        {
            register u32 stride, highMask, secondStride;
            register Address headBase;
            stride = 4;
            bucketShiftOrHeadWord = stride << SHIFT_COUNT(bucketShiftOrHeadWord);
            headAddress = (u32)bufferIndex << 14;
            headAddress += bucketShiftOrHeadWord;
            headBase = (Address)D_800F3560;
            headAddress += headBase;
            highMask = 0xFF000000U;
            vertexOrPacketWord = *(u32 *)packetTag;
            headAddress = *(u32 *)headAddress;
            vertexOrPacketWord &= highMask;
            headAddress &= mask;
            vertexOrPacketWord |= headAddress;
            secondStride = 4;
            KEEP_WITH(vertexOrPacketWord, secondStride);
            *(u32 *)packetTag = vertexOrPacketWord;
            /* Reload the bucket address after writing the packet tag. */
            SYNC();
            bucketShiftOrHeadWord = HEAD_INPUT(u32, scratch);
            bufferIndex = HEAD_INPUT(u8, scratch + 0x29D);
            bucketShiftOrHeadWord = secondStride << SHIFT_COUNT(bucketShiftOrHeadWord);
            headAddress = (u32)bufferIndex << 14;
            headAddress += bucketShiftOrHeadWord;
            headBase = (Address)D_800F3560;
            headAddress += headBase;
            bucketShiftOrHeadWord = *(u32 *)headAddress;
            highMask = 0xFF000000U;
            bucketShiftOrHeadWord &= highMask;
            bucketShiftOrHeadWord |= (Address)packet;
            *(u32 *)headAddress = bucketShiftOrHeadWord;
        }
        /* Carry the current packet indices and mask to the loop latch. */
        USE(mask);
        USE(slot);
        USE(packetStep);
        packetStep += 0x28;
    }
}
