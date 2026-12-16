#include "common.h"

#ifdef __mips__
#define MATCH_REG(reg) __asm__(reg)
#else
#define MATCH_REG(reg)
#endif

typedef union {
    s16 signedValue;
    u16 raw;
} ChannelLevel;

typedef struct {
    u32 mask;
    ChannelLevel left, right;
    s16 leftMode, rightMode;
    u32 unknown0C;
    u16 start, end;
    u32 flag4, flag1;
    u16 register1B4, register1B6;
    u32 flag8, flag2;
} MixerSettings;
extern volatile u16 *D_800D558C;

#define MODE_CASES \
    case 1: mode = 0x8000; break; \
    case 2: mode = 0x9000; break; \
    case 3: mode = 0xA000; break; \
    case 4: mode = 0xB000; break; \
    case 5: mode = 0xC000; break; \
    case 6: mode = 0xD000; break; \
    case 7: mode = 0xE000; break

#define UPDATE_FLAG(maskBit, field, regBit) \
    if (all || (mask & (maskBit))) { \
        volatile u16 *regs; \
        u16 value; \
        if (req->field == 0) { \
            regs = D_800D558C; \
            value = (u16)(regs[0x1AA / 2] & ~(regBit)); \
        } else { \
            regs = D_800D558C; \
            value = (u16)(regs[0x1AA / 2] | (regBit)); \
        } \
        regs[0x1AA / 2] = value; \
    }

void func_800C3FC8(MixerSettings *req)
{
    /* Preserve the two channel dispatches and the live mask across the MMIO writes. */
    register u32 left MATCH_REG("a2") = 0;
    register u32 mask MATCH_REG("t1") = req->mask;
    register u32 all MATCH_REG("t2") = mask == 0;
    register u32 right MATCH_REG("t0") = 0;
    register u32 mode MATCH_REG("a1");

    if (all || (mask & 1)) {
        if (all || (mask & 4)) {
            switch (req->leftMode) {
                case 0: goto leftRaw;
                MODE_CASES;
                default: goto leftRaw;
            }
        } else {
leftRaw:
            left = req->left.raw;
            mode = 0;
        }
        if (mode != 0) {
            register s32 signedLevel MATCH_REG("a3") = req->left.signedValue;
            /* Retail samples the same halfword once with each load width interpretation. */
            u32 raw = ({ __asm__ volatile("" : : : "memory"); req->left.raw; });
            left = 127;
            if (signedLevel < 128) {
                left = 0;
                if (signedLevel >= 0) {
                    __asm__("" : "=r"(raw) : "0"(raw));
                    left = raw;
                }
            }
        }
        {
            register u32 output MATCH_REG("v0") = left & 0x7FFF;
            __asm__("" : : "r"(output), "r"(mode));
            D_800D558C[0x180 / 2] = output | mode;
        }
    }
    if (all || (mask & 2)) {
        if (all || (mask & 8)) {
            switch (req->rightMode) {
                case 0: goto rightRaw;
                MODE_CASES;
                default: goto rightRaw;
            }
        } else {
rightRaw:
            right = req->right.raw;
            mode = 0;
        }
        if (mode != 0) {
            register s32 signedLevel MATCH_REG("a2") = req->right.signedValue;
            u32 raw = ({ __asm__ volatile("" : : : "memory"); req->right.raw; });
            right = 127;
            if (signedLevel < 128) {
                right = 0;
                if (signedLevel >= 0) {
                    __asm__("" : "=r"(raw) : "0"(raw));
                    right = raw;
                }
            }
        }
        {
            register u32 output MATCH_REG("v0") = right & 0x7FFF;
            __asm__("" : : "r"(output), "r"(mode));
            D_800D558C[0x182 / 2] = output | mode;
        }
    }

    if (all || (mask & 0x40))
        D_800D558C[0x1B0 / 2] = req->start;
    if (all || (mask & 0x80))
        D_800D558C[0x1B2 / 2] = req->end;
    if (all || (mask & 0x400))
        D_800D558C[0x1B4 / 2] = req->register1B4;
    if (all || (mask & 0x800))
        D_800D558C[0x1B6 / 2] = req->register1B6;

    UPDATE_FLAG(0x100, flag4, 4);
    UPDATE_FLAG(0x200, flag1, 1);
    UPDATE_FLAG(0x1000, flag8, 8);
    UPDATE_FLAG(0x2000, flag2, 2);
    __asm__ volatile("" : : "r"(mask));
}
