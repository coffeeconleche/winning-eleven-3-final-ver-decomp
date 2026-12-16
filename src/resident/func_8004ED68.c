#include "types.h"
extern u8 *func_8001D004(s32);
extern u8 D_800CA30C[], D_800FF748[];

/* The bindings name real roster/glyph values, not artificial operands.
 * Empty byte captures and scheduling fences preserve GCC 2.7.2 ordering.
 * The single-argument resource helper consumes the selector low halfword.
 */
void func_8004ED68(u32 arg0) {
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    register u8 *roster __asm__("$4");
    u32 recordOffset;
    register s32 side __asm__("$3");
    s32 groupProduct;
    register s32 member __asm__("$3");
    u32 teamAddress;
    u32 rosterDisplacement;
    u8 *ui;
    u8 *resource;
    register s32 firstGlyph __asm__("$3");
    u32 secondCell;
    u8 *glyphs;
    u32 formation;
    u32 formationRow;
    u32 rowAddress;
    s32 uiSelector;
    s32 positionIndex0;
    s32 positionIndex1;
    u8 *teamScratch;
    s32 entryIndex;
    s32 jerseyRow0;
    s32 jerseyRow1;
    s32 teamWord0;
    s32 teamWord1;
    s32 scan0;
    s32 scan1;
    register s32 row __asm__("$6");
    s32 position;
    s32 jerseyY0;
    s32 jerseyY1;
    u8 jersey0;
    u8 jersey1;
    u8 selection;
    u8 team;
    register u32 selector0 __asm__("$3");
    register u32 selector1 __asm__("$3");
    u8 *record0;
    u8 *record1;
    u8 *glyphScratch0;
    u8 *glyphScratch1;

    ui = func_8001D004(6);
    if (!(arg0 & 0xFF)) {
        if (*(u8 *)0x1F8002E2 == 2) {
            selector0 = *(u8 *)0x1F800240;
        } else {
            selector0 = ((u8 *)0x1F800240)[*(u8 *)0x1F8002E0];
        }
        recordOffset = ((selector0 % 24u) & 0xFF) * 1000;
        record0 = (u8 *)(recordOffset + (u32)base);
        __asm__ volatile ("");
        scan0 = 0;
        team = record0[0x398];
        __asm__("" : : "r"(team));
        side = record0[0x399];
        jersey0 = record0[0x392];
        groupProduct = side * 11;
        member = record0[0x38D];
        groupProduct += 1;
        position = member - groupProduct;
        __asm__ volatile ("");
        teamAddress = (team & 255) * 22 + (u32)base;
        rosterDisplacement = 0x8E9C;
        roster = (u8 *)(teamAddress + rosterDisplacement);
        for (; (u32)(scan0 & 255) < 11; scan0++) {
            if (roster[scan0 & 255] == (jersey0 & 255)) { position = scan0; break; }
        }
        teamWord0 = team & 0xFF;
        jerseyRow0 = (jersey0 & 0xFF) / 11u;
        ui[0x3] = (((jerseyRow0 & 0xFF) << 6) + (teamWord0 << 7));
        jerseyY0 = (((jersey0 & 0xFF) % 11u) & 0xFF) * 0x10;
        ui[0x4] = jerseyY0;
        resource = func_8001D004(0x27);
        glyphScratch0 = (u8 *)((u32)scratch + teamWord0);
        formation = glyphScratch0[0x2FD];
        glyphs = D_800CA30C;
        formationRow = formation * 11;
        rowAddress = formationRow + (u32)glyphs;
        positionIndex0 = position & 0xFF;
        firstGlyph = *(u8 *)(rowAddress + positionIndex0);
        ui = resource;
        firstGlyph = ((firstGlyph & 1) * 16) - 128;
        ui[0x3] = firstGlyph;
        /* This reread follows the UI byte store, which may alias the tables. */
        secondCell = glyphScratch0[0x2FD];
        ui[0x4] = ((((u8) *((secondCell * 0xB) + glyphs + positionIndex0) >> 1) * 0x10) - 0x70);
        uiSelector = 0;
    } else {
        if (*(u8 *)0x1F8002E2 == 2) {
            selector1 = *(u8 *)0x1F800241;
        } else {
            selector1 = ((u8 *)0x1F800240)[*(u8 *)0x1F8002E0 ^ 1];
        }
        recordOffset = ((selector1 % 24u) & 0xFF) * 1000;
        record1 = (u8 *)(recordOffset + (u32)base);
        __asm__ volatile ("");
        scan1 = 0;
        team = record1[0x398];
        __asm__("" : : "r"(team));
        side = record1[0x399];
        jersey1 = record1[0x392];
        groupProduct = side * 11;
        member = record1[0x38D];
        groupProduct += 1;
        position = member - groupProduct;
        __asm__ volatile ("");
        teamAddress = (team & 255) * 22 + (u32)base;
        rosterDisplacement = 0x8E9C;
        roster = (u8 *)(teamAddress + rosterDisplacement);
        for (; (u32)(scan1 & 255) < 11; scan1++) {
            if (roster[scan1 & 255] == (jersey1 & 255)) { position = scan1; break; }
        }
        teamWord1 = team & 0xFF;
        jerseyRow1 = (jersey1 & 0xFF) / 11u;
        ui[0xF] = (((jerseyRow1 & 0xFF) << 6) + (teamWord1 << 7));
        jerseyY1 = (((jersey1 & 0xFF) % 11u) & 0xFF) * 0x10;
        ui[0x10] = jerseyY1;
        resource = func_8001D004(0x27);
        glyphScratch1 = (u8 *)((u32)scratch + teamWord1);
        formation = glyphScratch1[0x2FD];
        glyphs = D_800CA30C;
        formationRow = formation * 11;
        rowAddress = formationRow + (u32)glyphs;
        positionIndex1 = position & 0xFF;
        firstGlyph = *(u8 *)(rowAddress + positionIndex1);
        ui = resource;
        firstGlyph = ((firstGlyph & 1) * 16) - 128;
        ui[0xF] = firstGlyph;
        /* This reread follows the UI byte store, which may alias the tables. */
        secondCell = glyphScratch1[0x2FD];
        ui[0x10] = ((((u8) *((secondCell * 0xB) + glyphs + positionIndex1) >> 1) * 0x10) - 0x70);
        uiSelector = 1;
    }
    ui = func_8001D004(uiSelector);
    teamScratch = (u8 *)(team | (u32)scratch);
    if (*(s32 *)(scratch+0x290) & 8) {
        selection = teamScratch[0x305];
        if (selection != 0) {
            ui[(5 - selection) * 12 + 10] = 9;
            ui[((2 - teamScratch[0x305]) ^ 1) * 12 + 0x2E] = 0x5B;
        } else {
            ui[0x2E] = 0x5B;
            ui[0x3A] = 0x5B;
        }
    }
    row = 0;
    do {
        entryIndex = row & 0xFF;
        if (entryIndex == ((u8 *)(team | (u32)scratch))[0x2FF]) {
            ui[entryIndex * 12 + 10] = 0x79;
        } else {
            ui[entryIndex * 12 + 10] = 0x5B;
        }
        row += 1;
    } while ((u32) (row & 0xFF) < 3U);
}
