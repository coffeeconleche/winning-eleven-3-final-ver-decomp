#include "common.h"

extern void func_8001DD50(u32);
extern void func_80098428(void);
extern void func_8004FD14(u8);
extern void func_80096050(void);
extern s32 func_8001E6B8(s32);
extern void func_8001CEE0(u8,u16,u32,s16,s16,u8,u8,s16);
extern u32 func_8005CE30(u8);
extern void func_800AB620(s32);
/* Native-only boundary: 800573EC consumes live $s0, not a0-a3. At this
 * call it is 1 on the bypass path, or the selected 1000-byte record on
 * the selection path. The complete exact-function comparison preserves
 * both states. This declaration expresses no portable helper interface;
 * the callee's unusual low-address access on bypass is not repaired here. */
extern void func_800573EC();
extern void func_8001722C(u8);
extern void func_800171DC(void);
extern u8 D_800FF748[];
extern u8 D_800EF9C8, D_800FB5A8, D_800E6D68;
extern u16 D_800F0EE0, D_8010C2A0;
extern s16 D_800FB5D0[];
extern s16 scratch288 __asm__("0x1F800288");

/* Native halfword/byte access views; 0x7FFF marks unavailable entries.
 * Record indices are reduced to 0..23. abs operates on widened s16, so
 * -32768 has a defined magnitude. Arithmetic shifted into byte stores
 * uses unsigned multiplication, retaining the observed low byte. */

#define B(a) (*(u8 *)(a))
#define H(a) (*(u16 *)(a))

void func_80087D64(void)
{
    u8 *record;
    u8 *scratch;
    u8 *base;
    s32 value;
    u8 direction;
    func_8001DD50(12);
    func_80098428();
    func_8004FD14(1);
    B(0x1F8002C0)=0;
    func_80096050();
    B(0x1F8002E7)=(u32)func_8001E6B8(4)*64U;
    H(0x1F8002EA)=0x2000;
    D_800F0EE0=(u16)scratch288;
    func_8001CEE0(2,61,0x60000000,0,0,6,0,1);
    base=D_800FF748;
    scratch=(u8 *)0x1F800000;
    if (D_800EF9C8==0) {
        func_8001CEE0(1,62,0,0,0,6,0,1);
        scratch[0x2AE]=0;
    }
    while (D_800FB5D0[D_800F0EE0]==0x7FFF) {
        D_800F0EE0=(u16)(D_800F0EE0+1)%120U;
        if (D_800F0EE0==scratch288) {
            func_8001722C(3);
            return;
        }
    }
    *(u16 *)(scratch+0x288)=D_800F0EE0;
    if (D_800F0EE0==0) D_8010C2A0=119;
    else D_8010C2A0=D_800F0EE0-1;
    while (D_800FB5D0[D_8010C2A0]==0x7FFF) {
        if (D_8010C2A0==0) D_8010C2A0=119;
        else D_8010C2A0--;
    }
    switch (D_800EF9C8) {
    case 0:
        if (base[0xABDB]==0 && func_8001E6B8(8)==0) {
            record=base+(u8)((scratch[0x2AD]&255)%24U)*1000;
            if (scratch[0x2E2]==0 || scratch[0x2E2]==2 || scratch[0x2E2]==3) {
                if (func_8001E6B8(3)!=0 && record[0x398]==1)
                    scratch[0x2AE]=func_8005CE30(record[0x38D]);
                else scratch[0x2AE]=scratch[0x2AD];
            } else scratch[0x2AE]=scratch[0x2AD];
            record=base+(u8)((scratch[0x2AE]&255)%24U)*1000;
            direction=record[0x399];
            *(u16 *)(scratch+0x2EA)=0x1200;
            scratch[0x2E7]=(u32)direction*128U;
        } else scratch[0x2AE]=0;
        scratch[0x2F2]=0;
        func_800AB620(0x13B9);
        func_800AB620(0x13B9);
        func_800AB620(0x520);
        func_800573EC();
        break;
    case 2: case 3:
        if (func_8001E6B8(2)!=0) {
            value=__builtin_abs(D_800FB5D0[D_800F0EE0]);
            if (value>=8931) scratch[0x2F2]=4;
            else scratch[0x2F2]=8;
        } else scratch[0x2F2]=8;
        break;
    case 1:
        scratch[0x2F2]=3;
        break;
    case 4:
        scratch[0x2F2]=12;
        *(u16 *)(scratch+0x288)=(*(s16 *)(scratch+0x288)+48)%120;
        break;
    }
    D_800FB5A8=240;
    D_800E6D68=1;
    scratch[0x1E8]=1;
    func_800171DC();
}
