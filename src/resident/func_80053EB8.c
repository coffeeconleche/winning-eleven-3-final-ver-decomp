#include "common.h"

extern u8 D_800FF748[];
extern s16 scratchF8 __asm__("0x1F8000F8");
extern s16 scratchFC __asm__("0x1F8000FC");
extern s16 scratch31C __asm__("0x1F80031C");
extern s16 scratch36 __asm__("0x1F800036");
extern s16 scratch66 __asm__("0x1F800066");
extern u8 scratch2A9 __asm__("0x1F8002A9");
extern u8 *scratch2F4 __asm__("0x1F8002F4");
extern u32 scratch290 __asm__("0x1F800290");
extern void func_800676C4(u32, s16, s16, u8);
extern u32 func_800484B8(u32, u32, u32);
extern void func_800512B8(u8 *, u32);
extern s32 func_80052C6C(u8 *);
/* Compatible storage-free partial view of the existing 52D90 definition. */
typedef struct {
    u8 unknown000[0x38D];
    u8 byte38D;
    u8 unknown38E[0xB];
    u8 byte399;
    u8 unknown39A;
    u8 byte39B;
    u8 unknown39C[4];
    u32 word3A0;
    u8 unknown3A4[0x24];
    s16 half3C8;
} Resident3EF94View;
extern u8 func_80052D90(Resident3EF94View *);
extern s32 func_8005CE14(u32), func_800494C0(u8 *);
extern s32 abs(s32);

#define BYTE(n) scratch[n]
#define UHALF(n) (*(u16 *)(scratch + (n)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))
#define X(p) (*(s16 *)((p) + 2))
#define Z(p) (*(s16 *)((p) + 6))
#define SQUARE(n) ((u32)(n) * (u32)(n))

/* Valid mapped/aligned record and scratch views are prerequisites. Distances
 * intentionally retain the native low32 square/sum, including wraparound;
 * signed comparisons below interpret those bitpatterns as the target does.
 * Reached helper paths must be nontrapping: 484B8 -> 484F8 -> 4BAA4 has a
 * native DIVU/BREAK7 ground-contact fault when state1 reaches division with
 * scratchB8 == -1. No extra guard or default is added to hide that native trap.
 * Helper formal declarations agree with the existing separately compiled C;
 * signed arguments/results are narrowed or reinterpreted at their actual use. */
