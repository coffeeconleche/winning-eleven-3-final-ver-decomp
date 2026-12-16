#include "common.h"

extern s32 D_800F1014;
extern u8 *D_800F1098, *D_800F20B0;
extern s8 D_800FB578;
extern u8 D_8010A3DE[], D_8010A3D2[];
extern u16 D_800E78E8[], D_800E78F0[], D_800E78EC[], D_800E78EA[];
extern u16 D_800E78D8[], D_800E78E6[], D_800E78DA[], D_800E78EE[];
extern u8 D_800E78F5[];

extern s32 func_800C0AB8(s32, s32);
extern u32 func_800BE028(u32);
extern void func_800BE2B8(void);
extern void func_800BF758(s32);
extern u32 func_800BF56C(u32, u32);
extern void func_800BFDE8(u32, u32);

#define BIND(reg) asm(reg)
#define KEEP(x) asm("" : "=r"(x) : "0"(x))
#define USE(x) asm("" : : "r"(x))
#define BARRIER() asm volatile("" : : : "memory")
#define H(p, n) (*(u16 *)((p) + (n)))
#define SH(p, n) (*(s16 *)((p) + (n)))

/* Select and start a voice for the requested program and note. */
s32 func_800BD468(s32 bank, s32 program, s32 note, s32 tag, u16 pan,
                 s32 leftVolume, s32 rightVolume)
{
    register s32 leftInput BIND("$16");
    register s32 rightInput BIND("$17");
    register s32 bankSaved;
    register s32 bankInput BIND("$4") = bank;
    register s32 programSaved BIND("$22");
    register s32 noteSaved BIND("$19");
    register s32 tagSaved BIND("$21");
    register u32 panSaved BIND("$23");
    register s32 leftSaved BIND("$18");
    register s32 rightSaved BIND("$20");
    register s32 busy BIND("$2");
    register s32 locked BIND("$3");
    register u8 *work BIND("$16");
    register u32 voice BIND("$17");
    register s32 index BIND("$3");
    register u32 voiceOffset BIND("$2");
    register s32 result BIND("$2");

    leftInput = leftVolume;
    USE(leftInput);
    rightInput = rightVolume;
    USE(rightInput);
    busy = D_800F1014;
    USE(busy);
    bankSaved = bank;
    USE(bankSaved);
    programSaved = program;
    USE(programSaved);
    noteSaved = note;
    USE(noteSaved);
    tagSaved = tag;
    USE(tagSaved);
    panSaved = pan;
    USE(panSaved);
    locked = 1;
    USE(locked);
    leftSaved = leftInput;
    USE(leftSaved);
    rightSaved = rightInput;
    if (busy == locked) {
        result = -1;
        goto done;
    }
    D_800F1014 = locked;
    {
        register u32 bankBits BIND("$4");
        register s32 bankArg BIND("$4");
        register u32 programBits BIND("$5");
        register s32 programArg BIND("$5");

        bankBits = (u32)bankInput << 16;
        USE(bankBits);
        bankArg = (s32)bankBits >> 16;
        KEEP(bankArg);
        programBits = (u32)program << 16;
        USE(programBits);
        programArg = (s32)programBits >> 16;
        if (func_800C0AB8(bankArg, programArg) != 0)
            goto failed;
    }
    {
        /* Pack the left and right levels into the command. */
        register u8 *command BIND("$5") = D_8010A3DE;
        register s32 left BIND("$3");
        register s32 right BIND("$4");
        register s32 mix BIND("$2");
        register u32 shift BIND("$2");
        register u16 commandKind BIND("$2") = 33;
        USE(commandKind);
        KEEP(command);
        H(command, 0) = commandKind;
        shift = (u32)leftInput << 16;
        USE(shift);
        left = (s32)shift >> 16;
        KEEP(left);
        shift = (u32)rightInput << 16;
        USE(shift);
        right = (s32)shift >> 16;
        KEEP(right);
        command[-20] = tagSaved;
        command[-19] = panSaved;
        command[-10] = noteSaved;
        if (left == right) {
            command[-17] = 64;
            command[-18] = leftSaved;
        } else {
            if (right < left) {
                mix = (right * 64) / left;
                command[-18] = leftSaved;
            } else {
                register s32 quotient BIND("$3") = (left * 64) / right;
                register s32 limit BIND("$2") = 127;
                USE(limit);
                command[-18] = rightSaved;
                mix = limit - quotient;
            }
            command[-17] = mix;
        }
    }
    {
        /* Look up the program header and its selected 32-byte tone entry. */
        register u8 *programEntry BIND("$3");
        register u8 *toneEntry BIND("$2");
        register u32 raw BIND("$2");
        register u32 programBits BIND("$3") = (u32)programSaved << 16;
        register u8 *programBase BIND("$2");
        register s32 programOffset BIND("$3");
        register u16 instrument BIND("$4");
        register u8 parameter BIND("$4");
        register s32 bankIndex BIND("$3");
        register u32 toneBits BIND("$2");
        register u8 *toneBase BIND("$3");
        USE(programBits);
        programBase = D_800F1098;
        BARRIER();
        programOffset = (s32)programBits >> 12;
        programEntry = (u8 *)((u32)programOffset + (u32)programBase);
        raw = programEntry[1];
        asm("" : : "r"(raw), "r"(leftInput));
        work = D_8010A3D2;
        KEEP(work);
        work[0] = raw;
        BARRIER();
        raw = work[2];
        USE(raw);
        parameter = programEntry[4];
        USE(parameter);
        raw <<= 24;
        USE(raw);
        work[1] = parameter;
        parameter = programEntry[0];
        USE(parameter);
        bankIndex = *(s8 *)(work - 3);
        KEEP(bankIndex);
        {
            register s32 signedTone BIND("$2");
            register s32 bankShift BIND("$3");
            asm("" : "=r"(raw) : "0"(raw), "r"(bankIndex));
            signedTone = (s32)raw >> 24;
            USE(signedTone);
            bankShift = bankIndex * 16;
            USE(bankShift);
            toneBits = (u32)signedTone + (u32)bankShift;
        }
        toneBits <<= 16;
        USE(toneBits);
        work[-10] = parameter;
        toneBase = D_800F20B0;
        BARRIER();
        toneEntry = (u8 *)((u32)((s32)toneBits >> 11) + (u32)toneBase);
        work[5] = toneEntry[0];
        instrument = H(toneEntry, 0x16);
        H(work, 0xE) = instrument;
        work[3] = toneEntry[2];
        work[4] = toneEntry[3];
        work[6] = toneEntry[4];
        work[7] = toneEntry[5];
        work[0xA] = toneEntry[1];
        {
            register u8 lastToneByte BIND("$3") = toneEntry[6];
            register u32 instrumentBits BIND("$4");
            register s32 signedInstrument BIND("$4");
            register u8 lastByte BIND("$2");
            register s32 limit BIND("$2");

            asm("" : "=r"(instrument) : "0"(instrument), "r"(lastToneByte));
            instrumentBits = (u32)instrument << 16;
            USE(instrumentBits);
            work[8] = lastToneByte;
            lastByte = toneEntry[7];
            asm("" : "=r"(instrumentBits) : "0"(instrumentBits), "r"(lastByte));
            signedInstrument = (s32)instrumentBits >> 16;
            KEEP(signedInstrument);
            work[9] = lastByte;
            if (signedInstrument == 0)
                goto failed;

            voice = (u8)func_800BE028(signedInstrument);
            KEEP(voice);
            limit = D_800FB578;
            index = voice;
            KEEP(index);
            if (index != limit)
                goto submit;
        }
    }

failed:
    D_800F1014 = 0;
    result = -1;
    USE(result);
    goto done;
submit:
    {
        register s32 slot BIND("$3") = index;
        register u16 commandKind BIND("$3");
        register u8 bankByte BIND("$3");
        register u16 instrument BIND("$3");
        register u32 toneByte BIND("$4");
        register s32 tone BIND("$4");
        /* Voice fields are interleaved in 54-byte records. */
        voiceOffset = (u32)slot * 54U;
        USE(voiceOffset);
        commandKind = 33;
        H(work, 0x10) = voice;
        D_800E78E8[voiceOffset / 2] = commandKind;
        D_800E78F0[voiceOffset / 2] = bankSaved;
        bankByte = work[-3];
        USE(bankByte);
        D_800E78EC[voiceOffset / 2] = programSaved;
        D_800E78EA[voiceOffset / 2] = (s8)bankByte;
        instrument = H(work, 0xE);
        D_800E78D8[voiceOffset / 2] = instrument;
        toneByte = work[2];
        USE(toneByte);
        D_800E78E6[voiceOffset / 2] = (u16)tagSaved;
        D_800E78F5[voiceOffset] = 1;
        D_800E78DA[voiceOffset / 2] = 0;
        tone = (s8)toneByte;
        USE(tone);
        D_800E78EE[voiceOffset / 2] = tone;
    }
    func_800BE2B8();
    {
        register u32 tagArg BIND("$4") = (u16)tagSaved;
        if (SH(work, 0xE) == 255) {
            func_800BF758(voice);
        } else {
            func_800BFDE8(1, (u16)func_800BF56C(tagArg, panSaved));
        }
    }
    D_800F1014 = 0;
    result = voice;
done:
    return result;
}
