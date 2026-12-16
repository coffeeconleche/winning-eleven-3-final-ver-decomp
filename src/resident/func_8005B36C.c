#include "common.h"

/* These are existing read-only data objects. Each 33-byte copy is used as a
 * local angle lookup; the padding between them comes from the target ABI.
 * The coordinate arguments are narrowed to signed halfwords by the original
 * function. The two empty identities retain the separately observed quotient
 * registers and emit no instructions. */
typedef struct { u8 values[33]; } AngleTable;
extern const AngleTable D_80011FA8;
extern const AngleTable D_80011FCC;

u32 func_8005B36C(s32 x0, s32 z0, s32 x1, s32 z1)
{
    AngleTable shallow = D_80011FA8;
    AngleTable steep = D_80011FCC;
    s32 x = (s16)x1 - (s16)x0;
    s32 z = (s16)z1 - (s16)z0;
    s32 negz = 0, negx = 0;
    s32 result;

    if (x < 0) { negx = 1; x = -x; }
    if (z < 0) { negz = 1; z = -z; }
    if (x == 0 && z == 0) { x = 1; z = 2; }
    while (x < 33 && z < 33) { x *= 2; z *= 2; }
    if (z < x) {
        register s32 numerator __asm__("$2") = z * 32;
        register s32 ratio __asm__("$3");
        ratio = numerator / x;
        result = shallow.values[ratio];
        __asm__("" : "=r"(result) : "0"(result), "r"(ratio));
    } else {
        register s32 numerator __asm__("$2") = x * 32;
        register s32 ratio __asm__("$4");
        ratio = numerator / z;
        result = steep.values[ratio];
        __asm__("" : "=r"(result) : "0"(result), "r"(ratio));
    }
    {
        register s32 reflected = (u8)result;
        if (negx) {
            reflected = 384 - reflected;
            {
                register s32 adjusted = reflected;
                if (reflected < 0) adjusted = reflected + 255;
                result = reflected - (adjusted >> 8) * 256;
            }
        }
    }
    if (negz) result = -result;
    return (u8)result;
}