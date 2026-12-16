#include "common.h"

/* Observed 18-byte guest descriptor access view, not an array extent or an
 * assertion about the original owning type. All storage below is external. */
typedef struct {
    u16 current, selected, blink, transition, unknown8;
    u16 saved, first, last, unknown10;
} Descriptor749A4;
extern Descriptor749A4 D_800EF840[], *D_800F1068;
extern u8 D_800FF748[], D_800EF789[];
extern u8 D_800CA574[], D_800CA2F8[], D_800CA2FC[];
extern u16 D_8010A5A4;
extern u32 func_8006EC80(u32);
extern u8 *func_8001D004(u32);
extern s32 func_8006FAF4(u32,u32,u32);
extern void func_8007524C(s32);
extern void func_80075A14(u32);
extern void func_800AB620(s32);
extern s32 func_8006F4A8(u32,u32);
extern s32 func_8006F528(u32,u8 *,u32,u32);
extern s32 func_8006F714(u32,u8 *,u32);
extern s32 func_8006F624(u32,u8 *,u32);

#define BYTE(a) (*(u8 *)(u32)(a))
/* Only the first classification needs a fixed register for its real index. */
#define META_FIRST(id,side) ({ register u32 actualIndex asm("$2") = (u32)(id)-1U; u32 sideOffset = (u32)(side)*88U;  actualIndex *= 4U; actualIndex += sideOffset;  BYTE((u32)D_800EF789 + actualIndex); })
#define META(id,side) ({ u32 actualIndex = (u32)(id)-1U; u32 sideOffset = (u32)(side)*88U;  actualIndex *= 4U; actualIndex += sideOffset;  BYTE((u32)D_800EF789 + actualIndex); })

/* The observed caller supplies low-byte selector 0/1; retain the full input
 * word and its native low-byte view. Descriptor halfwords and roster bytes
 * remain unclamped. ID 0 retains the preceding mapped guest byte/metadata
 * entry through unsigned guest-address arithmetic, not bounded C indexing.
 * Empty asm and fixed registers below are measured matching aids only. */
