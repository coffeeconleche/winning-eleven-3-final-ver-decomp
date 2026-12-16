#include "common.h"

#define U8(p, o) ((p)[(o)])
#define H(p, o) (*(s16 *)((p) + (o)))
#define W(p, o) (*(u32 *)((p) + (o)))
#define SCR ((u8 *)0x1F800000)

extern u8 D_800FF748[];
extern s32 func_8001E6B8(s32);
extern s32 func_8005CE14(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_80065440(u8 *, u32, u32, u32);

u32 func_800655BC(u8 *input, u32 directionArg, u32 modeArg, u32 widthArg)
{
    register u8 *actor __asm__("s4") = input;
    register u8 *base __asm__("s1");
    register u8 *row __asm__("s2"), *coord __asm__("s1");
    register s32 width __asm__("s6"), offset __asm__("s5");
    register u32 rawWidth __asm__("s0") = widthArg;
    register u32 count __asm__("s7");
    u32 range;

    /*
     * The 88-byte retail frame accesses two local bytes at sp + 0x10 and
     * sp + 0x18. Reserve the rest of that local region without accessing it.
     */
    struct {
        u8 direction;
        u8 reservedAfterDirection[7];
        u8 order;
        u8 reservedAfterOrder[23];
    } scan;

    /* Empty constraints preserve the legacy compiler's register allocation. */
    __asm__("" : "=r"(actor) : "0"(actor));
    __asm__("" : "=r"(rawWidth) : "0"(rawWidth));
    base = D_800FF748;
    __asm__("" : "=r"(base) : "0"(base));
    scan.direction = (u8)directionArg;

    switch ((u8)modeArg) {
    case 0:
        width = 16;
        goto zero_offset;
    case 1:
        width = 24;
        offset = 0x10000;
        break;
    case 2:
        width = 28;
        offset = 0x40000;
        break;
    case 3:
    default:
        width = 28;
        offset = 0x100000;
        break;
    case 4:
        width = 36;
        offset = 0x310000;
        break;
    case 255:
        width = 4;
zero_offset:
        offset = 0;
        break;
    }
    __asm__("" : "=r"(width), "=r"(offset) : "0"(width), "1"(offset));

    /* Keep the initial RNG result in the byte slot the original reloads. */
    *(volatile u8 *)&scan.order = func_8001E6B8(2);
    {
        u32 displacement;
        if (!scan.order) {
            displacement = (u8)func_8005CE14(U8(actor, 0x38D)) * 1000 + 1000;
        } else {
            displacement = (u8)func_8005CE14(U8(actor, 0x38D)) * 1000 + 10000;
        }
        row = base + displacement;
    }

    count = 0;
    range = (u8)rawWidth;
    coord = row + 2;
    do {
        if (*row && actor != row) {
            register u32 selected __asm__("$3") = SCR[0x2AB];
            register u32 marker __asm__("$2") = U8(coord, 0x38B);
            __asm__("" : "=r"(selected), "=r"(marker) : "0"(selected), "1"(marker));
            if (marker != selected || !func_8001E6B8(3)) {
                register s32 ax __asm__("$6") = H(actor, 2);
                register s32 bx __asm__("$5") = H(coord, 0);
                register s32 az __asm__("$9"), bz __asm__("$4");
                register u32 xsq __asm__("$10"), zsq __asm__("$12");
                register s32 forwardX __asm__("$7"), forwardZ __asm__("$8");
                register s32 dx __asm__("$2"), dz __asm__("$2");
                register u32 distance __asm__("s3");
                register u32 bias __asm__("$3"), limit __asm__("$2");

                __asm__("" : "=r"(ax), "=r"(bx) : "0"(ax), "1"(bx));
                dx = ax - bx;
                __asm__("" : "=r"(dx) : "0"(dx));
                xsq = (u32)dx * (u32)dx;
                az = H(actor, 6);
                bz = H(coord, 4);
                __asm__("" : "=r"(az), "=r"(bz), "=r"(xsq) : "0"(az), "1"(bz), "2"(xsq));
                dz = az - bz;
                __asm__("" : "=r"(dz) : "0"(dz));
                zsq = (u32)dz * (u32)dz;
                bias = 0xFFF5FFFFU;
                forwardX = bx;
                distance = xsq + zsq;
                limit = 0x03F5FFFEU;
                __asm__("" : "=r"(bias), "=r"(limit) : "0"(bias), "1"(limit));
                if (distance + bias <= limit) {
                    register s32 callX __asm__("$4");
                    register s32 callZ __asm__("$5");
                    register u32 velX __asm__("$6");
                    register u32 velZ __asm__("$7");
                    register u32 angle __asm__("$5");
                    register u32 captured __asm__("$11");
                    register u32 delta __asm__("$2");
                    register u32 diff __asm__("$3");
                    register s32 small __asm__("$2");

                    forwardZ = bz;
                    callX = ax;
                    velX = W(coord, 6);
                    __asm__("" : "=r"(velX), "=r"(callX) : "0"(velX), "1"(callX));
                    callZ = az;
                    __asm__("" : "=r"(callX), "=r"(velX), "=r"(callZ) : "0"(callX), "1"(velX), "2"(callZ));
                    velX = ((u32)forwardX + velX * 2U) << 16;
                    __asm__("" : "=r"(velX) : "0"(velX));
                    velZ = W(coord, 14);
                    __asm__("" : "=r"(velZ) : "0"(velZ));
                    angle = func_8005B36C(callX, callZ, (s32)velX >> 16, (s16)((u32)forwardZ + velZ * 2U));
                    captured = *(volatile u8 *)&scan.direction;
                    __asm__("" : "=r"(angle), "=r"(captured) : "0"(angle), "1"(captured));
                    delta = angle - captured;
                    __asm__("" : "=r"(delta) : "0"(delta));
                    diff = (u8)delta;
                    if (diff <= 128) {
                        goto small_angle;
                    }
                    delta = captured - angle;
                    __asm__("" : "=r"(delta) : "0"(delta));
                    if ((s32)(u8)delta >= (s32)range) {
                        goto next;
                    }
                    goto within;
small_angle:
                    small = (s32)diff < (s32)range;
                    __asm__("" : "=r"(small) : "0"(small));
                    if (!small) {
                        goto next;
                    }
within:
                    {
                        s32 x = H(coord, 0);
                        u32 result = U8(coord, 0x38B);

                        if (x < 0) {
                            x = -x;
                        }
                        if (x >= 0x2E09) {
                            result = 255;
                        }
                        if (!(u8)func_80065440(actor, (u8)angle, (u8)width, distance + offset)) {
                            result = 255;
                        }
                        if ((u8)result != 255) {
                            return (u8)result;
                        }
                    }
                }
            }
        }
next:
        ++count;
        if (!scan.order) {
            coord += 1000;
            row += 1000;
        } else {
            coord -= 1000;
            row -= 1000;
        }
    } while ((u8)count < 10);
    return 255;
}
