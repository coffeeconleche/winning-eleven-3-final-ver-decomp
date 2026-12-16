#include "common.h"

/* Partial byte views of existing mapped storage; no complete object layouts
* or gameplay meanings are asserted. Scratch addresses require translation in
* a native port. Preserve native alignment, selector/count bounds and aliasing.
* Both known callers supply no consumed arguments and discard the result.
* Fixed registers and the initialized one/count ties retain actual live values;
* no additional data or stack storage is defined. */
extern u8 D_800FF748[], D_800EF78B[], D_800E7660[], D_8010A5D8[];
extern u8 D_800E6CD0[], D_800C8118[], D_800E7620[], D_8010C538;
extern void func_800729CC(void), func_8007B41C(void), func_800772F8(void);
extern void func_80079D5C(void), func_8001F53C(void), func_8005ADE4(void);
extern void func_8007A774(void), func_8004A2D0(void);
#define FLAG(at) (*(u8 *)((u32)D_800EF78B+(u32)(at)))
void func_80072A2C(void)
{
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    s32 i;
    s32 j;
    register u32 found __asm__("$9");
    if (scratch[0x2E1] == 5) {
        func_800729CC();
        if (scratch[0x29A] == 13) {
            register u8 *p __asm__("$2") = base + 1000;
            for (i = 21; i >= 0; i--, p+=1000) *p = 0;
        }
        switch (scratch[0x29A]) {
        case 4:
            if (scratch[0x29B]) {
                scratch[0x29B] = 1;
                func_8007B41C();
            }
            break;
        case 2:
            {
                u32 mode = scratch[0x29B];
                D_8010C538 = 1;
                if (mode<2) {
                    scratch[0x29B] = 0;
                    func_800772F8();
                } else {
                    scratch[0x29B] = 2;
                    func_80079D5C();
                }
            }
            break;
        }
        return;
    }
    if (scratch[0x2A1] == 0) {
        u8 *p;
        func_800729CC();
        p = base+1000;
        for (i = 21; i >= 0; i--, p+=1000) *p = 0;
    }
    i = 0;
    found = 0;
    {
        u32 mappingOffset = 0x8E9C;
        s32 flagsOffset = 0;
        register u8 *row __asm__("$7") = base;
detect_rows:
        {
            u8 *p;
            j = 0;
            p = row+mappingOffset;
detect_entries:
            {
                u8 flags = FLAG(*p*4+flagsOffset);
                if ((flags&1) && !(flags&0x12)) { found = 1; goto detect_next; }
            }
            j++; p++;
            if (j<22) goto detect_entries;
detect_next:
            flagsOffset+=88; i++; row+=22;
            if (i<2) goto detect_rows;
        }
    }
    if (scratch[0x333]) {
        u32 one = 1;
        register u32 selected __asm__("$2");
        __asm__("" : "=r"(one) : "0"(one));
        selected = (u8)found;

        if (selected) {
            register u32 mode __asm__("$2") = scratch[0x2C0];
            D_8010C538 = 0;
            i = 0;
            if (mode != one) goto append_init;
            {
                u8 *saved;
                u8 *pending;
                scratch[0x333] = 0;
                saved = D_800E7660;
                pending = D_8010A5D8;
clear_rows:
                {
                    u8 *p;
                    u8 *q;
                    register u8 *end __asm__("$6");
                    ((u8 *)((u32)scratch+(u32)i))[0x334] = 0;
                    p = saved;
                    q = pending;
                    end = saved+3;
clear_entries:
                    *q++=0; *p++=0;
                    if ((s32)p<(s32)end) goto clear_entries;
                    saved+=3; i++; pending+=3;
                    if (i<2) goto clear_rows;
                }
            }
        }
    }
    i = 0;
append_init:
    {
        u32 mappingOffset = 0x8E9C;
        u8 *start = D_800E6CD0;
        u8 *sc = scratch;
        u8 *saved = D_800E7660;
        s32 flagsOffset = 0;
        u8 *row = base;
        s32 offset3 = 0;
append_rows:
        {
            register s32 localOffset __asm__("$18") = offset3;
            s32 flagOffset = flagsOffset;
            register u8 *scHere __asm__("$12") = sc;
            u8 *startHere = start;
            u8 *p = start;
            u32 count;
            u8 *order;
            s32 n;
            u8 *output;

            count = sc[0x334];
            __asm__("" : "=r"(count) : "0"(count));
            order = row+mappingOffset;
            n = count;
            output = (u8 *)((u32)n+(u32)saved);
append_entries:
            {
                u8 flags = FLAG(*order*4+flagOffset);
                if (flags&1) {
                    if (!(flags&0x12)) {
                        if ((s32)p >= (s32)(startHere+11)) {
                            *output++=*order;
                            scHere[0x334]++;
                        } else {
                            u8 *pending = D_8010A5D8+localOffset;
                            pending+=n;
                            *pending = *order;
                            n++;
                        }
                    }
                    if ((s32)p >= (s32)(startHere+11)) {
                        u32 index = *order*4+flagOffset;
                        u32 value = FLAG(index);

                        FLAG(index) = value|0x10;
                    } else {
                        u32 index = *order*4+flagOffset;
                        u32 value = FLAG(index);

                        FLAG(index) = value|2;
                    }
                }
                *p++=*order++;
            }
            if ((s32)p<(s32)(startHere+22)) goto append_entries;
            start+=22; sc++; saved+=3; flagsOffset+=88; row+=22; i++; offset3+=3;
            if (i<2) goto append_rows;
        }
    }
    i = 0;
    {
        u32 mappingOffset = 0x8E9C;
        u8 *saved = D_800E7660;
        register u8 *sc __asm__("$12") = scratch;
        register u8 *row __asm__("$11") = D_800E6CD0;
        register u8 *rowBase __asm__("$13") = base;
        register u8 *pending __asm__("$25") = D_8010A5D8;
        register s32 offset3 __asm__("$24") = 0;
replace_rows:
        {
            j = 0;
            if (j<sc[0x334]) {
                s32 localOffset = offset3;
                u8 *localPending = pending;

replace_pending:
                {
                    u8 *from = localPending+j;
                    u8 *toBase = (u8 *)((u32)localOffset+(u32)saved);
                    u8 *to = toBase+j;
                    u8 *p = row;
                    u8 *order = rowBase+mappingOffset;
                    u8 *end = row+11;
replace_entries:
                    {
                        if (*from == *order) *p = *to;
                        p++; order++;
                    }
                    if ((s32)p<(s32)end) goto replace_entries;
                }
                j++;
                if (j<sc[0x334]) goto replace_pending;
            }
            sc++; row+=22; rowBase+=22; pending+=3; i++; offset3+=3;
            if (i<2) goto replace_rows;
        }
    }
    if (scratch[0x29C] == 5) {
        switch (scratch[0x29A]) {
        case 0:
            *(u16 *)(scratch+0x294) = 0;
            func_8001F53C();
            break;
        case 4:
            if (scratch[0x29B]) {
                scratch[0x29B] = 1;
                func_8005ADE4(); func_8007B41C();
            }
            func_800729CC();
            break;
        case 2:
            {
                u32 mode = scratch[0x29B];
                D_8010C538 = 1;
                if (mode<2) {
                    scratch[0x29B] = 0; func_800772F8();
                } else {
                    scratch[0x29B] = 2; func_80079D5C();
                }
            }
            func_800729CC();
            break;
        case 3:
            *(u16 *)(scratch+0x294) = 0;
            func_800729CC();
            if (scratch[0x29B]) {
                scratch[0x29B] = 1;
                func_8007A774(); func_8004A2D0();
            }
            break;
        case 9:
            *(u16 *)(scratch+0x294) = 0;
            func_800729CC();
            break;
default:
            {
                u8 *saved;
                register u8 *positions __asm__("$10");
                register u8 *p __asm__("$5");
                i = 0;
                while (i<22) {
                    saved = D_800E6CD0;
                    positions = D_800C8118;
                    p = base+0x779;
                    do {
                        u32 id = p[1];
                        u32 side = (u8)(scratch[0x2E0]^(i/11));
                        u8 *scSide;
                        u32 qOffset;
                        u8 *q;

                        scSide = scratch+side;
                        qOffset = side*22;

                        q = (u8 *)(qOffset+(u32)saved);
                        for (j = 0; j<11; j++, q++) {
                            if (id == *q)
                            *p = *(positions+scSide[0x2FD]*11+j);
                        }
                        i++; p+=1000;
                    } while (i<22);
                }
            }
            break;
        }
    }
    if (scratch[0x2A0] && scratch[0x2E1] != 5) {
        if (scratch[0x29A]) return;
        if (scratch[0x2DF]) return;
        if (*(u32 *)(scratch+0x2D0)&0xFFFF00) return;
    }
    i = 0;
    {
        u32 mappingOffset = 0x8E9C;
        register u8 *row __asm__("$7") = base;
        u8 *saved = D_800E7620;
copy_rows:
        {
            u8 *p = saved;
            u8 *q = row+mappingOffset;
            u8 *end = saved+22;
copy_entries:
            *p++=*q++;
            if ((s32)p<(s32)end) goto copy_entries;
            row+=22; i++; saved+=22;
            if (i<2) goto copy_rows;
        }
    }
}
