#pragma once

#include <gf/gf_task.h>
#include <it/it_gen_archive.h>
#include <st/st_positions.h>
#include <StaticAssert.h>

// The item drop of the adventure versus stages: once started it creates an item of its item table at a random item
// position of the stage, every [min, max) frames (picked at random each time).
// HYPOTHESIS: the member names follow how the functions use them.
class stAdventureVersusItemDrop : public gfTask {
public:
    stPositions* m_positions;   // 0x40
    itGenSheetKind m_sheetKind; // 0x44
    bool m_isActive;            // 0x4C
    bool m_isReady;             // 0x4D
    bool m_isStarted;           // 0x4E
    u32 m_minInterval;          // 0x50
    u32 m_maxInterval;          // 0x54
    u32 m_interval;             // 0x58
    u32 m_frame;                // 0x5C
    u32 m_waitFrame;            // 0x60

    stAdventureVersusItemDrop(const itGenSheetKind& sheetKind) :
        gfTask("stAdventureVersusItemDrop", static_cast<gfTask::Category>(0x21), 1, 13, true),
        m_positions(NULL), m_sheetKind(sheetKind), m_isActive(false), m_isReady(false), m_isStarted(false),
        m_minInterval(0), m_maxInterval(0), m_interval(0), m_frame(0), m_waitFrame(0) { }
    virtual void processUpdate();
    virtual ~stAdventureVersusItemDrop();
    void reset();
    void ready(stPositions* positions, u32 minInterval, u32 maxInterval);
    void start();
    void end();
    bool isReady();
    bool isStarted();
};

static_assert(sizeof(stAdventureVersusItemDrop) == 0x64, "Class is wrong size!");
