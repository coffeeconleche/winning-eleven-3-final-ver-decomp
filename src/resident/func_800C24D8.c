#include "common.h"
/* GCC 2 on MIPS emits SLLV, which masks the count. ISO C does not define
 * shifts by 32 or more; the other branch is the defined reference. */
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
#define PSX_LSL32(v, n) ((v) << (n))
#else
#define PSX_LSL32(v, n) ((v) << ((n) & 31U))
#endif

typedef struct { u32 address; s32 length; } Entry;
extern Entry * volatile D_800D55F4;
extern s32 D_800D55EC, D_800D55F0;
extern s32 D_800D5124, D_800D5128, D_800D55B4;
extern void func_800C21D8(void);

s32 func_800C24D8(s32 index_arg, u32 address_arg, s32 requested_arg)
{
    register s32 index __asm__("$10") = index_arg;
    register u32 address = address_arg;
    register s32 requested;
    register u32 m __asm__("$4") = 0x0FFFFFFFU;
    register Entry *initial __asm__("$3");
    register Entry *slot; register u32 indexBytes;
    register u32 old;
    register s32 length __asm__("$12");
    register s32 prefix;
    register u32 reserve;
    register s32 available;
    register s32 active __asm__("$3");
    register Entry *copy_ptr; register s32 copy_len;

    requested = requested_arg;

    initial = D_800D55F4;

    indexBytes = (u32)index << 3;
    slot = (Entry *)(indexBytes + (u32)initial);
    old = slot->address;
    active = D_800D5124;
    length = slot->length;
    __asm__ volatile("" : "=r"(old), "=r"(active), "=r"(length) : "0"(old), "1"(active), "2"(length) : "memory");
    prefix = (s32)(address - (old & m));
    if (active != 0) goto reserve_nonzero;
    __asm__ volatile("" : : : "$3"); reserve = 0;
    goto reserve_done;
reserve_nonzero:
    { register u32 v = 0x10000U - (u32)D_800D5128; register u32 sh __asm__("$4") = (u32)D_800D55B4;  reserve = PSX_LSL32(v, sh); }
reserve_done:
    if (old & 0x40000000U) { register u32 tmp = (u32)length - (u32)prefix;  available = (s32)(tmp - reserve); }
    else available = (s32)((u32)length - (u32)prefix);
    if (available < requested) return -1;

    if (old & 0x40000000U) {
        if (prefix > 0) {
            s32 n = D_800D55F0;
            Entry *pbase;
            Entry *p;
            s32 next;
            u32 flags;
            if ((s32)((u32)D_800D55EC - 2U) < n) return -1;
            pbase = D_800D55F4;
            p = (Entry *)(((u32)n << 3) + (u32)pbase);
            next = (s32)((u32)n + 1U);
            D_800D55F0 = next;
            flags = p->address;
            p->length = prefix;
            p->address = (flags & 0x0FFFFFFFU) | 0x80000000U;
            pbase[next].address = address;
            pbase[next].length = requested;
        } else {
            register s32 n = D_800D55F0;
            register Entry *pbase; register Entry *p __asm__("$2");
            u32 word;
            u32 mm;
            if ((s32)((u32)D_800D55EC - 1U) < n) return -1;
            mm = 0x0FFFFFFFU;
            pbase = D_800D55F4;
            p = (Entry *)(((u32)n << 3) + (u32)pbase);

            word = p->address;
            p->length = requested;
            p->address = word & mm;
        }
        {
            register u32 tail __asm__("$2");
            register s32 n;
            Entry *pbase; Entry *p;
            tail = (old & 0x0FFFFFFFU) + (u32)prefix + (u32)requested;
            n = D_800D55F0;
            pbase = D_800D55F4;
            n = (s32)((u32)n + 1U);
            D_800D55F0 = n;
            p = (Entry *)(((u32)n << 3) + (u32)pbase);
            p->address = tail | 0x40000000U;
            { register s32 rem __asm__("$2");
              __asm__ volatile("" : "=r"(length), "=r"(prefix), "=r"(requested) : "0"(length), "1"(prefix), "2"(requested) : "memory");
              rem = (s32)((u32)length - (u32)prefix - (u32)requested);
              p->length = rem; }
        }
    } else {
        u32 smaller = requested < available;
        if (prefix > 0) {
        s32 limit;
        s32 prior;
        register Entry *pbase;
        register Entry *selected __asm__("$2");
        register s32 n;
        register Entry *q;
        register u32 sa; register s32 sl;
        s32 next;
        if (available == requested) {
            limit = (s32)((u32)D_800D55EC - 2U);
            prior = D_800D55F0;
        } else {
            limit = (s32)((u32)D_800D55EC - 1U);
            prior = D_800D55F0;
        }
        if (limit < prior) return -1;
        pbase = D_800D55F4;
        selected = (Entry *)(((u32)index << 3) + (u32)pbase);
        n = D_800D55F0;

        selected->length = prefix;
        q = (Entry *)(((u32)n << 3) + (u32)pbase);
        sa = q->address;
        sl = q->length;
        next = (s32)((u32)n + 1U);
        q->address = address;
        q->length = requested;
        D_800D55F0 = next;
        q[1].address = sa;
        q[1].length = sl;
        if (available >= requested) {
            Entry *q2;
            register u32 v __asm__("$2");
            register u32 sa2; register s32 sl2;
            v = 0x0FFFFFFFU;
            q2 = (Entry *)(((u32)next << 3) + (u32)pbase);

            v = old & v; v += (u32)prefix; v += (u32)requested; v |= 0x80000000U;
            __asm__ volatile("" : "=r"(q2), "=r"(v) : "0"(q2), "1"(v) : "memory");
            sa2 = q2->address;
            sl2 = q2->length;

            q2->address = v;
            { register s32 rem __asm__("$2") = (s32)((u32)available - (u32)requested);  q2->length = rem; }

            { register s32 cnt = (s32)((u32)n + 2U);  D_800D55F0 = cnt; }
            copy_ptr = q2; copy_len = sl2;
            copy_ptr[1].address = sa2;
            goto copy_tail;
        }
    } else {
        register Entry *selected __asm__("$2"); register Entry *pbase; register u32 word;
        register u32 mm __asm__("$6");
        if (smaller && (s32)((u32)D_800D55EC - 1U) < D_800D55F0) return -1;
        mm = 0x0FFF0000U;
        pbase = D_800D55F4;
        selected = (Entry *)(((u32)index << 3) + (u32)pbase);
        __asm__("" : "=r"(selected) : "0"(selected));
        mm |= 0xFFFFU;
        word = selected->address;
        selected->length = requested;
        selected->address = word & mm;
        if (requested < available) {
            register u32 v __asm__("$2");
            u32 savedA; s32 savedL; s32 n; Entry *q;
            v = old & mm;

            n = D_800D55F0;
            v += (u32)requested;
            q = (Entry *)(((u32)n << 3) + (u32)pbase);
            savedA = q->address;
            v |= 0x80000000U;
            q->address = v;

            { register s32 rem __asm__("$2") = (s32)((u32)available - (u32)requested);  savedL = q->length; q->length = rem; }
            D_800D55F0 = (s32)((u32)n + 1U);
            copy_ptr = q; copy_len = savedL;
            copy_ptr[1].address = savedA;
            goto copy_tail;
        }
    }
    }
    goto copy_done;
copy_tail:
    copy_ptr[1].length = copy_len;
copy_done:
    func_800C21D8();
    return (s32)address;
}
