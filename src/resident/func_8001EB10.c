/* Reset native match state after the initialization helpers. Scratch bytes
 * are sampled after their preceding callbacks, including the final mode test.
 * The empty fence preserves store scheduling; the initialized scratch pointer
 * binding retains allocation. Neither supplies instructions or extra storage.
 * Native guest addresses, alignment and the complete data layouts are views.
 */
#include "common.h"

extern u8 D_800FF748[], D_8010A5A9;
extern void func_8005058C(void), func_8004FC54(u32), func_8001723C(u32), func_80050888(u32), func_8001720C(void), func_80017564(u32);
extern s32 func_8001E6B8(s32);
void func_8001EB10(void)
{
    u8 *base, *scratch;
    u8 flag;
    s32 random;
    func_8005058C();
    func_8004FC54(1);
    base = D_800FF748;
    scratch = (u8*)0x1F800000;
    if (scratch[0x2E1] == 0 && scratch[0x298] == 3) flag = 1;
    else flag = D_8010A5A9;
    *(u8*)0x1F800328 = flag;
    __asm__ volatile("" : : : "memory");
    scratch[0x2A1] = 0;
    scratch[0x2CE] = 0;
    {
        s32 team = 0;
        u32 byte_ff = 255;
        u32 off_q = 0x88D1;
        u32 off_p = 0x88A5;
        u8 *pair = base;
        s32 row = 0;
        register u8 *square __asm__("$6") = scratch;
        do {
            s32 j = 0;
            s32 index = row;
            u8 *p, *q, *end;
            u8 *team_base = base+team;
            u8 *team_scratch = scratch+team;
            team_base[0x8ED6] = 0;
            team_base[0x8ED4] = 0;
            team_base[0x8ED2] = 0;
            team_base[0x8ED0] = 0;
            team_base[0x8ECE] = 0;
            team_base[0x8ECC] = 0;
            team_base[0x8ECA] = 0;
            team_base[0x8EC8] = 0;
            square[0x2D6] = 0;
            square[0x2D5] = 0;
            square[0x2D4] = 0;
            square[0x2D3] = 0;
            team_scratch[0x2DB] = 0;
            team_scratch[0x2D1] = 0;
            team_base[0xAC70] = 0;
            scratch[0x333] = 0;
            team_scratch[0x334] = 0;
            for(;j < 32;j++) {
                u8 *dst = base+index;
                dst[0x88FF] = byte_ff;
                dst[0x88FE] = byte_ff;
                dst[0x88FD] = byte_ff;
                index += 3;
            }
            p = pair+off_p;
            q = pair+off_q;
            end = p+22;
            do {
                *q = 0;
                *p = 0;
                p++;
                q++;
            } while ((s32)(u32)p < (s32)(u32)end);
            pair += 22;
            row += 96;
            team++;
            square += 4;
        } while (team < 2);
    }
    base[0xAC76] = 0;
    base[0xAC77] = 0;
    base[0xAC75] = 0;
    *(u32*)(base+0xAC78) = 0;
    scratch[0x331] = 0;
    base[0xAC69] = func_8001E6B8(16);
    base[0xAC52] = func_8001E6B8(16);
    base[0xAC6B] = func_8001E6B8(16);
    base[0xAC50] = func_8001E6B8(16);
    base[0xAC57] = func_8001E6B8(16);
    base[0xAC66] = func_8001E6B8(16);
    base[0xAC6D] = func_8001E6B8(16);
    base[0xAC5C] = func_8001E6B8(16);
    base[0xAC5E] = func_8001E6B8(16);
    base[0xAC60] = func_8001E6B8(16);
    base[0xAC5D] = func_8001E6B8(10);
    base[0xAC68] = func_8001E6B8(16);
    base[0xAC67] = func_8001E6B8(16);
    base[0xAC5B] = func_8001E6B8(16);
    random = func_8001E6B8(16);
    base[0xAC61] = (u32)random+scratch[0x2DD]+scratch[0x2DE];
    base[0xAC62] = func_8001E6B8(16);
    func_8001723C(0);
    func_80050888(0);
    func_8001720C();
    if (scratch[0x298] == 5 && scratch[0x2E1] != 5) func_80017564(0xBF);
}
