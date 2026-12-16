#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

extern void func_800AD698(const char *, ...);
extern const char timeoutFormat[] __asm__("D_80015618+0x70");
extern const char dmaFormat[] __asm__("D_80015618+0x10");
extern const char fifoFormat[] __asm__("D_80015618+0x38");
extern volatile u32 *D_800D5A40, *D_800D5A14, *D_800D5A20;
extern volatile u32 *D_800D5A0C, *D_800D5A18;

s32 func_800C5484(const char *name)
{
    u32 status, inControl, outControl;
    volatile u32 *inPort;
    volatile u32 *outPort;
    register volatile u32 *retPoll __asm__("$3"), *retControl __asm__("$4");
    register u32 retValue __asm__("$3");
    register volatile u32 *clearPort __asm__("$2");
    register s32 result __asm__("$2");

    func_800AD698(timeoutFormat, name);
    status = *D_800D5A40;
    inControl = *D_800D5A14;
    outControl = *D_800D5A20;
    outPort = D_800D5A18;
    inPort = D_800D5A0C;
    func_800AD698(dmaFormat, (inControl >> 24) & 1, (outControl >> 24) & 1, *inPort, *outPort);
    func_800AD698(fifoFormat, (~status >> 31), (status >> 30) & 1, (status >> 29) & 1,
                  (status >> 28) & 1, (status >> 27) & 1, (status >> 25) & 1, (status >> 23) & 1);
    /* Stop both DMA channels before re-enabling the decoder. */
    *D_800D5A40 = 0x80000000U;
    *D_800D5A14 = 0;
    clearPort = D_800D5A20;
    *clearPort = 0;
    result = 0;
    retPoll = D_800D5A20;
    retControl = D_800D5A40;
    KEEP(retPoll);
    KEEP(retControl);
    __asm__ __volatile__("" : : "r"(result));
    retValue = *retPoll;
    retValue = 0x60000000U;
    *retControl = retValue;
    return result;
}
