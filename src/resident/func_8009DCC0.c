#include "common.h"
/* Old PsyQ matching uses PS1 low-five-bit hardware counts. Raw out-of-range
 * counts are not portable C. The masked reference remains the default on
 * other compilers and can be forced with WE3_PORTABLE_SHIFTS. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && \
    (__GNUC__ == 2) && !defined(WE3_PORTABLE_SHIFTS)
#define WE3_SHIFT_COUNT32(n) (n)
#else
#define WE3_SHIFT_COUNT32(n) ((u32)(n) & 31U)
#endif

/* Guest access views describe only consumed fields, not complete objects.
 * Position differences and their squared sum deliberately use low 32-bit
 * unsigned arithmetic before the PS1 signed comparison. The full side byte
 * remains separate from the hardware shift count: side 32 is nonzero. */
/* Compatible helper access view; no complete record layout is asserted. */
typedef struct {
    u16 unknown0, value2, unknown4, value6;
    u8 unknown8[0x38D - 8];
    u8 key38D;
    u8 unknown38E[0x3BC - 0x38E];
    u16 value3BC, value3BE;
    u8 unknown3C0[0x3E2 - 0x3C0];
    u8 value3E2, value3E3;
} Resident9E244View;

extern u8 D_800FF748[];
extern u32 func_8009E244(Resident9E244View *);
extern void func_8005E104(u8 *);
extern void func_8005E510(u8 *);
extern s32 func_8005346C(u8 *);
extern void func_8009F1BC(u8 *);

