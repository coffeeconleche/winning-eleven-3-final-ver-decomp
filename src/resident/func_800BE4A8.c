#include "common.h"

/* PsyQ matching follows PS1 low-five-bit SLLV counts. Raw counts outside
* 0..31 are not portable C; other compilers and WE3_PORTABLE_SHIFTS use the
* defined masked reference, as in accepted 8009DCC0. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && \
(__GNUC__ == 2) && !defined(WE3_PORTABLE_SHIFTS)
#define WE3_SHIFT_COUNT32(n) (n)
#else
#define WE3_SHIFT_COUNT32(n) ((u32)(n)&31U)
#endif

/* Native masked SDK voice-attribute object; unassigned members are not selected. */
typedef struct VoiceAttributes {
    u32 voice, mask;
    s16 volumeLeft, volumeRight;
    s16 volumeModeLeft, volumeModeRight;
    s16 volumeXLeft, volumeXRight;
    u16 pitch, note, sampleNote;
    u32 address, loopAddress;
    s32 attackMode, sustainMode, releaseMode;
    u16 attackRate, decayRate, sustainRate, releaseRate, sustainLevel;
    u16 adsr1, adsr2;
} VoiceAttributes;
typedef char VoiceAttributesMustBe64Bytes[(sizeof(VoiceAttributes)==64)?1:-1];

extern u32 D_8010A5B8, D_8010CE28[];
extern s8 D_800FB578, D_8010A5A0;
extern u8 D_800E78DE[], D_800E78F5[], D_800E78F6[], D_800E7902[];
extern u8 D_800E81E0[], D_8010A418[];
extern u16 D_800E75F8, D_800E75FA, D_800E75FC, D_800E75FE;
extern u16 D_800E7600, D_800E764C, D_8010CE6C, D_8010CE6E;
extern void (*D_8010A598)(s32), (*D_800FF730)(s32);
extern void func_800C4DF8(s32, u16 *);
extern void func_800C44A8(VoiceAttributes *);
extern void func_800C2AE8(u32, u32), func_800C3B98(u32, u32), func_800C39B8(u32, u32);

