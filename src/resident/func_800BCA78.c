typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern u8 *volatile D_8010C2A8[];
extern void func_800C0930(s16);
extern void func_800BE498(void);

#define BYTE(field) (*(volatile u8 *)(record + (field)))
#define HALF(field) (*(u16 *)(record + (field)))
#define WORD(field) (*(u32 *)(record + (field)))
#define FLAGS(base) (*(u32 *)((base) + 0x98))

void func_800BCA78(int group, int entry)
{
    u8 *volatile *bank;
    s32 shifted = (s32)((u32)group << 16);
    u32 base;
    s32 offset;
    u8 *record;
    u32 key;
    u32 word84, word8C, firstPointer, secondPointer;
    u16 half56;
    int lane;
    u32 scale;
    u32 initLevel;
    u16 *values;

    /* Interpret the low halfword of group as signed, then scale it by four. */
    base = (u32)D_8010C2A8;
    bank = (u8 *volatile *)((u32)(shifted >> 14) + base);
    offset = (s16)entry * 176;
    record = (u8 *)((u32)*bank + (u32)offset);
    /* Later flag writes reload the bank pointer. Keep the original record
     * pointer for the field resets after the two helpers. */
    FLAGS(record) &= ~1U;
    {
        u8 *current;
        current = (u8 *)((u32)offset + (u32)*bank);
        FLAGS(current) &= ~2U;
    }
    {
        u8 *current;
        current = (u8 *)((u32)offset + (u32)*bank);
        FLAGS(current) &= ~8U;
    }
    key = (u32)group | ((u32)entry << 8);
    {
        u8 *current;
        current = (u8 *)((u32)offset + (u32)*bank);
        FLAGS(current) &= ~0x400U;
    }
    {
        u8 *current;
        current = (u8 *)((u32)offset + (u32)*bank);
        FLAGS(current) |= 4U;
    }
    func_800C0930((s16)key);
    func_800BE498();

    /* Snapshot the fields before the first reset. */
    lane = 0;
    scale = 0x40;
    initLevel = 0x7F;
    word84 = WORD(0x84);
    word8C = WORD(0x8C);
    half56 = HALF(0x56);
    firstPointer = *(volatile u32 *)(record + 0x04);
    secondPointer = *(volatile u32 *)(record + 0x04);
    values = (u16 *)record;
    BYTE(0x14) = 0;
    WORD(0x88) = 0;
    BYTE(0x1C) = 0;
    BYTE(0x18) = 0;
    BYTE(0x19) = 0;
    BYTE(0x1E) = 0;
    BYTE(0x1A) = 0;
    BYTE(0x1B) = 0;
    BYTE(0x1F) = 0;
    BYTE(0x17) = 0;
    BYTE(0x21) = 0;
    BYTE(0x1C) = 0;
    BYTE(0x1D) = 0;
    BYTE(0x15) = 0;
    BYTE(0x16) = 0;
    WORD(0x90) = word84;
    WORD(0x94) = word8C;
    HALF(0x54) = half56;
    WORD(0x00) = firstPointer;
    WORD(0x08) = secondPointer;

    do {
        u8 *current = (u8 *)((u32)record + (u32)lane);
        *(volatile u8 *)(current + 0x37) = lane;
        *(volatile u8 *)(current + 0x27) = scale;
        values[0x60 / 2] = initLevel;
        /* Advance the lane after its three stores. */
        __asm__ volatile("" : "=r"(lane) : "0"(lane) : "memory");
        ++lane;
        ++values;
    } while (lane < 16);
    HALF(0x5C) = 0x7F;
    HALF(0x5E) = 0x7F;
}
