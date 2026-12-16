#include "common.h"

extern u8 *D_8010C2A8[];
extern u8 *D_800F1098;
extern u8 *D_800F20AC;
extern u8 *D_800F20B0;
extern s8 D_800FB578;
extern s16 D_8010A3E2;
extern u8 D_8010A3CD[];
extern u8 D_8010A3DE[];
extern u8 D_800E78D8[], D_800E78DA[], D_800E78E0[], D_800E78E2[];
extern u8 D_800E78E4[], D_800E78E6[], D_800E78E8[], D_800E78EA[];
extern u8 D_800E78EC[], D_800E78EE[], D_800E78F0[], D_800E78F2[], D_800E78F5[];
extern s32 func_800C0AB8(s32, s32);
extern s32 func_800BF1FC(s32, s32, s32, u32);
extern u32 func_800C09E8(u8 *, u8 *);
/* Explicit native caller setup, despite the known leaf ignoring a0. */
extern u32 func_800BE028(u32);
extern void func_800BE2B8(void);
extern void func_800BF758(s32);
extern u32 func_800BF498(void);
/* Observed caller compatibility word in a0; actual consumed input is a1. */
extern void func_800BFDE8(u32, u32);

#define HALF(p, o) (*(u16 *)((p) + (o)))
#define SIGNED_HALF(p, o) (*(s16 *)((p) + (o)))
#define VOICE_HALF(base) (*(u16 *)((base) + SIGNED_HALF(work, 2) * 54))
#define VOICE_BYTE(base) ((base)[SIGNED_HALF(work, 2) * 54])

