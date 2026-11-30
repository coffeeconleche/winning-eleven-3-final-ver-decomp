#include "common.h"

/* Native 21F28 replaces all argument registers before reading them; this
 * wrapper and its callers have no input arguments. Record layout and the
 * original return contract remain provisional; all mapped callers ignore it. */
extern void func_80021F28(void);
extern void func_8001BC30(u8 *);
extern u8 D_800FFB30[];

void func_800729CC(void)
{
    u8 *record;
    s32 i;

    func_80021F28();
    record = D_800FFB30;
    for (i = 0; i < 22; i++, record += 1000) {
        if (record[0] != 0) {
            func_8001BC30(record);
        }
    }
}
