#include "common.h"
extern u8 D_800FF748[],D_8010C1D8[];
extern u32 D_801C8004,D_801C8008,D_8013A000[];
extern void func_8001BC30(u8 *),func_8005BA30(u8 *,u32,u32);
#define B(o) p[o]
#define H(o) (*(u16 *)(p+(o)))
#define W(o) (*(u32 *)(p+(o)))
void func_8001D14C(u32 id_arg,u32 model,u32 animation_arg,u32 x_arg,u16 z_arg,u8 direction_arg,u32 sx_arg,u32 sy_arg,u32 sz_arg,u16 kind)
{
    register u32 id __asm__("$9")=id_arg;
    register u32 animation __asm__("$18")=animation_arg;
    register u32 x __asm__("$23")=x_arg;
    u32 z=z_arg;
    register u32 direction __asm__("$19")=direction_arg;
    register u32 scale_x __asm__("$20")=sx_arg;
    register u32 scale_y __asm__("$22")=sy_arg;
    register u32 scale_z __asm__("$21")=sz_arg;
    s32 rot;
    register s32 type __asm__("$3");
    u32 asset;
    register u8 *base __asm__("$8")=D_800FF748;
    register u8 *settings __asm__("$7")=D_8010C1D8;
    u8 *p;
    __asm__("" : : "r"(base), "r"(settings), "r"(animation));
    p=base+(u8)((u8)id%24)*1000;
    B(0)=kind;
    type=*(volatile u8 *)p;
    __asm__ volatile("" : "=r"(type) : "0"(type) : "memory");
    B(0x38D)=id;
    B(0x3A5)=0;
    if (type==18) { asset=D_801C8004; goto special; }
    if (type<18) goto normal;
    if (type>=28) goto normal;
    asset=D_801C8008;
special:
    {
        B(0x3A6)=1;
        W(0x20)=asset;
        func_8001BC30(p);
        func_8005BA30(p,(u8)animation,0);
        B(0x39C)=2;
        B(0x3D3)=1;
        B(0x396)=255;
        goto tail;
    }
normal:
    __asm__("" : : "r"(type));
    {
        if ((u8)id==0) W(0x20)=D_8013A000[(u8)model];
        if ((u8)id==23) {
            W(0x20)=D_8013A000[(u8)model+(u8)(settings[0x10]%10)];
            switch ((u8)(settings[0x10]%10)) {
            case 0: scale_y=0x11C7; scale_z=0xF0F; scale_x=0xF0F; break;
            case 1: scale_y=0x1071; scale_z=0x1000; scale_x=0x1000; break;
            case 2: scale_y=0xF8E; scale_z=0xF33; scale_x=0xF33; break;
            case 3: scale_y=0x1000; scale_z=0x1000; scale_x=0x1000; break;
            }
        }
        { register u32 lowid __asm__("$2")=(u8)id;  B(0x3A6)=(lowid==0)?1:12; }
        func_8001BC30(p);
        func_8005BA30(p,(u8)animation,0);
        B(0x3D3)=1;
    }
tail:
    rot=448-(u8)direction;
    B(0x3A8)=direction; B(0x3AA)=direction; B(0x3A4)=direction;
    H(0x26)=(rot%256)*16;
    B(0x3A8)=0; B(0x3A7)=0;
    H(2)=x; H(4)=0; H(6)=z;
    W(0x10)=0; W(0xC)=0; W(8)=0;
    H(0x28)=0; H(0x24)=0; H(0x26)=(rot%256)*16;
    W(0x2C)=scale_x; W(0x30)=scale_y; W(0x34)=scale_z;
    B(0x3D2)=0; B(0x39C)=0; B(0x3D1)=0; B(0x3AC)=0; B(0x396)=0;
}
