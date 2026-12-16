#include "common.h"

/* These layouts describe only the observed 16-byte records and image data. */
typedef struct { u16 x,y,w,h; } Rect195;
typedef struct { u32 mode; Rect195 pixels; u8 *pixel_data; Rect195 palette; u16 *palette_data; } Image195;
extern u8 D_800FF748[],D_800E8208[],D_8010A369,D_8010A368,D_800F3564;
extern u32 D_8010A3E8,D_800E765C,D_800E7668;
extern u8 *func_80019A44(u8 *,u8 *);
extern void func_800198B4(u16 *,u32);
extern s32 func_800AE7E0(Rect195 *,void *),func_800AE534(u32);
extern void func_800B5D58(u8 *,Image195 *);
#define H(o) (*(u16 *)(record+(o)))
#define P(o) (*(u8 **)(record+(o)))
/* Both resident and ENTER callers supply a pointer and a word. Only the low
 * byte of value is tested on the palette path; known callers ignore the result. */
void func_80019564(u8 *input,u32 value)
{
    u8 *incoming=input;
    u8 *record;
    u32 mode=value;
    u8 *base=D_800FF748;
    Image195 image;
    Rect195 rect;

    record=incoming;
    D_8010A369=0;
    D_8010A368=0;
    for (;;) {
        s32 kind=record[0];
        if (kind==9) goto kind9;
        if (kind<10) {
            if (kind==0) goto kind0;
            if (kind==5) goto kind5;
        } else if (kind==10) goto kind10;
        goto stop;
    kind9:
            if (D_800F3564) {
                u32 index=D_8010A3E8;
                if (index!=255) {
                    {
                        u32 offset=(record[1]+index)*4;
                        u8 *address;

                        address=base+offset;
                        *(u16 *)(address+0x7fa6)=H(2)+D_800E765C;
                    }
                    {
                        u32 offset=(record[1]+index)*4;
                        u8 *address;

                        address=base+offset;
                        *(u16 *)(address+0x7fa4)=H(4)+D_800E7668;
                    }
                }
                rect.x=H(2)+D_800E765C;
                rect.y=H(4)+D_800E7668;
            } else {
                {
                    u32 offset=record[1]*4;
                    u8 *address;

                    address=base+offset;
                    *(u16 *)(address+0x7fa6)=H(2);
                }
                {
                    u32 offset=record[1]*4;
                    u8 *address;

                    address=base+offset;
                    *(u16 *)(address+0x7fa4)=H(4);
                }
                rect.x=H(2);
                rect.y=H(4);
            }
            rect.w=H(6);rect.h=H(8);
            func_800AE7E0(&rect,P(12));
            goto next;
    kind10:
            func_80019A44(P(12),D_800E8208);
            if (D_800F3564) {
                rect.x=H(2)+D_800E765C;
                rect.y=H(4)+D_800E7668;
            } else {
                rect.x=H(2);rect.y=H(4);
            }
            rect.w=H(6);rect.h=H(8);
            func_800AE7E0(&rect,D_800E8208);
            goto next;
    kind0:
            if (D_800F3564) {
                rect.x=H(2)+D_800E765C;
                rect.y=H(4)+D_800E7668;
            } else {
                rect.x=H(2);rect.y=H(4);
            }
            rect.w=H(6);rect.h=H(8);
            func_800AE7E0(&rect,P(12));
            goto next;
    kind5:
            func_800B5D58(P(12)+4,&image);
            rect.x=image.pixels.x;rect.y=image.pixels.y;rect.w=image.pixels.w;rect.h=image.pixels.h;
            func_800AE7E0(&rect,image.pixel_data);
            if ((image.mode>>3)&1) {
                rect.x=image.palette.x;rect.y=image.palette.y;rect.w=image.palette.w;rect.h=image.palette.h;
                if ((u8)mode) func_800198B4(image.palette_data,(u32)image.palette.w*image.palette.h);
                func_800AE7E0(&rect,image.palette_data);
            }
            goto next;
    stop:
        D_800F3564=0;
        return;
    next:
        func_800AE534(0);
        record+=16;
    }
}