#include "common.h"

extern u8 D_800FF748[], D_8010C1D8[], D_8010865D;
extern s16 D_8010A378, D_8010A37A;
extern s16 D_8010A37C, D_8010A37E, D_8010A380;
extern s16 D_8010A384, D_8010A386, D_8010A388;
extern s16 D_8010A370, D_8010A372, D_8010A374, D_8010A376;
extern s32 D_8010A36C;
extern void func_800ADD94(u8 *);
extern void func_800ADCE0(u8 *, s32);
extern void func_800ADCB8(u8 *, u32);
extern s32 func_800ADAD8(s32, s32, s32, s32);

/* The negative branch below implements floor division by eight without
 * overflowing at INT_MIN. The PsyQ target uses its arithmetic signed shift;
 * the alternate expression defines the same result in ordinary C. Inputs to
 * these macros are local scalar values, with no side effects. */
#if defined(__mips__)
#define FLOOR8(v) ((v) >> 3)
#else
#define FLOOR8(v) ((v) < 0 ? -1 - (-((v) + 1) / 8) : (v) / 8)
#endif

/* Ordered halfword views preserve the observed overlapping stores and reads.
 * They do not identify a hardware register or a complete object layout. */
#define H(p, o) (*(volatile u16 *)((p) + (o)))
/* The nested switches correspond to separate original tables. The empty
 * compiler constraints retain their case boundaries and scheduling; they
 * emit no instruction or memory access. Integer operands on those empty
 * constraints are compile-time case tags, not game inputs. */

/* Register bindings and the two empty pointer identities retain the native
 * allocation and address order. All identity operands are initialized and
 * their reference behavior is to return the input unchanged. The byte and
 * halfword views describe only accesses established by the instructions.
 *
 * Partial native views: the scratch pointer and the selector are reread on
 * every packet after the helpers; the complete packet and global layouts are
 * not established. The loop counters originate at zero and stop at their measured bounds. Narrow stores retain the native low byte/halfword. */
