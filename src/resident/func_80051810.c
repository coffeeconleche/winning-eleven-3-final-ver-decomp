typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;

typedef struct {
    u32 words[8];
} ScratchRecord;

extern u8 ScratchMode __asm__("0x1F80029A");
extern void func_800975A0(void);
extern void func_80096808(void);
extern void func_80096094(int);
extern void func_800972AC(void);
extern void func_80096964(void);
extern void func_80097C04(void);
extern void func_8009787C(void);
extern void func_80051A84(void *);
extern void func_80097DB0(void);
extern u32 func_8001E694(u32, int);
extern u32 func_8001E5A4(u32, int);

#define BYTE(offset) (*(u8 *)(scratch + (offset)))
#define WORD(offset) (*(u32 *)(scratch + (offset)))
#define RECORD(offset) (*(ScratchRecord *)(scratch + (offset)))
#define POINT (*(s16 *volatile *)(scratch + 0x2F4))

void func_80051810(void)
{
    unsigned char *scratch = (unsigned char *)0x1F800000;
    int mode = ScratchMode;

    /* Selector 5 and values outside 1 through 13 share the epilogue. */
    switch (mode) {
    case 1:
    case 12:
        BYTE(0x1E8) = 0;
        goto update;
    case 2:
        func_800975A0();
        break;
    case 3:
        if (BYTE(0x29B)) {
            func_80096808();
            RECORD(0x210) = RECORD(0x1F0);
        }
        break;
    case 4:
        if (BYTE(0x29B))
            func_80096094(1);
        break;
    case 6:
        if (BYTE(0x29B))
            func_800972AC();
        break;
    case 7:
        if (BYTE(0x29B))
            func_80096964();
        break;
    case 8: {
        u32 base = 0x40;
        if (BYTE(0x29B) < 2) {
            WORD(0x200) = -0x100;
            WORD(0x1F4) = -0xA00;
            WORD(0x1FC) = base;
            WORD(0x204) = 0;
            WORD(0x1F0) = base;
            WORD(0x1F8) = -0x2400;
        } else {
            func_80097C04();
        }
        break;
    }
    case 9:
        if (BYTE(0x29B))
            func_80096094(2);
        break;
    case 10:
        if (BYTE(0x29B) >= 2) {
            BYTE(0x1EC) = 0;
            func_8009787C();
            break;
        }
    update:
        func_80051A84(scratch + 0x1F0);
        break;
    case 11:
        if (BYTE(0x29B) < 3)
            func_80097DB0();
        break;
    case 13:
        if (BYTE(0x29B)) {
            u32 dx, dz;
            s16 *point;
            u32 angle;
            int x;

            /* The point pointer is read again between scratch writes and calls. */
            WORD(0x1FC) = POINT[1];
            WORD(0x200) = POINT[2];
            WORD(0x204) = POINT[3];
            BYTE(0x2E7) = 0xC0;
            dx = func_8001E694(0xC0, 0x2000);
            point = POINT;
            angle = BYTE(0x2E7);
            x = point[1];
            WORD(0x1F4) = -0xC00;
            WORD(0x1F0) = x + dx;
            dz = func_8001E5A4(angle, 0x2000);
            WORD(0x1F8) = POINT[3] + dz;
        }
        break;
    }
}

