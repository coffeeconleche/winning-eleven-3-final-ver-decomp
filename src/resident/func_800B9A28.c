#include "common.h"

typedef struct {
    u8 bytes[4];
} HeaderTag;

typedef union {
    u32 words[8];
    struct {
        u16 kind;
        u16 flags;
        u16 part;
        u16 parts;
        u16 stream;
        u8 other[18];
        HeaderTag tag;
    } header;
} Descriptor;

extern volatile u8 *D_800D3D24, *D_800D3D2C, *D_800D3D30;
extern volatile u32 *D_800D3D34, *D_800D3D38, *D_800D3D44, *D_800D3D54;
extern u32 D_800FF680, D_800E81D4, D_800E81D8, D_800EF91C, D_800D3D6C;
extern u32 D_8010A59C, D_8010C1C0, D_8010C1C4, D_8010CD4C, D_8010CD58, D_8010CD84, D_8010CE68;
extern u32 D_800F3560, D_800F0F68, D_800F0F6C, D_800E7654;
extern s16 D_800E81CC;
extern Descriptor *D_8010CD8C, *D_800E7208;
extern u32 *D_8010CD88;
extern void (*D_800EF8B4)(void);

extern s32 func_800B6FEC(u32, u8 *);
extern void func_800B9908(u32, u32);
extern void func_800B96D8(void);
/* Keep the fourth argument passed by the interrupt handler's original call sites. */
extern void copy_transfer(u32 *, const u32 *, u32, u32) __asm__("func_800BA344");
extern void func_800BA370(u32, void *, u32, u32, u32, u32, u32);

/* The handler reads physical PS1 stack bytes even when this call did not write them. */
register u8 *guest_stack __asm__("$29");

/* StCdInterrupt. The register bindings and empty barriers preserve the
 * original allocation and the order of descriptor and device accesses.
 */
