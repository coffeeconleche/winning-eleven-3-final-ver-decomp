#include "common.h"

/* Coordinate and color fields shared by the two row styles. */
typedef struct {
    s16 halves[4];
    u8 bytes[12];
} RowQuad;

extern RowQuad D_801D8D78;
extern u8 D_800FF748[], D_801D94E8[], D_801D94EA[], D_801D94EB[], D_801D8F9B[], D_8010866A;
extern s16 D_801DA5D6;
extern void func_80193FB4(s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_801942E0(s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_801940EC(u32, u32, RowQuad *, u32, u32, u32);

/* The SELECT caller can observe the prior guest stack byte when no normal
 * row matches. This is a PS1 stack slot in the measured 144-byte frame. */
register volatile u8 *native_stack __asm__("$29");

u8 func_801B38E0(s32 unused, u16 startArg) {
    volatile u16 entry;
    /* The legacy compiler reserves stack homes for these live registers.
     * Together with entry and delta they preserve the guest slot at sp+0x50. */
    register volatile s32 i __asm__("$21");
    register volatile s32 id __asm__("$18");
    register volatile s32 textY __asm__("$22");
    register s32 markerY;
    register volatile u32 fill __asm__("$19");
    register volatile u32 white __asm__("$20");
    s32 delta;
    register u32 one __asm__("$23");
    register RowQuad *fields __asm__("$16");
    s32 offset;
    register u16 incoming __asm__("$5") = startArg;

    entry = incoming;
    func_80193FB4(1, 0x30E0, 0, -16, -3, 24, 99, 4096, 4096, 0, 0, 128, 128, 128, 0, 0, 1);
    func_80193FB4(2, 0x30AC, 0, 0, 0, 29, 0, 4096, 4096, 0, 0, 128, 128, 128, 0, 1, 1);
    func_80193FB4(8, 0x30C0, 0, 0, 0, 12, 0, 4096, 4096, 0, 0, 128, 128, 128, 0, 1, 1);
    i = 0;
    if (D_801DA5D6 > 0) {
        white = 255;
        one = 1;
        fields = &D_801D8D78;
        fill = 128;
        __asm__("" : "=r"(one), "=r"(fields) : "0"(one), "1"(fields));
        id = 10;
        textY = -72;
        delta = 0;
        __asm__("" : : "m"(delta));
        markerY = -66;
        do {
            {
                register u16 raw __asm__("$8") = entry;
                __asm__("" : "=r"(raw) : "0"(raw));
                {
                    register s32 combined __asm__("$2") = (s16)raw + i;
                    __asm__("" : "=r"(combined) : "0"(combined));
                    offset = combined * 45;
                }
            }
            if (D_801D94E8[offset] == white) {
                {
                    register s32 a0 __asm__("$4") = id;
                    register u8 *a1 __asm__("$5") = D_801D94EB + offset;
                    register s32 a2 __asm__("$6") = -170;
                    register s32 a3 __asm__("$7") = textY;
                    s32 width = 340;
                    register s32 two __asm__("$8");
                    __asm__("" : "=r"(width) : "0"(width), "r"(a0), "r"(a1), "r"(a2), "r"(a3));
                    two = 2;
                    /* The tied third use keeps the first two style stores
                     * ahead of the width store in the legacy scheduler. */
                    func_801942E0(a0, a1, a2, a3, width, two, two, 0, 0,
                                  ({
                                      register s32 option __asm__("$8") = two;
                                      __asm__("" : "=r"(option) : "0"(option));
                                      option;
                                  }), 4, one);
                }
                fields->halves[0] = -200;
                fields->halves[2] = 410;
                fields->halves[3] = 8;
                fields->halves[1] = markerY;
                fields->bytes[0] = white;
                fields->bytes[1] = white;
                fields->bytes[2] = fill;
                fields->bytes[3] = 0;
                fields->bytes[4] = white;
                fields->bytes[5] = white;
                fields->bytes[6] = white;
                fields->bytes[7] = white;
                fields->bytes[8] = fill;
                fields->bytes[9] = 0;
                fields->bytes[10] = white;
                fields->bytes[11] = white;
                func_801940EC(id, 0x70000000, fields, 2, 5, one);
            } else {
                register s32 savedDelta __asm__("$8");
                func_801942E0(id, D_801D94EB + offset, -170, textY, 340, one, 0, 0, 0, one, 4, one);
                {
                    u32 index = D_801D94EA[offset];
                    register u8 *base __asm__("$8") = D_800FF748;
                    {
                        register u8 *record __asm__("$2") = (u8 *)((u32)base - (u32)(-(s32)index));
                        __asm__("" : "=r"(record) : "0"(record));
                        if ((record[0xAB50] >> 1) & 1) {
                            register u32 nodeOffset __asm__("$2") = id * 24;
                            register u32 two __asm__("$8");
                            __asm__ volatile("" : "=r"(nodeOffset) : "0"(nodeOffset));
                            two = 2;
                            D_801D8F9B[nodeOffset] = two;
                        }
                    }
                }
                fields->halves[0] = -200;
                __asm__("" : "=m"(delta) : "m"(delta), "m"(fields->halves[0]));
                savedDelta = delta;
                fields->bytes[0] = fill;
                fields->bytes[1] = fill;
                fields->bytes[3] = fill;
                fields->bytes[4] = fill;
                fields->bytes[6] = fill;
                fields->bytes[7] = fill;
                fields->bytes[9] = fill;
                fields->bytes[10] = fill;
                {
                    register s32 normalY __asm__("$2") = savedDelta - 66;
                    __asm__("" : "=r"(normalY) : "0"(normalY) : "memory");
                    fields->halves[1] = normalY;
                }
                fields->halves[2] = 410;
                fields->halves[3] = 10;
                fields->bytes[2] = 64;
                fields->bytes[5] = 64;
                fields->bytes[8] = 64;
                fields->bytes[11] = 64;
                if (D_801D94EA[offset] == D_8010866A) {
                    u8 mode = *(u8 *)0x1F80029B;
                    ((u8 *)native_stack)[0x50] = id;
                    if (mode) {
                        if (mode != 10 && (*(u32 *)0x1F800290 & 16)) {
                            register u32 shade __asm__("$2") = 160;
                            __asm__ volatile("" : "=r"(shade) : "0"(shade));
                            fields->bytes[0] = shade;
                            fields->bytes[1] = shade;
                            fields->bytes[2] = shade;
                            fields->bytes[3] = shade;
                            fields->bytes[4] = shade;
                            fields->bytes[5] = shade;
                            fields->bytes[6] = shade;
                            fields->bytes[7] = shade;
                            fields->bytes[8] = shade;
                            fields->bytes[9] = shade;
                            fields->bytes[10] = shade;
                            fields->bytes[11] = shade;
                        }
                    }
                }
                func_801940EC(id, 0x60000000, &D_801D8D78, 2, 5, one);
            }
            id++;
            textY += 20;
            markerY += 20;
            i++;
            {
                register s32 savedDelta __asm__("$8") = delta;
                savedDelta += 20;
                delta = savedDelta;
            }
        } while (i < D_801DA5D6);
    }
    return native_stack[0x50];
}
