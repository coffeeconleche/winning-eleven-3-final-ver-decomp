#include "common.h"

/* Native guest access views, not complete historical structure/API types. */
#define H(o) (*(u16 *)(actor + (o)))
#define SB(o) (*(u8 *)(scratch + (o)))
#define SH(o) (*(u16 *)(scratch + (o)))
extern u32 func_800228BC(u8 *);
#define ACTION(name) extern void name(u8 *)
ACTION(func_8006C3D8); ACTION(func_8005CE4C);
ACTION(func_80023078); ACTION(func_80023A78); ACTION(func_800243D8);
ACTION(func_80029074); ACTION(func_80025268); ACTION(func_800259F0);
ACTION(func_8002BC78); ACTION(func_800318AC); ACTION(func_80033EEC);
ACTION(func_8002F70C); ACTION(func_80040324); ACTION(func_80035DE4);
ACTION(func_8003A174); ACTION(func_8003C0E8); ACTION(func_8003A8E0);
ACTION(func_8003B8AC); ACTION(func_8007AD20); ACTION(func_800842A4);
ACTION(func_8003E204); ACTION(func_800264CC); ACTION(func_80076A4C);
ACTION(func_80085C68); ACTION(func_8007B700); ACTION(func_8007DD14);
ACTION(func_8007C9B0); ACTION(func_80077D8C); ACTION(func_8007A154);
ACTION(func_800267D8); ACTION(func_80026A64); ACTION(func_80026B3C);
ACTION(func_800367E8); ACTION(func_8003B0C0); ACTION(func_80026D14);
ACTION(func_80041898); ACTION(func_80035184); ACTION(func_8007950C);
ACTION(func_800828C8); ACTION(func_800420E4); ACTION(func_80027140);
ACTION(func_8003C46C); ACTION(func_80044E40); ACTION(func_800442C4);
ACTION(func_80044BB8); ACTION(func_800273F4); ACTION(func_80028F98);
ACTION(func_800332EC); ACTION(func_80036C60); ACTION(func_800383F8);
ACTION(func_8008A240);
/* Unresolved bank imports: only observed actor argument/result-discard view. */
ACTION(func_801D2DA4); ACTION(func_801D4244); ACTION(func_801D30A0);
ACTION(func_801D31C8); ACTION(func_801D3500); ACTION(func_801D3C50);
ACTION(func_801D3F08); ACTION(func_801D4FA8); ACTION(func_80189894);

