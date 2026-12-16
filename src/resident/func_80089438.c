#include "common.h"

/* Resident memory views: 1000-byte records and two interleaved halfword
 * table axes. These declarations describe this executable, not a portable API. */
extern u8 D_800FF748[];
extern u8 D_800EF9C8;
extern s16 D_800C7DF8[][10][2];
extern s16 D_800C7DFA[][10][2];
extern void func_80089C08(void *);
extern s32 func_8004FBC4(s32);
extern void func_8001DD50(s32);
extern void func_80089BD8(void);
extern void func_8004FD14(u8);
extern void func_800AB620(s32);
extern u8 func_80087BF8(void);
extern s32 func_8005C7A0(u32);
extern s32 func_8001E6B8(s32);
extern u8 func_800526C8(u8);
extern void func_8005BA30(void *, u8, u8);
extern void func_80097D6C(void);
extern void func_80055974(void);
extern void func_800171DC(void);
extern u8 func_8005CE30(u8);
extern u8 func_8005CE14(u8);
extern void func_8001722C(s32);
extern void func_800171C4(s32);
extern void func_800171FC(s32);
extern void func_800597C8(u8);

#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define U(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(u32 *)((u8 *)(p)+(o)))

void func_80089438(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *base = D_800FF748;
    u8 *record = base + 1000;
    u8 *fields;
    s32 i;
    s32 index;
    /* Measured register-allocation guides; neither reserves frame storage. */
    register s32 number __asm__("$4");
    s32 value;
    s32 row;
    s32 offset;
    s32 second;
    register s32 result __asm__("$2");
    s32 absY;
    s32 x;
    s32 flag;

    for (i = 0; i < 22; i++, record += 1000) {
        func_80089C08(record);
    }
    if (func_8004FBC4(0)) {
        func_8001DD50(11);
        func_80089BD8();
        func_8004FD14(1);
        switch (D_800EF9C8) {
        case 0:
            func_800AB620(17);
        default:
            if (func_80087BF8()) {
                record = base + 1000;
                for (i = 0; i < 22; i++, record += 1000) {
                    fields = record + 0x397;
                    number = B(fields,-10);
                    if (number != 1 && number != 12) {
                        index = number-2;
                        if (number >= 13U) index = number-13;
                        value = D_800C7DF8[B(scratch+B(fields,1),0x2FD)][index][0];
                        if (B(fields,2)) value = -value;
                        H(fields,-0x395) = value;
                        /* Identity only: retain the scalar index across the first
                         * halfword store while reloading the aliased row byte. */
                        __asm__("" : "=r"(index) : "0"(index));
                        row = B(scratch+B(fields,1),0x2FD);
                        offset = index*4;
                        offset += row*40;
                        second = *(s16 *)((u8 *)D_800C7DFA+offset);
                        if (B(fields,2)) result = -second;
                        else result = second;
                        H(fields,-0x391) = result;
                        H(fields,-0x395) = func_8005C7A0(0x500) + H(fields,-0x395)*6/10;
                        H(fields,-0x391) = func_8005C7A0(0x500) + H(fields,-0x391)*6/10;
                    }
                    if (func_8001E6B8(4) &&
                        ((!B(base,0xABDB) && func_800526C8(B(fields,-10)) != func_800526C8(B(scratch,0x2AD))) ||
                         (B(base,0xABDB) && func_800526C8(B(fields,-10)) == func_800526C8(B(scratch,0x2AD))))) {
                        W(fields,9) = 0;
                        if (func_8001E6B8(2)) func_8005BA30(record,0x21,0);
                        else if (func_8001E6B8(2)) func_8005BA30(record,0x46,0);
                        else func_8005BA30(record,0x47,0);
                        B(fields,-1) = 17;
                        B(fields,0) = 16;
                    } else {
                        B(fields,-1) = 46;
                        B(fields,0) = 0;
                    }
                }
                func_80097D6C();
                B(scratch,0x2A9) = 0;
                B(scratch,0x2A8) = 0;
                B(*(u8 **)(scratch+0x2F4),0x396) = 0;
                H(*(u8 **)(scratch+0x2F4),4) = -32;
                W(scratch,0x2F8) = 255;
                B(scratch,0x331) = 0;
                func_80055974();
                func_800171DC();
            } else {
                if (!B(base,0xABDB)) B(scratch,0x2A8) = func_8005CE30(B(scratch,0x2AD));
                else B(scratch,0x2A8) = func_8005CE14(B(scratch,0x2AD));
                func_8001722C(3);
            }
            break;
        case 2: func_800171C4(9); goto common;
        case 3: func_800171C4(4); goto common;
        case 1: func_800171C4(12);
        common:
            func_800171FC(1);
            break;
        case 4:
            record = base + (u8)((u8)B(scratch,0x2AD)%24)*1000;
            func_800171C4(2);
            absY = (s16)U(scratch,0x2BE);
            /* Both negations operate on promoted signed halfwords. */
            if (absY < 0) absY = -absY;
            flag = 0;
            if (absY < 4852) {
                x = (s16)U(scratch,0x2BC);
                if ((B(record,0x399) && -x < -9186) ||
                    (!B(record,0x399) && x < -9186)) {
                    flag = 1;
                    func_800171FC(2);
                }
            }
            func_800597C8(flag);
            break;
        }
    }
}
