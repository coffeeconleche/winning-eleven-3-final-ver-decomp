#include "common.h"

/* The matching-only identities constrain initialized values and emit no code.
 * Pointer forms preserve observed address setup. Reference forms use ordinary
 * pointer arithmetic and the callees' byte and halfword parameter types. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define MATCH_REG(n) __asm__(n)
#define MATCH_KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#define MATCH_USE(v) __asm__ volatile("" : : "r"(v))
#define MATCH_CLOBBER3_MEMORY() __asm__ volatile("" : : : "$3", "memory")
#define MATCH_OFFSET(n, p) ((u8 *)((unsigned long)(n)+(unsigned long)(p)))
#define MATCH_STATE_BYTE(p, i) (*(u8 *)((unsigned long)(p)+(unsigned long)(u8)(i)+0xAB50))
#define WRITE_TITLE_SPACE() (*(volatile u8 *)(D_801D4274+13) = 0x20)
#define TITLE_START(p) ((p)-13)
#else
#define MATCH_REG(n)
#define MATCH_KEEP(v) ((void)(v))
#define MATCH_USE(v) ((void)(v))
#define MATCH_CLOBBER3_MEMORY() ((void)0)
#define MATCH_OFFSET(n, p) ((p)+(n))
#define MATCH_STATE_BYTE(p, i) ((p)[0xAB50+(u8)(i)])
#define WRITE_TITLE_SPACE() (*(volatile u8 *)&D_801D4281 = 0x20)
#define TITLE_START(p) ((void)(p), D_801D4274)
#endif

extern u8 D_800FF748[], D_8010866A;
extern u8 D_801D4274[], D_801D4275, D_801D4279, D_801D427A, D_801D4281;
extern s16 D_801D8D78, D_801D8D7A, D_801D8D7C, D_801D8D7E;
extern u8 D_801D8D80, D_801D8D81, D_801D8D82, D_801D8F9C[], D_801D94E8[];
/* The accessed byte is at offset 12 in each 24-byte descriptor. */
typedef struct { u8 padding[12]; u8 value; u8 tail[11]; } Descriptor24;
extern Descriptor24 D_801D8F90[];
extern u8 *func_8001D004(u16);
typedef struct { u16 halves[4]; u8 bytes[12]; } Fields20;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
/* These declarations expose the caller's outgoing word values. */
extern void func_80193FB4(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_801940EC(s32, u32, s16 *, s32, s32, s32);
extern void func_801942E0(s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#define DISPLAY_FIELDS(i, w, p, a, b, c) func_801940EC(i, w, p, a, b, c)
#else
extern void func_80193FB4(u8, u16, u32, u16, u16, u8, u8, u16, u16, u16, u16, u8, u8, u8, u32, u8, u8);
extern void func_801940EC(u8, u32, Fields20 *, u8, u16, u8);
extern void func_801942E0(u8, u8 *, u16, u16, u16, u8, u8, u8, u8, u8, u16, u8);
#define DISPLAY_FIELDS(i, w, p, a, b, c) func_801940EC(i, w, (Fields20 *)(p), a, b, c)
#endif
extern void func_801A8E08(void);
extern u8 *func_801A93CC(u8 *, s32);
extern void func_801BFCDC(u8 *, u32, u32);

static __inline__ u8 *add_base(u32 n, u8 *p) {
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    return (u8 *)((unsigned long)p+n);
#else
    return p+n;
#endif
}
void func_801BDE5C(u32 arg0) {
    register u32 mode MATCH_REG("$19") = arg0;
    register u8 *base = D_800FF748;
    register s32 i;
    s32 tens, selector;
    {
        register s32 first_digit MATCH_REG("$3");
        s32 second_number;
        u32 flag1, flag2;
        register s32 mark1;
        register s32 mark2;
        /* The byte plus one is promoted to signed int before division. */
        tens = (D_8010866A + 1) / 10;
        if (tens != 0) first_digit = tens + 0x30;
        else first_digit = 0x20;

        second_number = *(u8 *)(base + 0x8F22) + 1;
        D_801D4274[0] = first_digit;
        second_number %= 10;
        flag1 = ((u32)*(u8 *)(base + 0x8F1F) >> 6) & 1;
        D_801D4275 = second_number + 0x30;

        mark1 = 0x31;
        if (flag1) mark1 = 0x33;
        flag2 = *(u8 *)(base + 0x8F1F);
        D_801D4279 = mark1;
        mark2 = 0x30;
        if (!((flag2 >> 6) & 1)) mark2 = 0x35;
        D_801D427A = mark2;
    }
    func_80193FB4(0, 0x3020, 0, 0, 0, 0x1B, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 3, 0);
    selector = mode & 0xFF;
    switch (selector) {
        case 1:
        WRITE_TITLE_SPACE();
        /* fall through */
        case 0: {
            register u8 *label = &D_801D4281;

            *label = 0;
            func_801A8E08();
            func_80193FB4(0x39, 0x5009, 0, 0, 0, 9, 0xBA, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 6, 1);
            func_801942E0(0, TITLE_START(label), -0xA7, -0x49, 0x14E, 3, 1, 0, 0, 2, 0, 1);
            {
                register s32 a0 = 0;
                register u32 a1 = 0x60000000;
                register s16 *fields = &D_801D8D78;

                fields[0] = -0x54;
                D_801D8D7A = -0x48;
                D_801D8D7C = 0xA8;
                D_801D8D7E = 0x10;
                D_801D8D80 = 0x80;
                D_801D8D81 = 0x80;
                D_801D8D82 = 0x40;
                DISPLAY_FIELDS(a0, a1, fields, 0, 1, 1);
            }
            return;
        }
        case 2:
        case 3:
        {
            register u8 *pool = D_801D94E8;
            for (i = 0; (u8)i < 16; i++) {
                register s32 k MATCH_REG("$6") = 0;
                u8 *line = MATCH_OFFSET((u8)i*45, pool);
                do {
                    line[(u8)k] = 0;
                    k++;
                } while ((u8)k < 45);
            }
        }
        {
            register u32 map_offset = 0xAB80;
            register u32 loop_mode;
            i = 0;
            loop_mode = (u8)mode;
            do {
                register u32 tile;
                register s32 offset;
                register u8 *piece MATCH_REG("$16");
                u8 *image;
                {
                    u8 *chosen;
                    if (loop_mode == 2) chosen = (base+MATCH_STATE_BYTE(base, i));
                    else chosen = base+(u8)i;

                    tile = add_base(chosen[map_offset]*36, base)[0x8F25];
                }
                image = func_8001D004(0x3109);
                offset = (u8)i*12;
                {
                    register u8 *destination MATCH_REG("$4") = image+offset;

                    MATCH_KEEP(tile);
                    tile &= 0xFF;
                    func_801BFCDC(destination, tile, 0);
                }
                image = func_8001D004(0x310B);
                i++;
                piece = MATCH_OFFSET(offset, image);
                piece[2] = 14;
                piece[10] = 0x95;
                {
                    /* tile is a captured byte; division and remainder are unsigned. */
                    u32 quotient = tile / 18;
                    u32 narrowed;

                    narrowed = (u8)quotient;

                    piece[3] = narrowed << 6;
                    piece[4] = (u8)(tile % 18) * 14;
                }
                MATCH_CLOBBER3_MEMORY();
            } while ((loop_mode = (u8)mode), (u8)i < 16);
        }
        i = 0;

        MATCH_KEEP(mode);
        {
            register u32 map2 = 0xAB80;
            register u32 saved_mode = (u8)mode;
            register u32 test;
            do {
                /* This callback precedes the state reads on each iteration. */
                u8 *image2 = func_8001D004(0x310A);
                register s32 offset2 = (u8)i*12;
                u8 value2;

                {
                    register u8 *chosen2 = (base+(u8)i);

                    value2 = add_base(chosen2[map2]*36, base)[0x8F25];
                }
                func_801BFCDC(image2+offset2, value2, 0);
                MATCH_USE(saved_mode);
                i++;
            } while ((test = (u8)mode), (u8)i < 16);
            {
                register s32 first_index = 0x10;
                if (test == 2) {
                    i = 0;

                    {
                        register u8 *name_base = D_801D94E8;
                        register s32 one = 1;
                        do {
                            register s32 index = (u8)i;
                            register s32 triple = index*3;
                            register s32 offset = triple*15;
                            register s32 mask MATCH_REG("$6");
                            register s32 less MATCH_REG("$2");
                            register u8 *cursor = MATCH_OFFSET(offset, name_base);
                            register u8 *start = (base+index);
                            u32 value = start[0xAB60];

                            *cursor++ = 9;

                            {
                                register u8 *digits MATCH_REG("$4") = cursor+1;

                                i++;
                                less = value < 10;

                                mask = -less & 5;
                                *cursor = mask;
                                func_801A93CC(digits, value);
                            }

                            mode = index+4;
                            MATCH_KEEP(mode);
                            func_801942E0(mode, MATCH_OFFSET(offset, name_base), -0xAD, (triple*4-index)*2-0x9C, 0x100, one, 0, 0, 0, 6, one, one);
                            D_801D8F90[mode].value = 0x95;
                        } while ((u8)i < 16);
                    }

                    first_index = 0x10;
                }
                func_80193FB4(first_index, 0x310B, 0, 0, 2, 0x19, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
            }
        }
        func_80193FB4(0x11, 0x3103, 0, 0, 0, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 3, 1);
        func_80193FB4(0x12, 0x3109, 0, 0, 0, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 1, 1);
        func_80193FB4(0x13, 0x310A, 0, 0, 0, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 3, 0);
        func_80193FB4(0x14, 0x3104, 0, 0, 0, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 5, 0);
        func_80193FB4(0x15, 0x3105, 0, 0, 0, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 5, 0);
        func_80193FB4(0x16, 0x3108, 0, 0, 0, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 1, 0);
        func_80193FB4(0x17, 0x3106, 0, 0, -1, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 5, 0);
        func_80193FB4(0x18, 0x3107, 0, 0, 0, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 5, 0);
        func_80193FB4(0x33, 0x3101, 0, 0, 0, 9, 0xBA, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 6, 1);
        func_80193FB4(0x34, 0x3100, 0, 0, 0, 9, 0xBA, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 6, 1);
        break;
        default:
        break;
    }
}
