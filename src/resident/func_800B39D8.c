#include "common.h"

/* Partial guest-memory views, not complete recovered descriptor/SDK types.
 * The local matrix, vectors and six GTE output words are actual helper storage.
 * Fixed registers and the four empty inputs retain measured allocation/order;
 * they emit no instructions, clobbers or additional memory accesses. */
#define B(p,o) (*(u8 *)((u32)(p) + (o)))
#define H(p,o) (*(s16 *)((u32)(p) + (o)))
#define U(p,o) (*(u16 *)((u32)(p) + (o)))
#define W(p,o) (*(u32 *)((u32)(p) + (o)))
typedef struct { u32 words[8]; } Matrix;
typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z; } LongVector;
extern u8 *D_800EF8A8;
extern u16 D_800F1070, D_800F1072;
extern Matrix D_800FB5B0;
extern void *func_800B1488(void *, void *);
extern void *func_800B1348(void *, void *);
extern void *func_800B1318(void *, void *);
extern void func_800B3ED8(void *);
extern void func_800B3F08(void *);
extern s32 func_800B3F28(void);
extern s32 func_800B3F38(ShortVector *, ShortVector *, ShortVector *, ShortVector *,
    u32 *, u32 *, u32 *, u32 *, s32 *, s32 *);
extern u8 *func_800B3578(void *, void *, u32, u32);

