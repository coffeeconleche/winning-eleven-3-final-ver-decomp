#include "types.h"

extern u8 D_800FF748[];
extern u32 D_8010C330[];
extern void func_800729CC(void), func_800A5810(void), func_80096050(void);
extern void func_80051810(void), func_80098428(void), func_80089BD8(void);
extern void func_800204D8(void), func_8004ED68(u32), func_8005980C(u8 *);
extern void func_800171DC(void), func_8005BA30(u8 *, u32, u32);
extern void func_80078CE4(u8 *, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern void func_8001D470(u8,u8,s16,s16,u8,u32,u32,u32,u8);

void func_8007B41C(u32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    register u8 *cursor __asm__("$3");
    u8 *record;
    u8 *current;
    u32 index, side, dir, angle;
    register s32 i;
    u32 special;
    u32 mode;

    if (*(u16 *)(scratch + 0x334) != 0)
        func_800729CC();
    i = 0;
    special = 5;
    mode = 47;
    cursor = base + 0x77F;
    for (; i < 22; i++) {
        if (*(volatile u8 *)(scratch + 0x2E1) != special || cursor[3] == 0) {
            cursor[-1] = mode;
            cursor[0] = 0;
        }
        cursor += 1000;
    }
    index = (u8)(scratch[0x2AD] % 24U);
    scratch[0x2A8] = 0;
    record = base + index * 1000;
    *(u8 *)((u32)scratch + (u32)record[0x398] + 0x2CF) = 0;
    *(u8 *)((u32)scratch + (u32)(record[0x398] ^ 1) + 0x2CF) = 1;
    side = record[0x398];
    record[0x3AC] = (*(u32 *)((u8 *)D_8010C330 + record[0x392] * 12 + side * 264) >> 4) & 1;
    dir = 0x48;
    if (record[0x3AC] == 0)
        dir = 0x38;
    if ((s32)((u32)*(u16 *)(scratch + 0x2BC) << 16) < 0)
        *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) = -0x3280;
    else
        *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) = 0x3280;
    *(s16 *)(*(u8 **)(scratch + 0x2F4) + 4) = -32;
    if ((s32)((u32)*(u16 *)(scratch + 0x2BE) << 16) > 0) {
        dir -= 0x80;
        *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6) = 0x20C0;
    } else {
        *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6) = -0x20C0;
    }
    current = *(u8 **)(scratch + 0x2F4);
    angle = func_8005B36C(*(s16 *)(current + 2), *(s16 *)(current + 6),
                           record[0x399] == 0 ? 0x2BF0 : -0x2BF0, 0);
    (*(u8 **)(scratch + 0x2F4))[0x3A4] = angle;
    record[0x3AB] = (*(u8 **)(scratch + 0x2F4))[0x3A4];
    (*(u8 **)(scratch + 0x2F4))[0x396] = 0;
    func_8005BA30(record, 47, 0);
    record[0x397] = 1;
    record[0x3AA] = dir;
    func_80078CE4(record, (u8)dir);
    func_800A5810();
    func_80096050();
    func_80051810();
    func_80098428();
    scratch[0x1EC] = 0;
    func_80089BD8();
    *(u16 *)(scratch + 0x2B8) = 0x7FFF;
    *(u16 *)(scratch + 0x296) = 0;
    base[0x88A4] = 2;
    func_800204D8();
    func_8004ED68(0);
    func_8004ED68(1);
    *(u16 *)(scratch + 0x294) = 0;
    func_8005980C(record);
    func_800171DC();
    if (scratch[0x2E1] == 5) {
        func_8001D470(17, 9, 0, 0, 64, 4096, 4096, 4096, 0);
        base[0x6544] = 0;
        base[0x6454] = 0;
        base[0x647C] = 0;
    }
}
