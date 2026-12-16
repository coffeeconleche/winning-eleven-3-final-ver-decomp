#include "common.h"

extern u8 D_800FF748[], D_800FB580[], D_800F1018[];
extern void func_800B6A78(void *, void *);
extern void func_800B4A14(void *);
extern u32 func_800B2728(u32, u32, u32, u32, u32, u32, void *);
extern u32 func_800B2C28(u32, u32, u32, u32, u32, u32, void *, void *);
extern void func_80098E1C(void *);
extern void func_8009A8FC(void *);

/* PS1 word-addressed table arithmetic retains the native operand order.
 * The portable view uses ordinary pointer arithmetic on 20-byte records. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define WE3_REG(name) __asm__(name)
#define TABLE_PTR(table, index) ((void *)((index) * 20 + (u32)(table)))
#else
#define WE3_REG(name)
#define TABLE_PTR(table, index) ((void *)((table) + (index) * 20))
#endif

#define BYTE(p, n) (*(u8 *)((p) + (n)))
#define WORD(p, n) (*(u32 *)((p) + (n)))
#define SIGNED(p, n) (*(s32 *)((p) + (n)))

void func_8001CA00(void)
{
    register u8 *scratch = (u8 *)0x1f800000;
    register u8 *base = D_800FF748;
    register u8 *record;
    register u8 *entry WE3_REG("$17");
    register u8 *tableA;
    register u8 *tableB WE3_REG("$21");
    register u32 shift;
    register s32 i;

    record = base + 0x66d0;
    i = 0;
    shift = 14;
    tableA = D_800FB580;
    tableB = D_800F1018;
    entry = base + 0x6750;
    for (; i < 18; i++, entry += 0x90, record += 0x90) {
        if (BYTE(record, 0) == 0 || BYTE(entry, 0x0d) != 0)
            continue;
        WORD(entry, -0x54) = 0;
        func_800B6A78(record + 0x2c, scratch + 0x104);
        func_800B4A14(scratch + 0x104);
        switch (BYTE(record, 0)) {
        case 1: case 17: case 30: case 31:
            WORD(scratch, 0x2a4) = func_800B2728(
                WORD(entry, 4), WORD(entry, -4), WORD(entry, 0),
                WORD(scratch, 0x2a4), WORD(entry, 8), shift, TABLE_PTR(tableA, BYTE(scratch, 0x29d)));
            break;
        case 3: case 5:
            if (BYTE(scratch, 0x1e8) != 0 && SIGNED(scratch, 0x1f4) >= -0x83f
                && SIGNED(scratch, 0x1f0) >= -0xcff)
                WORD(scratch, 0x2a4) = func_800B2C28(
                    WORD(entry, 4), WORD(entry, -4), WORD(entry, 0),
                    WORD(scratch, 0x2a4), WORD(entry, 8), shift, TABLE_PTR(tableA, BYTE(scratch, 0x29d)), base + 0x70f0);
            else
                WORD(scratch, 0x2a4) = func_800B2728(
                WORD(entry, 4), WORD(entry, -4), WORD(entry, 0),
                WORD(scratch, 0x2a4), WORD(entry, 8), shift, TABLE_PTR(tableA, BYTE(scratch, 0x29d)));
            break;
        case 2: case 4:
            if (BYTE(scratch, 0x1e8) != 0 && SIGNED(scratch, 0x1f4) >= -0x83f
                && SIGNED(scratch, 0x1f0) < 0xd00)
                WORD(scratch, 0x2a4) = func_800B2C28(
                    WORD(entry, 4), WORD(entry, -4), WORD(entry, 0),
                    WORD(scratch, 0x2a4), WORD(entry, 8), shift, TABLE_PTR(tableA, BYTE(scratch, 0x29d)), base + 0x70f0);
            else
                WORD(scratch, 0x2a4) = func_800B2728(
                WORD(entry, 4), WORD(entry, -4), WORD(entry, 0),
                WORD(scratch, 0x2a4), WORD(entry, 8), shift, TABLE_PTR(tableA, BYTE(scratch, 0x29d)));
            break;
        case 11: case 12:
            WORD(scratch, 0x2a4) = func_800B2728(
                WORD(entry, 4), WORD(entry, -4), WORD(entry, 0),
                WORD(scratch, 0x2a4), WORD(entry, 8), shift - WORD(scratch, 0), TABLE_PTR(tableB, BYTE(scratch, 0x29d)));
            func_80098E1C(record);
            break;
        case 10: case 15:
            WORD(scratch, 0x2a4) = func_800B2728(
                WORD(entry, 4), WORD(entry, -4), WORD(entry, 0),
                WORD(scratch, 0x2a4), WORD(entry, 8), 15U - WORD(scratch, 0), TABLE_PTR(tableB, BYTE(scratch, 0x29d)));
            break;
        case 13: case 14:
            WORD(scratch, 0x2a4) = func_800B2728(
                WORD(entry, 4), WORD(entry, -4), WORD(entry, 0),
                WORD(scratch, 0x2a4), WORD(entry, 8), shift - WORD(scratch, 0), TABLE_PTR(tableB, BYTE(scratch, 0x29d)));
            func_8009A8FC(record);
            break;
        case 6: case 7: case 8: case 9: case 28: case 29:
            WORD(scratch, 0x2a4) = func_800B2728(
                WORD(entry, 4), WORD(entry, -4), WORD(entry, 0),
                WORD(scratch, 0x2a4), WORD(entry, 8), shift - WORD(scratch, 0), TABLE_PTR(tableB, BYTE(scratch, 0x29d)));
            break;
        }
    }
}
