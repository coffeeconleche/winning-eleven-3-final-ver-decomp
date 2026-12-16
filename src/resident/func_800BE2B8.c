typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u16 words[8];
} Row16;
typedef struct {
    u16 words[16];
} Row32;

extern s16 D_800E78DE[];
extern u8 D_800E81E0[];
extern u16 D_800EF980;
extern Row16 *D_800F1098;
extern Row32 *D_800F20B0;

/* These two address views overlap at the scaled index halfword. */
typedef struct {
    s16 selector;
    s16 channel;
    s16 outputIndex;
} SelectorView;

typedef struct {
    s16 scaledIndex;
    s16 rowIndex;
} OutputView;

extern SelectorView D_8010A3E0;
extern OutputView D_8010A3E4;
extern u16 D_8010A41E[];
extern u16 D_8010A420[];
extern u16 D_8010A422[];
extern u32 D_8010CE28[];

/* Keep the original variable-shift site. The R3000 masks its count to five bits. */
#if defined(__mips__)
#define CHANNEL_BIT(result, bit, selected) \
    __asm__ volatile("sllv %0,%1,%2" : "=r"(result) : "r"(bit), "r"(selected))
#else
#define CHANNEL_BIT(result, bit, selected) \
    ((result) = (bit) << ((u32)(selected) & 31U))
#endif

#define REQUEST_BYTE(offset) (*(s8 *)((u32)request + (u32)(offset)))
#define REQUEST_CHANNEL (*(s16 *)((u32)request - 2U))
#define REQUEST_ROW(table) \
    ((Row32 *)((u32)(32 * (REQUEST_BYTE(-21) * 16 + REQUEST_BYTE(-16))) + (u32)(table)))

void func_800BE2B8(void)
{
    s32 count = 0;
    OutputView *request = &D_8010A3E4;
    s16 *channelField;
    u32 bit;
    u32 *cursor;
    SelectorView *selector;
    s32 index;
    u16 value;
    s32 channel;

    /* Retain a single request base for the early field loads and stores. */
    __asm__("" : "=r"(request) : "0"(request));
    channelField = (s16 *)((u32)request - 2U);
    bit = 1;
    __asm__("" : : "r"(bit));
    cursor = D_8010CE28;
    channel = REQUEST_CHANNEL;
    request->scaledIndex = channel * 8;
    request->rowIndex = REQUEST_BYTE(-16) + REQUEST_BYTE(-21) * 16;
    *(s16 *)((u32)D_800E78DE + (u32)(channel * 54)) = 0x7FFF;

    /* The channel field is reloaded for every flag word. */
    do {
        count++;
        {
            s32 selected = *channelField;
            u32 flags = *cursor;
            u32 mask;

            CHANNEL_BIT(mask, bit, selected);
            *cursor = flags & ~mask;
        }
        cursor++;
    } while (count < 16);

    selector = &D_8010A3E0;
    __asm__("" : "=r"(selector) : "0"(selector));
    /* The signed division selects a 16-byte row. Parity selects its halfword. */
    if ((selector->selector & 1) > 0) {
        Row16 *record;
        s32 outSlot;
        {
            Row16 *table = D_800F1098;
            u32 offset = ((selector->selector - 1) / 2) * 16;
            record = (Row16 *)(offset + (u32)table);
        }
        outSlot = selector->outputIndex;
        /* Keep the scaled-index load ahead of the row halfword load. */
        __asm__ __volatile__("" : : : "memory");
        value = record->words[6];
        index = outSlot * 2;
    } else {
        Row16 *record;
        s32 outSlot;
        {
            Row16 *table = D_800F1098;
            u32 offset = ((selector->selector - 1) / 2) * 16;
            record = (Row16 *)(offset + (u32)table);
        }
        outSlot = selector->outputIndex;
        __asm__ __volatile__("" : : : "memory");
        value = record->words[7];
        index = outSlot * 2;
    }
    *(u16 *)((u32)D_8010A41E + (u32)index) = value;
    *(u8 *)((u32)D_800E81E0 + (u32)selector->channel) |= 8;
    __asm__ volatile("" : : "r"(selector));
    {
        OutputView *request = &D_8010A3E4;
        Row32 *table;

        __asm__("" : "=r"(request) : "0"(request));
        table = D_800F20B0;
        /* Both row reads use this table pointer and reload the byte pair. */
        *(u16 *)((u32)D_8010A420 + (u32)(request->scaledIndex * 2)) =
            REQUEST_ROW(table)->words[8];
        *(u16 *)((u32)D_8010A422 + (u32)(request->scaledIndex * 2)) =
            REQUEST_ROW(table)->words[9] + D_800EF980;
        *(u8 *)((u32)D_800E81E0 + (u32)REQUEST_CHANNEL) |= 0x30;
    }
}

#undef REQUEST_ROW
#undef REQUEST_CHANNEL
#undef REQUEST_BYTE
