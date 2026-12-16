#include "common.h"

/* Partial field views recovered from the routine's byte, halfword and word
 * accesses; pointer layout and helper APIs are native-game assumptions. The
 * MIPS target uses arithmetic right shift for signed fixed-width values. */

typedef struct {
    u8 pad00[2]; s16 x, y, z; s32 value08, speed, value10;
    u8 pad14[0x38c]; u32 power; u8 angle; u8 pad3a5[0x1d];
    s16 previous_x, previous_y, previous_z;
} Actor;
extern Actor *volatile scratch_initial __asm__("0x1F8002F4");
extern u8 scratch_mode __asm__("0x1F8002FC");
extern s16 scratch_flag __asm__("0x1F8000E0");
extern u8 D_800FF6A4;
extern void func_80098968(void);
extern void func_800987CC(Actor *, u32);
#define ACTOR (*(Actor *volatile *)(scratch + 0x2f4))
#define ABS16(a) ((a) < 0 ? -(a) : (a))

void func_800A8B94(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    Actor *actor;
    register Actor *tail_actor __asm__("$3");
    register s32 x0 __asm__("$2");
    s32 z0;
    u32 ybits;
    s32 yshift;
    s32 oldz;
    register s32 tail_x __asm__("$4");
    s32 tail_z;
    s32 tail_prev;
    s32 mag0;
    register s32 x __asm__("$7");
    register s32 z __asm__("$6");
    s32 prev;
    s32 magnitude;
    s32 margin;
    u32 angle, mirrored;
    s32 near;
    s32 angle_temp;
    s32 limit;
    u8 a;
    /* Both exits precede the first actor-pointer load. */
    if (scratch_mode == 1 || scratch_flag != 0) return;
    actor = scratch_initial;
    x0 = actor->x;
    mag0 = ABS16(x0);
    if (mag0 < 0x3321) return;
    ybits = (u16)actor->y;
    if ((u16)(ybits + 0x2D1) < 0xD7) {
        yshift = ybits << 16;
        if (actor->previous_y >= (yshift >> 16)) goto other;
        if (mag0 >= 0x35C5) goto other;
        z0 = actor->z;
        if (z0 < 0) z0 = -z0;
        if (z0 < 0x372 && actor->speed >= 0x81) {
            a = actor->angle;
            angle = (u8)-a;
            if (angle > 128) {
                angle_temp = (u32)a << 24;
                near = ((angle_temp >> 24) < 40);
            } else {
                near = ((s32)angle < 40);
            }
            if (!near) {
                a = ACTOR->angle;
                mirrored = (u8)(128 - a);
                if (mirrored > 128) {
                    angle_temp = (u8)(a + 128);
                    if (angle_temp >= 40) goto not_near_one;
                    /* Preserve the distinct near-angle branch. */
                    __asm__ __volatile__("");
                    goto near_one;
                }
                if ((s32)mirrored >= 40) goto not_near_one;
            }
        near_one:
            if (ACTOR->power > 0x9A00) goto other;
        not_near_one:
            if (ACTOR->power <= 0xB000) {
                *(s16 *)(scratch + 0xe0) = 2;
                func_80098968();
                return;
            }
        }
    }
other:
    a = ACTOR->angle;
    angle = (u8)-a;
    if (angle > 128) {
        angle_temp = (u32)a << 24;
        near = ((angle_temp >> 24) < 32);
    } else {
        near = ((s32)angle < 32);
    }
    margin = 0;
    if (!near) {
        a = ACTOR->angle;
        mirrored = (u8)(128 - a);
        /* This identity retains the initialized zero while preserving the
         * original margin-selection branches; it emits no instructions. */
        __asm__ __volatile__("" : "=r"(margin) : "0"(margin));
        if (mirrored > 128) {
            angle_temp = (u8)(a + 128);
            if (angle_temp < 32) goto margin_done;
            margin = 96;
            goto margin_done;
        }
        if ((s32)mirrored < 32) {
            margin = 0;
            goto margin_done;
        }
        /* Keep this far-angle path distinct from the other far path. */
        __asm__ __volatile__("");
        margin = 96;
    }
margin_done:
    actor = ACTOR;
    x = actor->x;
    magnitude = ABS16(x);
    margin = (u16)margin;
    if (magnitude < 0x35C5) {
        z = actor->z;
        limit = margin + 0x3F2;
        prev = ABS16(z);
        if (prev < limit && prev > 0x302 - margin) {
            oldz = actor->previous_z;
            if (oldz < 0) oldz = -oldz;
            if (prev < oldz && actor->y >= -0x28D) {
                if (x > 0) D_800FF6A4 = z > 0 ? 1 : 3;
                else D_800FF6A4 = z > 0 ? 2 : 4;
                func_800987CC(ACTOR, 1);
                return;
            }
        }
    }
    tail_actor = ACTOR;
    if (tail_actor->y < -0x265) return;
    tail_z = tail_actor->z;
    if (tail_z < 0) tail_z = -tail_z;
    if (tail_z >= 0x392) return;
    tail_x = tail_actor->x;
    magnitude = ABS16(tail_x);
    if (magnitude >= 0x3543) return;
    tail_prev = tail_actor->previous_x;
    if (tail_prev < 0) tail_prev = -tail_prev;
    if (tail_prev >= 0x3543) {
        s32 clipped = tail_x < 0 ? -0x3542 : 0x3542;
        tail_actor->x = clipped;
        tail_actor = ACTOR;
        *(s16 *)(scratch + 0xe0) = 5;
        *(s16 *)(scratch + 0xc2) = tail_actor->value10 / 6;
    }
}