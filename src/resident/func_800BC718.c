#include "common.h"

typedef struct {
    u32 mask;
    s16 left;
    s16 right;
    u32 otherFields[8]; /* Unselected by mask 3. */
} SoundAttribute;

extern void func_800C3FC8(SoundAttribute *);

void func_800BC718(u32 left, u32 right)
{
    SoundAttribute record;

    record.mask = 3;
    record.left = (s16)((s16)left * 129);
    record.right = (s16)((s16)right * 129);
    func_800C3FC8(&record);
}
