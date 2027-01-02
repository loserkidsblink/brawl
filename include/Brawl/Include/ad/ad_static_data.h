#pragma once

#include <StaticAssert.h>
#include <types.h>

struct adventureStaticData {
    u32 unk0;
    u8 unk4;

    static const u32 AllStepNum = 0x101;
    static adventureStaticData s_adventureStaticData[AllStepNum];
public:
    static s32 getStepIndex(u32 p1);
    static u32 getAllStepNum();
};
static_assert(sizeof(adventureStaticData) == 8, "Class is the wrong size!");

// HYPOTHESIS: per map point, two ranges of global flags that count towards its completion and the weight of the point
// in the whole adventure.
struct adMapPointFlagRange {
    u16 m_firstNum;
    u16 m_firstStart;
    u16 m_secondNum;
    u16 m_secondStart;
    float m_weight;
};
extern adMapPointFlagRange g_adMapPointFlagRanges[34];
