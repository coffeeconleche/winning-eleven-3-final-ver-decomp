#include "types.h"

/* Partial views of existing aligned guest memory, not recovered full layouts.
 * Side bytes retain their complete 0..255 domain; remainder uses ordinary %.
 * Named registers and empty scheduling aids carry initialized, consumed values.
 * Qualified reads reproduce measured rereads, not a claim of hardware MMIO.
 */
extern u8 D_800FF748[];
extern void func_800171DC(void);
extern s32 func_8001E5A4(u32, s32), func_8001E694(u32, s32);
extern void func_8004ED68(u32);
extern void func_800512B8(u8 *, u32), func_80051810(void);
extern u32 func_8005B36C(s32, s32, s32, s32);
typedef struct {
    u8 before2[2];
    u16 half2;
    u8 between4[2];
    u16 half6;
    u32 word8;
    u8 betweenC[4];
    u32 word10;
    u8 between14[0x12];
    u16 half26;
    u8 between28[0x37C];
    u8 copied3A4;
    u8 between3A5[5];
    u8 phase3AA;
} RecordView;
extern void func_8005B864(RecordView *, u16);
extern void func_8005BA30(u8 *, u32, u32);
extern void func_800676C4(u32, s16, s16, u8);
extern void func_800729CC(void), func_80089BD8(void), func_80096050(void), func_800A4630(void);
#define H(p,o) (*(u16 *)((p)+(o)))
#define SH(p,o) (*(s16 *)((p)+(o)))
#define W(p,o) (*(u32 *)((p)+(o)))
#define ASSOCIATED (*(u8 **)(scratch+0x2F4))

