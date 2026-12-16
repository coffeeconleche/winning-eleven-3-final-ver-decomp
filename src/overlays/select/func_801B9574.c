/* The normal build captures the actual incoming callee-saved $s4 at the
 * dispatch join, as the native code does for selectors outside 0..3. The
 * reference build takes that machine state explicitly as its second argument.
 *
 * The four high/low address splits address the same bytes of D_800FF748. They
 * avoid unused GCC 2.7.2 address temporaries while retaining the original frame.
 * Empty constraints preserve only initialized values and scheduling. The
 * normal-build u32 view of func_8001D004 retains its argument setup; its real
 * consumed width is u16, used by the reference. No extra storage is defined.
 */
#ifdef WE3_FUNC_801B9574_REFERENCE
#include "common.h"

extern u8 D_800FF748[], D_8010865D;
typedef struct { u16 halves[4]; u8 bytes[12]; } Fields20;
extern Fields20 D_801D8D90;
extern u8 *func_8001D004(u16);
extern void func_801941E0(u8,u32,Fields20 *,u8,u16,u8);
extern void func_80193FB4(u8,u16,u32,u16,u16,u8,u8,u16,u16,u16,u16,u8,u8,u8,u32,u8,u8);
extern u8 *func_801A9540(u8 *,s32,u8,s32,s32);
extern u8 *func_801A9614(u8 *,s32,u8,u8);

