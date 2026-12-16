#include "common.h"

/* Observed register/stack argument views from complete helper bodies.
 * In particular, 171DC takes no arguments, and E694/C8D0 take two/three. */
extern void func_800171C4(u32);
extern void func_800171DC(void);
extern void func_8001D14C(u32, u32, u32, s32, s32, u32, s32, s32, s32, u32);
extern s32 func_8001E5A4(u32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E6B8(s32);
extern void func_800597C8(u32);
extern s32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8005C7A0(u32);
extern void func_8005C8D0(u8 *, u32, u32);
extern u8 D_800EF9C8;
extern u8 D_800FF748[];
#define H(p, o) (*(s16 *)((p) + (o)))
#define U(p, o) (*(u16 *)((p) + (o)))

/* Native resident access view: 1000-byte records, observed byte indexes and
 * scratch addresses. This does not establish the original aggregate types
 * or table bounds. Squared distances retain the target's low 32 bits.
 * Remaining register bindings and empty identities are measured allocation
 * aids; they emit no instructions and have no clobbers. */
void func_8007C264(void)
{
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *record;
    u8 *other;
    u8 *cursor;
    s32 n;
    s32 x;
    s32 z;
    s32 value;
    s32 angle;
    s16 outX;
    u32 index;
    register u32 offset __asm__("$2");
    u32 group;
    u8 phase;
    register u32 mode __asm__("$4");
    register u32 count __asm__("$5");
    s32 random;
    u32 byteAngle;
    u32 tableOffset;

    *(s16 *)0x1F800294 = 0;
    record = base + (u8)((u32)*(u8 *)0x1F8002AD % 24U) * 1000;
    {
        u8 *initialCounter = base + record[0x398] + 0x8ECC;
        (*initialCounter)++;
    }
    if (*(u8 *)0x1F8002AF == 1) {
        func_800171C4(2);
        value = *(s16 *)0x1F8002BE;
        if (value < 0) value = -value;
        if (value < 0x12F4) {
            x = *(s16 *)0x1F8002BC;
            if (record[0x399]) {
                if (-x < -0x23E2) goto change;
                goto sound;
            }
            if (x < -0x23E2) {
change:
                base[0x59D8] = 0;
                D_800EF9C8 = 4;
                func_800171C4(11);
                return;
            }
            goto sound;
        }
sound:
        func_800597C8(0);
        return;
    }
    n = 0;
    cursor = base + 0x3EE;
    do {
        phase = cursor[0x387];
        if (phase != scratch[0x2AD] && phase != scratch[0x2AE]) {
            register s32 firstX __asm__("$2") = H(record,2);
            s32 secondX = H(cursor,-4);
            firstX = firstX - secondX;
            __asm__("" : "=r"(firstX) : "0"(firstX));
            x = firstX;
            z = H(record,6) - H(cursor,0);
            if ((s32)((u32)x * (u32)x + (u32)z * (u32)z) <= 0x23FFFF) {
                phase = func_8001E6B8(0x100);
                H(cursor,-4) = U(record,2) + func_8001E694(phase,0x600);
                H(cursor,0) = U(record,6) + func_8001E5A4(phase,0x600);
            }
        }
        n++;
        cursor += 1000;
    } while (n < 22);
    other = base + (u8)((u32)(scratch[0x2AE] & 255) % 24U) * 1000;
    {
        register u32 heading __asm__("$2") = func_8005B36C(H(record,2),H(record,6),H(other,2),H(other,6)) + 0x50;
        register s32 rounded __asm__("$6");
        register s32 reduced __asm__("$2");
        register s32 scale __asm__("$5");
        u32 callPhase;
        angle = 0x1C0 - (heading & 255);
        record[0x3AA] = heading;
        rounded = angle;
        if (angle < 0) rounded = angle + 255;
        scale = 0x280;
        reduced = rounded >> 8;
        reduced = (u32)reduced * 256U;
        reduced = angle - reduced;
        __asm__("" : "=r"(reduced) : "0"(reduced));
        callPhase = record[0x3AA];
        __asm__("" : : "r"(callPhase));
        reduced = (u32)reduced * 16;
        H(record,0x26) = reduced;
        __asm__("" : : "r"(scale));
        outX = U(record,2) + func_8001E694(callPhase,scale);
    }
    func_8001D14C(0x17, 0x41, 0x35, outX,
        (s16)(U(record, 6) + func_8001E5A4(record[0x3AA], 0x280)),
        (record[0x3AA] + 0x80) & 255, 0x1000, 0x1000, 0x1000, 1);
    index = (u8)((u32)(scratch[0x2AD] & 255) % 24U);
    tableOffset = 0x88A5;
    func_8005C8D0(base + index * 1000,
        *((base + record[0x398] * 22) + tableOffset + record[0x392]), 0x1A);
    random = func_8005C7A0(0x30) + 0x80;
    count = scratch[0x2F0] + 1;
    /* Qualified reads retain the measured load order, not an MMIO claim. */
    byteAngle = *(volatile u8 *)(record + 0x3AA);
    mode = *(volatile u8 *)(scratch + 0x2AF);
    byteAngle += random;
    __asm__("" : : "r"(byteAngle));
    __asm__("" : "=r"(mode) : "0"(mode));
    mode = (u8)mode;
    scratch[0x2E7] = byteAngle;
    scratch[0x2F0] = count;
    if (mode == 2) {
        register u8 *item __asm__("$2") = (u8 *)((u32)(record[0x398]*22) + (u32)base);
        item = item+tableOffset+record[0x392];
        __asm__("" : "=r"(item) : "0"(item));
        *item += 1;
        group = record[0x398];
        offset = 0x8ED0;
    } else {
        register u8 *item __asm__("$2") = (u8 *)((u32)(record[0x398]*22) + (u32)base);
        item = item+tableOffset+record[0x392];
        __asm__("" : "=r"(item) : "0"(item));
        *item += 4;
        group = record[0x398];
        __asm__("" : : "r"(group));
        offset = 0x8ECE;
    }
    {
        u8 *finalCounter;
        finalCounter = base + group + offset;
        *finalCounter += 1;
    }
    func_800171DC();
}