void func_800B39D8(void *input, void *entry, u16 value)
{
    u8 *d = input;
    void *row = entry;
    u16 incomingValue = value;
    u16 selector;
    Matrix matrix;
    ShortVector rotation;
    LongVector translation;
    ShortVector p0, p1, p2, p3;
    u32 xy0, xy1, xy2, xy3;
    s32 ir0, gteFlags;
    s32 flags;
    u32 *out;
    s32 identity;
    u32 direct;
    s32 sx, sy;
    register u32 high __asm__("$2");
    register u32 tail __asm__("$3");
    register u32 command __asm__("$3");
    s32 x;
    s32 y;

    flags = (s32)W(d, 0x0);
    selector = incomingValue;
    if (flags < 0 || !U(d, 0x8) || !U(d, 0xA)) return;
    identity = 0;
    direct = ((u32)flags >> 27) & 1;
    out = (u32 *)D_800EF8A8;
    if (W(d, 0x1C) == 0x10001000 && (s32)W(d, 0x20) == 0) {
        u32 identityBits = (u32)flags & 0xC00000;
        identity = identityBits == 0;
    }
    if (direct | identity) {
        register u32 *packet __asm__("$4");
        register void *rowArg __asm__("$5");
        register u32 selectorArg __asm__("$6");
        register u32 countArg __asm__("$7");
        register s32 yOffset __asm__("$2");
        {
            register u32 opcode __asm__("$7") = 0xE1000200;
            register u32 bits __asm__("$2");
            packet = out;
            rowArg = row;
            selectorArg = selector;
            bits = (((u32)flags >> 17) & 0x180) | opcode;
            command = U(d, 0xC);
            /* Capture both coordinates before the possibly aliasing word store. */
            sx = H(d, 0x4);
            sy = H(d, 0x6);
            command &= 0x1F;
            command |= bits;
            command |= (((u32)flags >> 23) & 0x60);
            packet[1] = command;
        }
        {
            register u32 color __asm__("$3");
            register u32 component __asm__("$2");
            register u32 blue __asm__("$7");
            color = (u32)flags >> 5;
            component = 0x02000000;
            color &= component;
            component = (u32)flags << 18;
            component &= 0x01000000;
            component |= 0x64000000;
            color |= component;
            blue = B(d, 0x16);
            blue <<= 16;
            color |= blue;
            component = B(d, 0x15) << 8;
            color |= component;
            component = B(d, 0x14);
            color |= component;
            {
                register s32 xOffset __asm__("$7") = (s16)D_800F1070;
                sx += xOffset;
                yOffset = (s16)D_800F1072;
                __asm__("" : : "r"(yOffset));
                countArg = 5;
            }

            packet[2] = color;
        }
        {
            s32 originX = H(d, 0x18);
            __asm__("" : : "r"(originX));
            sy += yOffset;
            sx -= originX;
            yOffset = H(d, 0x1A);
            sx &= 0xFFFF;
            sy -= yOffset;
            packet[3] = (u32)sx | ((u32)sy << 16);
        }
        packet[4] = B(d, 0xE) | (B(d, 0xF) << 8) | ((u32)H(d, 0x12) << 22) |
            (((u32)H(d, 0x10) << 12) & 0x3F0000);
        tail = U(d, 0x8);
        high = (u32)U(d, 0xA) << 16;
        tail |= high;
        packet[5] = tail;
        out = (u32 *)func_800B3578(packet, rowArg, selectorArg, countArg);
    } else {
        if ((s32)W(d, 0x20) == 0) {
            register u32 *src __asm__("$5") = D_800FB5B0.words;
            u32 a, b, c;
            a = src[0];
            b = src[1];
            c = src[2];
            matrix.words[0] = a;
            matrix.words[1] = b;
            matrix.words[2] = c;
            a = src[3];
            b = src[4];
            c = src[5];
            matrix.words[3] = a;
            matrix.words[4] = b;
            matrix.words[5] = c;
            a = src[6];
            b = src[7];
            matrix.words[6] = a;
            matrix.words[7] = b;
            /* This operand covers only the fully initialized default copy. */
            __asm__("" : : "m"(matrix));
        } else {
            rotation.x = 0;
            rotation.y = 0;
            rotation.z = (s32)W(d, 0x20) / 360;
            func_800B1488(&rotation, &matrix);
        }
        if (W(d, 0x1C) != 0x10001000) {
            translation.x = H(d, 0x1C);
            translation.y = H(d, 0x1E);
            translation.z = 0;
            func_800B1348(&matrix, &translation);
        }
        translation.x = H(d, 0x4);
        translation.y = H(d, 0x6);
        translation.z = func_800B3F28();
        func_800B1318(&matrix, &translation);
        func_800B3ED8(&matrix);
        func_800B3F08(&matrix);
        {
            register s32 dimension __asm__("$2");
            ShortVector *point0Arg;
            ShortVector *point1Arg;
            ShortVector *point2Arg;
            ShortVector *point3Arg;
            x = -H(d, 0x18);
            y = -H(d, 0x1A);
            p0.z = 0;
            p0.x = x;
            p0.y = y;

            dimension = U(d, 0x8);

            point0Arg = &p0;
            p1.y = y;
            p1.z = 0;
            p2.x = x;

            dimension += x;
            p1.x = dimension;
            dimension = U(d, 0xA);

            point1Arg = &p1;
            p2.z = 0;

            dimension += y;
            p2.y = dimension;
            dimension = U(d, 0x8);

            point2Arg = &p2;
            dimension += x;
            p3.x = dimension;
            dimension = U(d, 0xA);

            point3Arg = &p3;
            p3.z = 0;

            dimension += y;
            p3.y = dimension;
            func_800B3F38(point0Arg, point1Arg, point2Arg, point3Arg,
                &xy0, &xy1, &xy2, &xy3, &ir0, &gteFlags);
        }
        {
            u32 u0;
            register u32 v0 __asm__("$10");
            u32 u1;
            u32 v1;
            u32 sampleU;
            u32 sampleV;
            register u32 *packet __asm__("$4");
            register void *rowArg __asm__("$5");
            register u32 selectorArg __asm__("$6");
            register u32 countArg __asm__("$7");
            register u32 aux6 __asm__("$6");
            register u32 aux7 __asm__("$7");
            u32 aux8;

            /* Endpoints stay full words, including -1/509, until late ANDI masks.
             * Geometry uses the full U16 dimensions above; UVs use their low byte. */
            if (flags & 0x800000) {
                sampleU = B(d, 0xE);
                high = sampleU + (u8)U(d, 0x8);
                u0 = high - 1;
                u1 = sampleU;
            } else {
                u0 = B(d, 0xE);
                high = u0 + (u8)U(d, 0x8);
                u1 = high - 1;
            }
            if (flags & 0x400000) {
                sampleV = B(d, 0xF);
                high = sampleV + (u8)U(d, 0xA);
                v0 = high - 1;
                v1 = sampleV;
            } else {
                v0 = B(d, 0xF);
                high = v0 + (u8)U(d, 0xA);
                v1 = high - 1;
            }

            packet = out;
            rowArg = row;
            command = (u32)flags >> 5;
            high = 0x02000000;
            command &= high;
            high = (u32)flags << 18;
            aux6 = 0x01000000;
            high &= aux6;
            aux6 = 0x2C000000;
            high |= aux6;
            command |= high;
            u0 &= 255;
            v0 &= 255;
            v0 <<= 8;
            aux6 = B(d, 0x16);
            high = B(d, 0x15);
            aux6 <<= 16;
            command |= aux6;
            high <<= 8;
            command |= high;
            high = B(d, 0x14);
            command |= high;
            aux6 = xy0;
            packet[2] = aux6;
            selectorArg = selector;
            packet[1] = command;

            command = u0 | v0;
            /* Snapshot both page operands before packet[4] can overwrite them. */
            aux8 = (u32)H(d, 0x12);
            aux7 = (u32)H(d, 0x10);
            high = xy1;
            aux8 <<= 22;
            command |= aux8;
            aux7 <<= 12;
            packet[4] = high;
            high = 0x003F0000;
            aux7 &= high;
            command |= aux7;
            packet[3] = command;

            aux8 = U(d, 0xC);
            high = xy2;
            countArg = 9;
            packet[6] = high;
            high = v1 & 255;
            high <<= 8;
            u0 |= high;
            aux8 &= 31;
            __asm__("" : : "r"(aux8));
            aux8 <<= 16;
            command = xy3;
            packet[7] = u0;
            packet[8] = command;
            tail = u1 & 255;
            high = tail | high;
            tail |= v0;
            tail |= aux8;
            packet[9] = high;
            high = (u32)flags >> 1;
            aux8 = 0x01800000;
            high &= aux8;
            tail |= high;
            high = (u32)flags >> 7;
            aux8 = 0x00600000;
            high &= aux8;
            tail |= high;
            ((u32 *)packet)[5] = tail;
            out = (u32 *)func_800B3578((void *)packet, rowArg, selectorArg, countArg);
        }
    }
    D_800EF8A8 = (u8 *)out;
}
