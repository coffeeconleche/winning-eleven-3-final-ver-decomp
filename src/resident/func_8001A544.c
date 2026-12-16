#include "types.h"

/* The GCC 2 PSYQ matching build uses the R3000 SLLV hardware count.
 * Counts outside 0..31 in that matching-only form are not portable ISO C.
 * Other builds, or WE3_PORTABLE_SHIFTS, explicitly mask the count. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && \
    (__GNUC__ == 2) && !defined(WE3_PORTABLE_SHIFTS)
#define WE3_SHIFT_COUNT32(n) (n)
#else
#define WE3_SHIFT_COUNT32(n) ((u32)(n) & 31U)
#endif
extern u8 D_800FF748[], D_800E8208[], D_800F3560[];
#define D_1F80029D (*(u8 *)(scratch+0x29D))
#define D_1F800000 (*(u32 *)scratch)
#define D_1F8000F2 (*(s16 *)(scratch+0xF2))
#define D_1F800124 (*(u16 *)(scratch+0x124))
#define D_1F800126 (*(u16 *)(scratch+0x126))
#define D_1F800128 (*(u16 *)(scratch+0x128))
#define D_1F80013C (*(s32 *)(scratch+0x13C))
#define D_1F800140 (*(s32 *)(scratch+0x140))
#define D_1F800144 (*(s32 *)(scratch+0x144))
extern void func_8005C1CC(u8 *,u32);
extern void func_80019E90(void *,void *);
/* Native integer guest address views; mapped storage is required.
 * Halfword/word alignment and mapped record/buffer ranges follow the native
 * caller. Numeric unsigned address arithmetic preserves low-word wrapping.
 * See the local count guard for matching-only hardware shift semantics. */
void func_8001A544(u8 *argument)
{
    register u32 selectedBank asm("$3")=*(u8 *)0x1F80029D;
    register u8 *volatile player asm("$16")=argument;
    u8 *base=D_800FF748;
    u8 *scratch=(u8 *)0x1F800000;
    register u8 *volatile bank asm("$19");
    register volatile s32 slot asm("$17");
    register u32 bankOffset asm("$2");
    register u32 loadedSlot asm("$4")=player[0x38D];
    s32 angle;
    bankOffset=selectedBank*15040U;
    {
        register u8 *bankBase asm("$3")=D_800E8208;
        bank=(u8 *)(bankOffset+(u32)bankBase);
    }
    slot=(s32)loadedSlot-1;
    if(player[0x39C]==1){
        s32 height;
        register s32 y asm("$3");
        func_8005C1CC(player,1);
        {
            s32 coordinateX=*(s16 *)(player+2);
            height=D_1F8000F2;
            D_1F800140=0;
            D_1F80013C=coordinateX;
            D_1F800144=*(s16 *)(player+6);
        }
        y=height;
        if(height < -240) angle=224;
        else {
            {
                s32 belowThreshold=height < -95;
                if(!belowThreshold) D_1F8000F2=0;
                else {
                    register s32 reducedHeight asm("$2")=y+96;
                    D_1F8000F2=reducedHeight;
                }
            }
            {
                s32 directionAngle;
                switch(*(u16 *)(player+0x38E)){
                case 30: case 44: case 76: case 77: case 116:
                    directionAngle=64-player[0x3AA];goto blend_angle;
                case 92: case 93: case 98: case 99: case 101:
                case 103: case 107: case 113: case 117: case 119:
                    {
                    s32 copiedByte=player[0x3AA];
                    directionAngle=448-copiedByte;
                    }
                    if(player[0x3AC]!=0) goto subtract64;
                add64:
                    directionAngle+=64;goto blend_angle;
                case 39: case 46:
                    {
                    s32 copiedByte=player[0x3AA];
                    directionAngle=448-copiedByte;
                    }
                    if(player[0x3AC]!=0) goto add64;
                subtract64:
                    directionAngle-=64;goto blend_angle;
                default: directionAngle=192-player[0x3AA];break;
                }
            blend_angle:
                {
                    u32 rawHeight=*(u16 *)(scratch+0xF2);
                    y=(s16)rawHeight;
                }
                {
                    s32 maskedAngle=(u8)directionAngle;
                    s32 slope=y+144;
                    s32 product=maskedAngle*slope;
                    s32 numerator=product-y*224;
                    angle=numerator/144;
                }
            }
        }
        D_1F800124=0;
        D_1F800126=(u8)angle*16;
        D_1F800128=0;
    }else if(player[0x39C]==0){
        s32 coordinateX=*(s16 *)(player+2);
        D_1F800140=0;
        D_1F80013C=coordinateX;
        D_1F800144=*(s16 *)(player+6);
        D_1F800124=0;
        D_1F800126=0xE00;
        D_1F800128=0;
    }else return;
    {
        register u32 vertexAddress asm("$4")=(u32)base+0x7424U+slot*128U;
        register u32 packetOffset asm("$16")=slot*160U;
        register u32 packetAddress asm("$17")=packetOffset+0x50U;
        packetAddress=(u32)bank+packetAddress;
        func_80019E90((void *)vertexAddress,(void *)packetAddress);
        {
            register u32 lowMask asm("$6")=0xFFFFFFU;
            register u32 four asm("$5");
            u32 highMask=0xFF000000U;
            packetOffset+=(u32)bank;
            four=4;
            {
                register u32 packetWord asm("$4")=*(u32 *)(packetOffset+0x50U);
                u32 rawCount;
                register u32 depthOffset asm("$3");
                u32 rowOffset;
                u32 oldHead;
                rawCount=D_1F800000;
                depthOffset=four<<WE3_SHIFT_COUNT32(rawCount);
                rowOffset=D_1F80029D;
                rowOffset<<=14;
                rowOffset+=depthOffset;
                oldHead=*(u32 *)((u32)D_800F3560+rowOffset);
                packetWord=(packetWord&highMask)|(oldHead&lowMask);
                *(u32 *)(packetOffset+0x50U)=packetWord;
            }
            {
                register u32 headBase asm("$4")=(u32)D_800F3560;
                u32 rawCount=D_1F800000;
                register u32 depthOffset asm("$5")=four<<WE3_SHIFT_COUNT32(rawCount);
                register u32 rowOffset asm("$2")=D_1F80029D;
                register u32 oldHead asm("$3");
                rowOffset<<=14;
                rowOffset+=depthOffset;
                rowOffset+=headBase;
                oldHead=*(u32 *)rowOffset;
                packetAddress&=lowMask;
                oldHead=(oldHead&highMask)|packetAddress;
                *(u32 *)rowOffset=oldHead;
            }
        }
    }
}

#undef WE3_SHIFT_COUNT32