void func_800BE4A8(void)
{
    VoiceAttributes attributes;
    register s32 index __asm__("$16");
    s32 offset;
    u32 allSilent;
    u32 *history;
    s32 observedCount;
    u8 *record;
    u8 *pending;
    u16 *volumeLeft;
    u16 *volumeRight;
    u16 *pitch;
    u16 *address;
    u16 *adsr1;
    u16 *adsr2;

    index=0;
    D_8010A5B8=(D_8010A5B8+1U)&15U;
    *(u32 *)((u32)D_8010CE28+(D_8010A5B8<<2))=0;
    history=D_8010CE28;
    if (D_800FB578>0) {
        u32 *historyBase=history;
        u32 bitOne=1;
        record=D_800E78DE;
        __asm__("" : "=r"(index) : "0"(index));
        offset=0;
        do {
            func_800C4DF8(index, (u16 *)record);
            {
                u32 page=0x800E0000U;
                __asm__("" : "=r"(page) : "0"(page));
                page+=(u32)offset;
                if (*(u16 *)(page+0x78DEU)==0)
                historyBase[D_8010A5B8]|=bitOne<<WE3_SHIFT_COUNT32(index);
            }
            record+=54;
            observedCount=D_800FB578;
            index++;
            offset+=54;
        } while (index<observedCount);
    }
    index=0;
    if (D_8010A5A0==0) {
        allSilent=~0U;
        history=D_8010CE28;
        do {
            register u32 historyWord __asm__("$2")=*history;
            index++;
            allSilent &= historyWord;
            history++;
        } while (index<15);
        index=0;
        if (D_800FB578>0) {
            u8 *silentRecord;
            u32 bitOne=1;
            s32 releasedState=2;
            silentRecord=D_800E78F5;
            do {
                u32 low=bitOne<<WE3_SHIFT_COUNT32(index);
                if (allSilent&low) {
                    if (*(s8 *)silentRecord==releasedState) {
                        u32 high;
                        if (index<16) high=0;
                        else {
                            low=0;
                            high=bitOne<<WE3_SHIFT_COUNT32((u32)index-16U);
                        }
                        func_800C2AE8(0, ((high&255U)<<16)|(u32)(s32)(s16)low);
                    }
                    *silentRecord=0;
                }
                observedCount=D_800FB578;
                index++;
                silentRecord+=54;
            } while (index<observedCount);
        }
        index=0;
    }
    {
        u32 resetLow=D_8010CE6C;
        u32 clearedLow=D_800E75F8;
        resetLow=~resetLow;
        clearedLow &=resetLow;
        {
            u32 resetHigh=D_8010CE6E;
            offset=0;
            D_800E75F8=clearedLow;
            D_800E75FA &= (u16)~resetHigh;
        }
    }
    do {
        {
            u32 page=0x800E0000U;
            __asm__("" : "=r"(page) : "0"(page));
            page+=(u32)offset;
            if (*(s16 *)(page+0x78F6U)) D_8010A598(index);
        }
        __asm__("" : : "r"(offset));
        {
            u32 page=0x800E0000U;
            __asm__("" : "=r"(page) : "0"(page));
            page+=(u32)offset;
            if (*(s16 *)(page+0x7902U)) D_800FF730(index);
        }
        index++;
        offset+=54;
    } while (index<24);

    index=0;
    pending=D_800E81E0;
    {
        register u8 *parameters __asm__("$2")=D_8010A418;
        adsr2=(u16 *)(parameters+10);
        adsr1=(u16 *)(parameters+8);
        address=(u16 *)(parameters+6);
        pitch=(u16 *)(parameters+4);
        volumeRight=(u16 *)(parameters+2);
        volumeLeft=(u16 *)(parameters+0);
    }
    do {
        attributes.mask=0;
        attributes.voice=1U<<(u32)index;
        if (*pending&1) {
            attributes.mask=3;
            attributes.volumeLeft=*volumeLeft;
            attributes.volumeRight=*volumeRight;
        }
        if (*pending&4) {
            attributes.mask|=0x10;
            attributes.pitch=*pitch;
        }
        if (*pending&8) {
            attributes.mask|=0x80;
            attributes.address=(u32)*address<<3;
        }
        if (*pending&16) {
            attributes.mask|=0x60000;
            attributes.adsr1=*adsr1;
            attributes.adsr2=*adsr2;
        }
        if (attributes.mask) func_800C44A8(&attributes);
        *pending=0;
        pending++;
        adsr2+=8;
        adsr1+=8;
        address+=8;
        pitch+=8;
        volumeRight+=8;
        index++;
        volumeLeft+=8;
    } while (index<24);
    func_800C3B98(0, ((u32)(u8)D_8010CE6E<<16)|D_8010CE6C);
    func_800C3B98(1, ((u32)(u8)D_800E75FA<<16)|D_800E75F8);
    func_800C39B8(8, ((u32)(u8)D_800E75FE<<16)|D_800E75FC);
    func_800C2AE8(8, ((u32)(u8)D_800E764C<<16)|D_800E7600);
    /* Real high-page address and selected halfword for each reset. Keeping
    * each page in AT only until its own store models the native macro window. */
    {
        register u32 resetPage __asm__("$1");
        resetPage=0x80110000U;
        __asm__("" : "=r"(resetPage) : "0"(resetPage));
        *(u16 *)(resetPage+0xFFFFCE6CU)=0; /* D_8010CE6C */
        resetPage=0x80110000U;
        __asm__("" : : "r"(resetPage));
        *(u16 *)(resetPage+0xFFFFCE6EU)=0; /* D_8010CE6E */
        resetPage=0x800E0000U;
        __asm__("" : "=r"(resetPage) : "0"(resetPage));
        *(u16 *)(resetPage+0x000075F8U)=0; /* D_800E75F8 */
        resetPage=0x800E0000U;
        __asm__("" : "=r"(resetPage) : "0"(resetPage));
        *(u16 *)(resetPage+0x000075FAU)=0; /* D_800E75FA */
        resetPage=0x800E0000U;
        __asm__("" : "=r"(resetPage) : "0"(resetPage));
        *(u16 *)(resetPage+0x00007600U)=0; /* D_800E7600 */
        resetPage=0x800E0000U;

        *(volatile u16 *)(resetPage+0x0000764CU)=0; /* D_800E764C */
    }
}