void func_800B9A28(void)
{
    struct {
        u16 reserved; /* Stack slot before the two status halfwords. */
        volatile u16 flags, code;
    } event;
    HeaderTag fifo_header;
    u8 poll[8];
    Descriptor *descriptor;
    u32 i, dma_control;

    if (D_800FF680 == 1) {
        return;
    }
    if (D_800E81D4 != 0 && (*D_800D3D44 & 0x01000000)) {
        D_800EF91C = 1;
        if (D_8010CD4C != 0) {
            D_8010A59C++;
        }
        D_800D3D6C = 1;
        return;
    }
    if (func_800B6FEC(1, poll) == 5) {
        return;
    }
    {
        /* CdReady can return without writing the status buffer. */
        register u32 flags __asm__("$2") = ((volatile u8 *)guest_stack)[0x30];
        register u32 code __asm__("$3") = ((volatile u8 *)guest_stack)[0x31];
        __asm__("" : "=r"(flags), "=r"(code) : "0"(flags), "1"(code));
        event.flags = flags;
        event.code = code;
    }
    if (event.flags & 4) {
        D_800D3D6C = 3;
        return;
    }
    {
        register Descriptor *entry __asm__("$3") = D_8010CD8C + D_8010C1C0;
        __asm__("" : : "r"(entry));
        D_800E7208 = entry;
        __asm__("" : : "r"(entry) : "memory");
        if (((volatile Descriptor *)entry)->header.kind != 0) {
            if (D_8010CD4C != 0) {
                D_8010A59C++;
            }
            D_800D3D6C = 4;
            return;
        }
    }
    *D_800D3D24 = 0;
    *D_800D3D30 = 0;
    *D_800D3D24 = 0;
    *D_800D3D30 = 0x80;
    *D_800D3D34 = 0x20943;
    *D_800D3D38 = 0x1323;
    i = 0;
    if (D_800E81D8 == 0) {
        do {
            fifo_header.bytes[i++] = *D_800D3D2C;
        } while (i < 4);
        /* The physical stack view below observes these stores. */
        __asm__("" : : "m"(fifo_header));
        i = 0;
        {
            volatile u8 *fifo = D_800D3D2C;
            do {
                (void)*fifo;
            } while (++i < 8);
        }
    }
    {
        register u32 dma __asm__("$8") = 0x11000000;
        if (D_8010CD4C != 0) {
            __asm__("" : : "r"(dma));
            copy_transfer(D_800E7208->words, (const u32 *)(D_8010CD4C + (D_8010A59C << 11)), 8, 0);
        } else {
            func_800BA370(3, D_800E7208, 0, 8, dma, 0, 0);
        }
    }
    {
        register volatile u32 *dma_status __asm__("$4") = D_800D3D54;
        register u32 busy_mask __asm__("$3") = 0x01000000;
        if (*dma_status & busy_mask) {
            register volatile u32 *repeat_status __asm__("$3") = dma_status;
            register u32 repeat_mask __asm__("$4") = 0x01000000;
            __asm__("" : "=r"(repeat_status), "=r"(repeat_mask) : "0"(repeat_status), "1"(repeat_mask));
            do {
            } while (*repeat_status & repeat_mask);
        }
    }
    {
        register u32 bus __asm__("$4") = 0x20843;
        register Descriptor *entry __asm__("$2") = D_800E7208;
        register volatile u32 *bus_port __asm__("$3") = D_800D3D34;
        __asm__("" : : "r"(bus), "r"(entry), "r"(bus_port));
        /* In mode D_800E81D8 != 0 this is the prior stack tag. */
        entry->header.tag = *(const HeaderTag *)(guest_stack + 0x28);
        *bus_port = bus;
    }
    *D_800D3D38 = 0x1325;
    if (D_8010CD84 == 1) {
        register u32 wanted __asm__("$4") = D_800F0F6C;
        __asm__("" : "=r"(wanted) : "0"(wanted));
        if (wanted != 0) {
            register Descriptor *entry __asm__("$3") = D_800E7208;
            __asm__("" : "=r"(entry) : "0"(entry));
            if (wanted != entry->header.stream) {
                entry->header.kind = 0;
                __asm__("" : : : "memory");
                if (D_8010CD4C != 0) {
                    D_8010A59C++;
                }
                return;
            }
            D_8010CD84 = 0;
        }
    }
    descriptor = D_800E7208;
    if (descriptor->header.kind != 0x160 ||
    ((descriptor->header.flags >> 10) & 0x1f) != D_800F3560) {
        if (D_8010CD4C != 0) {
            D_8010A59C = 0;
        } else {
            (void)*(volatile u16 *)&descriptor->header.kind;
        }
        D_800D3D6C = 5;
        D_800E7208->header.kind = 0;
        return;
    }
    if (D_800E81CC != (s32)descriptor->header.part ||
    (D_800E7654 != 0 && D_800E7654 != descriptor->header.stream)) {
        D_800E7654 = 0;
        D_800E81CC = 0;
        func_800B9908(D_8010C1C4, D_8010C1C0 - D_8010C1C4);
        D_8010C1C0 = D_8010C1C4;
        D_800E7208->header.kind = 0;
        __asm__("" : : : "memory");
        if (D_8010CD4C != 0) {
            D_8010A59C++;
        }
        D_800D3D6C = 6;
        return;
    }
    {
        register Descriptor *entry __asm__("$3") = D_800E7208;
        __asm__("" : : "r"(entry));
        if (entry->header.part == 0) {
            u16 stream = entry->header.stream;
            D_800E81CC = 0;
            D_800E7654 = stream;
            if (D_8010CD58 != 0 && stream >= D_8010CD58) {
                D_800E7654 = 0;
                D_800E81CC = 0;
                func_800B9908(D_8010C1C4, D_8010C1C0 - D_8010C1C4);
                D_8010C1C0 = D_8010C1C4;
                D_800E7208->header.kind = 0;
                __asm__("" : : : "memory");
                D_8010CD84 = 1;
                if (D_800EF8B4 != 0) {
                    D_800EF8B4();
                }
                if (D_8010CD4C != 0) {
                    D_8010A59C++;
                }
                D_800D3D6C = 7;
                return;
            }
            descriptor = D_800E7208;
            if (D_8010CE68 - D_8010C1C0 - 1 < descriptor->header.parts) {
                const u32 *source;
                u32 *destination;
                register u32 occupied __asm__("$2");
                register s32 base_kind;
                if (D_8010CD58 == 0) {
                    descriptor->header.kind = 1;
                    __asm__("" : : : "memory");
                    D_8010CD84 = 1;
                    if (D_800EF8B4 != 0) {
                        D_800EF8B4();
                    }
                    if (D_8010CD4C != 0) {
                        D_8010A59C++;
                    }
                    D_800D3D6C = 8;
                    return;
                }
                /* This check uses the signed halfword view of the ring base. */
                base_kind = *(const s16 *)D_8010CD8C;
                __asm__("" : : "r"(base_kind));
                if (base_kind != 0) {
                    descriptor->header.kind = 0;
                    __asm__("" : : : "memory");
                    if (D_8010CD4C != 0) {
                        D_8010A59C++;
                    }
                    D_800D3D6C = 9;
                    return;
                }
                occupied = 1;
                __asm__("" : : "r"(occupied));
                descriptor->header.kind = occupied;
                __asm__("" : : : "memory");
                destination = D_8010CD8C->words;
                source = D_800E7208->words;
                i = 0;
                D_8010C1C0 = 0;
                do {
                    *destination++ = *source++;
                } while (++i < 8);
                D_800E7208 = D_8010CD8C;
            }
            D_8010C1C4 = D_8010C1C0;
        }
    }
    D_800D3D6C = 10;
    D_800E81CC = (u16)((u16)D_800E81CC + 1);
    D_8010CD88 = (u32 *)((u32)D_8010CD8C + (D_8010CE68 << 5) + D_8010C1C0 * 0x7e0U);
    dma_control = 0x11000000;
    if (D_800E81D4 != 0) {
        *D_800D3D34 = 0x20943;
        *D_800D3D38 = 0x1323;
    } else {
        *D_800D3D34 = 0x21020843;
        dma_control = 0x11400100;
    }
    {
        register Descriptor *entry __asm__("$2") = D_800E7208;
        register u32 last __asm__("$3");
        register u32 current __asm__("$2");
        __asm__("" : : "r"(entry));
        last = entry->header.parts - 1;
        current = entry->header.part;
        __asm__("" : : "r"(last), "r"(current));
        if (last == current) {
            D_800FF680 = 1;
            if (D_8010CD4C != 0) {
                copy_transfer(D_8010CD88, (const u32 *)(D_8010CD4C + (D_8010A59C << 11) + 0x20), 0x1f8, 1);
                D_8010A59C++;
            } else {
                func_800BA370(3, D_8010CD88, 0, 0x1f8, dma_control, 1, 0);
            }
            D_800E81CC = 0;
            D_800E7654 = 0;
            D_800F3560 = D_800F0F68;
        } else {
            if (D_8010CD4C != 0) {
                copy_transfer(D_8010CD88, (const u32 *)(D_8010CD4C + (D_8010A59C << 11) + 0x20), 0x1f8, 0);
                D_8010A59C++;
            } else {
                func_800BA370(3, D_8010CD88, 0, 0x1f8, dma_control, 0, 0);
            }
        }
    }
    *D_800D3D38 = 0x1325;
    D_800E7208->header.kind = 3;
    D_8010C1C0++;
    if (D_8010CD4C != 0 && D_800FF680 != 0) {
        func_800B96D8();
    }
}
