#include "types.h"

/* The native scratch addresses and 1000-byte pool records are observed
 * access views; the complete record layouts and historical types are unknown. */
#ifdef WE3_800A0B60_REFERENCE
typedef u16 AccessU16 __attribute__((__may_alias__));
typedef s16 AccessS16 __attribute__((__may_alias__));
extern u8 *reference_scratch;
extern u8 *reference_other;
#define SCRATCH_BASE reference_scratch
#define SCRATCH_OTHER reference_other
#define NATIVE_REG(r)
#define TIE(dst,src) ((dst) = (src))
static s32 reference_signed_word(u32 value)
{
    return value <= 0x7FFFFFFFU ? (s32)value : -1 - (s32)(0xFFFFFFFFU - value);
}
#define SIGNED_WORD(value) reference_signed_word(value)
#else
typedef u16 AccessU16;
typedef s16 AccessS16;
#define SCRATCH_BASE ((u8 *)0x1F800000)
#define SCRATCH_OTHER (*(u8 **)(scratch + 0x2F4))
#define NATIVE_REG(r) __asm__(r)
/* Initialized tied values preserve measured register lifetimes; each is an
 * ordinary identity assignment in the reference form and emits no code. */
#define TIE(dst,src) __asm__("" : "=r"(dst) : "0"(src))
#define SIGNED_WORD(value) ((s32)(value))
#endif

extern u8 D_800FF748[];
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);

/* Existing guest record/scratch access views; native contracts provisional. */
void func_800A0B60(u8 *record, s16 *outX, s16 *outZ)
{
    u8 *scratch = SCRATCH_BASE;
    u8 *records = D_800FF748;
    u8 *associated;
    u8 status, side;
    u32 phase0, phase1;
    /* This adjustment survives the angle and component calls. */
    register s32 adjust NATIVE_REG("$16");
    s16 direction;
    s32 x, z, dx, dz, component, initialValue;
    register s32 magnitude;
    u32 squareX, squareZ, distance;
    s16 initial;

    if (scratch[0x30B] == 5) return;
    status = scratch[0x2FF + record[0x398]];
    adjust = 0;
    switch (status) {
    case 0:
        break;
    case 1:
        side = record[0x399];
        if ((side == 0 && *(AccessS16 *)(SCRATCH_OTHER + 2) >= 0xBC1) ||
            (side == status && *(AccessS16 *)(SCRATCH_OTHER + 2) < -0xBC0)) {
    case 2:
            adjust = 1;
        }
        break;
    }
    side = record[0x399];
    {
        u8 *entry = scratch;
        entry += side * 2;
        associated = records + (u8)(entry[0x31E] % 24U) * 1000;
    }
    direction = -1;
    if (side == 0) direction = 1;
    x = *(AccessS16 *)(associated + 2);
    dx = x - *outX;
    squareX = (u32)((long long)dx * dx);
    z = *(AccessS16 *)(associated + 6);
    dz = z - *outZ;
    squareZ = (u32)((long long)dz * dz);
    distance = squareX + squareZ;
    switch (record[0x3E3]) {
    case 0:
        if (record[0x38D] != scratch[5]) goto finish;
        if (distance > 0x50FFFFU) goto finish;
        {
            phase0 = (u8)func_8005B36C(x, z, *(AccessS16 *)(record + 2), *(AccessS16 *)(record + 6));
            component = func_8001E694(phase0, 0x800);
            *(AccessU16 *)outX = *(AccessU16 *)(associated + 2) + (u32)component;
            component = func_8001E5A4(phase0, 0x800);
            *(AccessU16 *)outZ = *(AccessU16 *)(associated + 6) + (u32)component;
            record[0x3E2] = 11;
            record[0x3E3] = 1;
        }
        break;
    case 1:
        phase1 = (u8)func_8005B36C(x, z, *(AccessS16 *)(record + 2), *(AccessS16 *)(record + 6));
        component = func_8001E694(phase1, 0x800);
        *(AccessU16 *)outX = *(AccessU16 *)(associated + 2) + (u32)component;
        component = func_8001E5A4(phase1, 0x800);
        {
            u16 zvalue = *(AccessU16 *)(associated + 6) + (u32)component;
            /* Reuse the component result register for the byte check. */
            register u32 check NATIVE_REG("$2") = (u8)adjust;

            *(AccessU16 *)outZ = zvalue;
            if (check != 0 && direction * *(AccessS16 *)(record + 2) < direction * *(AccessS16 *)(associated + 2)) {
                component = func_8001E694(phase1, 0x800);
                *(AccessU16 *)outX = *(AccessU16 *)(associated + 2) + (u32)((long long)component * direction);
            }
        }
        record[0x3E2] = 11;
        record[0x3E3] = record[0x3E3];
        if (record[0x38D] != scratch[5]) {
            record[0x3E2] = 11;
            goto clear;
        }
        break;
    case 2: {
        s32 otherDx = x - *(AccessS16 *)(record + 2);
        u32 otherSquareX = (u32)((long long)otherDx * otherDx);
        s32 otherDz = z - *(AccessS16 *)(record + 6);
        u32 otherSquareZ = (u32)((long long)otherDz * otherDz);
        if (SIGNED_WORD(otherSquareX + otherSquareZ) <= 0xFFFFF || record[0x38D] != scratch[5]) {
            record[0x3E2] = 11;
            record[0x3E3] = 0;
        }
        {
            register u32 value = scratch[0x2FC];
            if (value == 0) goto finish;

            value = 17;
            record[0x3E2] = value;
            goto clear;
        }
    }
    }
    goto finish;
clear:
    record[0x3E3] = 0;
finish:
    initialValue = *outX;
    if (initialValue < 0) {
        TIE(magnitude, initialValue);
        magnitude = -magnitude;
    } else {
        magnitude = initialValue;
    }
    if (magnitude >= 0x2E09) {
        initial = 0x2E08;
        if (initialValue < 0) initial = -0x2E08;
        *outX = initial;
    }
}
