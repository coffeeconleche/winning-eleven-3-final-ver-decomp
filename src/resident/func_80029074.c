#include "common.h"
/* Partial views of existing aligned actor/scratch storage; no storage is allocated. */
#define FIELD(T, P, O) (*(T *)((u8 *)(P) + (O)))
typedef struct {
    u8 pad000[2];
    s16 signedValue;             /* 0x002 */
    u8 pad004[0x394];
    u8 selector;                 /* 0x398 */
    u8 mode;                     /* 0x399 */
    u8 pad39A[0x28];
    u16 status;                  /* 0x3C2 */
    u8 pad3C4[0x10];
    u16 mask;                    /* 0x3D4 */
} RecordView;
typedef struct {
    u8 unknown[2];
    s16 half2;
    u8 unknown4[2];
    s16 half6;
    u8 unknown8[0x38A];
    u8 byte392;
    u8 unknown393[5];
    u8 byte398;
    u8 unknown399[0x1B];
    u8 byte3B4;
} Resident4840CView;

extern s32 func_8001E6B8(s32);
extern void func_80029928(u8 *), func_80029F30(u8 *,u32,u32);
extern void func_8002A7D8(RecordView *), func_8004840C(Resident4840CView *);
extern void func_8002A83C(u8 *,u32),func_8002B38C(u8 *),func_8003F7A4(u8 *);
extern u32 func_8002AFE0(u8 *,u32);
extern void func_800479B8(u8 *,u32),func_80047F6C(u8 *,u32),func_800498AC(u8 *);
extern s32 func_8005385C(u8 *,u32),func_80053B44(u8 *);
extern void func_80054A1C(u8 *);
extern u32 func_8005B36C(s32,s32,s32,s32),func_8005B7CC(u32,u32,u32);
extern void func_8005B908(u8 *),func_8005BA30(u8 *,u32,u32),func_8005BA78(u8 *,u32,u32);
extern u32 func_8005BD1C(u8 *);
extern u8 D_800C6C04[],D_800C6C44[];

/* Complete byte state domain: cases 0..9, with case 6/default using the shared
 * final callbacks. Unsigned word counters saturate; half/byte stores wrap.
 * The sole register home carries an initialized actor pointer into 5385C.
 * The empty scheduling boundary retains the real state-store/callback epoch.
 * Neither aid emits an instruction, adds storage, or asserts a hidden input. */
