#include "types.h"

extern u8 D_800FF748[];
extern u8 D_801002B0;
extern u8 D_8010C1D8[];
extern s32 abs(s32);

#define B(o) (*(u8 *)(scratch+(o)))
#define H(p,o) (*(s16 *)((p)+(o)))

/* Partial native guest-memory views, not recovered complete record layouts.
 * The two mapped callers discard the native residual return register. */
void func_800A03FC(void)
{
    u8 *bank = D_800FF748;
    u8 *records = bank + 2000;
    u8 *state;
    u32 scratch = 0x1F800000;
    register u8 *field __asm__("$4");
    u8 count;
    u8 side;
    u8 first, second;
    s32 phase;
    u32 selectorFlag;

    selectorFlag = B(0x2CF+D_801002B0);
    state = D_8010C1D8;
    if (selectorFlag == 0) records = bank+13000;
    side = records[0x399];
    if (side == 0 && H(*(u8 **)(scratch+0x2F4),2) >= 3009) return;
    if (side == 1 && H(*(u8 **)(scratch+0x2F4),2) < -3008) return;
    count = 0;
    field = records+0x3E1;
    do {
        if (field[-0x47] != 0) {
            u32 address = scratch + field[-0x48]*2;
            first = field[-0x54];
            second = *(u8 *)(address + 0x31E);
        } else {
            if (field[-0x54] == B(0x240)) field[0] = 0;
            first = B(0x241);
            second = field[-0x54];
        }
        if (second == first) field[0] = 0;
        count++;
        field += 1000;
    } while ((u8)count < 10U);

    phase = B(0x29A) & 255;
    if (phase != 1) {
        if ((B(0x2E1)&255) == 3) {
            records = bank+2000;
            if (B(0x2CF+bank[0xB68]) == 1) records = bank+13000;
            count = 0;
            do {
                records[0x3E0] = 0;
                count++;
                records += 1000;
            } while ((u8)count < 10U);
            return;
        }
        records = bank+2000;
        if (B(0x2CF+bank[0xB68]) == 0) records = bank+13000;
        count = 0;
        {
            register u32 marker __asm__("$4") = 53;
            u8 *reset = records+0x3E1;
            do {
                if (reset[-0x4B] == marker) reset[0] = 0;
                count++;
                reset += 1000;
            } while ((u8)count < 10U);
        }
        records = bank+2000;
        if (B(0x2CF+bank[0xB68]) == 1) records = bank+13000;
        count = 0;
        {
            /* Let this loop derive its cursor from the advancing records. */
            u8 *field;
            do {
                field = records+0x3E0;
                field[0] = 0;
                if (records[0] != 0 && field[-0x53] != B(0x2A9)) {
                    if (abs(H(field,-0x3DA)) < 8449) {
                        switch (field[-0x4F]) {
                        case 1: case 2: case 3: case 4:
                        case 5: case 6: case 7: case 8:
                            field[0] = 1; break;
                        case 9: case 10: case 13:
                            field[0] = 2; break;
                        }
                        if (abs(H(field,-0x3DA)) >= 4853) field[0] = 0;
                    }
                }
                count++;
                records += 1000;
            } while ((u8)count < 10U);
        }
        return;
    }
    records = bank+2000;
    if (B(0x2CF+bank[0xB68]) == phase) records = bank+13000;
    switch (B(0x30B)&255) {
    case 5: {
        register u8 *field __asm__("$4");
        register u32 one __asm__("$7");
        u32 two;
        count = 0;
        one = 1;
        two = 2;
        field = records+0x3E0;
        do {
            field[0] = 0;
            if (records[0] != 0 && field[-0x53] != B(0x2A9)) {
                if (field[-0x4F] < 6U ||
                    (abs(H(field,-0x3DE)) >= 8931 && abs(H(field,-0x3DA)) < 4084)) {
                    field[0] = one;
                } else if (abs(H(field,-0x3DE)) >= 7907 && abs(H(field,-0x3DA)) < 4340) {
                    field[0] = two;
                }
            }
            count++;
            field += 1000;
            records += 1000;
        } while ((u8)count < 10U);
        return;
    }
    case 4: {
        register u8 *field __asm__("$4");
        u32 one;
        count = 0;
        one = 1;
        field = records+0x3E0;
        do {
            field[0] = 0;
            if (records[0] != 0 && field[-0x53] != B(0x2A9)) {
                if ((field[-0x4F] < 6U && abs(H(field,-0x3DA)) < 4852) ||
                    (abs(H(field,-0x3DE)) >= 8931 && abs(H(field,-0x3DA)) < 4084)) {
                    field[0] = one;
                } else if (abs(H(field,-0x3DE)) >= 7907 && abs(H(field,-0x3DA)) < 4340) {
                    register u32 two __asm__("$2") = 2;
                    field[0] = two;
                }
            }
            count++;
            field += 1000;
            records += 1000;
        } while ((u8)count < 10U);
        return;
    }
    case 3: {
        register u8 *field __asm__("$4");
        u32 one;
        count = 0;
        one = 1;
        field = records+0x3E0;
        do {
            field[0] = 0;
            if (records[0] != 0) {
                first = field[-0x53];
                if (first != B(0x2A9)) {
                    if (field[-0x4F] < 6U || first == state[4] ||
                        (abs(H(field,-0x3DE)) >= 6883 && abs(H(field,-0x3DA)) < 2742)) {
                        field[0] = one;
                    } else {
                        first = field[-0x53];
                        if (first == B(7) || first == B(6)) field[0] = one;
                    }
                }
            }
            count++;
            field += 1000;
            records += 1000;
        } while ((u8)count < 10U);
        return;
    }
    case 2: {
        register u8 *field __asm__("$4");
        register u32 one __asm__("$7");
        u32 two;
        count = 0;
        one = 1;
        two = 2;
        field = records+0x3E0;
        do {
            field[0] = 0;
            if (records[0] != 0 && field[-0x53] != B(0x2A9)) {
                if (field[-0x4F] < 6U ||
                    (abs(H(field,-0x3DE)) >= 6883 && abs(H(field,-0x3DA)) < 2742)) {
                    field[0] = one;
                } else {
                    first = field[-0x53];
                    if (first == B(7) || first == B(6)) field[0] = two;
                }
            }
            count++;
            field += 1000;
            records += 1000;
        } while ((u8)count < 10U);
        return;
    }
    case 1: {
        register u8 *field __asm__("$4");
        u32 one;
        count = 0;
        one = 1;
        field = records+0x3E0;
        do {
            field[0] = 0;
            if (records[0] != 0 && field[-0x53] != B(0x2A9) && field[-0x4F] < 6U) field[0] = one;
            count++;
            field += 1000;
            records += 1000;
        } while ((u8)count < 10U);
        return;
    }
    case 0:
        count = 0;
        do {
            records[0x3E0] = 0;
            count++;
            records += 1000;
        } while ((u8)count < 10U);
        break;
    }
}
