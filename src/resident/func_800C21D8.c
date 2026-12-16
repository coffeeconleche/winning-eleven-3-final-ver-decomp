#include "common.h"

typedef struct {
    u32 tag;
    u32 size;
} Descriptor;

extern volatile s32 D_800D55F0;
extern volatile Descriptor *volatile D_800D55F4;

/* Initialized ties preserve register assignments and the observed loop targets. */
#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#define NEXT_INDEX(i) ((s32)((u32)(i) + 1U))

void func_800C21D8(void)
{
    register s32 index __asm__("$9");
    register s32 limit __asm__("$2") = D_800D55F0;

    /* Coalesce consecutive eligible ranges, skipping vacated slots. */
    index = 0;
    if (limit >= 0) {
        register u32 joinable __asm__("$12") = 0x80000000U;
        register u32 vacant __asm__("$10") = 0x2FFFFFFFU;
        register u32 addressMask __asm__("$11") = 0x0FFFFFFFU;
        register volatile Descriptor *base __asm__("$8") = D_800D55F4;
        register s32 last __asm__("$13") = limit;
        register volatile Descriptor *current __asm__("$7") = base;

        do {
            register u32 flags __asm__("$2") = current->tag & joinable;
            register s32 next __asm__("$6") = NEXT_INDEX(index);
            register volatile Descriptor *probe __asm__("$3");
            register volatile Descriptor *neighbor __asm__("$5");
            register u32 raw __asm__("$3");
            register u32 neighborAddress __asm__("$2");
            register u32 currentEnd __asm__("$3");

            if (flags == 0)
                goto advance_merge;
            {
                register u32 byteOffset __asm__("$2") = (u32)next << 3;
                probe = (volatile Descriptor *)(byteOffset + (u32)base);
skip_vacant:
                {
                    register u32 tag __asm__("$2") = probe->tag;
                    ++probe;
                    if (tag == vacant) {
                        next = NEXT_INDEX(next);
                        goto skip_vacant;
                    }
                }
                byteOffset = (u32)next << 3;
                neighbor = (volatile Descriptor *)(byteOffset + (u32)base);
                KEEP(neighbor);
                raw = neighbor->tag;
                flags = raw & joinable;
                if (flags != 0) {
                    u32 start, span;
                    neighborAddress = raw & addressMask;
                    start = current->tag;
                    span = current->size;
                    currentEnd = (start & addressMask) + span;
                    if (neighborAddress == currentEnd) {
                        u32 currentSize, neighborSize;
                        neighbor->tag = vacant;
                        currentSize = current->size;
                        neighborSize = neighbor->size;
                        ((Descriptor *)current)->size = currentSize + neighborSize;
                        goto joined;
                    }
                }
            }

advance_merge:
            ++current;
            index = NEXT_INDEX(index);
joined:
            ;
        } while (index <= last);
        limit = D_800D55F0;
    }

    /* A separate pass stamps the empty-range marker. */
    KEEP(limit);
    index = 0;
    if (limit >= 0) {
        register u32 vacant __asm__("$5") = 0x2FFFFFFFU;
        register s32 last __asm__("$4") = limit;
        register volatile Descriptor *entry __asm__("$3") = D_800D55F4;
        do {
            if (entry->size == 0)
                entry->tag = vacant;
            index = NEXT_INDEX(index);
            ++entry;
        } while (index <= last);
    }

    /* Sort the pairs by their low 28-bit address before the terminal slot. */
    {
        register s32 last __asm__("$3") = D_800D55F0;
        index = 0;
        if (last >= 0) {
            register u32 terminal __asm__("$14") = 0x40000000U;
            register u32 addressMask __asm__("$12") = 0x0FFFFFFFU;
            register volatile Descriptor *base __asm__("$13") = D_800D55F4;
            register volatile Descriptor *current __asm__("$10") = base;

            do {
                register s32 next __asm__("$6");
                register volatile Descriptor *probe __asm__("$4");
                register volatile Descriptor *destination __asm__("$8");
                register s32 innerLast __asm__("$11");

                if (current->tag & terminal)
                    break;
                next = NEXT_INDEX(index);

                {
                    register s32 stop __asm__("$2");
                    register u32 offset __asm__("$2");
                    stop = last < next;
                    if (!stop) {
                        offset = (u32)next << 3;
                        destination = current;
                        innerLast = D_800D55F0;
                        probe = (volatile Descriptor *)(offset + (u32)base);
                        do {
                            register u32 right __asm__("$5") = probe->tag;
                            register u32 left __asm__("$7");
                            {
                                register u32 marker __asm__("$2") = right & terminal;
                                register u32 address __asm__("$2");
                                if (marker)
                                    break;
                                address = right & addressMask;
                                KEEP(address);
                                left = destination->tag;
                                if (address < (left & addressMask)) {
                                    u32 rightSize, leftSize;
                                    destination->tag = right;
                                    rightSize = probe->size;
                                    leftSize = destination->size;
                                    destination->size = rightSize;
                                    probe->tag = left;
                                    probe->size = leftSize;
                                }
                            }
                            next = NEXT_INDEX(next);
                            ++probe;
                        } while (next <= innerLast);
                    }
                }
                last = D_800D55F0;
                index = NEXT_INDEX(index);
                ++current;
            } while (index <= last);
        }
    }

    /* Replace the first vacant pair with the current terminal pair. */
    {
        register s32 last __asm__("$5") = D_800D55F0;
        index = 0;
        if (last >= 0) {
            register u32 terminal __asm__("$8") = 0x40000000U;
            register u32 vacant __asm__("$7") = 0x2FFFFFFFU;
            register volatile Descriptor *base __asm__("$6") = D_800D55F4;
            register volatile Descriptor *current __asm__("$4") = base;
            do {
                register u32 tag __asm__("$3") = current->tag;
                if (tag & terminal)
                    break;
                if (tag == vacant) {
                    register u32 offset __asm__("$2") = (u32)last << 3;
                    register volatile Descriptor *end __asm__("$2");
                    u32 size;
                    end = (volatile Descriptor *)(offset + (u32)base);
                    current->tag = end->tag;
                    size = end->size;
                    D_800D55F0 = index;
                    ((Descriptor *)current)->size = size;
                    goto trim;
                }
                last = D_800D55F0;
                index = NEXT_INDEX(index);
                ++current;
            } while (index <= last);
        }
    }

trim:
    /* Extend the terminal range across the eligible pairs immediately before it. */
    limit = D_800D55F0;
    KEEP(limit);
    index = (s32)((u32)limit - 1U);
    {
        register u32 finalOffset __asm__("$2");
        finalOffset = (u32)index << 3;
        if (index >= 0) {
            register u32 joinable __asm__("$8") = 0x80000000U;
            register u32 addressMask __asm__("$6") = 0x0FFFFFFFU;
            register u32 terminal __asm__("$7") = 0x40000000U;
            register volatile Descriptor *base __asm__("$5") = D_800D55F4;
            register volatile Descriptor *current __asm__("$4");
            KEEP(finalOffset);
            current = (volatile Descriptor *)(finalOffset + (u32)base);
            do {
                register u32 tag __asm__("$3") = current->tag;
                register s32 formerLast __asm__("$3");
                register u32 size __asm__("$2");
                register u32 marker __asm__("$2") = tag & joinable;
                register u32 address __asm__("$2");
                if (!marker)
                    break;
                address = tag & addressMask;
                KEEP(address);
                formerLast = D_800D55F0;
                current->tag = address | terminal;
                size = current->size;
                D_800D55F0 = index;
                {
                    register u32 bytes __asm__("$3") = (u32)formerLast << 3;
                    bytes += (u32)base;
                    size += ((volatile Descriptor *)bytes)->size;
                }
                index = (s32)((u32)index - 1U);
                current->size = size;
                --current;
            } while (index >= 0);
        }
    }
}