s32 func_800BEC88(u32 packedWord, s32 firstWord, s32 secondWord, u32 tagWord, u32 volumeWord, u32 panWord)
{
    /* C09E8 appends at most127 initialized pairs from its signed count byte. */
    u8 instruments[128];
    u8 indices[128];
    u16 second;
    register s32 secondInput __asm__("$6")=secondWord;
    u32 packed=packedWord;
    register s32 first __asm__("$2")=firstWord;
    register u32 originalPacked __asm__("$22");
    s32 originalFirst;
    u32 tag;
    u32 volume;
    u32 pan;
    register u8 *bank __asm__("$21");
    u8 *header;
    u8 *command;
    u8 *work;
    register u8 *entry __asm__("$3");
    u32 count;
    u32 index;
    u32 selected;
    s32 result = 0;
    s32 loopPacked;
    s32 firstArgument;
    s32 secondArgument;
    s32 secondSigned;
    s32 packedSigned;
    register u32 tableOffset __asm__("$6");

    __asm__("" : "=r"(packed), "=r"(first) : "0"(packed), "1"(first));
    firstArgument=(s16)first;
    secondArgument=(s16)secondInput;
    __asm__("" : "=r"(firstArgument), "=r"(secondArgument) : "0"(firstArgument), "1"(secondArgument));
    originalPacked=packed;
    __asm__("" : : "r"(originalPacked));
    originalFirst=first;
    __asm__("" : : "r"(originalFirst));
    tag=tagWord;
    __asm__("" : : "r"(tag));

    second=(u16)secondInput;
    tableOffset=(packed&255)*4U;

    { u32 signedBits=packed << 16;

      packedSigned=(s32)signedBits >> 16; }
    __asm__("" : "=r"(packedSigned) : "0"(packedSigned));
    { s32 group=(packedSigned & 0xFF00)>>8;
      register s32 offset __asm__("$2")=group*176;
      register u8 *bankBase __asm__("$3");

      bankBase=*(u8 **)((u8 *)D_8010C2A8+tableOffset);
      bank=bankBase+offset; }
    volume=(u16)volumeWord;
    pan=(u16)panWord;
    if (func_800C0AB8(firstArgument, secondArgument) != 0) return -1;
    header = D_8010A3DE;
    __asm__("" : "=r"(header) : "0"(header));
    HALF(header, 0) = packed;
    header[-20] = tag;
    header[-19] = 0;
    if (packedSigned == 33) {
        header[-18] = volume;
    } else {
        s32 product=(s32)volume * SIGNED_HALF(bank, 0x60 + bank[0x17] * 2);
        header[-18] = product / 127;
    }
    command = D_8010A3CD;
    __asm__("" : "=r"(command) : "0"(command));
    command[0] = pan;

    { u8 *initialEntry;
      u32 shifted=(u32)second<<16;

      secondSigned=(s32)shifted>>16;

      initialEntry=(u8 *)((u32)(secondSigned*16)+(u32)D_800F1098);

      command[5] = initialEntry[1];
      command[6] = initialEntry[4];
      command[-5] = initialEntry[0]; }
    if ((s8)command[2] >= (s32)HALF(D_800F20AC, 0x12)) return -1;
    if (volume == 0) {
        result = func_800BF1FC((s16)originalPacked, (s16)originalFirst, secondSigned, tag & 65535);
    } else {
        count = func_800C09E8(indices, instruments);
        index = 0;
        if ((u8)count != 0) {
            work = command + 0x13;
            loopPacked=(s16)originalPacked;
            do {
                HALF(work, 0) = instruments[(u8)index];
                selected = indices[(u8)index];
                work[-12] = selected;
                { s32 bankByte=(s8)work[-17];
                  s32 samplePart=(s8)selected;
                  register u32 offset __asm__("$3");
                  u8 *basePointer;

                  offset=(u16)(samplePart+bankByte*16);
                  __asm__("" : : "r"(offset));
                  basePointer=D_800F20B0;
                  entry=(u8 *)((u32)(offset*32)+(u32)basePointer);
                }
                work[-9] = entry[0];
                work[-11] = entry[2];
                work[-10] = entry[3];
                work[-8] = entry[4];
                work[-7] = entry[5];
                work[-4] = entry[1];
                work[-6] = entry[6];
                work[-5] = entry[7];
                { register u32 selectedByte __asm__("$2")=(u8)func_800BE028(0);
                  s32 voiceIndex;
                  s32 voiceCount;
                  __asm__("" : "=r"(selectedByte) : "0"(selectedByte));
                  voiceCount=D_800FB578;
                  voiceIndex=selectedByte;
                  HALF(work,2)=selectedByte;
                  if (voiceIndex < voiceCount) {

                    D_800E78F5[voiceIndex*54] = 1;
                    VOICE_HALF(D_800E78DA) = 0;
                    VOICE_HALF(D_800E78E8) = originalPacked;
                    VOICE_HALF(D_800E78F0) = (s8)work[-23];
                    VOICE_HALF(D_800E78EA) = (s8)work[-17];
                    VOICE_HALF(D_800E78EC) = (u16)second;
                    if (loopPacked != 33) {
                        VOICE_HALF(D_800E78E0) = volume;
                        VOICE_HALF(D_800E78E4) = bank[0x17];
                    }
                    VOICE_BYTE(D_800E78E2) = pan;
                    VOICE_HALF(D_800E78EE) = (s8)work[-12];
                    VOICE_HALF(D_800E78E6) = tag;
                    VOICE_HALF(D_800E78F2) = (s8)work[-9];
                    VOICE_HALF(D_800E78D8) = HALF(work, 0);
                    func_800BE2B8();
                    if (SIGNED_HALF(work, 0) == 255) {
                        func_800BF758(work[2]);
                    } else {
                        func_800BFDE8((u8)count, (u16)func_800BF498());
                    }
                    /* Successful native voice paths preserve selected slot0..23. */
                    result = (u32)result | (1U << D_8010A3E2);
                  } else {
                    result = -1;
                  }
                }
                index++;
            } while ((u32)(u8)index < (u32)(u8)count);
        }
    }
    return result;
}
