#include "common.h"

extern void func_800AEB28(void *);

typedef struct {
    u32 fields[4];
    void *last;
} OrderingTableView;

void func_800B5A28(const OrderingTableView *table)
{
    /* Keep the field load after the saved return address. */
    __asm__ volatile(".Lordering_table_argument:" : : : "memory");
    func_800AEB28(table->last);
}
