#include "common.h"

extern u8 D_800FF748[];
#define CAP(v) __asm__("" : "=r"(v) : "0"(v))
#define AFTER(a, b) __asm__("" : "=r"(a) : "0"(a), "r"(b))
#define DISTANCE_AT(base, index) (*(u32 *)((u32)(base) + (u32)(index) * 4))
#define DISTANCE_AFTER_IDS(address) (*(u32 *)((address) + 16))

void func_800477A0(u8 *position, u32 count)
{
    /* GCC's frame puts IDs at sp and scores at sp + 16. The score
     * accesses use native addresses and keep the unbounded low-byte count. */
    u8 nearest[16];
    u32 distances[12];
    register u8 *origin __asm__("$16") = position;
    s32 i;
    register s32 row __asm__("$15");
    register u8 *base __asm__("$17") = D_800FF748;
    register u8 *active __asm__("$24");
    register u8 *record __asm__("$13");
    register u8 *flags __asm__("$4");
    register u32 prior_id_base __asm__("$4");
    register u32 prior_dist_base __asm__("$25");
    register s32 phase_count __asm__("$18");
    register s32 initial_limit __asm__("$6");

    /* The empty operands preserve the initial register and save order. */
    CAP(origin);
    {
        register s32 start __asm__("$8") = 0;
        __asm__("" : : "r"(start));
        i = start;
    }
    {
        register u8 *bind_base __asm__("$17") = base;
        AFTER(count, bind_base);
        initial_limit = (u8)count;
    }
    if (i < initial_limit) {
        register u32 empty_distance __asm__("$7") = -1;
        do {
            DISTANCE_AT(distances, i) = empty_distance;
        } while (++i < initial_limit);
    }
    /* Scan the 22 records after the leading record. */
    active = base + 1000;
    row = 0;
    phase_count = (u8)count;
    /* Retain the narrowed count in s2 at the start of the first scan. */
    __asm__ volatile("" : : "r"(phase_count));
    prior_id_base = (u32)nearest - 1;
    prior_dist_base = (u32)distances - 4;
    record = base + 0x775;
    for (; row < 22; row++, record += 1000, active += 1000) {
        if (*active && !record[0x45]) {
            s32 x = *(s16 *)(origin + 2) - *(s16 *)(record - 0x38B);
            s32 z = *(s16 *)(origin + 6) - *(s16 *)(record - 0x387);
            /* The signed differences fit in s32. Their squares and sum wrap. */
            register u32 distance __asm__("$14") = (u32)x * (u32)x + (u32)z * (u32)z;
            for (i = 0; i < (u8)count; i++) {
                if (distance < DISTANCE_AT(distances, i)) {
                    register s32 j __asm__("$3") = (u8)count;
                    j--;
                    /* Shift lower-ranked entries down before inserting. */
                    if (i < j) {
                        u32 offset = j * 4U;
                        register u32 distance_in __asm__("$10") = offset + prior_dist_base;
                        register u32 distance_out __asm__("$9") = offset + (u32)nearest;
                        register u32 id_out __asm__("$7") = j + (u32)nearest;
                        register u32 id_in __asm__("$6") = j + prior_id_base;

                        /* Keep the word offset live through cursor setup. */
                        __asm__ volatile("" : : "r"(offset));
                        do {
                            u8 id = *(u8 *)id_in;
                            u32 prior;
                            id_in--;
                            j--;
                            *(u8 *)id_out = id;
                            prior = *(u32 *)distance_in;
                            distance_in -= 4;
                            id_out--;
                            DISTANCE_AFTER_IDS(distance_out) = prior;
                            distance_out -= 4;
                        } while (i < j);
                    }
                    nearest[i] = record[0];
                    DISTANCE_AT(distances, i) = distance;
                    break;
                }
            }
        }
    }
    /* Apply the default flags, then update active records in the ID list. */
    {
        register u32 tail_count __asm__("$5") = count;
        register s32 wanted __asm__("$11");
        register u32 default_near __asm__("$10");
        register u32 default_far __asm__("$12");
        register u32 selected __asm__("$9");
        register u8 *flag_base __asm__("$17");
        active = base + 1000;
        row = 0;
        default_near = 12;
        default_far = 24;
        wanted = (u8)tail_count;
        selected = 1;
        flag_base = base;
        flags = flag_base + 0x784;
        do {
            if (*active) {
                i = 0;
                flags[9] = default_near;
                flags[10] = default_far;
                flags[0x37] = 0;
                flags[0] = 0;
                if (wanted) {
                    register u32 id __asm__("$7") = flags[-15];
                    register s32 limit __asm__("$6") = (u8)tail_count;
                    register u8 *cursor __asm__("$3") = nearest;

                    do {
                        if (id == *cursor) {
                            flags[9] = 0;
                            flags[10] = default_near;
                            flags[0x37] = selected;
                            flags[0] = selected;
                            goto next_row;
                        }
                        cursor++;
                        i++;
                    } while (i < limit);
                }
            }
next_row:
            row++;
            flags += 1000;
            active += 1000;
        } while (row < 22);
    }
}
