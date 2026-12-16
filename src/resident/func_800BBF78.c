#include "common.h"

/* Partial native record view: the gaps are fields outside this routine's
 * accesses, and the 176-byte stride follows its indexed address arithmetic. */
typedef struct EventRecord {
    u8 *cursor;
    u8 unknown04[12];
    u8 *start;
    u8 unknown14[2];
    u8 status;
    u8 channel;
    u8 unknown18[120];
    s32 delay;
    u8 unknown94[4];
    u32 flags;
    u8 unknown9c[20];
} EventRecord;

extern EventRecord *D_8010C2A8[];
extern void (*D_800E7808)(s32, s32, u32, u32);
extern void (*D_800E780C)(s32, s32, u32);
extern void (*D_800E7810)(s32, s32);
extern void (*D_800E7814)(s32, s32, u32);
extern void (*D_800E7818)(s32, s32, u32);
extern void func_800BBD34(s32, s32, u32);
extern s32 func_800BC328(s32, s32);

s32 func_800BBF78(s32 input0, s32 input1)
{
    register s32 a, b __asm__("$8");
    register s32 offset;
    register u32 table_base __asm__("$2");
    register u32 shifted __asm__("$2");
    register u8 *stream __asm__("$2");
    EventRecord *record;
    register u8 *cursor __asm__("$7");
    register u32 event __asm__("$18");
    register u32 note __asm__("$18");
    register s32 call0 __asm__("$17"), call1 __asm__("$16");
    register void (*note_callback)(s32, s32, u32, u32) __asm__("$2");
    register s32 out0 __asm__("$4"), out1;
    register u32 out2;
    register s32 pitch0 __asm__("$4");
    register u32 pitch1;
    register void (*callback3)(s32, s32, u32) ;
    register s32 callback_state __asm__("$6");
    register u32 data __asm__("$6");
    register u32 extra __asm__("$20");
    s32 result;
    register u32 status_bit;

    shifted = (u32)input0 << 16;
    a = (s32)shifted >> 16;
    table_base = (u32)D_8010C2A8;
    callback_state = a * 4 + table_base;
    shifted = (u32)input1 << 16;
    b = (s32)shifted >> 16;
    offset = b * 176;
    __asm__("" : "=r"(offset) : "0"(offset));
    record = (EventRecord *)((u8 *)*(EventRecord **)callback_state + offset);
    cursor = record->cursor;
    event = *(volatile u8 *)cursor;
    record->cursor = cursor + 1;

    result = 0;
    if ((((EventRecord *)(offset + (u32)*(EventRecord **)callback_state))->flags & 0x401) == 0x401) {
        if (record->cursor == record->start + 1) {
            func_800BBD34(a, b, record->start[1]);
            return -1;
        }
        status_bit = event & 0x80;
        goto status_test;
    }
    status_bit = event & 0x80;
status_test:
    if (status_bit) {
        record->channel = event & 0x0F;
        callback_state = event & 0xF0;
        switch (callback_state) {
        case 0x90:
            call0 = (s16)input0;
            out0 = call0;
            call1 = (s16)input1;
            record->status = callback_state;
            stream = record->cursor;
            note = *(volatile u8 *)stream;
            record->cursor = stream + 1;
            stream = record->cursor;
            extra = *(volatile u8 *)stream;
            record->cursor = stream + 1;
            record->delay = func_800BC328(out0, call1);
            out0 = call0;
            out1 = call1;
            note_callback = D_800E7808;
            out2 = note;
            goto note_call;
        case 0xB0:
            out0 = (s16)input0;
            pitch1 = (u32)input1 << 16;
            __asm__("" : "=r"(pitch1) : "0"(pitch1));
            record->status = callback_state;
            stream = record->cursor;
            data = *(volatile u8 *)stream;
            record->cursor = stream + 1;
            __asm__ __volatile__("" : : : "memory");
            callback3 = D_800E7818;
            callback3(out0, (s32)pitch1 >> 16, data);
            break;
        case 0xC0:
            out0 = (s16)input0;
            pitch1 = (u32)input1 << 16;
            __asm__("" : "=r"(pitch1) : "0"(pitch1));
            record->status = callback_state;
            stream = record->cursor;
            data = *(volatile u8 *)stream;
            record->cursor = stream + 1;
            __asm__ __volatile__("" : : : "memory");
            callback3 = D_800E780C;
            callback3(out0, (s32)pitch1 >> 16, data);
            break;
        case 0xE0:
            pitch0 = (s16)input0;
            stream = record->cursor;
            pitch1 = (u32)input1 << 16;
            record->status = callback_state;
            record->cursor = stream + 1;
            goto pitch_call;
        case 0xF0:
            stream = record->cursor;
            {
                register u32 ff  = 0xFF;
                record->status = ff;
            }
            data = *(volatile u8 *)stream;
            record->cursor = stream + 1;
            __asm__ __volatile__("" : : : "memory");
            __asm__("" : "=r"(data) : "0"(data));
            {
                register u32 end_code __asm__("$2") = 0x2F;
                data = (u8)data;
                if (data == end_code) goto end_track;
            }
            goto meta_call;
        }
    } else {
        switch (record->status) {
        case 0x90:
            call0 = (s16)input0;
            out0 = call0;
            call1 = (s16)input1;
            note = event;
            stream = record->cursor;
            extra = *(volatile u8 *)stream;
            record->cursor = stream + 1;
            record->delay = func_800BC328(out0, call1);
            out0 = call0;
            out1 = call1;
            out2 = note;
            note_callback = D_800E7808;
        /* Keep the running-status fall-through distinct from the explicit
         * note jump at the callback load delay; the label address emits no code. */
        note_wait:
            __asm__ __volatile__("" : : "i" (&&note_wait));
        note_call:
            note_callback(out0, out1, out2, extra);
            break;
        case 0xB0:
            out0 = (s16)input0;
            D_800E7818(out0, (s16)input1, event);
            break;
        case 0xC0:
            out0 = (s16)input0;
            D_800E780C(out0, (s16)input1, event);
            break;
        case 0xE0:
            pitch0 = (s16)input0;
            pitch1 = (u32)input1 << 16;
        pitch_call:
            /* The native call leaves the observed state in argument register 3. */
            __asm__("" : : "r"(callback_state));
            D_800E7810(pitch0, (s32)pitch1 >> 16);
            break;
        case 0xFF:
            data = (u8)event;
            if (data == 0x2F) {
            end_track:
                result = 1;
                func_800BBD34((s16)input0, (s16)input1, 0x2F);
                break;
            }
        meta_call:
            out0 = (s16)input0;
            pitch1 = (u32)input1 << 16;
            D_800E7814(out0, (s32)pitch1 >> 16, data);
            break;
        }
    }
    return result;
}
