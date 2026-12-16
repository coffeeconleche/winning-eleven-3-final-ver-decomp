#include "common.h"

extern const char D_8001507C[];
extern void func_800AD698(const char *, ...);

void func_800B4C94(const s16 *matrix)
{
    /* The last six signed elements occupy the outgoing stack argument area. */
    func_800AD698(D_8001507C, matrix[0], matrix[1], matrix[2],
                  matrix[3], matrix[4], matrix[5], matrix[6], matrix[7], matrix[8]);
}
