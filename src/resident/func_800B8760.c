typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern char D_800153B8[], D_800153C4[];
extern u8 D_800D3C30[];
extern u8 D_800D396D, D_800D396C;
extern u32 D_800D3950, D_800D394C, D_800D3960, D_800D395C;
extern volatile u8 *D_800D3C14, *D_800D3C20, *D_800D3C1C;
extern volatile u32 *D_800D3C24;
extern volatile u8 D_800D3C2C[];
extern void func_800B8D80(char *);
extern s32 func_800AD698(char *, ...);
/* The initialized dispatch table consumes zero and two arguments respectively. */
extern u32 func_800BA738(void);
extern u32 func_800BA768(u32, void (*)(void));
extern void D_800B8CA0(void);
extern s32 func_800B80BC(u8, u8 *, u8 *, s32);
extern u32 func_800B7B74(u32, void *);

s32 func_800B8760(void)
{
    func_800B8D80(D_800153B8);
    func_800AD698(D_800153C4, (u32)D_800D3C30);

    D_800D396D = 0;
    D_800D396C = 0;
    D_800D3950 = 0;
    D_800D394C = 0;
    D_800D3960 = 0;
    D_800D395C = 0;
    func_800BA738();
    func_800BA768(2, D_800B8CA0);

    *D_800D3C14 = 1;
    while (*D_800D3C20 & 7) {
        *D_800D3C14 = 1;
        *D_800D3C20 = 7;
        *D_800D3C1C = 7;
    }

    {
        /* Stage the first command arguments around the MMIO setup. */
        register s32 command __asm__("a0") = 1;
        register u8 *parameters __asm__("a1") = 0;
        volatile u8 *state;
        u8 *response;
        volatile u8 *control;
        u8 pending;

        __asm__("" : : "r"(command));
        __asm__("" : : "r"(parameters));
        state = D_800D3C2C;
        __asm__("" : "=r"(state) : "0"(state));
        state[2] = 0;
        pending = state[2];
        response = 0;
        state[1] = pending;
        control = D_800D3C14;
        state[0] = 2;
        *control = 0;
        *D_800D3C20 = 0;
        *D_800D3C24 = 0x1325;
        func_800B80BC(command, parameters, response, 0);
    }

    if (D_800D395C & 0x10)
        func_800B80BC(1, 0, 0, 0);

    if (func_800B80BC(0xA, 0, 0, 0))
        return -1;
    if (func_800B80BC(0xC, 0, 0, 0) != 0)
        goto second_failed;
    {
        /* Retain the failure result in v0 across the comparison. */
        u32 result;
        u32 expected;
        register s32 failure __asm__("v0");

        result = func_800B7B74(0, 0);
        expected = 2;
        failure = -1;
        if (result != expected)
            return failure;
        return 0;
    }
second_failed:
    return -1;
}