void func_8009DCC0(u8 *input)
{
    u8 *actor = input;
    u8 *scratch;
    u8 *records;
    register u8 *reference __asm__("$4");
    u8 *opposite;
    u8 *other;
    s32 z, value;
    register s32 recordX __asm__("$2");
    register u32 firstQuotient __asm__("$2");
    register u32 recordOffset __asm__("$2");
    u32 thresholdCompare;
    u32 side, id;
    u32 first;
    u32 earlySide;
    s32 threshold;
    s32 coordinate;
    register u32 rawThreshold __asm__("$2");
    s32 actionCoordinate;
    s32 dx;
    s32 dz;
    u32 square;
    u16 copyX;
    u16 copyZ;
    {
        u32 group = actor[0x398];

        records=D_800FF748;
        scratch=(u8 *)0x1F800000;
        if (*(u8 *)(0x1F8002CF + group) == 0) {
            id = actor[0x38D];
            if (id == *(u8 *)0x1F8002A9) {
                input[0x3E2] = 13;
                input[0x3E3] = 0;
                func_8009E244((Resident9E244View *)input);
                return;
            }
            if (id == *(u8 *)(0x1F80031E + actor[0x399] * 2)) {
                actor[0x3E2] = 11;
                actor[0x3E3] = 0;
            }
            id = (u32)(s32)*(s16 *)(actor + 2);
            if ((s32)id < 0) {
                value=(s32)id;
                __asm__("" : "=r"(value) : "0"(value));
                value=-value;
            } else {
                value=(s32)id;
            }
            if (value < 0x22E3) goto update;
            z = *(s16 *)(actor + 6);
            if (z < 0) z = -z;
            if (z >= 0xFF4) goto update;
            if (actor[0x399]) {
                if ((s32)id > 0) goto checkReference;
                goto update;
            } else {
                if ((s32)id >= 0) goto update;
checkReference:
                earlySide = actor[0x399];
                if ((earlySide != 0 || *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) >= -0x23E2) &&
                    (earlySide != 1 || *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) < 0x23E3)) {
update:
                    actor[0x3E2] = 11;
                    actor[0x3E3] = 0;
                }
            }
        }
    }
    side = actor[0x399];
    id = actor[0x38D];
    square = (u32)scratch + side * 2U;
    first=*(u8 *)(square + 0x31EU);
    if (id == first || id == scratch[0x241]) {
        if (scratch[0x2A9]) goto primary;
        if ((s16)*(u16 *)(scratch + 0x4E) < -255) goto secondary;
        value = *(s32 *)(*(u8 **)(scratch + 0x2F4) + 12);
        if (value < 0) value = (s32)(0U - (u32)value);
        if (value >= 0x1700) goto secondary;
primary:
        func_8005E510(actor);
        goto copyClear;
secondary:
        func_8005E104(actor);
copyClear:
        copyX = *(u16 *)(actor + 2);
        copyZ = *(u16 *)(actor + 6);
        actor[0x3E1] = 0;
        goto writeCopy;
    }
    if (id != *(u8 *)(square + 0x31FU)) goto unrelated;
    firstQuotient=first / 24U;
    __asm__("" : "=r"(firstQuotient) : "0"(firstQuotient));
    id=firstQuotient * 24U;
    id=first - id;
    id &= 255U;
    recordOffset=id * 1000U;
    first=(u32)records + recordOffset;
    id=*(u16 *)(scratch + 0x3E);
    recordX=*(s16 *)((u8 *)first + 2);
    coordinate=(s16)id;
    if (side) recordX=-recordX;
    first=(u32)(recordX - 512);
    __asm__("" : "=r"(actor) : "0"(actor), "r"(first));
    if (actor[0x399]) {
        threshold = -0xFE2;
        if (-coordinate >= (s32)first) threshold = -0x17E2;
    } else {
        thresholdCompare=coordinate < (s32)first;
        threshold = -0xFE2;
        if (!thresholdCompare) threshold = -0x17E2;
    }
    side = actor[0x399];
    opposite=(u8 *)((u32)scratch + (side ^ 1U) * 2U);
    recordOffset=((opposite[0x31E] % 24) & 255) * 1000U;
    other=(u8 *)((u32)records + recordOffset);
    if (!scratch[0x2A9]) {
        if (*(u32 *)(scratch + 0x2B0) == 1) {
            reference = *(u8 **)(scratch + 0x2F4);
            dx=*(s16 *)(actor + 2);
            id=(u32)(s32)*(s16 *)(reference + 2);
            dx -= (s32)id;
            square = (u32)dx * (u32)dx;
            dz=*(s16 *)(actor + 6);
            id=(u32)(s32)*(s16 *)(reference + 6);
            dz -= (s32)id;
            id=square + (u32)dz * (u32)dz;
            if ((s32)id <= 0x3FFFF) goto action;
            z = (s16)*(u16 *)(scratch + 0x100);
            if (z < 0) z = -z;
            if (z >= 0x12F4) goto fallback;
            rawThreshold=*(u16 *)(scratch + 0xFE);
            __asm__("" : "=r"(rawThreshold) : "0"(rawThreshold));
            actionCoordinate=(s16)rawThreshold;
            rawThreshold=(u32)threshold << 16;
            __asm__("" : "=r"(rawThreshold) : "0"(rawThreshold));
            id=(u32)((s32)rawThreshold >> 16);
            if (side) goto compareReversed;
            goto compareNormal;
        }
        if (func_8005346C(actor)) {
            copyX = *(u16 *)(actor + 2);
            copyZ = *(u16 *)(actor + 6);
            __asm__("" : "=r"(copyX) : "0"(copyX));
            actor[0x3E1] = 0;
            goto writeCopy;
        }
        goto fallback;
    }
    dx=*(s16 *)(actor + 2);
    id=(u32)(s32)*(s16 *)(other + 2);
    dx -= (s32)id;
    square = (u32)dx * (u32)dx;
    dz=*(s16 *)(actor + 6);
    id=(u32)(s32)*(s16 *)(other + 6);
    dz -= (s32)id;
    id=square + (u32)dz * (u32)dz;
    square=side & 255U;
    if ((s32)id <= 0x3FFFF ||
        (((s32)scratch[0x3D0] >> WE3_SHIFT_COUNT32(square)) & 1)) goto action;
    id=*(u32 *)(scratch + 0x2F4);
    z = *(s16 *)((u8 *)id + 6);
    if (z < 0) z = -z;
    if (z >= 0x14F4) goto fallback;
    rawThreshold=(u32)threshold << 16;
    __asm__("" : "=r"(rawThreshold) : "0"(rawThreshold));
    actionCoordinate=*(s16 *)((u8 *)id + 2);
    id=(u32)((s32)rawThreshold >> 16);
    if (!square) goto compareNormal;
compareReversed:
    recordX=-actionCoordinate;
    thresholdCompare=recordX < (s32)id;
    if (thresholdCompare) goto action;
    goto fallback;
compareNormal:
    thresholdCompare=actionCoordinate < (s32)id;
    if (!thresholdCompare) goto fallback;
action:
    other=actor;
    actor[0x3E1] = 0;
    func_8005E510(other);
    copyX = *(u16 *)(actor + 2);
    copyZ = *(u16 *)(actor + 6);
writeCopy:
    *(u16 *)(actor + 0x3BC) = copyX;
    *(u16 *)(actor + 0x3BE) = copyZ;
    return;
fallback:
    if (((actor[0x38D] % 22) & 255) == *(s32 *)(scratch + 0x290) % 22) {
        func_8009F1BC(actor);
        actor[0x39C] = 1;
        *(u16 *)(actor + 0x3D8) = *(u16 *)(actor + 0x3D4);
    } else {
        id=actor[0x396];
        *(u16 *)(actor + 0x3D6) = 0;
        actor[0x39C] = 0;
        if (id != 7) {
            copyX = *(u16 *)(actor + 2);
            copyZ = *(u16 *)(actor + 6);
            *(u16 *)(actor + 0x3BC) = copyX;
            *(u16 *)(actor + 0x3BE) = copyZ;
        }
    }
    scratch[0x28C] = *(u16 *)(actor + 0x3D4) >> 12;
    return;
unrelated:
    func_8009F1BC(actor);
}