void func_8018B020(void)
{
    register s32 i __asm__("$20");
    s32 x;
    s32 y;
    register s32 left __asm__("$6");
    s32 top;
    register s32 rem __asm__("$5");
    s32 quotient;
    s32 adjusted;
    register s32 adjusted0 __asm__("$3");
    s32 scaled4;
    s32 h26;
    s32 h45;
    s32 h56;
    s32 h60;
    u16 a;
    register u16 b __asm__("$3");
    u8 *p;
    D_8010A378 = -0x2100;
    D_8010A37A = -0x2900;
    D_8010A378 = -0x2180;
    D_8010A37A = -0x2880;
    D_8010A384 = -0x400; D_8010A37C = -0x400;
    D_8010A36C = 0;
    D_8010A370 = 0; D_8010A372 = 0; D_8010A376 = 0; D_8010A374 = 0;
    D_8010A386 = 0x400; D_8010A37E = 0x400;
    D_8010A388 = 0; D_8010A380 = 0;
    {
        s32 side = 0;
        s32 sideoff = 0;
        u8 *halfptr = D_800FF748;
        do {
            register s32 bank __asm__("$18") = 0;
            {
                register u8 *scratchbase __asm__("$13") = D_8010C1D8;
                u8 *ctrl;
                register u8 *base __asm__("$3");
                __asm__ volatile("" : "=r"(scratchbase) : "0"(scratchbase));
                ctrl = scratchbase + side;
                scratchbase = D_800FF748;
                __asm__ volatile("" : "=r"(scratchbase) : "0"(scratchbase));
                base = scratchbase + side;

                *(u8 *)(ctrl + 13) = 0;
                *(u8 *)(base + 0xAC20) = 1;
                *(u16 *)(halfptr + 0xAC44) = 0x1000;
            }
            do {
                register s32 n __asm__("$17") = 0;
                register s32 savedoff __asm__("$23") = sideoff;
                s32 bank64 = bank * 64;
                register s32 packetoff __asm__("$19") = 0;
                do {
                    register u8 *cursor __asm__("$4") = *(u8 **)0x1F800190;
                    register s32 selector __asm__("$3") = D_8010865D;
                    s32 packetbase;
                    register u8 *packet __asm__("$16");
                    register s32 xx __asm__("$3");
                    register s32 yy __asm__("$2");
                    s32 w;
                    register s32 h __asm__("$7");
                    s32 q;

                    cursor += savedoff;
                    selector = bank ^ selector;
                    packetbase = selector * 0x820 + 0x13B0;

                    cursor += packetbase;
                    packet = cursor + packetoff;
                    func_800ADD94(packet);
                    func_800ADCE0(packet, 0);
                    func_800ADCB8(packet, 0);
                    *(u16 *)(packet + 0x1A) = func_800ADAD8(0, 0, 0x1C0, 0);
                    xx = n; if (n < 0) xx = n + 7;

                    q = FLOOR8(xx);

                    xx = n - q * 8;

                    w = 8; if (xx == 7) { __asm__ volatile("" : "=r"(xx) : "0"(xx)); w = 7; }
                    h = (q == 4) ? 7 : 8;

                    packetoff += 0x34;
                    n++;
                    xx = xx * 8 + bank64;
                    yy = q * 8 - 80;
                    w += xx;
                    ((u8 *)packet)[0xD] = yy; ((u8 *)packet)[0x19] = yy;
                    yy = h + yy;
                    ((u8 *)packet)[0x25] = yy; ((u8 *)packet)[0x31] = yy;
                    ((u8 *)packet)[0xC] = xx; ((u8 *)packet)[0x18] = w;
                    ((u8 *)packet)[0x24] = xx; packet[0x30] = w;
                } while (n < 40);
                bank++;
            } while (bank < 2);
            sideoff += 0x3AC0;
            side++;
            halfptr += 2;
        } while (side < 2);
    }
    i = 0;
    h26 = 26; h45 = 45; h56 = 56; h60 = 60;

    p = D_800FF748;
    for (; i < 40; i++, p += 32) {
        adjusted0 = i; if (i < 0) adjusted0 = i + 7;
        quotient = FLOOR8(adjusted0);
        rem = quotient * 8;

        rem = i - rem; scaled4 = rem * 4;
        x = (scaled4 + rem) * 30; left = x - 600;

        y = quotient * 150; top = y - 375; x -= 450; y -= 225;

        H(p, 0x83A4) = left; H(p, 0x83A6) = top; H(p, 0x83A8) = 0;
        H(p, 0x83AC) = x; H(p, 0x83AE) = top; H(p, 0x83B0) = 0;
        H(p, 0x83B4) = left; H(p, 0x83B6) = y; H(p, 0x83B8) = 0;
        H(p, 0x83BC) = x; H(p, 0x83BE) = y; H(p, 0x83C0) = 0;
        switch (rem) {
        case 0: H(p, 0x83A8) = 0; H(p, 0x83B0) = h26; H(p, 0x83B8) = 0; H(p, 0x83C0) = h26; break;
        case 1: H(p, 0x83A8) = h26; H(p, 0x83B0) = h45; H(p, 0x83B8) = h26; H(p, 0x83C0) = h45; break;
        case 2: H(p, 0x83A8) = h45; H(p, 0x83B0) = h56; H(p, 0x83B8) = h45; H(p, 0x83C0) = h56; break;
        case 3: H(p, 0x83A8) = h56; H(p, 0x83B0) = h60; H(p, 0x83B8) = h56; H(p, 0x83C0) = h60; break;
        case 4: H(p, 0x83A8) = h60; H(p, 0x83B0) = h56; H(p, 0x83B8) = h60; H(p, 0x83C0) = h56; break;
        case 5: H(p, 0x83A8) = h56; H(p, 0x83B0) = h45; H(p, 0x83B8) = h56; H(p, 0x83C0) = h45; break;
        case 6: H(p, 0x83A8) = h45; H(p, 0x83B0) = h26; H(p, 0x83B8) = h45; H(p, 0x83C0) = h26; break;
        case 7: H(p, 0x83A8) = h26; H(p, 0x83B0) = 0; H(p, 0x83B8) = h26; H(p, 0x83C0) = 0; break;
        }

        adjusted = i; if (i < 0) adjusted = i + 7;
        switch (i - ((FLOOR8(adjusted)) * 8)) {
        case 0:
        case 7:
            adjusted = i;
            if (i < 0) adjusted = i + 7;
            quotient = FLOOR8(adjusted);
            switch (quotient) {
            case 0:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a;
                a = H(p, 0x83B8);
                goto tail_19;
            case 1:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a + 19;
                a = H(p, 0x83B8);
                H(p, 0x83B0) = b + 19;
                b = H(p, 0x83C0);
                a += 28;
                b += 28;
                goto tail_store;
            case 2:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a + 28;
                a = H(p, 0x83B8);
                H(p, 0x83B0) = b + 28;
                b = H(p, 0x83C0);
                a += 28;
                __asm__ volatile("");
                b += 28;
                goto tail_store;
            case 3:
                goto tail_case3;
            case 4:
                goto tail_case4;
            }
            break;
        case 1:
        case 6:
            adjusted = i;
            if (i < 0) adjusted = i + 7;
            quotient = FLOOR8(adjusted);
            switch (quotient) {
            case 0:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a;
                a = H(p, 0x83B8);
                __asm__ volatile("");
                goto tail_19;
            case 1:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a + 19;
                a = H(p, 0x83B8);
                H(p, 0x83B0) = b + 19;
                b = H(p, 0x83C0);
                a += 28;
                __asm__ volatile("" : : "r"(i));
                b += 28;
                goto tail_store;
            case 2:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a + 28;
                a = H(p, 0x83B8);
                H(p, 0x83B0) = b + 28;
                b = H(p, 0x83C0);
                a += 28;
                __asm__ volatile("" : : "i"((1)*2+1));
                b += 28;
                goto tail_store;
            case 3:
                goto tail_case3;
            case 4:
                goto tail_case4;
            }
            break;
        case 2:
        case 5:
            adjusted = i;
            if (i < 0) adjusted = i + 7;
            quotient = FLOOR8(adjusted);
            switch (quotient) {
            case 0:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a;
                a = H(p, 0x83B8);
                __asm__ volatile("" : : "r"(i));
                goto tail_19;
            case 1:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a + 19;
                a = H(p, 0x83B8);
                H(p, 0x83B0) = b + 19;
                b = H(p, 0x83C0);
                a += 28;
                __asm__ volatile("" : : "r"(i));
                b += 28;
                goto tail_store;
            case 2:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a + 28;
                a = H(p, 0x83B8);
                H(p, 0x83B0) = b + 28;
                b = H(p, 0x83C0);
                a += 28;
                __asm__ volatile("" : : "i"((2)*2+1));
                b += 28;
                goto tail_store;
            case 3:
                goto tail_case3;
            case 4:
                goto tail_case4;
            }
            break;
        case 3:
        case 4:
            adjusted = i;
            if (i < 0) adjusted = i + 7;
            quotient = FLOOR8(adjusted);
            switch (quotient) {
            case 0:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a;
                a = H(p, 0x83B8);
                __asm__ volatile("" : : "r"(i));
                goto tail_19;
            case 1:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a + 19;
                a = H(p, 0x83B8);
                H(p, 0x83B0) = b + 19;
                b = H(p, 0x83C0);
                a += 28;
                __asm__ volatile("" : : "r"(i));
                b += 28;
                goto tail_store;
            case 2:
                a = H(p, 0x83A8);
                b = H(p, 0x83B0);
                H(p, 0x83A8) = a + 28;
                a = H(p, 0x83B8);
                H(p, 0x83B0) = b + 28;
                b = H(p, 0x83C0);
                a += 28;
                __asm__ volatile("" : : "i"((3)*2+1));
                b += 28;
                goto tail_store;
            case 3:
                goto tail_case3;
            case 4:
                goto tail_case4;
            }
            break;
        }
        goto next;
tail_case3:
        a = H(p, 0x83A8); b = H(p, 0x83B0); H(p, 0x83A8) = a + 28; a = H(p, 0x83B8);
        __asm__ volatile(""); b += 28;
tail_19:
        H(p, 0x83B0) = b; b = H(p, 0x83C0); a += 19; b += 19;
tail_store:
        H(p, 0x83B8) = a; H(p, 0x83C0) = b;
        goto next;
tail_case4:
        {
            u16 aa=H(p, 0x83A8);
            u16 cc=H(p, 0x83B8);
            u16 dd=H(p, 0x83C0);

            H(p, 0x83A8) = aa+19;
            {
                u16 bb=H(p, 0x83B0);
                H(p, 0x83B8) = cc; H(p, 0x83C0) = dd;

                H(p, 0x83B0) = bb+19;
            }
        }
next:;
    }
}
