/* Partial actor, table, and scratchpad views. The initial helper runs before
 * the state and position tests; later fields are read after their callbacks.
 * Position squares are added as unsigned words to preserve native wrapping.
 *
 * The PsyQ-only MOD24 view captures the high word of an initialized product;
 * its ordinary remainder branch is the reference behavior for the byte input.
 * It also initializes the loop counter after evaluating the helper argument.
 * Empty constraints retain measured allocation and scheduling without emitting
 * instructions or allocating data. Field meanings and complete layouts remain
 * provisional and require the native mapping and alignment.
 */
#include "common.h"
extern u8 D_800FF748[], D_8010C32C[];
extern u16 D_8010A394, D_800C7D9A[];
extern void func_800AB620(s32);
extern s32 func_8001E6B8(s32);
extern s32 func_80057AE4(u8 *, u32, u32);
extern s32 func_8005CE14(u32);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
#define MOD24(value) __extension__ ({ \
    register u32 n_ __asm__("$2") = (u32)(value); \
    register u32 magic_ = 0xAAAAAAABU; \
    register u32 hi_ __asm__("$7"); \
    register u32 q_ __asm__("$4"); \
    register u32 r_; \
    unsigned long long p_; u32 hh_; \
    i=0; \
    p_ = (unsigned long long)n_ * magic_; \
    __asm__("" : "=h"(hh_) : "x"(p_)); \
    hi_ = hh_; __asm__("" : : "r"(hi_)); \
    q_ = hi_ >> 4; __asm__("" : : "r"(q_)); \
    r_ = n_ - q_ * 24U;  r_; \
})
#else
#define MOD24(value) ((i=0), ((u32)(value) % 24U))
#endif
#define B(o) record[o]
#define H(o) (*(s16 *)(record+(o)))
#define STAT (*(u32 *)(D_8010C32C+B(0x392)*12+B(0x398)*264))
void func_800598C8(u8 *record) {
    u8 *base = D_800FF748;
    register s32 count = 0;
    register u32 index = 0;
    register s32 pos = 0;
    register s32 target2 = 0;
    register u32 second_side  = 0;
    register s32 z __asm__("$2") = 0;
    register s32 angle = 0;
    register s32 ball_angle = 0;
    register s32 raw = 0;
    register s32 target = 0;
    register s32 square __asm__("$6") = 0;
    register u32 i __asm__("$5") = 0;
    register s32 diff = 0;
    register u32 distance __asm__("$16") = 0;
    func_800AB620(16);
    if (D_8010A394 != 0) return;
    {
        register s32 currentpos = *(s16 *)(*(u8 **)0x1F8002F4+2);
        if (B(0x399)) currentpos = -currentpos;
        if (currentpos < 0xB00) return;
    }
    func_80057AE4(record,0,0);
    if (H(0x3C8) != 0) {
        func_800AB620(func_8001E6B8(2)+0xDF5);
        return;
    }
    pos = H(2);
    target = ((u8 *)record)[0x399] ? pos+0x3320 : pos-0x3320;
    z = H(6);
    square = z*z;
    second_side = ((u8 *)record)[0x399];
    target2 = second_side ? pos+0x3320 : pos-0x3320;
    {
        s32 product = target*target2;
        __asm__ volatile("" : : "r"(target2), "r"(target));
        ball_angle = (*(u8 **)0x1F8002F4)[0x3A8];
        angle = B(0x399)*128;
        raw = angle - ball_angle;
        distance = (u32)product+(u32)square;
        if ((u8)raw <= 128) diff = raw;
        else {
            diff = ball_angle-angle;
        }
        __asm__("" : : "r"(product));
    }
    if (distance > 0x4000000U) {
        u8 *other;
        count=0;
        other=base+(u8)MOD24((u8)func_8005CE14(B(0x38D)))*1000+6;
        do {
            s32 x=*(s16 *)(other-4);
            if (x<0) x=-x;
            if (x<0x23E2) {
                s32 y;
                y=*(s16 *)other;
                if (y<0) y=-y;
                if (y<0x12F4) count++;
            }
            other+=1000;
            index=(u8)(++i);
        } while (index<10);
        if (func_8001E6B8(2) && (u8)count && (u8)count<4) {
            if (func_8001E6B8(3)==0) func_800AB620(0xDE3);
            else func_800AB620(D_800C7D9A[index]);
        } else if (((s32)STAT & 15)>=8) {
            func_800AB620(func_8001E6B8(4)+0xDE6);
        } else {
            func_800AB620(func_8001E6B8(2)+0xDDF);
        }
    } else {
        if (func_8001E6B8(2) && ((s32)STAT&15)>=8) {
            func_800AB620(func_8001E6B8(2)+0xDF7);
            return;
        }
        if (func_8001E6B8(2) && (u8)diff<32 && distance<0x2400000U) {
            func_800AB620(0xDEF);
            return;
        }
        {
            u8 sound=(u8)func_8001E6B8(5);
            if (sound!=1) func_800AB620(sound+0xDF0);
        }
    }
    *(u16 *)(base+0xAC4C)=1;
}