s32 func_800749A4(s32 argument)
{
    u8 *base = D_800FF748;
    u32 side = (u8)argument;
    u32 input;
    u32 value;
    u8 *resource;
    u32 resourceCommand;
    s32 changed;
    register u32 refreshSide asm("$4");
    u32 cancelSide;

    D_800F1068 = &D_800EF840[side];
    {
    u32 rawInput = func_8006EC80(side);
    s32 dispatch = (u16)rawInput;
    D_8010A5A4 = rawInput;
    switch (dispatch) {
    case 0x4000:
        {
        if (BYTE(0x1F8002E1) != 4) {
            Descriptor749A4 *header = D_800F1068;
            u16 current = header->current;
            u32 next;
            if (current < 10U) { next=(u32)current+1U; header->current = next; }
            else next = 0;
            /* Preserve distinct UP/DOWN store tails; next is consumed below. */
            asm("" : "=r"(next) : "0"(next));
            header->current = next;
            goto soundMove;
        }
        {
            Descriptor749A4 *header = D_800F1068;
            u16 current = header->current;
            if (current == header->last) {
                if (current >= 21U) goto tail;
                {
                    u16 first = header->first+1;
                    u16 last = *(volatile u16 *)&header->last+1;
                    u16 next = *(volatile u16 *)&header->current+1;
                    header->first = first;
                    header->last = last;
                    header->current = next;
                }
                func_8007524C(side);
                {
                    u32 item, value;
                    u32 slot = side+1;
                    if (D_800F1068->last == 21) { item=1; value=0x5B; }
                    else { item=0; value=10; }
                    func_8006FAF4(slot,item,value);
                    asm("");
                }
            } else header->current = current+1;
        }
        goto soundMove;
        }
    case 0x1000:
        {
        if (BYTE(0x1F8002E1) != 4) {
            Descriptor749A4 *header = D_800F1068;
            u16 current = header->current;
            u32 next;
            if (current != 0) { next=(u32)current-1U; header->current = next; }
            else next = 10;
            /* The asymmetric pre-store boundary emits no instruction. */
            asm("");
            header->current = next;
            goto soundMove;
        }
        {
            Descriptor749A4 *header = D_800F1068;
            u16 current = header->current;
            register u32 first asm("$4") = header->first;
            if (current == first) {
                if (current == 0) goto tail;
                header->first = first-1;
                header->last = header->last-1;
                header->current = header->current-1;
                func_8007524C(side);
                {
                    u32 item, value;
                    u32 slot = side+1;
                    if (D_800F1068->first == 0) { item=0; value=0x5B; }
                    else { item=1; value=10; }
                    func_8006FAF4(slot,item,value);
                }
            } else header->current = current-1;
        }
soundMove:
        func_800AB620(0x50D);
        goto tail;
        }
    case 0x8000:
        {
        Descriptor749A4 *header;
        if (BYTE(0x1F8002E1) != 4) goto tail;
        header = D_800F1068;
        if (header->first == 0) goto tail;
        header->first = 0;
        header->current = 0;
        header->last = 10;
        resource = func_8001D004(side+0x6A);
        resourceCommand = 0x50D;

        resource[10] = 0x5B;
        asm("");
        value = 10;
        goto setResource;
        }
    case 0x2000:
        {
        Descriptor749A4 *header;
        if (BYTE(0x1F8002E1) != 4) goto tail;
        header = D_800F1068;
        if (header->first >= 11U) goto tail;
        header->first = 11;
        header->last = 21;
        header->current = 21;
        resource = func_8001D004(side+0x6A);
        resourceCommand = 0x50D;

        resource[10] = 10;
        asm("");
        value = 0x5B;
setResource:
        resource[22] = value;
        func_800AB620(resourceCommand);
        goto tail;
        }
    case 0x20:
        {
        Descriptor749A4 *header;
        u32 roster;
        u8 *currentAddress;
        u32 currentID;
        header = D_800F1068;
        if (header->selected == 0) {
            header->selected = 1;
            header->saved = header->current;
            goto soundSelect;
        }
        if (header->saved == header->current) {
            header->selected = 0;
            cancelSide = side;
            goto cancelSelection;
        }
        roster = (u32)base+side*22U+0xABAAU;
        header->selected = 0;
        currentAddress = (u8 *)(roster+header->current);
        currentID = *currentAddress;
        if (META_FIRST(currentID,side) == 0) {
            u8 savedByte = BYTE(roster+header->saved);
            if (META(savedByte,side) != 0) {
                if (currentID >= 12U || savedByte >= 12U) goto cancelState;
                refreshSide = side;
                *currentAddress = savedByte;
                BYTE(roster+D_800F1068->saved) = 1;
                goto refreshSwap;
            }
            goto recheckCurrent;
        }
        if (META(BYTE(roster+header->saved),side) != 0) goto swapMappings;
        }
recheckCurrent:
        {
        Descriptor749A4 *header;
        u32 roster;
        u8 *currentAddress;
        u8 recheckedByte;
        side = (u8)argument;
        roster = side*22U+(u32)base+0xABAAU;
        header = D_800F1068;
        recheckedByte = BYTE(roster+header->current);
        if (META(recheckedByte,side) == 0) goto swapMappings;
        if (recheckedByte >= 12U) goto cancelState;
        currentAddress = (u8 *)(roster+header->saved);
        if (*currentAddress >= 12U) goto cancelState;
        refreshSide = side;
        *currentAddress = recheckedByte;
        BYTE(roster+D_800F1068->current) = 1;
        goto refreshSwap;
        }
cancelState:
        {
        Descriptor749A4 *cancelHeader = D_800F1068;
        cancelSide = (u8)argument;
        cancelHeader->selected = 0;
        }
cancelSelection:
        func_80075A14(cancelSide);
        func_800AB620(0x512);
        goto tail;
swapMappings:
        {
        Descriptor749A4 *header;
        u32 roster;
        u32 mapping;
        u32 savedID, old;
        u8 *currentAddress;
        side = (u8)argument;
        roster = side*22U+(u32)base;
        mapping = roster+0x8E9CU;

        roster += 0xABAAU;
        header = D_800F1068;
        {
        register u32 currentSlot asm("$3");
        register u32 savedSlot asm("$4");
        u32 currentRosterID;
        u32 savedRosterID;
        currentSlot = header->current;
        savedSlot = header->saved;
        currentSlot = roster+currentSlot;
        savedSlot = roster+savedSlot;
        currentRosterID = BYTE(currentSlot);
        savedRosterID = BYTE(savedSlot);
        currentAddress = (u8 *)(mapping+currentRosterID-1U);
        savedID = BYTE(mapping+savedRosterID-1U);
        }
        old = *currentAddress;
        *currentAddress = savedID;
        {
        u32 finalRosterID = BYTE(roster+D_800F1068->saved);
        refreshSide = side;
        BYTE(mapping+finalRosterID-1U) = old;
        }
        }
refreshSwap:
        func_80075A14(refreshSide);
        func_8007524C(side);
soundSelect:
        func_800AB620(0x528);
        goto tail;
    case 0x40:
        {
        Descriptor749A4 *header = D_800F1068;
        if (header->selected != 0) {
            header->selected = 0;
            func_80075A14(side);
            func_800AB620(0x529);
        }
        goto tail;
        }
    case 0x800:
        func_800AB620(0x528);
        return 2;
    default:
        goto tail;
    }
    }
tail:
    input = D_8010A5A4;
    if (input == 0x1000 || input == 0x4000) {
        Descriptor749A4 *header = D_800F1068;
        func_8006F4A8((u8)argument+18,
            ((u32)header->current-(u32)header->first)*16U+0xFFB4U);
        input = D_8010A5A4;
    }
    if (input == 0x8000 || input == 0x2000) {
        Descriptor749A4 *header;
        side = (u8)argument;
        header = D_800F1068;
        func_8006F4A8(side+18,
            ((u32)header->current-(u32)header->first)*16U+0xFFB4U);
        func_8007524C(side);
    }
    {
    Descriptor749A4 *header = D_800F1068;
    if (header->selected != 0) {
        u16 saved = header->saved;
        if (saved != header->current && *(s32 *)0x1F800290 % 5 == 0 &&
            saved >= header->first && saved <= header->last) {
            u32 toggle = header->blink^1;
            header->blink = toggle;
            if (toggle != 0)
                func_8006FAF4((u8)argument+16,
                    (u32)header->saved-(u32)header->first,11);
            else
                func_8006FAF4((u8)argument+16,
                    (u32)header->saved-(u32)header->first,8);
        }
        if (D_800F1068->selected != 0)
            func_8006F528((u8)argument+18,D_800CA574,3,1);
    }
    }
    if (D_800F1068->transition == 0)
        changed = func_8006F714((u8)argument+1,D_800CA2F8,8);
    else changed = func_8006F624((u8)argument+1,D_800CA2FC,8);
    if (changed != 0) D_800F1068->transition ^= 1;
    return 0;
}