void func_80022AAC(u8 *actor)
{
    u8 *scratch;
    u32 state = func_800228BC(actor);
    u32 mode;
    scratch = (u8 *)0x1f800000;
    switch (state) {
    case 0:
        H(0x3d6)=0;
        H(0x3d4)=0;
        SB(0x28c)=0;
        func_8006C3D8(actor);
        actor[0x39c]=1;
        break;
    case 1:
        H(0x3d4)=SH(0x230);
        H(0x3d6)=SH(0x234);
        mode=SB(0x2e7)&255;
        if (mode==0) {
            u16 input=H(0x3d4);
            SB(0x28c)=((input&0x7000)>>11)|(input>>15);
            goto common_setup;
        }
        goto nonzero_mode;
    case 2:
        H(0x3d4)=SH(0x238);
        H(0x3d6)=SH(0x23c);
        mode=SB(0x2e7)&255;
        if (mode==0) goto second_zero_mode;
nonzero_mode:
        if (mode==128) goto high_mode;
        goto raw_mode;
second_zero_mode:
        {
            u16 input=H(0x3d4);
            SB(0x28c)=((input&0x7000)>>11)|(input>>15);
            goto common_setup;
        }
high_mode:
        {
            u16 input=H(0x3d4);
            SB(0x28c)=(input>>13)|((input&0x1000)>>9);
            goto common_setup;
        }
raw_mode:
        SB(0x28c)=H(0x3d4)>>12;
common_setup:
        actor[0x39a]=0;
        actor[0x39c]=1;
        actor[0x3e1]=0;
        H(0x3bc)=H(2);
        H(0x3be)=H(6);
        break;
    case 3:
        func_8005CE4C(actor);
        actor[0x39a]=2;
        SB(0x28c)=H(0x3d4)>>12;
        if (actor[0x396]!=7) {
            H(0x3bc)=H(2);
            H(0x3be)=H(6);
        }
        actor[0x39c]=1;
        actor[0x3e1]=0;
        break;
    case 4:
        func_8005CE4C(actor);
        actor[0x39c]=1;
        H(0x3d8)=H(0x3d4);
        SB(0x28c)=H(0x3d4)>>12;
        break;
    case 5:
        actor[0x39c]=0;
        H(0x3d4)=H(0x3d8);
        break;
    }
    switch (actor[0x396]) {
    case 0: func_80023078(actor); break;
    case 7: func_80023A78(actor); break;
    case 1: func_800243D8(actor); break;
    case 4: func_80029074(actor); break;
    case 2: case 0x13: func_80025268(actor); break;
    case 3: func_800259F0(actor); break;
    case 5: case 6: func_8002BC78(actor); break;
    case 8: func_800318AC(actor); break;
    case 9: func_80033EEC(actor); break;
    case 0xb: func_8002F70C(actor); break;
    case 0xd: func_80040324(actor); break;
    case 0x22: func_80035DE4(actor); break;
    case 0x20: func_8003A174(actor); break;
    case 0x1e: func_8003C0E8(actor); break;
    case 0x1f: func_8003A8E0(actor); break;
    case 0x21: func_8003B8AC(actor); break;
    case 0x2c: func_8007AD20(actor); break;
    case 0x2d: func_800842A4(actor); break;
    case 0xc: func_8003E204(actor); break;
    case 0xe: func_800264CC(actor); break;
    case 0x2b: func_80076A4C(actor); break;
    case 0x2e: func_80085C68(actor); break;
    case 0x2f: func_8007B700(actor); break;
    case 0x33: func_8007DD14(actor); break;
    case 0x32: func_8007C9B0(actor); break;
    case 0x30: func_80077D8C(actor); break;
    case 0x31: func_8007A154(actor); break;
    case 0x10: func_800267D8(actor); break;
    case 0x11: func_80026A64(actor); break;
    case 0x12: func_80026B3C(actor); break;
    case 0x23: func_800367E8(actor); break;
    case 0x29: func_8003B0C0(actor); break;
    case 0x14: func_80026D14(actor); break;
    case 0xf: func_80041898(actor); break;
    case 0x15: func_80035184(actor); break;
    case 0x35: func_8007950C(actor); break;
    case 0x36: func_800828C8(actor); break;
    case 0x37: func_801D2DA4(actor); break;
    case 0x38: func_801D4244(actor); break;
    case 0x39: func_801D30A0(actor); break;
    case 0x3a: func_801D31C8(actor); break;
    case 0x3b: func_801D3500(actor); break;
    case 0x3c: func_801D3C50(actor); break;
    case 0x3d: func_801D3F08(actor); break;
    case 0x3e: func_801D4FA8(actor); break;
    case 0xfe: func_80189894(actor); break;
    case 0x16: func_800420E4(actor); break;
    case 0x18: func_80027140(actor); break;
    case 0x2a: func_8003C46C(actor); break;
    case 0x19: func_80044E40(actor); break;
    case 0x17: func_800442C4(actor); break;
    case 0x1a: func_80044BB8(actor); break;
    case 0x1b: func_800273F4(actor); break;
    case 0x1d: func_80028F98(actor); break;
    case 0xa: func_800332EC(actor); break;
    case 0x24: case 0x25: func_80036C60(actor); break;
    case 0x26: case 0x27: case 0x28: func_800383F8(actor); break;
    default: func_8008A240(actor); break;
    }
    if (actor[0x3d0]!=0) actor[0x3d0]--;
}
