#include "common.h"

extern void func_8005C1CC(u8 *record, u32 index);

/* Partial record access view; complete layout and field meanings are unknown.
 * Only the two signed halfword fields this routine corrects are named. */
typedef struct {
    u16 unknown0;
    s16 value2;
    u16 unknown4;
    s16 value6;
} Resident498ACView;

/* Matching-only GCC 2.7.2 register lifetimes, not volatile guest fields.
 * All qualified values are initialized and used. Eight word/pointer slots
 * plus a halfword round to 40 bytes; with outgoing/saved areas the frame is
 * naturally 72 bytes. The compiler emits no accesses to those local slots.
 * No padding object or input-only observer is used.
 *
 * abs(-32768) is 32768 as a word, then deliberately narrows back to -32768
 * for the signed-halfword comparisons. Preserve this edge case, not a clamp.
 * The shift left is unsigned; the signed conversion/arithmetic right shift
 * use this compiler's documented 32-bit two's-complement target behavior.
 * Other arithmetic fits s32; stores retain low16. Empty tied outputs hand off
 * initialized values actually used by later comparisons/corrections.
 */
void func_800498AC(u8 *record)
{
    register Resident498ACView *volatile r __asm__("$17") = (Resident498ACView *)record;
    u8 *scratch;
    register volatile s32 xabs __asm__("$16");
    register volatile s32 dist __asm__("$18");
    register volatile s32 f0 __asm__("$2");
    register volatile s32 yl __asm__("$2");
    register volatile s32 yc __asm__("$3");
    register volatile s32 yn __asm__("$2");
    register volatile s32 f0c __asm__("$3");
    register s32 m __asm__("$2");
    s32 n;
    register volatile u16 limit __asm__("$5");

    xabs = r->value2;
    if (xabs < 0) {
        xabs = -xabs;
    }
    func_8005C1CC(record, 0);
    dist = xabs;
    xabs = (s32)((u32)xabs << 16);
    scratch = (u8 *)0x1F800000;

    f0 = *(s16 *)(scratch + 0xF0);
    xabs >>= 16;
    __asm__ ("" : "=r"(xabs) : "0"(xabs));
    if (f0 < 0) {
        f0 = -f0;
    }
    __asm__ ("" : "=r"(f0) : "0"(f0));
    f0c = f0;
    __asm__ ("" : "=r"(f0c) : "0"(f0c));
    *(s16 *)(scratch + 0xF0) = f0;
    if ((s16)f0 >= xabs) {
        limit = *(u16 *)(scratch + 0xF4);
        dist = f0c;
    } else {
        limit = r->value6;
    }

    /* The correction only applies to far targets; both passes apply the
     * selected halfword limit and keep the low halfword on each store. */
    if ((s16)dist < 0x32E1) {
        return;
    }
    m = (s16)limit + 0x3C0;
    if (m < 0) {
        m = -m;
    }
    if (m < 0xC0) {
        if ((s16)dist >= 0x3368) {
            yl = r->value6;
            yc = yl;
            __asm__ ("" : "=r"(yc) : "0"(yc));
            yn = (yl < -0x3BF ? yc - 0x481 : yc - 0x2FF);
            r->value6 = yn - limit;
        } else {
            yl = r->value2;
            yc = yl;
            if (yl > 0) {
                yn = yc + 0x32E0;
                r->value2 = yn - dist;
            } else {
                yn = yc - 0x32E0;
                r->value2 = dist + yn;
            }
        }
    } else {
        n = (s16)limit - 0x3C0;
        if (n < 0) {
            n = -n;
        }
        if (n < 0xC0) {
            if ((s16)dist >= 0x3368) {
                yl = r->value6;
                yc = yl;
            __asm__ ("" : "=r"(yc) : "0"(yc));
                yn = (yl < 0x3C1 ? yc + 0x2FF : yc + 0x481);
                r->value6 = yn - limit;
            } else {
                yl = r->value2;
                yc = yl;
                if (yl > 0) {
                    yn = yc + 0x32E0;
                    r->value2 = yn - dist;
                } else {
                    yn = yc - 0x32E0;
                    r->value2 = dist + yn;
                }
            }
        }
    }
    m = (s16)limit;
    if (m < 0) {
        m = -m;
    }
    if (m >= 0x3C0) {
        return;
    }
    if ((s16)dist < 0x3555) {
        return;
    }
    yl = r->value2;
    yc = yl;
    if (yl > 0) {
        yn = yc + 0x3554;
        r->value2 = yn - dist;
    } else {
        yn = yc - 0x3554;
        r->value2 = dist + yn;
    }
}
