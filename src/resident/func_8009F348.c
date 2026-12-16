#include "common.h"

extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32);
extern u32 position_x __asm__("0x1F8001F0");
extern u32 position_z __asm__("0x1F8001F8");
extern u32 target_x __asm__("0x1F8001FC");
extern u32 target_z __asm__("0x1F800204");

#define WORD(base, index) (*(u32 *)((base) + (index)))

u8 func_8009F348(void)
{
    /* Subtract, square and add as 32-bit words before the length lookup. */
    u32 x = position_x - target_x;
    u32 z = position_z - target_z;
    u8 *scratch = (u8 *)0x1F800000;
    u32 best_error = -1U;
    s32 phase = 0;
    u8 sample = 0;
    s32 scale = func_800B1128(x * x + z * z);
    /* With stable coordinates, at least one cardinal sample scores below
     * UINT32_MAX. The first strict improvement initializes best_phase. */
    s32 best_phase;
    register u32 abs_x __asm__("$16");
    u32 error_z;
    register u32 error_x __asm__("$6");
    u32 predicted_x;
    u32 predicted_z;
    s32 offset;
    u32 angle;
    u32 second_angle;

    /* Sample the full byte phase range in steps of 16. */
    do {
        angle = (u8)phase;
        offset = func_8001E694(angle, scale);
        second_angle = angle;

        predicted_x = WORD(scratch, 0x1FC);
        error_x = WORD(scratch, 0x1F0);
        predicted_x += (u32)offset;
        error_x -= predicted_x;
        abs_x = error_x;
        if ((s32)error_x < 0)
            abs_x = 0U - abs_x;
        offset = func_8001E5A4(second_angle, scale);
        predicted_z = WORD(scratch, 0x204);
        error_z = WORD(scratch, 0x1F8);
        predicted_z += (u32)offset;
        error_z -= predicted_z;
        if ((s32)error_z < 0)
            error_z = 0U - error_z;
        abs_x += error_z;
        if (abs_x < best_error) {
            best_phase = phase;
            best_error = abs_x;
        }
        sample++;
        phase += 16;
    } while (sample < 0x10);

    /* Test a sixteen-phase window centered on the coarse winner. */
    best_error = -1U;
    phase = best_phase - 8;
    sample = 0;
    do {
        angle = (u8)phase;
        offset = func_8001E694(angle, scale);
        second_angle = angle;

        predicted_x = WORD(scratch, 0x1FC);
        error_x = WORD(scratch, 0x1F0);
        predicted_x += (u32)offset;
        error_x -= predicted_x;
        abs_x = error_x;
        if ((s32)error_x < 0)
            abs_x = 0U - abs_x;
        offset = func_8001E5A4(second_angle, scale);
        predicted_z = WORD(scratch, 0x204);
        error_z = WORD(scratch, 0x1F8);
        predicted_z += (u32)offset;
        error_z -= predicted_z;
        if ((s32)error_z < 0)
            error_z = 0U - error_z;
        abs_x += error_z;
        if (abs_x < best_error) {
            best_phase = phase;
            best_error = abs_x;
        }
        sample++;
        phase++;
    } while (sample < 0x10);
    return (u8)best_phase;
}
