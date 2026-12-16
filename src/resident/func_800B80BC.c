#include "common.h"

extern s32 func_800AD698(char *, ...);
extern u32 func_800B7B74(u32, void *);
extern s32 func_800BA518(s32);
extern void func_800B8D80(char *);
extern void func_800B8550(void);
extern s32 func_800BA88C(void);
extern s32 func_800B7618(void);
extern s32 D_800D3958;
extern char *D_800D3974[], *D_800D39F4[];
typedef struct {
    u8 a, b, c;
} State;
extern volatile State D_800D3C2C;
extern u8 D_800E71C8[];
/* The three adjacent mutable alarm words at 800E71E0, E4 and E8. */
typedef struct {
    s32 deadline;
    s32 counter;
    char *context;
} CdAlarm;
extern char D_8001537C[];
extern char D_800152D8[];

/* Initialized guest-page views used only by the real call arguments. */
#define MESSAGE(offset) ({ \
    register u32 page __asm__("$4") = 0x80010000U; \
    __asm__("" : "+r"(page)); \
    (char *)(page + (offset)); \
})

static __inline__ s32 check_timeout(volatile State *poll_state, char **command_names, char **status_names)
{
    u32 count_word;
    s32 count;
    if (((CdAlarm *)0x800E71E0U)->deadline < func_800BA518(-1) ||
        (count_word = (u32)((CdAlarm *)0x800E71E0U)->counter, count = (s32)count_word,
         count_word += 1U, ((CdAlarm *)0x800E71E0U)->counter = (s32)count_word, count > 0x3C0000)) {
        func_800B8D80(MESSAGE(0x52C8));
        {
            func_800AD698(D_800152D8, ((CdAlarm *)0x800E71E0U)->context,
                ((char * volatile *)command_names)[(*(u8 *)0x800D396DU)],
                ((char * volatile *)status_names)[poll_state->a],
                status_names[poll_state->b]);
        }
        func_800B8550();
        return -1;
    }
    return 0;
}

