typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern u16 D_800C8544[], D_800F10A0[], D_8010CD44[];

/* The original switch default keeps the incoming values in these registers.
 * The low byte of a1 becomes the first slot and the low byte of t5 is its limit. */
register u32 scanIndex __asm__("a1");
register u32 slotLimit __asm__("t5");

/* Preserve the original address and operand lifetimes without emitting code. */
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

u32 func_8006EC80(u32 input)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 slot;
    s32 rate;
    u16 *timer;
    u16 *entry;
    register u32 slotOffset __asm__("t2");

    /* A selector specifies a half-open range of slots. */
    switch ((u8)input) {
    case 0:
        scanIndex = 0;
        slotLimit = 1;
        break;
    case 1:
        scanIndex = 1;
        slotLimit = 2;
        break;
    /* Preserve the repeat path between the switch cases as in the retail layout. */
    repeat:
        {
            u16 *countPtr = D_800F10A0;
            u32 count;
            countPtr = (u16 *)(slotOffset + (u32)countPtr);
            *timer = 0;
            count = *countPtr;
            *countPtr = count + 1;
            return *entry;
        }
    case 2:
        scanIndex = 0;
        slotLimit = 2;
        break;
    default:
        break;
    }

    rate = scratch[0x298] == 4 ? 1 : 2;
    slot = scanIndex;
    if ((u8)slot < (u8)slotLimit) {
        u16 *masks = D_800C8544;
        u16 *timers = D_8010CD44;
        u32 divisor = (u8)rate;
        u16 *repeatCounts = D_800F10A0;

        KEEP(timers);
        KEEP(divisor);
        KEEP(repeatCounts);
        do {
            u16 *packet;
            register u16 *repeats __asm__("t3");
            register u32 narrowedSlot __asm__("v1");
            u32 offset;

            scanIndex = 4;
            narrowedSlot = (u8)slot;
            KEEP(narrowedSlot);
            offset = narrowedSlot * 8;
            packet = (u16 *)((u32)scratch + offset);
            slotOffset = narrowedSlot * 2;
            timer = (u16 *)(slotOffset + (u32)timers);
            repeats = (u16 *)(slotOffset + (u32)repeatCounts);

            do {
                u32 index = (u8)scanIndex;
                register u32 bits __asm__("v0");
                u32 mask;
                register u32 maskOffset __asm__("v0") = index * 2;
                KEEP(maskOffset);
                entry = (u16 *)(maskOffset + (u32)masks);
                /* Edge state takes precedence over held state. */
                bits = *(u16 *)((u32)packet + 0x234);
                mask = *entry;

                bits = mask & bits;
                if (bits)
                    return (u16)mask;

                bits = *(u16 *)((u32)packet + 0x230);
                {
                    register u32 eligible __asm__("v0");
                    register s32 base __asm__("v0");
                    s32 threshold;
                    u32 count;
                    u32 next;
                    if (!(mask & bits))
                        goto next_mask;
                    eligible = index < 8;
                    if (!eligible)
                        goto next_mask;
                    base = 16;
                    threshold = base / (s32)divisor;
                    count = *timer;
                    if ((s32)count >= threshold)
                        goto repeat;
                    if (*repeats >= 2)
                        next = count + 3;
                    else
                        next = count + 1;
                    *timer = next;
                    return 0;
                }
            next_mask:
                scanIndex += 1;
            } while ((u8)scanIndex < 0x12);
            {
                u32 previous = (u8)slot;
                slot += 1;
                *(u16 *)((u32)timers + previous * 2) = 0;
                *(u16 *)((u32)repeatCounts + previous * 2) = 0;
            }
        } while ((u8)slot < (u8)slotLimit);
    }
    return 0;
}
