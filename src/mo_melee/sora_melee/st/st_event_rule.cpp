#include <st/st_global_event_rule.h>
#include <st/st_event_rule.h>
#include <types.h>

stEventRule::stEventRule(int flag) {
    unk4 = flag;
}

stEventRule::~stEventRule() { }

u8 stEventRule::notifyEventDead(int entryId, u32 playerIndex) {
    return unk4;
}

void stEventRule::notifyEventStartStage() { }

void stEventRule::notifyEventStartGame() { }

void stEventRule::notifyEventDeadCorpsMember(int index) { }

void stEventRule::notifyEventYoshiEgg(int num) { }

void stEventRule::notifyEventPikminBloom() { }

bool stEventRule::chechEventRule() {
    return false;
}

GlobalEventRule g_globalEventRule;

void GlobalEventRule::init() {
    unk0_80 = false;
    unk0_40 = false;
    unk0_20 = false;
    unk0_10 = false;
    unk0_08 = false;
    unk0_04 = false;
    unk0_02 = false;
    m_rates[0] = 1.0f;
    m_rates[1] = 1.0f;
    m_rates[2] = 1.0f;
    m_rates[3] = 1.0f;
    m_rates[4] = 1.0f;
}
