#include "types.h"

extern u8 D_800FF748[];
extern u8 D_8010865D;
extern u8 D_8010A5A8[];
extern u8 D_800EF78A[][1];
extern u8 D_800C6AD8[];
extern u32 D_8010C328[][1];
extern u8 D_800E7DE8;
extern void func_8004F25C(void);
extern void func_800AB620(u32);
extern void func_8001720C(void);

void func_8001EE84(u32 unused, u32 rawActor)
{
    register u8 *actor = (u8 *)rawActor;
    register u8 *scratch;
    register u8 *base = D_800FF748;
    register u8 *clock = D_8010A5A8;
    /* Reuse the incoming actor register after its last field read. */
    register u8 *record __asm__("$5");
    u32 count, selector;
    s32 value;
    register s32 extra;
    register s32 i;
    register u32 flag = D_8010865D;

    scratch = (u8 *)0x1F800000;
    if (flag == 0)
        *(u8 *)0x1F8002A8 = 11;
    else
        *(u8 *)0x1F8002A8 = 22;
    *(u32 *)(scratch + 0x198) = 1;
    scratch[0x2C2] = 0;
    *(u32 *)(scratch + 0x19C) = 2;
    scratch[0x1E8] = 0;
    if (scratch[0x2DF] < 2)
        *(u32 *)(scratch + 0x2C4) = (clock[0] + 1) * 9000;
    else
        *(u32 *)(scratch + 0x2C4) = (clock[0] + 1) * 3000;
    i = 0;
    *(u32 *)(scratch + 0x2C8) = 120;
    {
        register u32 v = D_800EF78A[actor[0x392] * 4 + actor[0x398] * 88][0];
        record = base + 0x796;
        extra = v - 2;
    }
    for (; i < 22; i++, record += 1000) {
        selector = *(volatile u8 *)(scratch + 0x2DF);
        if (selector == 0) {
            {
                u32 a = record[-0x1C] * 12;
                u32 b = record[-0x16] * 264;

                count = (D_8010C328[(a + b) >> 2][0] >> 8) & 15;
            }
            value = ((s32)D_800C6AD8[count] + count + extra) * 1000 + 9000;
            *(u16 *)record = (u16)(value * (clock[0] + 1));
        } else if (selector == 1) {
            {
                u32 a = record[-0x1C] * 12;
                u32 b = record[-0x16] * 264;

                count = (D_8010C328[(a + b) >> 2][0] >> 8) & 15;
            }
            value = ((s32)D_800C6AD8[count] + count + extra) * 1000 + 4500;
            *(u16 *)record = (u16)(value * (clock[0] + 1));
        }
    }
    base[0xAC73] = 0;
    func_8004F25C();
    scratch[0x1EC] = 0;
    if ((u32)(scratch[0x2E1] - 4) >= 2 && scratch[0x2CE] == 0) {
        u32 sound = 0x510;
        if (scratch[0x298] == 3 && !(D_800E7DE8 & 1))
            sound = 0x204;
        func_800AB620(sound);
    }
    func_8001720C();
}
