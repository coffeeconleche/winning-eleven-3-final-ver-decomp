#include "common.h"

/* Consumed native word-ABI views; both helpers still have assembly bodies.
 * These declarations do not claim complete historical source APIs. */
extern void func_8001D14C(u32,u32,u32,u32,s32,u32,u32,u32,u32,u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern s16 D_800C7DF8[];
extern s16 D_800C7DFA[];
/* Partial views of existing guest storage; no new object or extent. */
#define H(p,o) (*(s16 *)((p)+(o)))
#define W(p,o) (*(u32 *)((p)+(o)))

/* The known caller supplies a record and an initialized phase byte. Keep
 * complete mode/selection words and native low-byte tests; no keeper/phase/
 * formation invariant or bounded table extent is imposed. Table accesses use
 * numeric guest addresses, preserving negative and large native offsets.
 * Empty statements and named registers are measured matching aids only. */
void func_80021A68(u8 *record, u8 *state, u32 mode, u32 selection)
{
    u32 choice = selection;
    register u8 *scratch __asm__("$18") = (u8 *)0x1F800000;
    s32 x;
    register s32 z __asm__("$2");
    register s32 byteOffset __asm__("$3");
    u32 groupIndex;
    u32 addressIndex;
    u32 formationAddress;
    s32 formation;
    u32 preservedId;
    register s32 tableX __asm__("$7");
    s32 tableZ;
    register u32 side __asm__("$2");
    u32 identity;
    u8 value;
    s32 angle;
    u32 stateValue;

    __asm__("" : "=r"(scratch) : "0"(scratch));
    if (!(mode & 255)) {
        stateValue = *state;

        switch (stateValue) {
        case 0:
            side = record[0x399];
            identity = record[0x38D];
            x = 66;
            if (side != 0) goto positive;
            __asm__("" : "=r"(side) : "0"(side));
            x = -66;
            if (side != 0) goto positive;
            z = -64;
            goto firstCall;
positive:
            z = 64;
firstCall:
            func_8001D14C(identity,0,0x30,x,z,
                ((record[0x399] * 128) + 32) & 255,
                W(record,0x2C),W(record,0x30),W(record,0x34),1);
            stateValue = record[0x38D];
            record[0x3A4] = record[0x399] * 128;
            scratch[0x2AD] = stateValue;
            scratch[0x2A9] = stateValue;
            scratch[0x2A8] = stateValue;
            record[0x397] = 16;
            value = *state + 1;
            goto increment;
        case 1:
            side = record[0x399];
            identity = record[0x38D];

            if (side == 0) z = 0x25B;
            else z = -0x25B;
            func_8001D14C(identity,0,1,0,z,
                ({
                    /* Expanded after the real fifth outgoing argument store. */
                    __asm__("");
                    (-64 - record[0x399] * 128) & 255;
                }),
                W(record,0x2C),W(record,0x30),W(record,0x34),1);
            scratch[0x2AE] = record[0x38D];
            record[0x397] = 32;
            record[0x3D1] = 1;
            value = *state + 1;
            goto increment;
        default:
            identity = record[0x38D];
            if (identity == 1 || identity == 12) {
                x = 0x3220;
                if (record[0x399] == 0) x = -0x3220;
                func_8001D14C(identity,0,1,x,0,0,W(record,0x2C),W(record,0x30),W(record,0x34),1);
            } else {
                preservedId = identity;

                byteOffset = choice & 255;
                groupIndex = *(volatile u8 *)(record+0x398);
                byteOffset -= 2;
                addressIndex = groupIndex;
                __asm__("" : "=r"(addressIndex) : "0"(addressIndex));
                formationAddress = (u32)(scratch)+addressIndex;
                formation = *(u8 *)(formationAddress+0x2FD);
                byteOffset *= 4;
                byteOffset += formation*40;

                tableX = *(s16 *)((u32)(D_800C7DF8)+(u32)byteOffset);
                if (*(u8 *)(record+0x399) != 0) {
                    register s32 negative __asm__("$2") = -tableX;

                    tableX = (s16)negative;
                }
                __asm__("" : "=r"(choice) : "0"(choice));
                byteOffset = choice & 255;
                groupIndex = *(volatile u8 *)(record+0x398);
                byteOffset -= 2;
                addressIndex = groupIndex;
                __asm__("" : "=r"(addressIndex) : "0"(addressIndex));
                formationAddress = (u32)(scratch)+addressIndex;
                formation = *(u8 *)(formationAddress+0x2FD);
                byteOffset *= 4;
                byteOffset += formation*40;

                tableZ = *(s16 *)((u32)(D_800C7DFA)+(u32)byteOffset);
                if (*(volatile u8 *)(record+0x399) != 0) z = (s16)-tableZ;
                else z = tableZ;
                func_8001D14C(preservedId,0,1,tableX,z,0,W(record,0x2C),W(record,0x30),W(record,0x34),1);
            }
            record[0x397] = 0;
            record[0x3AA] = func_8005B36C(H(record,2),H(record,6),0,0);
            break;
        }
        goto finish;
    }
    identity = record[0x38D];
    if (identity == 1 || identity == 12) {
        x = 0x3220;
        if (record[0x399] == 0) x = -0x3220;
        func_8001D14C(identity,0,1,x,0,0,W(record,0x2C),W(record,0x30),W(record,0x34),1);
    } else {
        preservedId = identity;

        byteOffset = choice & 255;
        groupIndex = *(u8 *)(record+0x398);
        byteOffset -= 2;
        addressIndex = groupIndex;

        formation = *(u8 *)((u32)((u8 *)0x1F800000)+addressIndex+0x2FD);
        byteOffset *= 4;
        byteOffset += formation*40;

        tableX = *(s16 *)((u32)(D_800C7DF8)+(u32)byteOffset);
        if (*(u8 *)(record+0x399) != 0) {
            register s32 negative __asm__("$2") = -tableX;

            tableX = (s16)negative;
        }
        __asm__("" : "=r"(choice) : "0"(choice));
        byteOffset = choice & 255;
        groupIndex = *(volatile u8 *)(record+0x398);
        byteOffset -= 2;
        addressIndex = groupIndex;
        __asm__("" : "=r"(addressIndex) : "0"(addressIndex));
        formationAddress = (u32)(scratch)+addressIndex;
        formation = *(volatile u8 *)(formationAddress+0x2FD);
        byteOffset *= 4;
        byteOffset += formation*40;

        tableZ = *(s16 *)((u32)(D_800C7DFA)+(u32)byteOffset);
        if (*(volatile u8 *)(record+0x399) != 0) z = (s16)-tableZ;
        else z = tableZ;
        func_8001D14C(preservedId,0,1,tableX,z,0,W(record,0x2C),W(record,0x30),W(record,0x34),1);
    }
    side = scratch[0x2E1];
    {
    s32 expected = 5;
    __asm__("" : "=r"(side) : "0"(side));
    if ((side & 255) == expected) {
        H(record,2) = 0x7000;
        H(record,6) = 0;
        record[0x396] = 255;
        return;
    }
    }
    record[0x3AA] = func_8005B36C(H(record,2),H(record,6),0,0);
    record[0x397] = 0;
    value = *state;
    if (value == 0) {
        value++;
increment:
        *state = value;
    }
finish:
    W(record,0x3A0) = 0;
    angle = 0x1C0 - record[0x3AA];
    H(record,0x26) = (angle % 256) * 16;
    record[0x396] = 0x2B;
    record[0x3E2] = 0;
    record[0x3E3] = 0;
}
