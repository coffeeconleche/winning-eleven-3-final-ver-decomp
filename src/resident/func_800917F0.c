#include "common.h"

extern u8 D_8010C32F[];
/* Existing scratch RAM halfword; no storage or hardware volatility added. */
extern s16 scratch31C __asm__("0x1F80031C");
/* Measured MIPSel low-four-bit guest-byte access view, not an original SDK
 * structure. The size assertion and native LBU/ANDI15 validate this view. */
struct NibbleByte { unsigned char low:4; };
typedef char NibbleByte_size_must_be_one[(sizeof(struct NibbleByte) == 1) ? 1 : -1];
extern void func_8006EC5C(u8 *);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern u32 func_800B1128(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern s32 func_80094EEC(u8 *, u32);
extern s32 func_8001E6B8(s32);
extern void func_80095E8C(u8 *);
extern void func_800954E8(u8 *);
extern s32 func_80095F40(void);
extern s32 func_8009462C(u8 *, u32, u32, s32, s32);

#define B(o) record[o]
#define H(o) (*(u16 *)(record + (o)))
#define S(o) (*(s16 *)(record + (o)))
#define W(o) (*(u32 *)(record + (o)))
#define I(o) (*(s32 *)(record + (o)))
#define SH(o) (*(s16 *)(0x1F800000U + (o)))
#define UH(o) (*(u16 *)(scratch + (o)))
#define BALL (*(u8 **)(scratch + 0x2F4))

/* Partial guest-memory access views only; complete layouts/API are unknown.
 * Signed16 coordinate differences fit s32. Squares and velocity scaling keep
 * the native low word before signed division; random results remain signed.
 * The caller ignores return residue. The two empty assembly statements emit
 * no instructions: one preserves the measured CFG edge, the other consumes
 * the actual initialized flag before loading the byte used in both branches.
 * The adjustment binding retains measured allocation of that consumed value. */
void func_800917F0(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 heading, raw, difference, speed, cap, phase;
    u32 amount, count, lift;
    s32 dx, dz, angle, fifth;

    switch (B(0x397)) {
    case 0:
        if (SH(0x31C) < 19 - (s32)((B(0x3B9) / 10U) & 255)) {
            if (B(0x3D0) != 0) {
                func_8006EC5C(record);
                if (scratch31C != 1) return;
                heading = func_8005B36C(S(2), S(6), S(0x3C2), S(0x3C6));
                raw = BALL[0x3A4];
                difference = (heading - raw) & 255;
                if (difference >= 129) {
                    if ((s32)((raw - heading) & 255) < 64) {
                        __asm__("");
                        goto initialize;
                    }
                } else {
                    if ((s32)difference < 64) goto initialize;
                }
                B(0x396) = 0x96;
                B(0x397) = 0;
                return;
            }
        }
initialize:
        func_8005C2AC(record, 0x6B, 9, B(0x3AB), B(0x3AC));
        dx = S(0x3C2) - (s16)UH(0xF0);
        dz = S(0x3C6) - (s16)UH(0xF4);
        speed = func_800B1128((u32)((long long)dx * dx) +
                             (u32)((long long)dz * dz)) / 10U;
        if (W(0x3A0) >= 48) {
            cap = 44 + ((s32)((struct NibbleByte *)(D_8010C32F + B(0x392) * 12))[B(0x398) * 264].low >> 1);
        } else {
            cap = 38 + ((s32)((struct NibbleByte *)(D_8010C32F + B(0x392) * 12))[B(0x398) * 264].low >> 1);
        }
        if (cap < speed) speed = cap;
        heading = func_8005B36C((s16)UH(0xF0), (s16)UH(0xF4), S(0x3C2), S(0x3C6));
        phase = heading & 255;
        B(0x3A4) = heading;
        I(8) = func_8001E694(phase, speed);
        I(12) = (S(0x3C4) - (s16)UH(0xF2)) / 5;
        I(16) = func_8001E5A4(phase, speed);
        func_8005BA30(record, 0x6B, 0);
        B(0x3AA) = func_8005B7CC(B(0x3AB), B(0x3AA), 64);
        angle = 0x1C0 - B(0x3AA);
        H(0x26) = (angle % 256) * 16;
        H(4) = 0;
        H(2) += W(8);
        H(6) += W(16);
        B(0x397)++;
        break;
    case 1:
        func_8005BD1C(record);
        switch (B(0x390)) {
        case 5: case 6: case 7: case 8:
            H(4) += W(12);
        case 1: case 2: case 3: case 4:
            H(2) += W(8);
            H(6) += W(16);
            B(0x3AA) = func_8005B7CC(B(0x3AB), B(0x3AA), 12);
            angle = 0x1C0 - B(0x3AA);
            H(0x26) = (angle % 256) * 16;
            break;
        case 9:
            H(2) += W(8);
            H(4) += W(12);
            H(6) += W(16);
            if (func_80094EEC(record, 80)) {
                amount = func_8001E6B8(((B(0x3B9) / 10U) & 255) + 4);
                UH(0x31C) += amount;
                func_80095E8C(record);
            }
            break;
        case 10: case 11: case 12:
            if (func_80094EEC(record, 80)) {
                amount = func_8001E6B8(((B(0x3B9) / 10U) & 255) + 4);
                UH(0x31C) += amount;
                func_80095E8C(record);
            }
            H(2) += W(8);
            H(4) -= W(12);
            H(6) += W(16);
            I(8) = (s32)(W(8) * 94U) / 100;
            I(16) = (s32)(W(16) * 94U) / 100;
            break;
        case 13:
            I(8) = (s32)(W(8) * 7U) / 10;
            I(16) = (s32)(W(16) * 7U) / 10;
        default:
            H(4) = 0;
            H(2) += W(8);
            I(8) = (s32)(W(8) * 88U) / 100;
            H(6) += W(16);
            I(16) = (s32)(W(16) * 88U) / 100;
            if (B(0x390) == 22 && B(0x38D) == scratch[0x2A8]) {
                B(0x396) = 0x84;
                B(0x397) = 0;
            } else if (B(0x390) == 27) {
                B(0x396) = 0x83;
                B(0x397) = 0;
            }
            break;
        }
        break;
    }
    func_800954E8(record);
    {
        register u32 adjustment __asm__("$4") = (u32)func_8001E6B8(36) + 32U;
        u32 byte;
        u32 flag = B(0x3AC);
        __asm__("" : : "r"(flag));
        byte = B(0x3AB);
        heading = byte + adjustment;
        if (flag == 0) heading = byte - adjustment;
    }
    count = 10;
    if (B(0x390) != 9) count = 12;
    lift = (u32)func_8001E6B8(16) + 8U;
    fifth = func_80095F40();
    func_8009462C(record, count, heading & 255, (s32)lift, fifth);
}
