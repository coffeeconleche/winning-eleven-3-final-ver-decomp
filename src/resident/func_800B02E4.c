#include "common.h"

/* The queue counters are read afresh around helpers and callbacks. The four
 * overlapping D_8010A9B* symbols are the original 96-byte queue-record views.
 * The scoped register bindings and empty identities model the compiler's
 * register lifetimes; the memory clobber keeps each copy store ordered before
 * the next read. They emit no instructions. A version without these aids is
 * preserved with the verification artifacts. */
typedef void (*QueueCallback)(u32,u32);
typedef struct { u8 unknown; u8 pending; u8 reserved[6]; u32 active; u32 deferred; } QueueState;
/* Both names address the same unqualified word: reads use a volatile view. */
extern u32 D_800CEBBC;
extern volatile u32 QUEUE_HEAD __asm__("D_800CEBBC");
extern volatile u32 D_800CEBC0;
extern volatile u32 D_800CEBC4;
extern QueueState D_800CEAC4;
extern volatile u32 *D_800CEBA8;
extern volatile u32 *D_800CEB9C;
extern u8 D_8010A9B8[],D_8010A9BC[],D_8010A9C0[],D_8010A9C4[];
extern void func_800B0A80(void);
extern s32 func_800B0AB4(void);
extern u32 func_800B0594(void);
extern u32 func_800BA8B4(u32);
extern s32 func_800BA798(u32,u32 (*)(void));

s32 func_800B02E4(QueueCallback callback,u32 source,s32 length,u32 argument)
{
    register QueueCallback cb __asm__("s3")=callback;
    register u32 data __asm__("s0")=source;
    register s32 size __asm__("s1")=length;
    register u32 arg __asm__("s2")=argument;
    register QueueState *state __asm__("$4");
    u32 pending;
    func_800B0A80();
    while (((QUEUE_HEAD+1)&63)==D_800CEBC0) {
        if (func_800B0AB4()) return -1;
        func_800B0594();
    }
    D_800CEBC4=func_800BA8B4(0);
    state=&D_800CEAC4;
    __asm__("" : "=r"(state) : "0"(state));
    pending=*(volatile u8 *)&state->pending;
    state->active=1;
    if (!pending ||
        (QUEUE_HEAD==D_800CEBC0 && !(*D_800CEBA8 & 0x01000000) && !*(volatile u32 *)&state->deferred)) {
        while (!(*D_800CEB9C & 0x04000000)) {}
        cb(data,arg);
        func_800BA8B4(D_800CEBC4);
        return 0;
    }
    func_800BA798(2,func_800B0594);
    {
    register s32 i __asm__("$6")=0;
    if (size) {
        register u32 *from __asm__("$7");
        register u8 *queueBase __asm__("$8")=D_8010A9C4;
        register s32 remaining __asm__("$2");
        from=(u32 *)data;
        remaining=size;
        for (;;) {
            register u32 offset __asm__("$4");
            register u8 *destination __asm__("$4");
            register u32 word __asm__("$5");
            register u32 head __asm__("$3");
            register u8 *slot __asm__("$2");
            if (i>=remaining/4) break;
            offset=(u32)i*4;
            word=*from++;
            head=QUEUE_HEAD;

            ++i;
            slot=(u8 *)((u32)head*96+(u32)queueBase);
            destination=(u8 *)((u32)offset+(u32)slot);
            __asm__("" : "=r"(destination) : "0"(destination), "r"(word));
            *(u32 *)destination=word;
            __asm__ volatile("" : : : "memory");
            remaining=size;
        }
        {
            u32 dest=QUEUE_HEAD;
            u32 src=QUEUE_HEAD;
            *(u32 *)(D_8010A9BC+(u32)dest*96)=(u32)(D_8010A9C4+(u32)src*96);
        }
    } else {
        *(u32 *)(D_8010A9BC+(u32)QUEUE_HEAD*96)=data;
    }
    }
    *(u32 *)(D_8010A9C0+(u32)QUEUE_HEAD*96)=arg;
    *(u32 *)(D_8010A9B8+(u32)QUEUE_HEAD*96)=(u32)cb;
    D_800CEBBC=(QUEUE_HEAD+1)&63;
    func_800BA8B4(D_800CEBC4);
    func_800B0594();
    return (QUEUE_HEAD-D_800CEBC0)&63;
}
