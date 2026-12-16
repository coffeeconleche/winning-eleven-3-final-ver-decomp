#include "common.h"

extern u8 D_8010C32F[];

/* Measured MIPSel low-nibble guest-byte view, not an original SDK structure.
 * sizeof1 and emitted LBU/ANDI15 establish this compiler's low-four-bit view. */
struct NibbleByte { unsigned char low:4; unsigned char high:4; };
typedef char NibbleByte_size_must_be_one[(sizeof(struct NibbleByte) == 1) ? 1 : -1];

extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern u32 func_800B1128(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern void func_80094474(s32 *, s32, s32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern s32 func_80094EEC(u8 *, u32);
extern s32 func_8005C7A0(u32);
extern s32 func_8001E6B8(s32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_80095090(u8 *);
/* Both observed callers supply the actor, although the known callee ignores
 * a0. This is a caller compatibility view, not a recovered historical header. */
extern void func_80057A94(u8 *);
extern void func_8004B278(void);
extern void func_80049A94(u8 *, u32, u32, s32, s32);
extern s32 func_8009462C(u8 *, u32, u32, s32, s32);
extern void func_800954E8(u8 *);

#define B(o) record[o]
#define H(o) (*(u16 *)(record + (o)))
#define S(o) (*(s16 *)(record + (o)))
#define W(o) (*(u32 *)(record + (o)))
#define I(o) (*(s32 *)(record + (o)))
#define BALL (*(u8 **)(scratch + 0x2F4))
#define SH(o) (*(s16 *)(0x1F800000U + (o)))
#define UH(o) (*(u16 *)(scratch + (o)))

/* Partial guest views. Products and sums explicitly retain the native low
 * word; no reduced coordinate or nonnegative random-result domain is assumed.
 * Register names, empty value constraints and the empty scheduling fence retain
 * measured code generation only. Constrained values are initialized/consumed. */
void func_80092C0C(u8 *input)
{
    register u8 *record __asm__("$17") = input;
    u8 *scratch = (u8 *)0x1F800000;
    u32 speed, phase;
    register u32 targetPhase __asm__("$6");
    s32 dx, dz;
    u32 distance, cap;
    register u32 turned __asm__("$2");
    s32 angle;
    u32 aim;
    register u32 lift __asm__("$16");
    s32 jitter, movement;
    u32 jitterBits;
    u8 *ball;
    register u8 *target __asm__("$4");
    register u32 count __asm__("$5");
    s32 zero;

    __asm__("" : "=r"(record) : "0"(record));
    switch (B(0x397)) {
    case 0:
        B(0x3AB) = func_8005B7CC((B(0x399) << 7) & 0x80,
            (BALL[0x3A4] + 0x80) & 0xFF, 0x18);
        B(0x3AC) = 0;
        func_8005C2AC(record, 0x6A, 9, B(0x3AB), 0);
        dx = S(0x3C2) - SH(0xF0);
        dz = S(0x3C6) - SH(0xF4);
        distance = (u32)((long long)dx * dx) + (u32)((long long)dz * dz);
        speed = func_800B1128(distance) / 10U;
        cap = ((s32)((struct NibbleByte *)(D_8010C32F + B(0x392) * 12))[B(0x398) * 264].low >> 1) + 56;
        if (cap < speed) speed = cap;
        phase = (u8)func_8005B36C(SH(0xF0), SH(0xF4), S(0x3C2), S(0x3C6));
        I(8) = func_8001E694(phase, speed);
        I(12) = (S(0x3C4) - SH(0xF2)) / 5;
        func_80094474(&I(12), 255,
            (s16)(0xFFF6 - ((D_8010C32F + B(0x392) * 12)[B(0x398) * 264] & 15)));
        I(16) = func_8001E5A4(phase, speed);
        func_8005BA30(record, 0x6A, 0);
        H(2) += W(8);
        H(6) += W(16);
        B(0x397)++;
        break;
    case 1:
        func_8005BD1C(record);
        switch (B(0x390)) {
        case 5: case 6: case 7: case 8: case 10:
            H(4) += W(12);
        case 1: case 2: case 3: case 4:
            turned = func_8005B7CC(B(0x3AB), B(0x3AA), 12);
            angle = 0x1C0 - (u8)turned;
            B(0x3AA) = turned;
            H(0x26) = (angle % 256) * 16;
            H(2) += W(8);
            H(6) += W(16);
            break;
        case 9:
            turned = func_8005B7CC(B(0x3AB), B(0x3AA), 12);
            angle = 0x1C0 - (u8)turned;
            B(0x3AA) = turned;
            H(0x26) = (angle % 256) * 16;
            H(2) += W(8);
            H(4) += W(12);
            H(6) += W(16);
            if (func_80094EEC(record, 256)) {
                aim = func_8005B7CC((B(0x399) << 7) & 128, B(0x3AA), 32);
                aim += (u32)func_8005C7A0(16);
                lift = (u32)func_8001E6B8(16) + 128U;
                jitter = func_8001E6B8(4);
                func_8004B0F0(record, (u8)aim, lift, (u32)jitter + 16U);
                func_80095090(record);
                func_80057A94(record);
                func_8004B278();
                func_80049A94(record, 1, 1, (s16)UH(0x2B4), (s16)UH(0x2B6));
            }
            break;
        case 11: case 12: case 13: case 14: case 15: case 16:
            H(2) += W(8);
            H(4) -= W(12);
            H(6) += W(16);
            break;
        case 17:
            H(4) = 0;
            break;
        case 23:
            B(0x396) = 0x82;
            B(0x397) = 0;
            break;
        }
        break;
    }
    jitter = func_8005C7A0(4);
    ball = BALL;
    {
        register s32 rawMovement __asm__("$8") = *(s32 *)(ball + 12);
        movement = rawMovement / 736;
        target = record;
        count = 12;
        zero = 0;
        __asm__("" : : "r"(zero));
        /* Unsigned left shift avoids signed-shift overflow; the measured
         * MIPS signed right shift sign-extends the original low16 bits. */
        jitterBits = (u32)jitter << 16;
        targetPhase = ball[0x3A4];
        jitter = (s32)jitterBits >> 16;
        targetPhase = (targetPhase + 128) & 255;
        __asm__("");
        if (movement < 0) movement = -movement;
        func_8009462C(target, count, targetPhase, zero, jitter - movement);
    }
    func_800954E8(record);
}
