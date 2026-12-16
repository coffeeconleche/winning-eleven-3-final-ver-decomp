typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern char D_8001542C[];
extern volatile u8 *D_800D3D24;
extern volatile u32 *D_800D3D3C, *D_800D3D40;
extern s32 func_800AD698(char *, ...);

#define CHANNEL_STATUS(offset) (*(volatile u32 *)(0x1F801088U + (offset)))

/* The R3000 masks variable shifts to five bits. */
#if defined(__mips__)
#define DMA_REG(name) __asm__(name)
#define SHIFT_BIT(result, one, shift) \
    __asm__ volatile("sllv %0,%1,%2" : "=r"(result) : "r"(one), "r"(shift))
#else
#define DMA_REG(name)
#define SHIFT_BIT(result, one, shift) \
    ((result) = (one) << ((u32)(shift) & 31U))
#endif

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

void func_800BA370(u32 channel, u32 address, u32 highWord, u32 lowWord,
                  volatile u32 control, u32 enableWord)
{
    register u32 high DMA_REG("s3") = highWord;
    register u32 low DMA_REG("s4") = lowWord;
    u32 attempts;
    u32 offset;
    u32 active;
    register u32 busyMask DMA_REG("v1");
    u32 limit;
    /* Both hardware readbacks use the same word at SP + 0x10. */
    volatile u32 readback;
    volatile u32 *registers;
    volatile u8 *status;
    u32 enable = (u8)enableWord;

    /* Keep the three command words available across the timeout call. */
    __asm__("" : : "r"(address), "r"(high), "r"(low));
    attempts = 0;
    offset = channel * 16;
    busyMask = 0x01000000U;
    active = CHANNEL_STATUS(offset) & busyMask;
    /* Keep the limit load with the first busy-test branch. */
    __asm__ volatile("" : : "r"(active));
    limit = 0x10000U;
    while (active) {
        if (attempts == limit) {
            func_800AD698(D_8001542C, CHANNEL_STATUS(offset));
            goto configure;
        }
        active = CHANNEL_STATUS(offset) & busyMask;
        ++attempts;
    }
configure:
    {
        register volatile u8 *mask DMA_REG("v1");
        u32 result;
        u32 one = 1;
        register u32 previous DMA_REG("a0");
        u32 bit;

        if (enable == one) {
            mask = (volatile u8 *)D_800D3D40;
            previous = mask[2];
            SHIFT_BIT(bit, one, channel);
            result = previous | bit;
        } else {
            mask = (volatile u8 *)D_800D3D40;
            SHIFT_BIT(bit, one, channel);
            previous = mask[2];
            result = previous & ~bit;
        }
        mask[2] = result;
    }
    readback = *D_800D3D40;

    /* Keep the interrupt and channel updates after the readback. */
    __asm__ volatile("" : : : "memory");
    {
        u32 bit;
        register u32 one DMA_REG("v1");
        register u32 shift DMA_REG("a2");
        register u32 baseAddress DMA_REG("a1");
        register u32 size DMA_REG("v0");
        register u32 state DMA_REG("a2");
        register volatile u32 *interruptControl DMA_REG("a0");

        shift = channel * 4;
        /* Keep the multiply and add in the retail order. */
        KEEP(shift);
        shift += 3;
        one = 1;
        SHIFT_BIT(bit, one, shift);
        baseAddress = 0x1F801080U;
        size = channel * 16;
        registers = (volatile u32 *)(size + baseAddress);
        interruptControl = D_800D3D3C;
        size = high << 16;
        state = *interruptControl;
        size |= low;
        state |= bit;
        *interruptControl = state;
        *registers++ = address;
        *registers++ = size;
    }

    status = D_800D3D24;
    while (!(*status & 0x40)) {
    }
    *registers = control;
    readback = *registers;
}
