#include "common.h"

extern u8 D_800FF748[], D_8010A322, D_8018B1F0[];
extern volatile u8 D_801D8803, D_801D8804, D_801D8A48, D_801D8B18, D_801D8DFB, D_801D8DFC,
    D_801DA2F0, D_801DADB6, D_801DA333, D_801DA334, D_801DA618;
extern volatile u16 D_801DA5D0, D_801DA5D2, D_801DA5D4, D_801DA5D6;
extern u8 * volatile D_801D8A4C;
extern void func_800171C4(u32), func_801A9C54(void), func_801AA7C4(u8), func_801B84D8(u8),
    func_801B8708(u8), func_801B8A20(void), func_801B8BB0(u8, u8), func_801B8CD4(void),
    func_801B8F38(void), func_801B9100(void);
extern s32 func_8006F07C(u32), func_8006F0DC(u8, u8), func_8018EA8C(s32, u8), func_801A9A08(void),
    func_801ACE2C(s32), func_801AE294(s32), func_801B7804(void);
/* The state update consumes the low byte of the actual word-sized sum.
 * GCC 2.7.2 reserves the union's natural stack slot although it keeps this
 * value in a register. The reference view uses ordinary u8 conversion;
 * the matching view relies on the native little-endian union layout. */
#ifdef WE3_REFERENCE_LOW_BYTE
#define LOW_BYTE(value) ((u8)(value))
#else
#define LOW_BYTE(value) (((union { u8 byte; u32 word; }){ .word = (value) }).byte)
#endif
#define STEP do { next = base[0xABDA];  next++; goto store_next; } while (0)
void func_801B70C4(void) {
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    register u32 a, b __asm__("$3");
    register u32 next __asm__("$2"), next1;
    D_801D8A48 = 1;
    switch (D_8010A322) {
    case 0:
        base[0x8F22] = 0;
        base[0x8F23] = 0;
        base[0xABA8] = 0;
        D_801D8B18 = 1;
        D_801D8DFC = 0;
        D_801D8DFB = 0;
        D_801DA2F0 = 0;
        D_801DADB6 = 0;
        D_801DA5D0 = 0;
        D_801DA5D2 = 0;
        D_801DA5D4 = 1;
        /* Keep the state read after the preceding global stores. */
        __asm__("" : : : "memory");
        next1 = base[0xABDA];
        D_801DA5D6 = 4;
        base[0xABA1] = 0;
        base[0xABA0] = 0;
        next1++;
        goto store_next1;
    case 1:
        func_801B84D8(1);
        STEP;
    case 2:
        /* D_8018B1F0 is also the interior label at entry 61 of the dispatch
         * table. Each row lookup uses the current mode, including rereads. */
        {
            register s32 index  = 0;
            register u32 mode  = base[0x8F20];
            if (mode) {
                register u8 *table  = D_8018B1F0;
                register u32 val3  = 3, valff  = 255;
                do {
                    register u32 offset  = mode<<6;
                    register u8 *entry;
                    offset+=(u32)table;
                    entry = *(u8 **)(offset+index*4);
                    entry[6] = val3;
                    entry[7] = index;
                    entry[8] = valff;
                    mode = base[0x8F20];
                    index++;
                } while (index<(s32)mode);
            }
        }
        func_801B84D8(0);
        base[0xABDA] = 10;
        return;
    case 10:
        func_801B8708(0);
        base[0x8F23] = 0;
        next = base[0xABDA];
        D_801DADB6 = 0;
        next++;
        goto store_next;
    case 11:
        func_801B8CD4();
        if (D_801DA618) STEP;
        func_801B8A20();
        func_801B8BB0(1, 2);
        func_801B8BB0(5, 3);
        func_801B84D8(0);
        return;
    case 12:
        base[0x8F15] = 0;
        func_801A9A08();
        STEP;
    case 13:
        func_801B84D8(0);
        func_801AA7C4(1);
        STEP;
    case 14:
        func_801B8708(0);
        func_801B8CD4();
        func_801A9C54();
        {
            register u8 *pos  = base+base[0xABA0]*36;
            register u32 value  = pos[0x8F26];
            pos[0x8F26] = value+1;
        }
        {
            register u8 *pos  = base+base[0xABA1]*36;
            register u32 value  = pos[0x8F26];
            pos[0x8F26] = value+1;
        }
        {
            register u8 *pos  = base+base[0xABA0]*36;
            pos[0x8F37] = D_801D8A4C[5];
        }
        {
            register u8 *pos  = base+base[0xABA1]*36;
            pos[0x8F37] = D_801D8A4C[5];
        }
        STEP;
    case 15:
        {
            register u32 v0 __asm__("$2") = scratch[0x2D1];
            register u32 v1 __asm__("$3") = scratch[0x2D2];
            D_801DA333 = v0;
            D_801DA334 = v1;
            a = v0;
            b = v1;
        }
        if (a>=b) {
            a = base[0xABA0];
            b = base[0xABA1];
        }
        else {
            a = base[0xABA1];
            b = base[0xABA0];
        }
        D_801D8803 = a;
        D_801D8804 = b;
        D_801D8A4C[6] = 3;
        D_801D8A4C[7] = D_801D8803;
        D_801D8A4C[8] = D_801D8804;
        base[0xABDA] = 20;
        return;
    case 20:
        func_801B84D8(0);
        {
            register u32 status  = D_801D8A4C[4];
            if (status==0xFF) {
                func_801B8A20();
                base[0xABA8] = D_801D8803;
                func_801B8F38();
                D_801DA2F0 = 0;
                base[0xABDA] = 30;
            }
            else {
                register u32 ten = 10;
                register u32 value  = base[0x8F22];
                base[0xABDA] = ten;
                base[0x8F22] = value+1;
            }
            return;
        }
    case 30:
        func_801B9100();
        next = base[0xABDA];
        D_801DADB6 = 1;
        next++;
        goto store_next;
    case 31:
        if (func_8006F07C(16)) STEP;
        return;
    case 32:
        {
            register s32 result  = func_8018EA8C(1, 0);
            register u32 current  = base[0xABDA];
            {
                register u32 sum = current+result;
                base[0xABDA] = LOW_BYTE(sum);
            }
            return;
        }
    case 33:
        if (!func_8006F0DC(64, 0)) return;
        next = 40;
        goto store40;
    case 41:
        {
            register s32 result  = func_801B7804();
            if (result==1) goto case41_one;
            if (result!=2) return;
            next = 50;
            goto store50;
            case41_one:
                base[0xABDA] = 30;
            return;
        }
    case 51:
        {
            register s32 result  = func_801AE294(0);
            if (result==1) goto case51_one;
            if (result!=2) return;
            next = 60;
            goto store60;
            case51_one:
                next = 40;
            store40:
                base[0xABDA] = next;
            return;
        }
    case 40:
    case 50:
    case 60:
        next = base[0xABDA];
        base[0xABD8] = 0;
        next++;
        store_next:
            base[0xABDA] = next;
        return;
    case 61:
        {
            register s32 result  = func_801AE294(1);
            if (result==1) goto case61_one;
            if (result!=2) return;
            base[0xABDA] = 70;
            return;
            case61_one:
                next = 50;
            store50:
                base[0xABDA] = next;
            return;
        }
    case 70:
        D_801D8DFC = 0;
        D_801D8DFB = 1;
        /* Keep the state read after the preceding global stores. */
        __asm__("" : : : "memory");
        next1 = base[0xABDA];
        scratch[0x2A2] = 65;
        base[0xABD8] = 0;
        next1++;
        store_next1:
            base[0xABDA] = next1;
        return;
    case 71:
        {
            register s32 result  = func_801ACE2C(3);
            if (result==1) goto case71_one;
            if (result==3) goto case71_three;
            return;
            case71_one:
                next = 60;
            store60:
                base[0xABDA] = next;
            return;
            case71_three:
                func_801B8708(1);
            scratch[0x29F] = 0;
            func_800171C4(255);
            return;
        }
    default:
        return;
    }
}
