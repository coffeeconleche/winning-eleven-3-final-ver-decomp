typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern u8 D_800E6BD9;
extern u16 D_800E6BAA;
extern u8 D_800E6AE0, D_800E6AE1, D_800E6AE2;
extern u8 D_800E6AFD, D_800E6AFE, D_800E6AFF;
extern u8 D_800CE9D4[], D_800CDDD4[];
extern s32 func_800B72A4(u32, u8 *, u8 *);
extern u32 func_800BA738(void);
extern u32 func_800B7450();
extern u32 func_800B9510(u32);
extern u32 func_800B7020(u32);
extern void func_800A91E4(void);

s32 func_800A920C(s32 selection)
{
    u8 saved[8];
    u8 mode[8];

    D_800E6BD9 = 0;
    D_800E6BAA = 0;
    mode[0] = 3;
    while (!func_800B72A4(0xE, mode, 0)) {
    }

    if (selection != -1) {
        u32 offset = ((u32)selection - 0x200U) * 6;
        u32 position;
        u8 *table;
        /* Preserve the command-2 result through the unconditional command-3 call. */
        register s32 result __asm__("s0");

        D_800E6AE0 = *(u8 *)((u32)D_800CE9D4 + offset);
        D_800E6AE1 = *(u8 *)((u32)(D_800CE9D4 + 1) + offset);
        position = (u32)selection * 6;
        D_800E6AE2 = *(u8 *)((u32)(D_800CE9D4 + 2) + offset);
        table = D_800CDDD4;
        do {
            result = func_800B72A4(2, (u8 *)(position + (u32)table), 0);
            func_800B72A4(3, 0, 0);
        } while (!result);
    } else {
        u8 first = D_800E6AFD;
        u8 second = D_800E6AFE;
        u8 third = D_800E6AFF;
        /* Preserve the command-2 result through the unconditional command-3 call. */
        register s32 result __asm__("s0");
        saved[0] = first;
        saved[1] = second;
        saved[2] = third;
        func_800BA738();
        func_800B7450(0);
        func_800B9510(0);
        func_800B7020((u32)func_800A91E4);
        do {
            result = func_800B72A4(2, saved, 0);
            func_800B72A4(3, 0, 0);
        } while (!result);
    }
    return 0;
}
