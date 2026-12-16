#include "common.h"

extern void func_800B9A28(void);

/* Registered through the native D_800B95CC callback address. */
void func_800B95CC(void)
{
    func_800B9A28();
}