s32 func_800B80BC(u8 command_input, u8 *parameters, u8 *result, s32 asynchronous_formal)
{
    s32 asynchronous = asynchronous_formal;
    u8 command = command_input;
    register u32 sync_mode __asm__("$4");
    u32 command_index;
    s32 i;
    s32 status;
    register u32 saved_control __asm__("$17");
    u8 *from;
    u8 *output;
    u8 *parameter_home;

    if (D_800D3958 >= 2) {
        u32 offset = (u32)command * 4U;
        register u32 address_page __asm__("$5");
        char *name;
        u32 format_page;
        /* This is the real argument, captured before the diagnostic call. */
        register s32 asynchronous_input __asm__("$7") = asynchronous;
        __asm__("" : : "r"(asynchronous_input));
        asynchronous = asynchronous_input;

        address_page = 0x800D0000U;
        __asm__("" : "+r"(address_page));
        address_page += offset;

        name = *(char **)(address_page + 0x3974U);

        format_page = 0x80010000U;
        __asm__("" : "+r"(format_page));
        func_800AD698((char *)(format_page + 0x5364U), name);
    }
    parameter_home = parameters;
    __asm__("" : "+r"(parameter_home));
    parameters = parameter_home;
    {
        u32 command_word = command;
        u32 offset;
        u32 address_page;
        s32 required;

        offset = command_word << 2;

        __asm__("");
        address_page = 0x800D0000U;
        __asm__("" : "+r"(address_page));
        address_page += offset;

        required = *(s32 *)(address_page + 0x3B94U);
        sync_mode = 0;
        if (required && !parameters) {

            if (*(s32 *)0x800D3958U > 0) {
                register u32 name_page __asm__("$5");
                char *name;
                u32 format_page;
                __asm__("");
                name_page = 0x800D0000U;
                __asm__("" : "+r"(name_page));
                name_page += offset;

                name = *(char **)(name_page + 0x3974U);

                format_page = 0x80010000U;
                __asm__("" : "+r"(format_page));
                func_800AD698((char *)(format_page + 0x536CU), name);
            }
            return -2;
        }
    }
    func_800B7B74(sync_mode, 0);
    command_index = command;
    if (command_index == 2) {
        for (i = 0; i < 4; i++) {
            u32 parameter_address = (u32)parameters + (u32)i;
            u32 byte_value;
            /* This page dies at the real byte store, before another AT macro. */
            register u32 page __asm__("$1");

            byte_value = *(u8 *)parameter_address;
            __asm__("");
            page = 0x800D0000U;
            __asm__("" : "+r"(page));
            page += (u32)i;
            *(u8 *)(page + 0x3968U) = (u8)byte_value;
            __asm__("");
        }

        command_index = command;
    }
    if (command_index == 14) (*(u8 *)0x800D396CU) = parameters[0];
    __asm__("");
    {
        register volatile State *status_address __asm__("$5") = &D_800D3C2C;
        u32 offset;
        u32 flag_page;
        u32 table_base;
        u32 count_base;
        s32 *length;
        s32 *active_count;
        s32 send_index;
        s32 flag;
        __asm__("" : "+r"(status_address));
        offset = command_index * 4U;

        status_address->a = 0;
        __asm__("");
        flag_page = 0x800D0000U;
        __asm__("" : "+r"(flag_page));
        flag_page += offset;

        flag = *(s32 *)(flag_page + 0x3A94U);
        __asm__("");
        table_base = 0x800D0000U;
        __asm__("" : "+r"(table_base));
        table_base += 0x3A94U;
        if (flag) status_address->b = 0;
        *(*(volatile u8 **)0x800D3C14U) = 0;

        count_base = table_base + 0x100U;
        length = (s32 *)(offset + count_base);
        send_index = 0;
        if (*length > 0) {
            active_count = length;
            do {
                u32 parameter_address = (u32)parameters + (u32)send_index;

                *({
                    register u32 page __asm__("$3") = 0x800D0000U;
                    *(volatile u8 **)(page + 0x3C1CU);
                }) = *(u8 *)parameter_address;
                send_index++;
            } while (send_index < *active_count);
        }
    }
    (*(u8 *)0x800D396DU) = command;
    *(*(volatile u8 **)0x800D3C18U) = command;
    if (asynchronous) return 0;

    {
        volatile State *initial_state;
        u32 deadline = (u32)func_800BA518(-1) + 0x3C0U;
        register u32 initial_event __asm__("$3");

        initial_state = &D_800D3C2C;
        __asm__("" : "+r"(initial_state));
        (*(s32 *)0x800E71E0U) = (s32)deadline;
        (*(s32 *)0x800E71E4U) = 0;
        initial_event = initial_state->a;
        __asm__("");
        (*(char **)0x800E71E8U) = D_8001537C;
        if (!initial_event) {
            char **command_names = D_800D3974;
            char **status_names;
            volatile State *poll_state;
            volatile u8 *secondary;
            __asm__("" : "+r"(command_names));
            status_names = D_800D39F4;
            __asm__("" : "+r"(status_names));
            poll_state = initial_state;
            secondary = &poll_state->b;
            __asm__("" : : "r"(secondary));
            do {
                if (check_timeout(poll_state, command_names, status_names)) return -1;
                if (func_800BA88C()) {
                    {
                        register u32 control_byte __asm__("$2") = *(*(volatile u8 **)0x800D3C14U);
                        __asm__("" : : "r"(control_byte));
                        saved_control = control_byte & 3U;
                    }
                    while ((status = func_800B7618()) != 0) {
                        u32 callback_two;
                        if ((status & 4) && (*(void (**)(u32, u8 *))0x800D3950U)) {
                            register u32 event __asm__("$4") = *secondary;
                            u32 response_page = 0x800E0000U;
                            __asm__("" : "+r"(response_page) : "r"(event));
                            (*(void (**)(u32, u8 *))0x800D3950U)(event, (u8 *)(response_page + 0x71D0U));
                        }
                        callback_two = (u32)status & 2U;
                        if (callback_two && (*(void (**)(u32, u8 *))0x800D394CU)) {
                            register u32 event __asm__("$4") = poll_state->a;
                            u32 response_page = 0x800E0000U;
                            __asm__("" : "+r"(response_page) : "r"(event));
                            (*(void (**)(u32, u8 *))0x800D394CU)(event, (u8 *)(response_page + 0x71C8U));
                        }
                    }
                    *(*(volatile u8 **)0x800D3C14U) = saved_control;
                }
            } while (!poll_state->a);
        }
    }
    output = result;
    from = D_800E71C8;
    __asm__("" : "+r"(from));
    if (output) {
        register s32 remaining __asm__("$3") = 7;
        do {
            u8 value = *from++;
            --remaining;
            *output++ = value;
        } while (remaining != -1);
    }
    i = 0;
    {
        volatile State *final_state = &D_800D3C2C;
        __asm__("" : "+r"(final_state));
        if (final_state->a == 5) i = -1;
    }
    return i;
}