void func_80029074(u8 *actor) {
    u8 *scratch = (u8 *)0x1F800000;
    s32 bias;
    s32 reset_class;
    u32 sample5;
    u32 sample7;
    u32 sample9;
    u16 updated_half;
    u32 counter5;
    u32 counter7;
    u32 counter8;
    u32 counter9;
    u32 decreased_counter;
    u32 turn_step;
    u8 increment1;
    u8 increment2;
    u32 entry_state;
    u32 heading9;
    u8 next_state;
    u32 adjusted_heading9;

    FIELD(u8, actor, 0x3A7) = 1;
    entry_state = FIELD(u8, actor, 0x397);
    FIELD(u16, actor, 0x3AE) = (u16) (FIELD(u16, actor, 0x3AE) - 2);
    switch (entry_state) {
    case 0:
        FIELD(u8, actor, 0x3D1) = 2;
        if ((FIELD(u8, actor, 0x39A) == 0) || (FIELD(s16, actor, 0x3C2) >= 2)) {
            FIELD(s16, actor, 0x3C2) = 0;
        }
        FIELD(u16, actor, 0x3C6) = 4U;
        FIELD(u8, actor, 0x3B1) = 0;
        FIELD(u8, actor, 0x3B0) = 0U;
        if (FIELD(u8, actor, 0x38D) == FIELD(u8, scratch, 0x2A8)) {
            if (FIELD(u32, actor, 0x3A0) != 0) {
                func_8005BA78(actor, 0x26, FIELD(u8, actor, 0x390));

            } else {
                if (FIELD(u16, actor, 0x38E) != 1) {
                    func_8005BA30(actor, 1, 0);
                }
            }
            next_state = 2;
        } else {
            func_80054A1C(actor);
            next_state = 1;
        }
        FIELD(u8, actor, 0x397) = next_state;
        /* Publish the selected state before preparing the next callback. */
        __asm__("");
        func_8005BD1C(actor);
        FIELD(u8, actor, 0x3A4) = (u8) FIELD(u8, actor, 0x3AA);
        break;
    case 1:
        func_8005BD1C(actor);
        if (FIELD(u16, actor, 0x3D4) & FIELD(u16, scratch, 0x12 + FIELD(u8, actor, 0x398) * 2)) {
            FIELD(u16, actor, 0x3C6) = (u16) (FIELD(u16, actor, 0x3C6) + 2);
        }
        func_8002A7D8((RecordView *)actor);
        func_8004840C((Resident4840CView *)actor);
        {
            u8 *operation_record;
            u32 heading;
            if ((u32)(((s32)func_8005B36C(FIELD(s16, actor, 0x2), FIELD(s16, actor, 0x6), FIELD(s16, scratch, 0x3E), FIELD(s16, scratch, 0x6E)) - (FIELD(u8, actor, 0x399) << 7)) & 255) >= 129U) {
                heading = func_8005B36C(FIELD(s16, actor, 0x2), FIELD(s16, actor, 0x6), FIELD(s16, scratch, 0x3E), FIELD(s16, scratch, 0x6E));
                operation_record = actor;
                if ((((FIELD(u8, actor, 0x399) << 7) - (s32)heading) & 255) < 33) goto near_heading;
                goto far_heading;
            }
            heading = func_8005B36C(FIELD(s16, actor, 0x2), FIELD(s16, actor, 0x6), FIELD(s16, scratch, 0x3E), FIELD(s16, scratch, 0x6E));
            operation_record = actor;
            if ((((s32)heading - (FIELD(u8, actor, 0x399) << 7)) & 255) < 33) {
    near_heading:
                func_800479B8(operation_record, 1);
            } else {
    far_heading:
                func_80047F6C(actor, 1);
            }
        }
        {
        register u8 *test_record __asm__("$4") = actor;
        increment1 = FIELD(u8, actor, 0x3B0) + 1;
        FIELD(u8, actor, 0x3B0) = increment1;
        if (((u32) (increment1 & 0xFF) < 0x3DU) || (FIELD(u8, actor, 0x38D) == FIELD(u8, scratch, 0x2A9))) {
            if (func_8005385C(test_record, 4) != 0) {
                if (!(FIELD(u16, actor, 0x3D4) & FIELD(u16, scratch, 0x12 + FIELD(u8, actor, 0x398) * 2))) goto finish_action;
                if ((s16) FIELD(u16, actor, 0x3C6) >= 8) goto finish_action;

            } else {
                func_8003F7A4(actor);
            }
        } else {
            reset_class = 1;
            goto reset_state;
        }
        }
        break;
    case 2:
        FIELD(u8, actor, 0x3D1) = 2;
        func_8005BD1C(actor);
        if (FIELD(u32, actor, 0x3A0) != 0) {
            func_8004840C((Resident4840CView *)actor);
            func_800479B8(actor, 1);
        }
        increment2 = FIELD(u8, actor, 0x3B0) + 1;
        FIELD(u8, actor, 0x3B0) = increment2;
        if (((u32) (increment2 & 0xFF) < 0x21U) || (FIELD(u8, actor, 0x38D) == FIELD(u8, scratch, 0x2A9))) {
            if ((FIELD(u16, actor, 0x3D4) & FIELD(u16, scratch, 0x12 + FIELD(u8, actor, 0x398) * 2)) && (updated_half = FIELD(u16, actor, 0x3C6) + 2, FIELD(u16, actor, 0x3C6) = updated_half, (((s16) updated_half < 8) != 0))) {

            } else {
                goto finish_action;
            }
        } else {
            reset_class = 0x18;
            goto reset_state;
        }
        break;
    case 3:
        func_8005BD1C(actor);
        if (FIELD(u16, actor, 0x3D4) & FIELD(u16, scratch, 0x12 + FIELD(u8, actor, 0x398) * 2)) {
            FIELD(u16, actor, 0x3C6) = (u16) (FIELD(u16, actor, 0x3C6) + 2);
        }
        func_8002A7D8((RecordView *)actor);
        FIELD(u8, actor, 0x3AA) = func_8005B7CC(FIELD(u8, actor, 0x3AB), FIELD(u8, actor, 0x3AA), 0xA);
        if (FIELD(u8, actor, 0x390) == 0x1A) {
            if (func_80053B44(actor) != 0) {
                s32 scale = FIELD(s16, actor, 0x3C8);
                u8 *call_record;
                if (scale >= 0x101) {
                    s32 random = func_8001E6B8(4);
                    call_record = actor;

                    bias = random + 5;
                } else {
                    call_record = actor;

                    bias = 4;

                }
                {
                    u32 direction = func_8002AFE0(call_record, bias) & 255;
                    direction = func_8005B7CC(direction, FIELD(u8, actor, 0x3AA), 48) & 255;
                    func_80029F30(actor, (u16)FIELD(s16, actor, 0x3C8), direction);
                }
            }
            if ((FIELD(u8, actor, 0x39B) != 0) && (func_8001E6B8(2) != 0)) {
                FIELD(u8, actor, 0x396) = 0x14;
                FIELD(u8, actor, 0x397) = 0x10U;
            } else {
                FIELD(u8, actor, 0x397) = 4U;
                FIELD(u8, actor, 0x3AB) = (u8) FIELD(u8, actor, 0x3AA);
            }
        }
        break;
    case 4:
        func_8005BD1C(actor);
        FIELD(u32, actor, 0x3A0) = (u32) D_800C6C04[FIELD(u8, actor, 0x390)];
        if (FIELD(u8, actor, 0x390) == 0x2B) {
            func_8005BA30(actor, 1, 0);
            reset_class = 0x18;
reset_state:
            FIELD(u8, actor, 0x396) = reset_class;
            FIELD(u8, actor, 0x397) = 0U;
        }
        break;
    case 5:
        func_8005BD1C(actor);
        func_8002A7D8((RecordView *)actor);
        if (FIELD(u16, actor, 0x3D4) & FIELD(u16, scratch, 0x12 + FIELD(u8, actor, 0x398) * 2)) {
            FIELD(u16, actor, 0x3C6) = (u16) (FIELD(u16, actor, 0x3C6) + 2);
        }
        if (FIELD(u8, actor, 0x390) == 9) {
            if (func_80053B44(actor) != 0) {
                sample5 = (func_8001E6B8(0x10) + 0xB8) & 0xFFFF;
                func_80029F30(actor, sample5, func_8002AFE0(actor, 3) & 0xFF);
            }
            if ((FIELD(u8, actor, 0x39B) != 0) && (func_8001E6B8(2) != 0)) {
                FIELD(u8, actor, 0x396) = 0x14;
                FIELD(u8, actor, 0x397) = 0x10U;
            }
        }
        if (FIELD(u8, actor, 0x390) == 0x16) {
            FIELD(u8, actor, 0x396) = 0x18;
            FIELD(u8, actor, 0x397) = 0U;
        }
        FIELD(u8, actor, 0x3AA) = func_8005B7CC(FIELD(u8, actor, 0x3AB), FIELD(u8, actor, 0x3AA), 0xA);
        if ((u8) FIELD(u8, actor, 0x390) >= 0xAU) {
            counter5 = FIELD(u32, actor, 0x3A0);
            if (counter5 < 0x13U) goto clear_counter;
            decreased_counter = counter5 - 0x12;
            goto store_counter;
        }
        break;
    case 7:
        func_8005BD1C(actor);
        if (FIELD(u16, actor, 0x3D4) & FIELD(u16, scratch, 0x12 + FIELD(u8, actor, 0x398) * 2)) {
            FIELD(u16, actor, 0x3C6) = (u16) (FIELD(u16, actor, 0x3C6) + 2);
        }
        FIELD(u8, actor, 0x3AA) = func_8005B7CC(FIELD(u8, actor, 0x3AB), FIELD(u8, actor, 0x3AA), 0xA);
        if ((FIELD(u8, actor, 0x390) == 4) && (func_80053B44(actor) != 0)) {
            FIELD(u8, actor, 0x3B1) = 0;
            sample7 = (func_8001E6B8(0x10) + 0xB8) & 0xFFFF;
            func_80029F30(actor, sample7, func_8002AFE0(actor, 5) & 0xFF);
            FIELD(u16, FIELD(u8 *, scratch, 0x2F4), 0x3C8) = 0;
        }
        if (FIELD(u8, actor, 0x390) == 0x10) {
            FIELD(u8, actor, 0x396) = 0x18;
            FIELD(u8, actor, 0x397) = 0U;
        }
        if ((u8) FIELD(u8, actor, 0x390) >= 5U) {
            counter7 = FIELD(u32, actor, 0x3A0);
            if (counter7 < 0x11U) {
                FIELD(u32, actor, 0x3A0) = 0U;
            } else {
                FIELD(u32, actor, 0x3A0) = (u32) (counter7 - 0x10);
            }
        }
        if ((u8) FIELD(u8, actor, 0x390) >= 6U) {
            FIELD(u8, actor, 0x3AA) = func_8005B7CC(FIELD(u8, actor, 0x3AB), FIELD(u8, actor, 0x3AA), 2);
        }
        break;
    case 8:
        func_8005BD1C(actor);
        counter8 = FIELD(u32, actor, 0x3A0);
        if (counter8 < 0x13U) {
            FIELD(u32, actor, 0x3A0) = 0U;
        } else {
            FIELD(u32, actor, 0x3A0) = (u32) (counter8 - 0x12);
        }
        if (FIELD(u8, actor, 0x3D0) == 0) {
finish_action:
            func_80029928(actor);
        }
        break;
    case 9:
        func_8005BD1C(actor);
        if (FIELD(u16, actor, 0x3D4) & FIELD(u16, scratch, 0x12 + FIELD(u8, actor, 0x398) * 2)) {
            FIELD(u16, actor, 0x3C6) = (u16) (FIELD(u16, actor, 0x3C6) + 2);
        }
        turn_step = D_800C6C44[FIELD(u8, actor, 0x390)];

        {
            u32 flag = FIELD(u8, actor, 0x3AC);
            heading9 = FIELD(u8, actor, 0x3AB);
            if (flag != 0) adjusted_heading9 = heading9 - turn_step;
            else adjusted_heading9 = heading9 + turn_step;
        }
        FIELD(u8, actor, 0x3AA) = adjusted_heading9;
        if ((FIELD(u8, actor, 0x390) == 7) && (func_80053B44(actor) != 0)) {
            FIELD(u8, actor, 0x3B1) = 0;
            sample9 = (func_8001E6B8(0x10) + 0xA0) & 0xFFFF;
            func_80029F30(actor, sample9, func_8002AFE0(actor, 8) & 0xFF);
            FIELD(u16, FIELD(u8 *, scratch, 0x2F4), 0x3C8) = 0;
        }
        if (FIELD(u8, actor, 0x390) == 0x1A) {
            FIELD(u8, actor, 0x396) = 0x18;
            FIELD(u8, actor, 0x397) = 0U;
        }
        if ((u8) FIELD(u8, actor, 0x390) >= 8U) {
            counter9 = FIELD(u32, actor, 0x3A0);
            if (counter9 < 0x13U) {
clear_counter:
                FIELD(u32, actor, 0x3A0) = 0U;
            } else {
                decreased_counter = counter9 - 0x12;
store_counter:
                FIELD(u32, actor, 0x3A0) = decreased_counter;
            }
        }
        break;
    }
    func_8002B38C(actor);
    func_8002A83C(actor, (u8) FIELD(u16, actor, 0x3C6));
    func_8005B908(actor);
    func_800498AC(actor);
}
