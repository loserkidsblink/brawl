#pragma once

#include <types.h>

// Per-character CSS table entry (16 bytes), indexed by CSS selection kind (selchkind).
struct muCharColorInfo {
    u8 gmCharacterKind; // 0xFF if none
    u8 gmCharacterKind2; // alternate (e.g. Pokemon Trainer's sub-characters)
    u8 muCharKind;
    u8 stockchkind;
    u32 selectVoice;
    const u8* colors; // pairs of {charColorNo, fighterColorFileNo}, terminated by charColorNo == 0xC
    u8 isLarge : 1;
    u8 unkC : 7;
    u8 unkD[3];
};

extern muCharColorInfo g_muCharColors[];

// Stock icon / voice table entry (16 bytes), 61 entries.
struct muStockInfo {
    u8 unk0;
    u8 unk1;
    u8 gmCharacterKind;
    u8 gmCharacterKind2;
    u8 unk4;
    u8 unk5[3];
    u32 voice;
    u8 voiceLengthE;
    u8 voiceLengthJ;
    u8 unkE[2];
};

extern muStockInfo g_muStockInfo[];

// 8 bytes per entry.
struct muEntry8 {
    u32 unk0;
    u32 unk4;
};
extern muEntry8 g_muEntryPairs[];