s32 func_80053EB8(u8 *actor)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *bank = D_800FF748;
    u8 *primary, *opposite, *table;
    u32 control = BYTE(0x2CF + actor[0x398]);
    s16 savedX, savedZ;
    s32 ax, bx, originalX, heading, delta;
    s32 queryX;
    u32 selfDistance, oppositeDistance, primaryDistance, distance;
    u32 side;
    s32 forward;

    if (control == 1 && scratch31C < 17) return 1;
    if (scratch2A9) return 1;
    if (scratch31C < 9) return 1;
    if (scratch2F4[0x3B2]) return 1;
    if (scratch290 & 3) return 1;

    savedX = scratchF8;
    savedZ = scratchFC;
    selfDistance = SQUARE(X(actor) - savedX) + SQUARE(Z(actor) - savedZ);
    if (!control) {
        if (SQUARE(X(actor) - scratch36) + SQUARE(Z(actor) - scratch66) + 0x40000U >= selfDistance)
            return 1;
    }

    queryX = (s16)UHALF(0x2B4);
    if (queryX != 0x7FFF)
        func_800676C4(actor[0x399], queryX, (s16)UHALF(0x2B6), 0);
    else
        func_800676C4(actor[0x399], (s16)UHALF(0x46), (s16)UHALF(0x76), 0);
    side = actor[0x399];
    table = scratch + side * 2;
    primary = bank + (u8)(table[0x322] % 24U) * 1000;
    if (actor[0x38D] == primary[0x38D])
        primary = bank + (u8)(table[0x323] % 24U) * 1000;
    {
        u8 *oppositeField = scratch;
        oppositeField += (side ^ 1) * 2;
        opposite = bank + (u8)(oppositeField[0x31E] % 24U) * 1000;
    }
    func_800484B8(X(opposite), Z(opposite), *(u16 *)(opposite + 0x3A0));
    oppositeDistance = SQUARE(X(opposite) - (s16)UHALF(0xF8)) +
        SQUARE(Z(opposite) - (s16)UHALF(0xFC));

    {
        u8 *actorField = scratch;
        actorField += actor[0x399] * 2;
        if (actor[0x38D] == actorField[0x31E]) {
            func_800484B8(X(primary), Z(primary), *(u16 *)(actor + 0x3A0));
            ax = X(primary);
            bx = (s16)UHALF(0xF8);
            primaryDistance = SQUARE(ax - bx) + SQUARE(Z(primary) - (s16)UHALF(0xFC));
            if (primaryDistance + 0x90000U < selfDistance) {
                if (primaryDistance < oppositeDistance ||
                    (actor[0x399] ? -ax < -bx : ax < bx)) {
                    if (oppositeDistance < selfDistance) goto switchPrimary;
                    {
                        s32 projectedX = (s16)UHALF(0xF8);
                        ax = X(primary);
                        if (actor[0x399]) { ax = -ax; projectedX = -projectedX; }
                        if (ax < projectedX) goto switchPrimary;
                    }
                    if (selfDistance <= 0x23FFFFU) {
                        u8 *current = CURRENT;
                        /* Preserve the actual pointer for the native field reloads. */
                        __asm__("" : "=r"(actor) : "0"(actor));
                        heading = current[0x3A4];
                        delta = ((actor[0x399] << 7) - heading) & 255;
                        if ((u32)delta > 128 ? ((heading - (actor[0x399] << 7)) & 255) >= 80 : delta >= 80) {
                            s32 actorX = X(actor);
                            originalX = savedX;
                            if (actor[0x399]) {
                                originalX = -originalX;
                                if (originalX < -actorX) goto switchPrimary;
                            } else if (originalX < actorX) goto switchPrimary;
                        }
                    }
                }
            }
            goto keepPrimary;

switchPrimary:
            {
                u8 *field = scratch;
                field += actor[0x399] * 2;
                field[0x31E] = primary[0x38D];
            }
            {
                u8 *field = scratch;
                field += actor[0x399] * 2;
                field[0x31F] = actor[0x38D];
            }
            func_800512B8(primary, 1);
            UHALF(0xF8) = savedX;
            UHALF(0xFC) = savedZ;
            if (func_80052C6C(primary) & 255) return 1;
            if (!BYTE(0x2A9) && (actor[0x396] == 27 || actor[0x396] == 1)) {
                primary[0x396] = 27;
                primary[0x397] = 0;
                *(s16 *)(primary + 0x3C2) = 255;
            } else {
                primary[0x396] = 15;
                primary[0x397] = 0;
            }
            return 0;

keepPrimary:
            {
                s32 candidateX = X(primary);
                forward = actor[0x399] ? -candidateX < -0x23E1 : candidateX < -0x23E1;
            }
            if (forward && abs(Z(primary)) >= 0x12F4) {
                if (BYTE(0x2A9)) goto afterPrimary;
                if ((s16)UHALF(0x2B4) != 0x7FFF) goto afterOpposite;
                if (selfDistance > 0xFFFFU || selfDistance >= oppositeDistance) goto afterPrimary;
                distance = SQUARE(X(actor) - X(CURRENT)) + SQUARE(Z(actor) - Z(CURRENT));
                if ((s32)distance > 0x3FFFF) goto afterPrimary;
            }
            if (!(func_80052D90((Resident3EF94View *)primary) & 255) && primary[0x396] != 7 &&
                primary[0x396] != 23 && primary[0x396] != 0) {
                primary[0x396] = 1;
                primary[0x397] = 0;
            }
        }
    }

afterPrimary:
    if ((s16)UHALF(0x2B4) == 0x7FFF && actor[0x396] != 15 &&
        (oppositeDistance < 0x200U || selfDistance <= 0xFFFFFU) &&
        !(func_80052D90((Resident3EF94View *)opposite) & 255)) {
        if (oppositeDistance < selfDistance) {
            UHALF(0xF8) = savedX;
            UHALF(0xFC) = savedZ;
            return 0;
        }
    }
afterOpposite:
    if (selfDistance > 0x23FFFFU) goto restore;
    {
        s32 actorX = X(actor);
        if (actor[0x399] ? -actorX < -0x23E2 : actorX < -0x23E2) {
            primary = bank + (u8)((u8)func_8005CE14(actor[0x38D]) % 24U) * 1000;
            if (actor[0x38D] == primary[0x38D]) goto restore;
            distance = SQUARE(X(primary) - X(CURRENT)) + SQUARE(Z(primary) - Z(CURRENT));
            if ((s32)distance > 0x400000) goto restore;
            func_800484B8(X(primary), Z(primary), *(u16 *)(primary + 0x3A0));
            primaryDistance = SQUARE(X(primary) - (s16)UHALF(0xF8)) +
                SQUARE(Z(primary) - (s16)UHALF(0xFC));
            if (primary[0x396] == 0x9D && primaryDistance <= 0x3FFFFU) {
                if (*(s16 *)(CURRENT + 0x3DC)) goto setActorState;
                if ((u32)func_800494C0(primary) > 0x100000U) goto setActorState;
            }
            if (BYTE(0x2FC)) goto setActorState;
            if (SQUARE(X(primary) - (s16)UHALF(0xF8)) +
                SQUARE(Z(primary) - (s16)UHALF(0xFC)) >= selfDistance &&
                primaryDistance > 0x3FFFFU) goto updateActor;

setActorState:
            UHALF(0xF8) = savedX;
            UHALF(0xFC) = savedZ;
            actor[0x396] = 27;
            actor[0x397] = 24;
            return 1;
updateActor:
            func_800512B8(actor, 1);
        }
    }
restore:
    UHALF(0xF8) = savedX;
    UHALF(0xFC) = savedZ;
    return 1;
}
