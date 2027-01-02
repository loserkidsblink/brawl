#pragma once

#include <types.h>

// HYPOTHESIS: one entry of the table of boot parameters (five words) that the current boot parameter is taken from.
struct scMeleeBootParam {
    union {
        int m_unk[5];
        struct {
            int m_unk0;
            int m_unk4;         // what the scene starts with
            u32 m_gameMode;     // the game mode a replay of the entry runs in
            int m_unkC;         // what a replay starts with
            u8 m_unk10_b7 : 1;  // an online match
            u8 m_unk10_b6 : 1;
            u8 m_unk10_b5 : 1;
            u8 m_unk10_b4 : 1;
            u8 m_unk10_b3 : 1;
            u32 m_unk10_b2 : 1;
            bool m_unk10_b1 : 1;
            u8 m_unk10_b0 : 1;
            bool m_unk11_b7 : 1;
            u8 m_unk11_b0 : 7;
        };
    };
    // Word by word, the way every copy of an entry is made.
    scMeleeBootParam& operator=(const scMeleeBootParam& other) {
        m_unk[0] = other.m_unk[0];
        m_unk[1] = other.m_unk[1];
        m_unk[2] = other.m_unk[2];
        m_unk[3] = other.m_unk[3];
        m_unk[4] = other.m_unk[4];
        return *this;
    }
};

// Shared with the player loader in sora_melee (sora_scene .bss + 0x1738).
extern scMeleeBootParam s_currentBootParam;
