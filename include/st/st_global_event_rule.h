#pragma once

// HYPOTHESIS: the event-wide tuning block of sora_melee. The scene resets the seven flags and five rates.
struct GlobalEventRule {
    bool unk0_80 : 1;
    bool unk0_40 : 1;
    bool unk0_20 : 1;
    bool unk0_10 : 1;
    bool unk0_08 : 1;
    bool unk0_04 : 1;
    bool unk0_02 : 1;
    bool : 1;
    float m_rates[5];
    void init();
};

extern GlobalEventRule g_globalEventRule;
