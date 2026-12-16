#include "common.h"

typedef struct {
    u16 first;
    u8 mode;
    u8 third;
    u8 fourth;
} ControlRecord;

typedef struct {
    u16 width;
    u16 height;
    u8 reserved[8];
    u8 flag;
    u8 option;
} DisplayRecord;

extern ControlRecord D_800F0F8C;
extern DisplayRecord D_800F0FDC;
extern u16 D_8010CD80;
extern void func_800B4330(u32, u32, u32);

void func_800B42C8(u32 width, u32 height, u32 flags, u32 mode, u32 option)
{
    register volatile ControlRecord *control __asm__("$2");
    volatile DisplayRecord *display;
    u16 optionHalfword;
    register u32 fieldFlag __asm__("$2");

    /* Keep both record bases and the stack halfword available before the stores. */
    control = &D_800F0F8C;
    __asm__("" : "=r"(control) : "0"(control));
    optionHalfword = (u16)option;
    __asm__("" : "=r"(optionHalfword) : "0"(optionHalfword));
    display = &D_800F0FDC;
    __asm__("" : "=r"(display) : "0"(display));

    control->first = 0;
    control->mode = (u8)mode;
    control->third = 0;
    control->fourth = 0;
    fieldFlag = flags & 1;
    flags &= 4;
    display->width = (u16)width;
    /* Narrow the outgoing width between the two dimension stores. */
    width = (u16)width;
    __asm__("" : "=r"(width) : "0"(width));
    display->height = (u16)height;
    height = (u16)height;
    display->flag = fieldFlag;
    D_8010CD80 = flags;
    display->option = (u8)optionHalfword;
    func_800B4330(width, height, flags);
}
