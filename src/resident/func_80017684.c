#include "common.h"

extern u8 D_800F106E;
extern u8 D_800F3564;
extern s32 D_800C6098[];
extern u8 *D_800C609C[];
extern u32 D_800C60A0[];
extern s32 D_800E6C00;
extern u8 *D_800E6C04;
extern u32 D_800E6C08;
extern u8 D_800E6C0C;
extern u8 D_800E6BF8[];
extern s32 D_800E6BFC;

extern void func_800AD648(void *, const void *, u32);
extern s32 func_800B7170(s32, u8 *);
extern s32 func_800B6FCC(s32, u8 *);
extern u8 *func_800B7494(s32, u8 *);
extern s32 func_800B9348(u32, u8 *, u32);
extern s32 func_800B9448(s32, u8 *);

#define REG(name) __asm__(name)

s32 func_80017684(s32 selection)
{
    register u32 state = D_800F106E;
    register s32 next REG("$2");
    register s32 status;

    {
        register u32 valid = state < 7;
        /* The failed bounds comparison supplies zero directly. */
        if (!valid)
            return valid;
    }
    switch (state) {
    case 1: {
        u32 wordOffset = (u16)selection * 3U;
        register s32 first = D_800C6098[wordOffset];
        register u8 *second = D_800C609C[wordOffset];
        register u32 count = D_800C60A0[wordOffset];

        D_800F3564 = 0;
        D_800E6C00 = first;
        D_800E6C04 = second;
        D_800E6C08 = count;
        if (first >= 0)
            goto queue;
        func_800AD648((void *)first, second, count << 11);
    }
    /* A negative descriptor completes through the same path as state zero. */
    case 0:
        /* Keep this completion target distinct from state six. */
        __asm__ volatile("");
        return 1;
queue:
        D_800E6C0C = 0;
        D_800F106E = 2;
        return 0;
    case 2:
        if (func_800B7170(9, 0)) {
            next = 3;
            goto setState;
        }
        {
            register u32 cooldown = D_800E6C0C + 1;
            D_800E6C0C = cooldown;
            if ((u8)cooldown < 16)
                goto pending;
        }
        next = 1;
        goto setState;
    case 3: {
        register u8 *command;
        register s32 commandCode;
        if (func_800B6FCC(1, 0) != 2)
            return 0;
        commandCode = D_800E6C00;
        command = D_800E6BF8;
        func_800B7494(commandCode, command);
        if (func_800B7170(2, command) == 0)
            goto retry;
        /* Keep the next-state literal after the retry decision. */
        __asm__ volatile("" : : : "$2");
        next = 4;
        goto setState;
    }
    case 4:
        status = func_800B6FCC(1, 0);
        if (status != 2) {
            next = 5;
            goto compareStatus;
        }
        if (func_800B9348(D_800E6C08, D_800E6C04, 128) == 0)
            goto pending;
        next = 5;
        goto setState;
    case 5:
        status = func_800B9448(1, 0);
        D_800E6BFC = status;
        next = -1;
        if (status != 0)
            goto compareStatus;
        next = 6;
        D_800F106E = next;
        next = 2;
        D_800E6C0C = next;
        return 0;

compareStatus:
        if (status != next)
            goto pending;
retry:
        /* Keep the retry target separate from the state store. */
        __asm__ volatile("");
        next = 2;
setState:
        D_800F106E = next;
pending:
        /* Keep the shared pending return distinct from the epilogue. */
        __asm__ volatile("" : : : "memory");
        return 0;
    case 6:
        {
            u32 cooldown = D_800E6C0C - 1;
            D_800E6C0C = cooldown;
            if ((u8)cooldown != 0)
                return 0;
        }
        D_800F106E = 0;
        return 1;
    }
    return 0;
}
