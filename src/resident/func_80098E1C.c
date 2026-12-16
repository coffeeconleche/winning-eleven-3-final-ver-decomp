#include "types.h"

extern void func_800B1488(void *, void *);
extern void func_800B1348(void *, void *);
extern void func_800B11B8(void *, void *);
extern void func_800B12C8(void *, void *, void *);
extern void func_800ADC04(u32 *, u32 *);
extern u8 D_800E6D90[];
extern s16 D_800CA774[];
extern u8 D_800E8208[];
extern u8 D_800F3568[];

/* PS1 GTE register setup and projection operations. */
#define GTE_SET_MATRIX(m) __asm__ volatile( \
    "lw $12,0(%0); lw $13,4(%0); ctc2 $12,$0; ctc2 $13,$1;" \
    "lw $12,8(%0); lw $13,12(%0); lw $14,16(%0);" \
    "ctc2 $12,$2; ctc2 $13,$3; ctc2 $14,$4;" \
    "lw $12,20(%0); lw $13,24(%0); ctc2 $12,$5;" \
    "lw $14,28(%0); ctc2 $13,$6; ctc2 $14,$7" \
    : : "r"(m) : "$12", "$13", "$14", "memory")
#define GTE_PROJECT(v) __asm__ volatile( \
    "lwc2 $0,0(%0); lwc2 $1,4(%0); nop; nop; rtps" \
    : : "r"(v) : "memory")
#define GTE_STORE_SXY(p) __asm__ volatile("swc2 $14,0(%0)" : : "r"(p) : "memory")
#define GTE_GET_SZ(p) __asm__ volatile( \
    "mfc2 $12,$19; nop; sra $12,$12,2; sw $12,0(%0)" \
    : : "r"(p) : "$12", "memory")

void func_80098E1C(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    u16 coords[40];
    register s32 group;
    register s32 i;
    u32 shift;
    s32 depth;
    u8 *packet;

    *(u16 *)(scratch + 0x124) = *(u16 *)(record + 0x14);
    *(u16 *)(scratch + 0x126) = *(u16 *)(record + 0x16) + 0x800;
    *(u16 *)(scratch + 0x128) = *(u16 *)(record + 0x18);
    {
        u16 val = *(u16 *)(record + 8);
        *(u16 *)(scratch + 0x12E) = 0;
        *(u16 *)(scratch + 0x12C) = val;
    }
    {
        u16 val = *(u16 *)(record + 0x0C);
        *(u32 *)(scratch + 0x14C) = 0x1000;
        *(u32 *)(scratch + 0x150) = 0x1000;
        *(u32 *)(scratch + 0x154) = 0x1000;
        *(u16 *)(scratch + 0x130) = val;
    }
    func_800B1488(scratch + 0x124, scratch + 0x104);
    func_800B1348(scratch + 0x104, scratch + 0x14C);
    func_800B11B8(scratch + 0x1A8, scratch + 0x104);
    func_800B12C8(scratch + 0x1A8, scratch + 0x12C, scratch + 0x13C);
    {
    register u8 *hw  = (u8 *)0x1F800000;

    *(u32 *)(scratch + 0x118) = *(u32 *)(scratch + 0x13C) + *(u32 *)(scratch + 0x1BC);
    *(u32 *)(scratch + 0x11C) = *(u32 *)(scratch + 0x140) + *(u32 *)(scratch + 0x1C0);
    *(u32 *)(scratch + 0x120) = *(u32 *)(scratch + 0x144) + *(u32 *)(scratch + 0x1C4);
    {
        register u8 *matrix = scratch + 0x104;
        GTE_SET_MATRIX(matrix);
    }
    {
        register u8 *vertex;
        register u16 *saved;
        register u8 *first __asm__("$5");
        register u8 *projected;
        register u8 *arena;
        i = 0;

        saved = coords;
        vertex = D_800E6D90;
        arena = D_800E8208;
        *(u32 *)(scratch + 0x190) = (u32)arena;

        {
            register u32 raw __asm__("$3");
            register u32 bank;
            raw = record[0x8C];

            bank = scratch[0x29D];

            group = (s32)raw - 8;
            {
                register u32 bank_address __asm__("$3") = (u32)arena + bank * 15040u;
                register u32 group_address __asm__("$2");

                group_address = (u32)(group * 640 + 0xEB0);

                first = (u8 *)(bank_address + group_address);
            }
        }
        projected = first + 8;
        for (; i < 20; i++) {
            GTE_PROJECT(vertex);
            GTE_STORE_SXY(projected);
            saved[0] = *(u16 *)(first + 8);
            vertex += 8;
            saved[20] = *(u16 *)(first + 10);
            saved++;
        }
    }
    {
    register u32 group_offset;
    register u32 group_product;
    register s16 *map1;
    register s16 *map0;
    register u16 *coord_base;
    register u32 map_offset;
    i = 0;

    group_product = (u32)(group * 640);

    group_offset = group_product + 0xEB0;
    coord_base = coords;
    map1 = (s16 *)((u32)D_800CA774 + 4);
    map0 = map1 - 1;
    map_offset = 0;
    for (; i < 20; i++) {
        register u32 bank __asm__("$3") = *(volatile u8 *)(hw + 0x29D);
        u32 out = *(volatile u32 *)(hw + 0x190);
        s32 vertex = *(s16 *)((u32)D_800CA774 + map_offset);
        packet = (u8 *)(out + bank * 15040u + group_offset + i * 32);
        GTE_PROJECT((void *)((u32)D_800E6D90 + (u32)vertex * 8u));
        GTE_STORE_SXY(packet + 8);
        *(u16 *)(packet + 0x10) = *(u16 *)((u32)coord_base + (u32)((s32)*map0 * 2));
        *(u16 *)(packet + 0x12) = *(u16 *)((u32)coord_base + 0x28u + (u32)((s32)*map0 * 2));
        *(u16 *)(packet + 0x18) = *(u16 *)((u32)coord_base + (u32)((s32)*map1 * 2));
        *(u16 *)(packet + 0x1A) = *(u16 *)((u32)coord_base + 0x28u + (u32)((s32)*map1 * 2));
        GTE_GET_SZ(hw + 0xEC);
        depth = *(s32 *)(hw + 0xEC);
        if (depth > 0) {
            s32 bucket;
            u32 word;
            register u32 fixed __asm__("$4") = 14u;

            bank = *(volatile u8 *)(hw + 0x29D);
            word = *(volatile u32 *)hw;
            bank <<= 14;
            shift = fixed - word;
            /*
             * The PS1 variable shift masks its count to five bits.
             * For the positive GTE depth here, the defined C equivalent is
             *     bucket = depth >> (shift & 31u);
             * Keep this with the projection-depth operation so all scratchpad
             * shift counts retain the hardware behavior.
             */
            __asm__("sra %0,%1,%2" : "=r"(bucket) : "r"(depth), "r"(shift));
            func_800ADC04((u32 *)((u32)D_800F3568 + bank + (bucket << 2)), (u32 *)packet);
        }
        map1 += 3;
        map0 += 3;
        map_offset += 6;
    }
    }
    }
}
