#include "common.h"

extern s32 func_800B6464(s32 *values);
extern s32 func_800B652C(s32 value);

/* Process the six words in address order so overlap follows the native loads. */
void func_800B6378(s32 *source, s32 *destination)
{
    s32 count = func_800B652C(func_800B6464(source));
    s32 last;

    /* The helper counts right shifts of a positive signed word, so its
     * result is at most 31 and the six shift counts below are in [1, 16]. */
    if (count >= 16) {
        count -= 15;
        destination[0] = source[0] >> count;
        destination[1] = source[1] >> count;
        destination[2] = source[2] >> count;
        destination[3] = source[3] >> count;
        destination[4] = source[4] >> count;
        last = source[5] >> count;
    } else {
        destination[0] = source[0];
        destination[1] = source[1];
        destination[2] = source[2];
        destination[3] = source[3];
        destination[4] = source[4];
        last = source[5];
    }
    destination[5] = last;
}
