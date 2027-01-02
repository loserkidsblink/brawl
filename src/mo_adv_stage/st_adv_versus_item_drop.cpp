#include <ad/ad_keep_manager.h>
#include <gf/gf_task.h>
#include <it/it_gen_archive.h>
#include <it/it_manager.h>
#include <mt/mt_prng.h>
#include <st/st_positions.h>
#include <types.h>

// Two header-level records {0xFF, 0} and {0xFF, 1} that every unit of this kind carries (see sc_prize_info).
// HYPOTHESIS: their type and names; only the values are known.
struct stAdvItemDropEntry {
    int m_id;
    int m_flag;
    stAdvItemDropEntry(int id, int flag) : m_id(id), m_flag(flag) { }
};
static stAdvItemDropEntry s_itemDropEntry0(0xFF, 0);
static stAdvItemDropEntry s_itemDropEntry1(0xFF, 1);

#include <sora_adv_stage/st_adv_versus_item_drop.h>

void stAdventureVersusItemDrop::reset() {
    m_positions = NULL;
    m_isActive = false;
    m_isReady = false;
    m_isStarted = false;
    m_minInterval = 0;
    m_maxInterval = 0;
    m_interval = 0;
    m_frame = 0;
}

void stAdventureVersusItemDrop::ready(stPositions* positions, u32 minInterval, u32 maxInterval) {
    m_positions = positions;
    m_minInterval = minInterval;
    m_maxInterval = maxInterval;
    m_isReady = true;
}

void stAdventureVersusItemDrop::start() {
    m_isActive = true;
    m_isStarted = true;
    m_frame = 0;
    m_interval = m_minInterval + (u32)((m_maxInterval - m_minInterval) * randf());
}

void stAdventureVersusItemDrop::end() {
    m_positions = NULL;
    m_isActive = false;
    m_isReady = false;
    m_isStarted = false;
    m_minInterval = 0;
    m_maxInterval = 0;
    m_interval = 0;
    m_frame = 0;
}

bool stAdventureVersusItemDrop::isReady() {
    return m_isReady;
}

bool stAdventureVersusItemDrop::isStarted() {
    return m_isStarted;
}

void stAdventureVersusItemDrop::processUpdate() {
    if (m_waitFrame < 120) {
        m_waitFrame++;
    } else if (m_isActive) {
        if (m_frame == m_interval) {
            if (m_positions != NULL) {
                Vec3f pos;
                pos.m_z = 0.0f;
                pos.m_y = 0.0f;
                pos.m_x = 0.0f;
                m_positions->getRandItemPos(&pos);
                // TODO: clean up - global flag 1001 picks the second item table (the getter's result is compared
                // with zero as a word).
                itGenId genId = static_cast<itGenId>(10001 + (adKeepManager::getInstance()->getGlobalFlag(1001) != 0));
                itManager::getInstance()->lotCreateItem(m_sheetKind, genId, &pos, -1, -1, static_cast<itKind>(-1));
            }
            m_frame++;
        } else if (m_frame >= m_maxInterval) {
            start();
        } else {
            m_frame++;
        }
    }
}

stAdventureVersusItemDrop::~stAdventureVersusItemDrop() { }
