#include "common.h"
extern s32 func_8001E6B8(s32);
extern void func_8005E634(u32);
extern s32 func_80067A88(u8 *);
extern s32 func_80067E7C(u8 *);
extern u8 D_800E6CB2;
extern u8 D_8010C1D8[];
extern u8 D_8010C328[];
extern u8 D_8010C32C[];

/* Partial existing-storage views only; full layouts and selector domains are
 * unknown. Signed halfwords promote to 32 bits before negation/absolute value,
 * including -32768. Random signed remainders retain negative default paths.
 * The dispatching caller forwards its real record argument and ignores v0. */
void func_8005EB48(u8 *input) {
    u8 *record = input;
    u8 *state = D_8010C1D8;
    u8 *scratch = (u8 *)0x1F800000;
    s32 argument;
    s32 x;
    s32 x2;
    s32 z;
    s32 z2;
    s32 z3;
    s32 random;
    s32 random2;
    s32 random3;
    s32 random4;
    u32 choice;
    u32 choice2;
    u8 selector;
    u8 side;
    u32 offset;
    u32 offset2;


    if (record[0x39A] == 2 || scratch[0x298] == 3) {
        selector = 2;
    } else {
        selector = scratch[0x328];
    }
    D_800E6CB2 = selector;
    /* Keep the observed publish-before-dispatch capture. This real initialized
     * pointer identity emits no instructions, accesses or clobbers. */
    __asm__("" : "=r"(state) : "0"(state));

    switch (state[0x2D]) {
    case 1:
        choice = func_8001E6B8(6);
        switch (choice) {
        case 0: state[0x14]=1; state[0x15]=2; break;
        case 1:
        case 2:
        case 3: state[0x14]=1; state[0x15]=6; break;
        case 4:
        case 5: state[0x14]=1; state[0x15]=0; break;
        }
        break;
    case 2:
        choice2 = func_8001E6B8(6);
        switch (choice2) {
        case 0:
        case 1:
        case 4: state[0x14]=1; state[0x15]=2; break;
        case 2:
        case 3: state[0x14]=1; state[0x15]=6; break;
        case 5: state[0x14]=1; state[0x15]=0; break;
        }
        break;
    case 4:
        random = func_8001E6B8(6);
        switch (random) {
        case 0: case 1: case 2: case 3: state[0x14]=1; state[0x15]=6; break;
        case 4: case 5: state[0x14]=1; state[0x15]=0; break;
        }
        break;
    case 5:
        random2 = func_8001E6B8(6);
        switch (random2) {
        case 0: case 1: state[0x14]=1; state[0x15]=6; break;
        case 2: case 3: case 4: case 5: state[0x14]=1; state[0x15]=0; break;
        }
        break;
    case 3:
        random3 = func_8001E6B8(6);
        switch (random3) {
        case 0: case 1: case 2:
                state[0x14] = 1;
                state[0x15] = 6;
                break;
        case 3: case 4: case 5:
                state[0x14] = 1;
                state[0x15] = 2;
        }
        break;
    case 6:
        random4 = func_8001E6B8(6);
        switch (random4) {
        case 0: case 1: case 2: case 3:
                state[0x14] = 1;
                state[0x15] = 6;
                break;
        case 4: case 5:
                state[0x14] = 1;
                state[0x15] = 2;
        }
        if (func_80067A88(record) < 4) {
            state[0x14] = 1;
            state[0x15] = 0;
        }
        break;
    }
    argument = 2;
    if (record[0x399] != 0) argument = 3;
    func_8005E634(argument);
    if (*(s16 *)(record+6) < 0) func_8005E634(0);
    else func_8005E634(1);
    z = *(s16 *)(record+6);
    if (z < 0) z = -z;
    if (z < 0x8B6) {
        x = *(s16 *)(record+2);
        if (record[0x399] != 0) {
            if (-x >= 0x18E3) goto probabilityCheck;
            goto randomCheck;
        } else if (x < 0x18E3) goto randomCheck;
probabilityCheck:
        offset = record[0x392]*12 + record[0x398]*264;
        if (func_8001E6B8(100-(*(u32 *)(D_8010C328+offset)&15)*5) == 0) goto stateFour;
        offset2 = record[0x392]*12 + record[0x398]*264;
        if (func_8001E6B8(100-(*(u32 *)(D_8010C32C+offset2)&15)*5) == 0) goto stateFour;
    }
randomCheck:
    if (func_8001E6B8(10) == 0) {
        z2 = *(s16 *)(record+6);
        if (z2 < 0) z2 = -z2;
        if (z2 < 0x9B6) {
            x2 = *(s16 *)(record+2);
            if (record[0x399] != 0) {
                if (-x2 >= 0x22E3) goto stateFour;
                goto lastCheck;
            } else if (x2 < 0x22E3) goto lastCheck;
stateFour:
            state[0x14] = 4;
            state[0x15] = 0;
            return;
        }
    }
lastCheck:
    side = record[0x399];
    if ((side == 0 && *(s16 *)(*(u8 **)(scratch+0x2F4)+2) >= 0x1781) || (side == 1 && *(s16 *)(*(u8 **)(scratch+0x2F4)+2) < -0x1780)) {
        z3 = *(s16 *)(record+6);
        if (z3 < 0) z3 = -z3;
        if (z3 >= 0x12F5 && func_80067E7C(record) != 0) {
            *(u16 *)(record+0x3C2) = 0;
            *(u16 *)(record+0x3D6) = *(u16 *)(record[0x398]*2+(u32)scratch+0x1A);
        }
    }
}
