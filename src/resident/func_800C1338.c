#include "common.h"

extern volatile u32 *D_800D559C;
extern u16 *volatile D_800D558C;
extern u32 D_800D55A8, D_800D55AC, D_800D55B0, D_800D55B4;
extern u32 D_800D55B8, D_800D55BC, D_800D55C0, D_800D55C4, D_800D55C8;
extern u16 D_800D55A4, D_800F0EA8[];
extern u8 D_800D55CC[], D_8001551C[], D_8001552C[];
extern void func_800C1E10(void);
extern void func_800C15B8(void *, u32);
extern void func_800AD698(const u8 *, const u8 *);

s32 func_800C1338(s32 mode)
{
    register u16 *p asm("$2");
    register s32 n asm("$4");
    register u16 *cursor asm("$5");

    *D_800D559C |= 0x000b0000;
    p = D_800D558C;
    D_800D55A8 = 0;
    D_800D55AC = 0;
    D_800D55A4 = 0;
    *(volatile u16 *)&p[0xc0] = 0;
    *(volatile u16 *)&p[0xc1] = 0;
    /* This store occupies the helper call's delay slot. */
    p[0xd5] = 0;
    func_800C1E10();

    p = D_800D558C;
    *(volatile u16 *)&p[0xc0] = 0;
    *(volatile u16 *)&p[0xc1] = 0;
    __asm__ volatile("" : "=r"(p) : "0"(p) : "memory");
    {
        register u32 status asm("$2") = *(volatile u16 *)(p + 0xd7) & 0x7ff;
        register u32 count asm("$3");

        __asm__ volatile("" : "=r"(status) : "0"(status) : "$3");
        count = 0;
        if (status) {
            __asm__("" : "=r"(count) : "0"(count));
            count++;
            do {
                if (count >= 0xf01U) {
                    {
                        register const u8 *msg asm("$4") = D_8001551C;
                        register u32 arg asm("$5");
                        __asm__("" : "=r"(msg) : "0"(msg));
                        /* D_8001552C is fixed at 0x8001552c in the resident image. */
                        arg = 0x80010000U;
                        __asm__("" : "=r"(arg) : "0"(arg));
                        func_800AD698(msg, (const u8 *)(arg + 0x552cU));
                    }
                    goto initialized;
                }
                status = *(volatile u16 *)(D_800D558C + 0xd7) & 0x7ff;
                count++;
            } while (status);
        }
    }
initialized:
    n = 0;
    cursor = D_800F0EA8;
    __asm__("" : "=r"(n), "=r"(cursor) : "0"(n), "1"(cursor));
    D_800D55B0 = 2;
    D_800D55B4 = 3;
    D_800D55B8 = 8;
    D_800D55BC = 7;
    __asm__ volatile("" ::: "memory");
    p = D_800D558C;
    *(volatile u16 *)&p[0xd6] = 4;
    *(volatile u16 *)&p[0xc2] = 0;
    *(volatile u16 *)&p[0xc3] = 0;
    *(volatile u16 *)&p[0xc6] = 0xffff;
    *(volatile u16 *)&p[0xc7] = 0xffff;
    *(volatile u16 *)&p[0xcc] = 0;
    *(volatile u16 *)&p[0xcd] = 0;
    {
        do {
            __asm__("" : "=r"(n), "=r"(cursor) : "0"(n), "1"(cursor));
            *cursor++ = 0;
            n++;
        } while (n < 10);
    }
    {
        register s32 result asm("$2");
        result = 0;
        if (mode) goto finish;
        {
            register u8 *first asm("$4") = D_800D55CC;
            __asm__("" : "=r"(first) : "0"(first));
            D_800D55A4 = 0x200;
            p = D_800D558C;
            *(volatile u16 *)&p[0xc8] = 0;
            *(volatile u16 *)&p[0xc9] = 0;
            *(volatile u16 *)&p[0xca] = 0;
            *(volatile u16 *)&p[0xcb] = 0;
            *(volatile u16 *)&p[0xd8] = 0;
            *(volatile u16 *)&p[0xd9] = 0;
            *(volatile u16 *)&p[0xda] = 0;
            *(volatile u16 *)&p[0xdb] = 0;
            __asm__ volatile("" ::: "$5");
            func_800C15B8(first, 16);
            {
                register volatile u16 *cursor asm("$3");
                register s32 n asm("$4") = 0;
                register u32 w asm("$6") = 0x3fff, h asm("$5") = 0x200;
                __asm__("" : "=r"(n), "=r"(w), "=r"(h) : "0"(n), "1"(w), "2"(h));
                cursor = D_800D558C;
                /* A label only: keeps the load-delay nop outside the loop target. */
                __asm__ volatile("$L99999:" : "=r"(cursor) : "0"(cursor));
                do {
                    cursor[0] = 0;
                    cursor[1] = 0;
                    cursor[2] = w;
                    cursor[3] = h;
                    cursor[4] = 0;
                    cursor[5] = 0;
                    cursor += 8;
                    n++;
                } while (n < 24);
            }
            p = D_800D558C;
            *(volatile u16 *)&p[0xc4] = 0xffff;
            /* These two stores likewise occupy their helper calls' delay slots. */
            p[0xc5] = 0xff;
            func_800C1E10();
            func_800C1E10();
            func_800C1E10();
            func_800C1E10();
            p = D_800D558C;
            *(volatile u16 *)&p[0xc6] = 0xffff;
            p[0xc7] = 0xff;
            func_800C1E10();
            func_800C1E10();
            func_800C1E10();
            func_800C1E10();
        }
        result = 0;
        __asm__("" : "=r"(result) : "0"(result));
finish:
        __asm__("" : "=r"(result) : "0"(result));
        {
            register u16 *end asm("$4") = D_800D558C;
            __asm__("" : "=r"(end) : "0"(end));
            D_800D55C0 = 1;
            *(volatile u16 *)&end[0xd5] = 0xc000;
            D_800D55C4 = 0;
            D_800D55C8 = 0;
            __asm__ volatile("" ::: "memory");
        }
        return result;
    }
}
