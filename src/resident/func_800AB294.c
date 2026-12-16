/* Resident audio initialization, 0x800AB294..0x800AB61F.
 * The byte at D_800CE824 is reread after the loader call. If it is nonzero,
 * the original uses incoming s7 as the destination base; otherwise it uses
 * 0x801E0000. The register declarations capture the native entry context.
 *
 * Initialized register-bound scalars retain GCC 2.7.2 allocation; the real
 * saved-register values and return address are saved and restored explicitly.
 * The frame has 16 outgoing bytes, compiler slots at sp+0x10..0x5f,
 * and saved native registers at sp+0x60..0x80. The slots are compiler
 * allocation for used scalars, not a claim about historical object layouts.
 * These compiler extensions are not a portable host ABI. The independently
 * executable reference model uses explicit register and memory state.
 */
#include "common.h"

extern u8 D_800E6B88, D_800E6BD8, D_800E6AEA, D_800E6BD9, D_800E6B00, D_800E6B14, D_800E6B74, D_800E6B90, D_800E6B15;
extern u16 D_800E6B76, D_800E6B34, D_800E6AEC, D_800E6B4C, D_800E6B16, D_800E6B44, D_800E6ADC, D_800E6AD6, D_800E6B6C, D_800CE750;
extern s16 D_800E6ABC;
extern u32 D_800E6BB8, D_800E6B5C;
extern u16 D_800EF898[], D_8010CD7E;
extern u8 D_800CE824[], D_800CE826[], D_800CEA25[], D_80014B38[];
extern u32 D_800CE808[], D_800CE80C[], D_800CE81C[], D_800CE820[];
extern void func_800BC718(s32, s32), func_800C0B98(s32), func_800A96C4(void), func_800BDD88(s32), func_800BDE38(void), func_800BDCF8(s32, s32), func_800BC658(s32, s32, s32), func_800AD698(void*), func_800C1188(s32), func_800BCD68(s32), func_800BC9B8(void), func_800A95E8(void), func_800AB03C(void), func_800A9714(s32), func_800A98E0(s32);
extern s32 func_800C39E8(s32), func_800A9128(u32, u32, u8*), func_800C0BF8(u8*, u32, u32), func_800C1028(u8*, s32, u32);
register u32 native_ra __asm__("$31");
register u32 native_s0 __asm__("$16");
register u32 native_s1 __asm__("$17");
register u32 native_s2 __asm__("$18");
register u32 native_s3 __asm__("$19");
register u32 native_s4 __asm__("$20");
register u32 native_s5 __asm__("$21");
register u32 native_s6 __asm__("$22");
register u32 native_incoming_s7 __asm__("$23");
void func_800AB294(void)
{
    register volatile u32 clear_value __asm__("$4"), first_cursor __asm__("$3"), second_cursor __asm__("$2");
    register volatile s32 initial_offset __asm__("$16"), sectors __asm__("$5"), amount __asm__("$5");
    register volatile u32 blocks __asm__("$2"), flag __asm__("$6");
    register u32 bank_address;
    register u8 *volatile destination __asm__("$4");
    register volatile s32 initial_volume __asm__("$4");
    volatile u8 local_zero;
    register volatile s32 channel_count __asm__("$4"), i __asm__("$21");
    register volatile s32 entry __asm__("$20"), result __asm__("$17"), remaining __asm__("$16"), chunk __asm__("$18");
    register volatile s32 offset2 __asm__("$22"), io_status __asm__("$2");
    register volatile u32 source __asm__("$19");
    volatile u32 saved_native_s0, saved_native_s1, saved_native_s2, saved_native_s3;
    volatile u32 saved_native_s4, saved_native_s5, saved_native_s6, saved_native_s7, saved_native_ra;
    clear_value = 9999;
    saved_native_s5 = native_s5;
    i = 7;
    first_cursor = (u32)(D_800EF898+7);
    saved_native_ra = native_ra;
    saved_native_s7 = native_incoming_s7;
    saved_native_s6 = native_s6;
    saved_native_s4 = native_s4;
    saved_native_s3 = native_s3;
    saved_native_s2 = native_s2;
    saved_native_s1 = native_s1;
    saved_native_s0 = native_s0;
    local_zero = 0;
    D_800E6B88 = 1;
    D_800E6B76 = 0;
    D_800E6B34 = 0;
    D_800E6BD8 = 0;
    D_800E6AEC = 0;
    D_800E6B4C = 0;
    D_800E6B16 = 0;
    D_800E6AEA = 0;
    D_800E6BD9 = 0;
    D_800E6B00 = 0;
    D_800E6B14 = 0;
    D_800E6B74 = 1;
    D_800E6BB8 = 0;
    {
        do {
            *(u16 *)first_cursor = clear_value;
            first_cursor -= 2U;
            i--;
        } while (i >= 0);
    }
    {
        i = 15;
        second_cursor = (u32)&D_8010CD7E;
        do {
            *(u16 *)second_cursor = 0;
            second_cursor -= 2U;
            i--;
        } while (i >= 0);
    }
    bank_address = 0x801E1800;
    initial_volume = 0;
    D_800E6B90 = 0;
    D_800E6B15 = 0;
    D_800E6B5C = bank_address;
    {
        func_800BC718(initial_volume, 0);
        channel_count = 22;
        func_800C0B98(channel_count);
        i = 0;
        func_800A96C4();
        func_800BDD88(2);
        entry = 0;
        func_800BDE38();
        result = func_800C39E8(2);
        func_800BDCF8(40, 40);
        func_800BC658(0, 0, 1);
        do {
            chunk = 65536;
            if (D_800CE826[entry] == 1) {
                source = *(u32*)((u8*)D_800CE80C+entry);
                {
                    initial_offset = entry;
                    do {
                        if (D_800CE824[initial_offset] == 0) result = func_800A9128(*(u32*)((u8*)D_800CE808+initial_offset), source, (u8*)0x801E0000);
                    }while (result != 0);
                }
                if (D_800CE824[entry] == 0) native_incoming_s7 = 0x801E0000;
                *(u8 *)(native_incoming_s7 + 0xA02U) = 0x60;
                *(u8 *)(native_incoming_s7 + 0x902U) = 0x6f;
                *(u8 *)(native_incoming_s7 + 0x904U) = 0x32;
                *(u8 *)(native_incoming_s7 + 0x913U) = 0x4c;
                *(u8 *)(native_incoming_s7 + 0x916U) = 5;
                result = (s16)func_800C0BF8((u8*)0x801E0000, D_800CE824[entry], 0x41010);
                *(u8 *)(native_incoming_s7 + 0x9e2U) = 0x7f;
                *(u8 *)(native_incoming_s7 + 0x9e4U) = 0x50;
                *(u8 *)(native_incoming_s7 + 0x9f6U) = 6;
                *(u8 *)(native_incoming_s7 + 0xab6U) = 11;
                *(u8 *)(native_incoming_s7 + 0xaf6U) = 11;
                if (result == -1)func_800AD698(D_80014B38);
                {
                    blocks = *(u32*)((u8*)D_800CE820+entry);
                    source = *(u32*)((u8*)D_800CE81C+entry);
                    remaining = (s32)(blocks<<11);
                }
                if (remaining < chunk)chunk = remaining;
                if (remaining > 0) {
                    offset2 = entry;
                    do {
                        {
                            do {
                                sectors = chunk;
                                if (chunk < 0) sectors = chunk + 2047;
                                io_status = func_800A9128(source, sectors >> 11, (u8*)0x801E3000);
                            } while (io_status != 0);
                        }
                        {
                            destination = (u8*)0x801E3000;
                            amount = chunk;
                            flag = D_800CE824[offset2];
                            __asm__ volatile("" : "=r"(source) : "0"(source));
                            source += 32;
                            remaining = (s32)((u32)remaining-(u32)chunk);
                            result = (s16)func_800C1028(destination, amount, flag);
                        }
                        func_800C1188(1);
                        if (chunk < remaining) goto keep_chunk;
                        chunk = remaining;
                        keep_chunk:;
                    } while (remaining > 0);
                }
            }
            i++;
            entry += 48;
        } while (i <= 0);
    }
    func_800BCD68(4096);
    D_800E6B44 = *(u8 *)((u32)D_800CEA25 + (u32)(s32)D_800E6ABC);
    func_800BC718(127, 127);
    func_800BC9B8();
    D_800E6B88 = 2;
    func_800A95E8();
    D_800E6B4C = 0;
    func_800AB03C();
    func_800A9714(12);
    func_800A98E0(12);
    D_800E6ADC = 0;
    D_800E6AD6 = 0;
    D_800E6B6C = D_800CE750;
    __asm__ volatile("" : : : "memory");
    native_ra = saved_native_ra;
    native_incoming_s7 = saved_native_s7;
    native_s6 = saved_native_s6;
    native_s5 = saved_native_s5;
    native_s4 = saved_native_s4;
    native_s3 = saved_native_s3;
    native_s2 = saved_native_s2;
    native_s1 = saved_native_s1;
    native_s0 = saved_native_s0;
}