void func_801B9574(u8 arg0, u8 *incoming_s4) {
    u8 entry = arg0;
    u8 other;
    register u8 *current;
    u8 *p, *base = D_800FF748, *scratch = (u8 *)0x1F800000;
    u32 side, mode, select;
    s32 phase;
    u8 style;


    D_801D8D90.halves[0] = 0;
    D_801D8D90.halves[1] = 0x14;
    D_801D8D90.halves[2] = 0x7A;
    D_801D8D90.halves[3] = 0x68;
    D_801D8D90.bytes[0] = 0;
    D_801D8D90.bytes[1] = 0;
    D_801D8D90.bytes[2] = 0x20;
    mode = entry;
    select = (mode >= 2);
    {
        register u32 raw_side = select ^ D_8010865D;
        register u32 complement = raw_side ^ 1;
        other = complement;
        side = raw_side;
    }
    func_801941E0(0, 0x60000000, &D_801D8D90, 0, 1, 1);
    func_80193FB4(4, 0x30F1, 0, 0, 0, 0x1A, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
    func_80193FB4(5, 0x30F0, 0, 0, 0, 0x1A, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
    func_80193FB4(6, 0x30F4, 0, 0, 0, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
    current = incoming_s4;
    switch ((s32)mode) {
    case 0: {
        p = func_8001D004(0x30F0);
        p = func_801A9540(p, 0, 2, 0xB0, 0x61);
        p = func_801A9540(p, 0, 1, 0xB0, 0x61);
        p = func_801A9540(p + 12, 0, 2, 0xB0, 0x5B);
        func_801A9540(p, 0, 1, 0xB0, 0x5B);
        p = func_8001D004(0x30F4);
        p = func_801A9614(p, 0, 2, 0x50);
        p = func_801A9614(p, 0, 1, 0x50);
        p = func_801A9614(p, 0, 2, 0x50);
        p = func_801A9614(p, 0, 1, 0x50);
        p = func_801A9614(p, 0, 2, 0x5B);
        p = func_801A9614(p, 0, 1, 0x5B);
        p = func_801A9614(p, 0, 2, 0x5B);
        current = func_801A9614(p, 0, 1, 0x5B);
        break;
    }
    case 1:
    case 2: {
        style = mode == 1 ? 0x5B : 0x61;
        p = func_8001D004(0x30F0);
        {
            register u8 *next_ptr = p;
            register u32 align = 2;
            register u32 width = 0xB0;
            register u32 indexed;
            register u32 page;
            indexed = (u32)base + (u8)side;
            page = 0x10000U;
            page = indexed + page;
            p = func_801A9540(next_ptr, *(u8 *)(page - 0x545EU), align, width, 0x61);
        }
        p = func_801A9540(p, base[0xABA2 + other], 1, 0xB0, 0x61);
        p = func_801A9540(p + 12, 0, 2, 0xB0, style);
        func_801A9540(p, 0, 1, 0xB0, style);
        p = func_8001D004(0x30F4);
        {
            register u8 *next_ptr = p;
            register u32 align = 2;
            u32 indexed;
            register u32 page;
            indexed = (u32)base + (u8)side * 2;
            page = 0x10000U;
            page = indexed + page;
            p = func_801A9614(next_ptr, *(u8 *)(page - 0x545CU), align, 0x50);
        }
        p = func_801A9614(p, base[0xABA4 + other * 2], 1, 0x50);
        p = func_801A9614(p, base[0xABA5 + (u8)side * 2], 2, 0x50);
        p = func_801A9614(p, base[0xABA5 + other * 2], 1, 0x50);
        p = func_801A9614(p, 0, 2, style);
        p = func_801A9614(p, 0, 1, style);
        p = func_801A9614(p, 0, 2, style);
        current = func_801A9614(p, 0, 1, style);
        break;
    }
    case 3: {
        p = func_8001D004(0x30F0);
        {
            register u8 *next_ptr = p;
            register u32 align = 2;
            register u32 width = 0xB0;
            register u32 indexed;
            register u32 page;
            indexed = (u32)base + (u8)side;
            page = 0x10000U;
            page = indexed + page;
            p = func_801A9540(next_ptr, *(u8 *)(page - 0x545EU), align, width, 0x61);
        }
        p = func_801A9540(p, base[0xABA2 + other], 1, 0xB0, 0x61);
        p = func_801A9540(p + 12, scratch[0x2D1 + (u8)side], 2, 0xB0, 0x61);
        func_801A9540(p, scratch[0x2D1 + other], 1, 0xB0, 0x61);
        p = func_8001D004(0x30F4);
        {
            register u8 *next_ptr = p;
            register u32 align = 2;
            u32 indexed;
            register u32 page;
            indexed = (u32)base + (u8)side * 2;
            page = 0x10000U;
            page = indexed + page;
            p = func_801A9614(next_ptr, *(u8 *)(page - 0x545CU), align, 0x50);
        }
        p = func_801A9614(p, base[0xABA4 + other * 2], 1, 0x50);
        p = func_801A9614(p, base[0xABA5 + (u8)side * 2], 2, 0x50);
        p = func_801A9614(p, base[0xABA5 + other * 2], 1, 0x50);
        p = func_801A9614(p, scratch[0x2D3 + (u8)side * 4], 2, 0x50);
        p = func_801A9614(p, scratch[0x2D3 + other * 4], 1, 0x50);
        p = func_801A9614(p, scratch[0x2D4 + (u8)side * 4], 2, 0x50);
        current = func_801A9614(p, scratch[0x2D4 + other * 4], 1, 0x50);
        break;
    }
    default:
        break;
    }
    {
    register s32 post_mode = entry;
    register u8 *first_ptr = current;
    register u32 first_align;
    register u32 high_page;
    register u8 *result;
    register u32 color;
    if (post_mode != 3) goto normal_result;
    phase = scratch[0x2DF];
    if (phase < 2) goto normal_result;
    first_align = 2;
    if (phase < 4) goto phase_low;
    high_page = 0x1F800000U;
    if (phase < 6) goto phase_high;
    goto normal_result;
phase_low:
    {
        register u32 address = side << 2;
        register u32 page;
        page = 0x1F800000U;
        address = page + address;
        p = func_801A9614(first_ptr, *(u8 *)(address + 0x2D5U) + *(u8 *)(address + 0x2D6U), first_align, 0x50);
    }
    {
        register u8 *next_ptr = p;
        register u32 align = 1;
        register u32 index = other;
        register u32 page;
        register u32 address;
        page = 0x1F800000U;
        address = page + (index << 2);
        current = func_801A9614(next_ptr, *(u8 *)(address + 0x2D5U) + *(u8 *)(address + 0x2D6U), align, 0x50);
    }
    current[10] = 0x50;
    current[3] = 0;
    current[4] = 0x38;
    result = func_8001D004(0x30F0);
    color = 0x5B;
    goto result_color;
phase_high:
    {
        register u32 address = high_page | side;
        p = func_801A9614(first_ptr, *(u8 *)(address + 0x2DBU), first_align, 0x50);
    }
    {
        register u8 *next_ptr = p;
        register u32 align = 1;
        register u32 index = other;
        register u32 page;
        register u32 address;
        page = 0x1F800000U;
        address = page | index;
        current = func_801A9614(next_ptr, *(u8 *)(address + 0x2DBU), align, 0x50);
    }
    current[10] = 0x50;
    current[3] = 0x20;
    current[4] = 8;
    result = func_8001D004(0x30F0);
    color = 0x5B;
    goto result_color;
normal_result:
    {
        p = func_801A9614(first_ptr, 0, 2, 0x5B);
        p = func_801A9614(p, 0, 1, 0x5B);
        {
            register u32 key = 0x30F0;
            p[10] = 0x5B;
            result = func_8001D004(key);
        }
        color = 0x61;
    }
result_color:
    result[0x76] = color;
    ;
    }
    {
    register s32 final_mode = entry;
    switch (final_mode) {
    case 0: {
        register u8 *tail = func_8001D004(0x30F4);
        register u32 ink = 0x5B;
        register s32 count = 7;
        tail += 0x54;
        do {
            tail[10] = ink;
            --count;
            tail = (u8 *)((u32)tail - 12U);
        } while (count >= 0);
    }
    case 1: {
        register u8 *tail = func_8001D004(0x30F4);
        register u32 ink = 0x5B;
        register s32 count = 12;
        tail += 0x90;
        do {
            tail[0x6A] = ink;
            --count;
            tail = (u8 *)((u32)tail - 12U);
        } while (count >= 0);
        break;
    }
    case 2: {
        register u8 *tail = func_8001D004(0x30F4);
        register u32 ink = 0x5B;
        register s32 count = 12;
        tail += 0x90;
        do {
            tail[0x6A] = ink;
            --count;
            tail = (u8 *)((u32)tail - 12U);
        } while (count >= 0);
        break;
    }
    }
    }
}

#else
#include "common.h"

extern u8 D_800FF748[], D_8010865D;
typedef struct { u16 halves[4]; u8 bytes[12]; } Fields20;
extern Fields20 D_801D8D90;
extern u8 *func_8001D004(u32);
extern void func_801941E0(u8,u32,Fields20 *,u8,u16,u8);
extern void func_80193FB4(u8,u16,u32,u16,u16,u8,u8,u16,u16,u16,u16,u8,u8,u8,u32,u8,u8);
extern u8 *func_801A9540(u8 *,s32,u8,s32,s32);
extern u8 *func_801A9614(u8 *,s32,u8,u8);

void func_801B9574(u8 arg0) {
    u8 entry = arg0;
    u8 other;
    register u8 *current __asm__("$20");
    u8 *p, *base = D_800FF748, *scratch = (u8 *)0x1F800000;
    u32 side, mode, select;
    s32 phase;
    u8 style;


    D_801D8D90.halves[0] = 0;
    D_801D8D90.halves[1] = 0x14;
    D_801D8D90.halves[2] = 0x7A;
    D_801D8D90.halves[3] = 0x68;
    D_801D8D90.bytes[0] = 0;
    D_801D8D90.bytes[1] = 0;
    D_801D8D90.bytes[2] = 0x20;
    mode = entry;
    select = (mode >= 2);
    {
        register u32 raw_side __asm__("$2") = select ^ D_8010865D;
        register u32 complement __asm__("$8") = raw_side ^ 1;
        other = complement;
        side = raw_side;
    }
    func_801941E0(0, 0x60000000, &D_801D8D90, 0, 1, 1);
    func_80193FB4(4, 0x30F1, 0, 0, 0, 0x1A, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
    func_80193FB4(5, 0x30F0, 0, 0, 0, 0x1A, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
    func_80193FB4(6, 0x30F4, 0, 0, 0, 0x1D, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
    /* Capture the incoming preserved register before assigning current. */
    __asm__("" : "=r"(current));
    switch ((s32)mode) {
    case 0: {
        p = func_8001D004(0x30F0);
        p = func_801A9540(p, 0, 2, 0xB0, 0x61);
        p = func_801A9540(p, 0, 1, 0xB0, 0x61);
        p = func_801A9540(p + 12, 0, 2, 0xB0, 0x5B);
        func_801A9540(p, 0, 1, 0xB0, 0x5B);
        p = func_8001D004(0x30F4);
        p = func_801A9614(p, 0, 2, 0x50);
        p = func_801A9614(p, 0, 1, 0x50);
        p = func_801A9614(p, 0, 2, 0x50);
        p = func_801A9614(p, 0, 1, 0x50);
        p = func_801A9614(p, 0, 2, 0x5B);
        p = func_801A9614(p, 0, 1, 0x5B);
        p = func_801A9614(p, 0, 2, 0x5B);
        current = func_801A9614(p, 0, 1, 0x5B);
        break;
    }
    case 1:
    case 2: {
        style = mode == 1 ? 0x5B : 0x61;
        p = func_8001D004(0x30F0);
        {
            register u8 *next_ptr __asm__("$4") = p;
            register u32 align __asm__("$6") = 2;
            register u32 width __asm__("$7") = 0xB0;
            register u32 indexed __asm__("$2");
            register u32 page __asm__("$1");
            __asm__ volatile("" : : "r"(next_ptr), "r"(align), "r"(width));
            indexed = (u32)base + (u8)side;
            page = 0x10000U;
            __asm__("" : "=r"(indexed), "=r"(page) : "0"(indexed), "1"(page));
            page = indexed + page;
            p = func_801A9540(next_ptr, *(u8 *)(page - 0x545EU), align, width, 0x61);
        }
        p = func_801A9540(p, base[0xABA2 + other], 1, 0xB0, 0x61);
        p = func_801A9540(p + 12, 0, 2, 0xB0, style);
        func_801A9540(p, 0, 1, 0xB0, style);
        p = func_8001D004(0x30F4);
        {
            register u8 *next_ptr __asm__("$4") = p;
            register u32 align __asm__("$6") = 2;
            u32 indexed;
            register u32 page __asm__("$1");
            __asm__ volatile("" : : "r"(next_ptr), "r"(align));
            indexed = (u32)base + (u8)side * 2;
            __asm__ volatile("" : : "r"(indexed));
            page = 0x10000U;
            __asm__("" : "=r"(page) : "0"(page));
            page = indexed + page;
            p = func_801A9614(next_ptr, *(u8 *)(page - 0x545CU), align, 0x50);
        }
        p = func_801A9614(p, base[0xABA4 + other * 2], 1, 0x50);
        p = func_801A9614(p, base[0xABA5 + (u8)side * 2], 2, 0x50);
        p = func_801A9614(p, base[0xABA5 + other * 2], 1, 0x50);
        p = func_801A9614(p, 0, 2, style);
        p = func_801A9614(p, 0, 1, style);
        p = func_801A9614(p, 0, 2, style);
        current = func_801A9614(p, 0, 1, style);
        break;
    }
    case 3: {
        p = func_8001D004(0x30F0);
        {
            register u8 *next_ptr __asm__("$4") = p;
            register u32 align __asm__("$6") = 2;
            register u32 width __asm__("$7") = 0xB0;
            register u32 indexed __asm__("$2");
            register u32 page __asm__("$1");
            __asm__ volatile("" : : "r"(next_ptr), "r"(align), "r"(width));
            indexed = (u32)base + (u8)side;
            page = 0x10000U;
            __asm__("" : "=r"(indexed), "=r"(page) : "0"(indexed), "1"(page));
            page = indexed + page;
            p = func_801A9540(next_ptr, *(u8 *)(page - 0x545EU), align, width, 0x61);
        }
        p = func_801A9540(p, base[0xABA2 + other], 1, 0xB0, 0x61);
        p = func_801A9540(p + 12, scratch[0x2D1 + (u8)side], 2, 0xB0, 0x61);
        func_801A9540(p, scratch[0x2D1 + other], 1, 0xB0, 0x61);
        p = func_8001D004(0x30F4);
        {
            register u8 *next_ptr __asm__("$4") = p;
            register u32 align __asm__("$6") = 2;
            u32 indexed;
            register u32 page __asm__("$1");
            __asm__ volatile("" : : "r"(next_ptr), "r"(align));
            indexed = (u32)base + (u8)side * 2;
            __asm__ volatile("" : : "r"(indexed));
            page = 0x10000U;
            __asm__("" : "=r"(page) : "0"(page));
            page = indexed + page;
            p = func_801A9614(next_ptr, *(u8 *)(page - 0x545CU), align, 0x50);
        }
        p = func_801A9614(p, base[0xABA4 + other * 2], 1, 0x50);
        p = func_801A9614(p, base[0xABA5 + (u8)side * 2], 2, 0x50);
        p = func_801A9614(p, base[0xABA5 + other * 2], 1, 0x50);
        p = func_801A9614(p, scratch[0x2D3 + (u8)side * 4], 2, 0x50);
        p = func_801A9614(p, scratch[0x2D3 + other * 4], 1, 0x50);
        p = func_801A9614(p, scratch[0x2D4 + (u8)side * 4], 2, 0x50);
        current = func_801A9614(p, scratch[0x2D4 + other * 4], 1, 0x50);
        break;
    }
    default:
        break;
    }
    {
    register s32 post_mode __asm__("$3") = entry;
    register u8 *first_ptr __asm__("$4") = current;
    register u32 first_align __asm__("$6");
    register u32 high_page __asm__("$8");
    register u8 *result __asm__("$2");
    register u32 color __asm__("$3");
    if (post_mode != 3) goto normal_result;
    phase = scratch[0x2DF];
    if (phase < 2) goto normal_result;
    first_align = 2;
    if (phase < 4) goto phase_low;
    high_page = 0x1F800000U;
    if (phase < 6) goto phase_high;
    goto normal_result;
phase_low:
    {
        register u32 address __asm__("$2") = side << 2;
        register u32 page __asm__("$9");
        __asm__ volatile("" : : "r"(address));
        page = 0x1F800000U;
        __asm__("" : "=r"(page) : "0"(page));
        address = page + address;
        p = func_801A9614(first_ptr, *(u8 *)(address + 0x2D5U) + *(u8 *)(address + 0x2D6U), first_align, 0x50);
    }
    {
        register u8 *next_ptr __asm__("$4") = p;
        register u32 align __asm__("$6") = 1;
        register u32 index __asm__("$8") = other;
        register u32 page __asm__("$9");
        register u32 address __asm__("$2");
        __asm__ volatile("" : : "r"(next_ptr), "r"(align), "r"(index));
        page = 0x1F800000U;
        __asm__("" : "=r"(page) : "0"(page));
        address = page + (index << 2);
        __asm__("" : : "r"(index), "r"(page), "r"(address));
        current = func_801A9614(next_ptr, *(u8 *)(address + 0x2D5U) + *(u8 *)(address + 0x2D6U), align, 0x50);
    }
    current[10] = 0x50;
    current[3] = 0;
    current[4] = 0x38;
    result = func_8001D004(0x30F0);
    __asm__ volatile("" : : "r"(current));
    color = 0x5B;
    goto result_color;
phase_high:
    {
        register u32 address __asm__("$2") = high_page | side;
        p = func_801A9614(first_ptr, *(u8 *)(address + 0x2DBU), first_align, 0x50);
    }
    {
        register u8 *next_ptr __asm__("$4") = p;
        register u32 align __asm__("$6") = 1;
        register u32 index __asm__("$9") = other;
        register u32 page __asm__("$8");
        register u32 address __asm__("$2");
        __asm__ volatile("" : "=r"(index) : "0"(index));
        page = 0x1F800000U;
        address = page | index;
        __asm__("" : : "r"(page), "r"(address));
        current = func_801A9614(next_ptr, *(u8 *)(address + 0x2DBU), align, 0x50);
    }
    current[10] = 0x50;
    current[3] = 0x20;
    current[4] = 8;
    result = func_8001D004(0x30F0);
    __asm__ volatile("" : : "r"(result));
    color = 0x5B;
    goto result_color;
normal_result:
    {
        p = func_801A9614(first_ptr, 0, 2, 0x5B);
        p = func_801A9614(p, 0, 1, 0x5B);
        {
            register u32 key __asm__("$4") = 0x30F0;
            __asm__("" : "=r"(key) : "0"(key));
            p[10] = 0x5B;
            result = func_8001D004(key);
        }
        color = 0x61;
    }
result_color:
    result[0x76] = color;
    ;
    }
    {
    register s32 final_mode __asm__("$3") = entry;
    switch (final_mode) {
    case 0: {
        register u8 *tail __asm__("$2") = func_8001D004(0x30F4);
        register u32 ink __asm__("$4") = 0x5B;
        register s32 count __asm__("$3") = 7;
        __asm__ volatile("" : "=r"(ink) : "0"(ink));
        tail += 0x54;
        do {
            tail[10] = ink;
            --count;
            tail = (u8 *)((u32)tail - 12U);
        } while (count >= 0);
    }
    case 1: {
        register u8 *tail __asm__("$2") = func_8001D004(0x30F4);
        register u32 ink __asm__("$4") = 0x5B;
        register s32 count __asm__("$3") = 12;
        __asm__ volatile("" : "=r"(ink) : "0"(ink));
        tail += 0x90;
        do {
            tail[0x6A] = ink;
            --count;
            tail = (u8 *)((u32)tail - 12U);
        } while (count >= 0);
        break;
    }
    case 2: {
        register u8 *tail __asm__("$2") = func_8001D004(0x30F4);
        register u32 ink __asm__("$4") = 0x5B;
        register s32 count __asm__("$3") = 12;
        __asm__ volatile("" : "=r"(ink) : "0"(ink));
        tail += 0x90;
        do {
            tail[0x6A] = ink;
            --count;
            tail = (u8 *)((u32)tail - 12U);
        } while (count >= 0);
        break;
    }
    }
    }
}

#endif
