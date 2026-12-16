#include "common.h"

/* Partial guest access views. Persistent scratch buffers are not automatic
 * initialized outputs: 51A84 conditionally updates only their first six words.
 * Interpolation products and sums wrap low32 before signed division. */
extern u8 D_800FF748[];
extern u32 D_800E6D74, D_800E6D78;
extern u32 D_800E6D7C, D_800E6D80, D_800E6D84;
extern void func_80051A84(void *);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
typedef struct { u32 word[8]; } GuestWords8;
extern GuestWords8 D_800E6D70;
#define B(o) (*(u8 *)(scratch + (o)))
#define UH(o) (*(u16 *)(scratch + (o)))
#define H(o) ((s16)*(volatile u16 *)(scratch + (o)))
#define W(o) (*(u32 *)(scratch + (o)))
#define REF (*(u8 **)(scratch + 0x2F4))
#define SH(p,o) (*(s16 *)((p) + (o)))
#define COPY32(d,s) (*(GuestWords8 *)(d) = *(GuestWords8 *)(s))
#define BLEND(a,b,x,y,n) ((s32)((u32)(a) * (u32)(x) + (u32)(b) * (u32)(y)) / (n))

/* The input is a complete ABI word: callers pass modes 1/2 or an actor
 * address. Only the two positive modes take the early path. Register views
 * retain the measured live values; no local scratch packet is allocated. */
void func_80096094(s32 input)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *actor;
    {
    s32 mode = input;
    u32 index = B(0x2AD);
    register u8 *base __asm__("$5") = D_800FF748;
    actor = base + (u8)(index % 24U) * 1000U;
    if (mode < 3 && ({ mode > 0; })) {
        u32 state = B(0x309);
        s32 value;
        u8 *reference;
        if (state == 255U) return;
        if (state == 2U) {
            B(0x2F2) = 3;
            func_80051A84(scratch + 0x1F0);
            COPY32(scratch + 0x210, scratch + 0x1F0);
            B(0x309) = 255;
            return;
        }
        value = func_8001E694(REF[0x3A4], 0x800);
        {
            u8 *nearReference = REF;
            s32 nearCoordinate = SH(nearReference,2);
            W(0x200) = (u32)-0x200;
            nearCoordinate = (s32)((u32)nearCoordinate + (u32)value);
            W(0x1FC) = nearCoordinate;
            value = func_8001E5A4(nearReference[0x3A4],0x800);
        }
        reference = REF;
        W(0x204) = (u32)SH(reference,6) + (u32)value;
        value = func_8001E694(reference[0x3A4],0x1800);
        {
            u8 *nearReference = REF;
            s32 nearCoordinate = SH(nearReference,2);
            W(0x1F4) = (u32)-0x480;
            nearCoordinate = (s32)((u32)nearCoordinate - (u32)value);
            W(0x1F0) = nearCoordinate;
            value = func_8001E5A4(nearReference[0x3A4],0x1800);
        }
        W(0x1F8) = (u32)SH(REF,6) - (u32)value;
        return;
    }
    }
    switch (B(0x2F0)) {
    case 0:
        UH(0x2E8) = 0;
        if (B(0x309) == 0) {
            s32 value;
            s32 coordinate;
            B(0x2F2) = 3;
            func_80051A84(scratch + 0x210);
            coordinate = SH(actor,2);
            W(0x200) = (u32)-0x1C0;
            W(0x1FC) = coordinate;
            W(0x204) = SH(actor,6);
            value = func_8001E694(B(0x2E7),0xC00);
            {
                s32 backCoordinate = SH(actor,2);
                W(0x1F4) = (u32)-0x400;
                backCoordinate = (s32)((u32)backCoordinate - (u32)value);
                W(0x1F0) = backCoordinate;
                value = func_8001E5A4(B(0x2E7),0xC00);
            }
            W(0x1F8) = (u32)SH(actor,6) - (u32)value;
            COPY32(&D_800E6D70, scratch + 0x1F0);
            B(0x2F0) = B(0x2F0) + 1;
            return;
        }
        B(0x2F0) = 3;
        return;
    case 1: {
        u16 timer = UH(0x2E8) + 1;
        UH(0x2E8) = timer;
        if ((s16)timer >= 5) {
            UH(0x2E8) = 0;
            B(0x2F0) = B(0x2F0) + 1;
        }
        return;
    }
    case 2: {
        register s32 span __asm__("$2") = 24;
        s32 timer = H(0x2E8);
        u32 origin = D_800E6D70.word[0];
        register s32 weight __asm__("$10");
        s32 q0,q1,q2,q3,q4,q5;
        u16 next;
        weight = span - timer;
        q0 = BLEND(origin,W(0x210),weight,timer,24);
        q1 = BLEND(D_800E6D74,W(0x214),weight,H(0x2E8),24);
        q2 = BLEND(D_800E6D78,W(0x218),weight,H(0x2E8),24);
        q3 = BLEND(D_800E6D7C,W(0x21C),weight,H(0x2E8),24);
        q4 = BLEND(D_800E6D80,W(0x220),weight,H(0x2E8),24);
        q5 = BLEND(D_800E6D84,W(0x224),weight,H(0x2E8),24);
        next = UH(0x2E8) + 1;
        UH(0x2E8) = next;
        W(0x1F0) = q0;
        W(0x1F4) = q1;
        W(0x1F8) = q2;
        W(0x1FC) = q3;
        W(0x200) = q4;
        W(0x204) = q5;
        if ((s16)next >= 24) {
            B(0x309) = 1;
            COPY32(scratch + 0x210,scratch + 0x1F0);
            B(0x2F0) = 255;
        }
        return;
    }
    case 3: {
        s32 timer,q0,q1,q2,q3,q4,q5;
        register s32 duration __asm__("$2");
        register s32 weight __asm__("$10");
        B(0x2F2) = 3;
        func_80051A84(scratch + 0x1F0);
        {
            register u32 rawTimer __asm__("$2") = *(volatile u16 *)(scratch + 0x2E8);
            rawTimer *= 65536U;
            timer = (s32)rawTimer >> 16;
        }
        duration = 10;
        weight = duration - timer;
        if (timer >= 10) {
            B(0x2F0) = 255;
            return;
        }
        q0 = BLEND(W(0x210),W(0x1F0),weight,timer,10);
        /* This first reload may move within the expression. Later timer
         * reloads retain their native access boundaries, including increment. */
        q1 = BLEND(W(0x214),W(0x1F4),weight,((s16)UH(0x2E8)),10);
        q2 = BLEND(W(0x218),W(0x1F8),weight,H(0x2E8),10);
        q3 = BLEND(W(0x21C),W(0x1FC),weight,H(0x2E8),10);
        q4 = BLEND(W(0x220),W(0x200),weight,H(0x2E8),10);
        q5 = BLEND(W(0x224),W(0x204),weight,H(0x2E8),10);
        UH(0x2E8) = *(volatile u16 *)(scratch + 0x2E8) + 1;
        W(0x1F0) = q0;
        W(0x1F4) = q1;
        W(0x1F8) = q2;
        W(0x1FC) = q3;
        W(0x200) = q4;
        W(0x204) = q5;
        return;
    }
    default:
        return;
    }
}