void func_8007A774(void)
{
    u8 *earlyScratch = (u8 *)0x1F800000;
    u8 *records;
    u8 *scratch;
    register u8 *record __asm__("$17");
    u8 *other;
    u8 *resetCursor, *choiceCursor, *objectCursor;
    u8 *initial, *bounded, *coordinates0, *coordinates1;
    u8 *side0, *side1, *sideOther, *opponent;
    register u32 phase __asm__("$18");
    u8 selected0, selected1, shirt;
    u8 controlled, opponentMode;
    u16 copiedZ;
    s32 helperX, helperZ;
    u32 helperDelta;
    u8 helperSide;
    u32 resetMode;
    u32 resetByte;
    s32 i, target;
    initial = *(u8 **)(earlyScratch + 0x2F4);
    earlyScratch[0x1E8] = 1;
    H(initial, 2) = H(earlyScratch, 0x2BC);
    bounded = *(u8 *volatile *)(earlyScratch + 0x2F4);
    records = D_800FF748;
    scratch = (u8 *)0x1F800000;
    if (SH(bounded, 2) >= 0x32A1) {
        SH(bounded, 2) = 0x32A0;
        bounded = *(u8 *volatile *)(earlyScratch + 0x2F4);
    }
    if (SH(bounded, 2) < -0x32A0) SH(bounded, 2) = -0x32A0;
    H(*(u8 **)(earlyScratch + 0x2F4), 4) = 0;
    phase = 0xC0;
    if (SH(earlyScratch, 0x2BE) < 0) {
        phase = 0x40;
        *(s16 *)(*(u8 *volatile *)(earlyScratch + 0x2F4) + 6) = -0x2300;
    } else {
        *(s16 *)(*(u8 *volatile *)(earlyScratch + 0x2F4) + 6) = 0x2300;
    }
    ASSOCIATED[0x396] = 3;
    H(scratch, 0x2B4) = 0x7FFF;
    H(scratch, 0x2B8) = 0x7FFF;
    if (*(u32 *)(scratch + 0x334) & 0xFFFF) func_800729CC();
    selected0 = *(u8 *)(scratch + 0x2AD);
    {
        register u32 bytesFirst __asm__("$2") = (u8)((selected0 & 255) % 24U) * 1000;
        record = records + bytesFirst;
    }
    (scratch + record[0x398])[0x2CF] = 0;
    (scratch + (record[0x398] ^ 1))[0x2CF] = 1;
    func_800A4630();
    i = 0;
    resetMode = 5;
    resetByte = 0x2C;
    resetCursor = records + 0x77F;
    do {
        __asm__("" : "=r"(resetCursor) : "0"(resetCursor));
        if (scratch[0x2E1] != resetMode || resetCursor[3] == 0) {
            resetCursor[-1] = resetByte;
            resetCursor[0] = 0;
        }
        i++;
        resetCursor += 1000;
    } while (i < 22);
    selected1 = *(u8 *)(scratch + 0x2AD);
    {
        register u32 bytesSelected __asm__("$2") = (u8)((selected1 & 255) % 24U) * 1000;
        record = records + bytesSelected;
    }
    func_8005BA30(record, 0x1D, 0);
    ASSOCIATED[0x3B1] = 4;
    record[0x397] = 5;
    H(record, 2) = H(ASSOCIATED, 2);
    copiedZ = H(ASSOCIATED, 6);
    controlled = record[0x39A];
    W(record, 0x3A0) = 0;
    record[0x3AB] = phase;
    H(record, 6) = copiedZ;
    if (controlled == 0) {
        __asm__("" : "=r"(record) : "0"(record));
        helperX = SH(record, 2);
        helperSide = record[0x399];
        helperZ = SH(record, 6);
        target = -0x28F0;
        if (helperSide == 0) target = 0x28F0;
        phase = func_8005B36C(helperX, helperZ, target, 0);
    }
    record[0x3AA] = phase;
    func_8005B864((RecordView *)record, 0);
    shirt = record[0x38D];
    coordinates0 = ASSOCIATED;
    scratch[0x2A9] = shirt;
    scratch[0x2A8] = shirt;
    func_800676C4(0, SH(coordinates0, 2), SH(coordinates0, 6), 0);
    coordinates1 = ASSOCIATED;
    func_800676C4(1, SH(coordinates1, 2), SH(coordinates1, 6), 0);
    side0 = scratch + record[0x399] * 2;
    side0[0x31E] = side0[0x322];
    side1 = scratch + record[0x399] * 2;
    side1[0x31F] = side1[0x323];
    sideOther = scratch + (record[0x399] ^ 1) * 2;
    sideOther[0x31E] = sideOther[0x322];
    i = 0;
    choiceCursor = (u8 *)(record[0x399] * 2U + (u32)scratch + 0x322U);
    do {
        {
            u32 bytesChoice = (u8)(*choiceCursor % 24U) * 1000;
            other = records + bytesChoice;
        }
        if (record != other) break;
        choiceCursor++;
        i++;
    } while (i < 2);
    phase &= 255;
    helperDelta = (u32)func_8001E694(phase, 0xA00);
    H(other, 2) = H(record, 2) + helperDelta;
    helperDelta = (u32)func_8001E5A4(phase, 0xA00);
    H(other, 6) = H(record, 6) + helperDelta;
    opponent = scratch + (record[0x399] ^ 1) * 2;
    {
        u32 bytesOpponent = (u8)((opponent[0x322]) % 24U) * 1000;
        other = records + bytesOpponent;
    }
    opponentMode = *(u8 *)(scratch + 0x2E1);
    if ((opponentMode & 255) != 5 || other[0x39A] == 0) {
        helperDelta = (u32)func_8001E694(phase, 0x1000);
        H(other, 2) = H(record, 2) + helperDelta;
        helperDelta = (u32)func_8001E5A4(phase, 0x1000);
        H(other, 6) = H(record, 6) + helperDelta;
    }
    func_800512B8(record, 6);
    objectCursor = records + 0x61D0;
    i = 9;
    do {
        objectCursor[4] = 0;
        i--;
        objectCursor += 40;
    } while (i >= 0);
    func_8004ED68(0);
    func_8004ED68(1);
    func_80096050();
    scratch[0x1EC] = 0;
    func_80051810();
    func_80089BD8();
    records[0x88A4] = 1;
    H(scratch, 0x294) = 0;
    func_800171DC();
}
