#include "common.h"

typedef struct {
    u16 unknown0;
    u16 value2;
    u16 value4;
    u16 value6;
    u8 unknown8[0x3BC - 8];
    u16 value3BC;
    u16 value3BE;
} Resident9F554View;

extern u8 D_800FF748[];
extern u8 *reference_position __asm__("0x1F8002F4");
extern u8 initial_id __asm__("0x1F8002AD");
extern u32 func_8007BA04(u8 *);
extern void func_8005A85C(u8 *, s16 *, s16 *);
extern s16 func_8005A76C(s32, s32, s16);
extern u32 func_8009F554(Resident9F554View *, u32, u32);
extern void func_800A3730(void), func_8009F574(void);

void func_800A71FC(void)
{
    s16 x, z;
    u8 *reference = reference_position;
    u8 *records = D_800FF748;
    u8 *scratch;
    u32 initial_side;
    register u32 side_of_reference __asm__("$16");
    register u32 group __asm__("$19");
    /* Model s5 as unavailable while capturing the initialized reference.
     * The empty constraint brings its save forward and leaves scratchpad
     * setup in the selector branch delay slot. It emits no instructions. */
    __asm__("" : "=r"(reference) : "0"(reference) : "$21");
    initial_side = *(s16 *)(reference + 2) < 1;
    __asm__("" : "=r"(initial_side) : "0"(initial_side));
    side_of_reference = initial_side;

    if (initial_id == 255) {
        u8 *first;
        scratch = (u8 *)0x1F800000;
        __asm__("" : "=r"(scratch) : "0"(scratch));
        first = records + 12000;
        if (!(u8)side_of_reference)
            first = records + 1000;
        scratch[0x2AD] = func_8007BA04(first);
    } else {
        scratch = (u8 *)0x1F800000;
    }

    /* Keep the group counter initialization after the optional ID update. */
    __asm__ volatile("");
    group = 0;
    {
        u32 reference_side = (u8)side_of_reference;
        do {
            register u8 *record __asm__("$17") = records + 12000;
            register u32 count __asm__("$18");
            register u8 *phase __asm__("$16");
            if (!(u8)group)
                record = records + 1000;
            count = 0;
            phase = record + 0x397;
            do {
                u32 id = phase[-10];
                s32 subtype;
                s32 magnitude;
                s32 second_target;
                s32 second_position;
                s32 second_weight;

                /* The two special record IDs use fixed placements. */
                if (id == 1) {
                    func_8009F554((Resident9F554View *)record, -0x3120, 0);
                    {
                        u32 active = 128;
                        phase[-1] = active;
                    }
                    goto next;
                }
                if (id == 12) {
                    func_8009F554((Resident9F554View *)record, 0x3120, 0);
                    {
                        u32 active = 128;
                        __asm__("" : "=r"(active) : "0"(active));
                        phase[-1] = active;
                    }
                    goto next;
                }

                func_8005A85C(record, &x, &z);
                /* Same-side subtypes 1..13 blend both coordinates toward
                 * the live reference. The other side blends one axis. */
                if (reference_side == phase[2]) {
                    subtype = phase[-6];
                    if (subtype >= 14 || subtype == 0)
                        goto place;
                    {
                        s16 next_x = func_8005A76C(x, *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2), 7);
                        u8 *target = *(u8 **)(scratch + 0x2F4);
                        second_position = z;
                        second_target = *(s16 *)(target + 6);
                        second_weight = 5;
                        x = next_x;
                    }
                    goto blend_second;
                }
                subtype = phase[-6];
                second_target = 0;
                if (subtype < 9 && subtype != 0) {
                    x = func_8005A76C(x, second_target, 2);
                } else {
                    second_position = z;
                    second_weight = 5;
blend_second:
                    z = func_8005A76C(second_position, second_target, second_weight);
                }

place:
                func_8009F554((Resident9F554View *)record, x, z);
                magnitude = *(s16 *)(phase - 0x391);
                if (magnitude < 0)
                    magnitude = -magnitude;
                if (magnitude < 0x12F4) {
                    magnitude = *(s16 *)(phase - 0x395);
                    if (magnitude < 0)
                        magnitude = -magnitude;
                    if (magnitude >= 0x23E2) {
                        s32 clamped = -0x2382;
                        if (!reference_side)
                            clamped = 0x2382;
                        *(s16 *)(phase - 0x395) = clamped;
                    }
                }
                phase[-1] = 0;
next:
                phase[0] = 0;
                count++;
                phase += 1000;
                record += 1000;
            } while ((u8)count < 11U);
            group++;
        } while ((u8)group < 2U);
    }
    func_800A3730();
    func_8009F574();
}
