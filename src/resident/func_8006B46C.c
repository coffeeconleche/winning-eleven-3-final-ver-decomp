#include "types.h"

/* These are observed access widths and offsets, not recovered field names.
 * The peer pointer and actor side are read again after the blend helper. */
extern u8 D_8010C1E4;
extern s16 func_8005A76C(s32, s32, s16);
#define SCR_F8 (*(u16 *)(spad + 0xF8))
#define SCR_FC (*(u16 *)(spad + 0xFC))
#define PEER (*(u8 **)(spad + 0x2F4))
#define OPPONENT ((s16 *)(spad + 0x30C))
#define FLAG9 (*(u8 *)(spad + 0x09))
#define FLAG2A9 (*(u8 *)(spad + 0x2A9))
void func_8006B46C(u8 *actor)
{
    register u8 *spad = (u8 *)0x1F800000;
    s16 sign;
    s16 n;

    u8 side = actor[0x399];

    sign = side == 0 ? 1 : -1;
    if (side == 0 && *(s16 *)(PEER + 2) >= 3009) goto limit;
    if (side == 1 && *(s16 *)(PEER + 2) < -3008) goto limit;
    if (actor[0x38D] == D_8010C1E4) {
        SCR_F8 = *(u16 *)(PEER + 2) - sign * 2816;
        SCR_FC = func_8005A76C((s16)SCR_FC, *(s16 *)(PEER + 6), 3);
    } else {
        SCR_F8 -= sign * 1536;
    }
    side = actor[0x399];
    if ((side == 0 && *(s16 *)(PEER + 2) < 0) ||
        (side == 1 && *(s16 *)(PEER + 2) > 0)) {
        {
            s16 local_n = OPPONENT[actor[0x399] ^ 1];
            if (sign * (s16)local_n < sign * (s16)SCR_F8 + 512)
                SCR_F8 = local_n + sign * 512;
        }
        {
            s32 v = (s16)SCR_F8;
            s32 magnitude;
            if (v < 0) {
                magnitude = v;
                /* Identity on the initialized value: the reference C is
                 * simply magnitude = v. This retains the measured branch
                 * scheduling without emitting an instruction. */
                __asm__("" : "=r"(magnitude) : "0"(magnitude));
                magnitude = -magnitude;
            } else {
                magnitude = v;
            }
            if (magnitude >= 9187) *(s16 *)(spad + 0xF8) = v < 0 ? -9186 : 9186;
        }
    }
limit:
    /* The two holes and values outside 17..25 share the no-op default. */
    switch (actor[0x391]) {
    case 25:
        if ((s16)SCR_F8 * sign > 768) SCR_F8 = sign * 768;
        break;
    case 17: case 18: case 21: case 22: case 23: case 24:
        if ((s16)SCR_F8 * sign > 0) SCR_F8 = 0;
        break;
    case 19: case 20:
    default:
        break;
    }
    if (!FLAG9) {
        if (actor[0x399] == 0) {
            n = OPPONENT[1];
            if ((s16)SCR_F8 > n + 1024) SCR_F8 = n + 1024;
        } else {
            n = OPPONENT[0];
            if ((s16)SCR_F8 < n - 1024) SCR_F8 = n - 1024;
        }
    }
    if (!FLAG2A9) {
        if (actor[0x399] == 0) {
            register s32 value;
            register s32 peer;
            register s16 saved;
            s16 peer_x;
            register s32 comparison;
            value = (s16)SCR_F8;
            peer_x = *(s16 *)(PEER + 2);
            peer = peer_x;
            saved = peer_x;
            comparison = peer < value;
            if (comparison) SCR_F8 = (u16)saved;
        } else {
            register s32 value;
            register s32 peer;
            register s16 saved;
            s16 peer_x;
            value = (s16)SCR_F8;
            peer_x = *(s16 *)(PEER + 2);
            peer = peer_x;
            saved = peer_x;
            if (value < peer) SCR_F8 = (u16)saved;
        }
    }
}
