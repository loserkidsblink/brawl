#define ST_ADVENTURE2_IMPL
#define IT_GEN_SHEET_KIND_INLINE_CTOR
#define ST_STAGE_OUT_EFFECT_INIT_FLAG
#define ST_TRIGGER_DATA_BYTE_VIEW

#include <OS/OSError.h>
#include <ad/ad_keep_manager.h>
#include <ft/ft_manager.h>
#include <gf/gf_archive.h>
#include <gm/gm_global.h>
#include <gm/gm_global_record.h>
#include <gr/ground.h>
#include <it/it_manager.h>
#include <sora_adv_stage/st_adventure2.h>
#include <sora_adv_stage/st_adventure2_gimmick_data.h>
#include <sora_adv_stage/st_adventure_info_emcorps.h>
#include <sora_adv_stage/st_adventure_info_mediation.h>
#include <st/st_positions.h>
#include <st/st_trigger.h>
#include <types.h>
#include <sora_adv_stage/st_adventure2_items.h>

static inline bool isCommonEnemyPac(EnemyKind enemyKind) {
    if (enemyKind == 0x17 || enemyKind == 0x1C || (enemyKind >= 0x1F && enemyKind <= 0x23)) {
        return true;
    }
    return false;
}

// HYPOTHESIS: unnamed function: adKeepManager's item record.
struct stAdventure2KeepItemEntry {
    int m_kind;
    int m_variation;
    u8 m_count;
    bool m_keep;
};
extern "C" void fn_8015A434(void* keepManager, stAdventure2KeepItemEntry* entry);

// HYPOTHESIS: stTriggerMng keeps a table of observers at 0x4C with its count at 0x50; getEntryEnemyCountForEmGen
// returns how many enemies observer [index] pops at the given level.
struct stTriggerMngObserverView {
    u8 _0[0x4C];
    void** m_observers;
    u32 m_observerNum;
};

extern char lbl_40_data_704[];

bool stAdventure2::isNextStepBgmEqualNowStepBgmFromFlag() {
    return m_flag550_6;
}

stDestroyBossParamCommon stAdventure2::getDestroyBossParamCommon(u32 index) const {
    stDestroyBossParamCommon defaultParam(60, 60, 5.0f, 180, 240, 120);
    stDestroyBossParamCommon* param = ((stDestroyBossParamCommon*)(m_destroyBossParamContainer->getData(index)));
    return param != NULL ? *param : defaultParam;
}

// BYTES: the table is read through this reference, so the search loop reloads the member instead of hoisting it.
static inline u8 dropItemGroupAt(stVersusDropItemParamCommon** const& items, u32 i) {
    return items[i]->unk0;
}

stVersusDropItemParamCommon stAdventure2::getVersusDropItemParamCommon() const {
    stVersusDropItemParamCommon defaultParam;
    if (m_versusDropItems == NULL) {
        return defaultParam;
    }
    if (m_advStageParam == NULL) {
        return defaultParam;
    }
    stAdventure2StageParam* stageParam = m_advStageParam;
    u8 group = stageParam->m_versusDropItemGroup[GmGetAdventureGameLevel()];
    for (u32 i = 0; i < m_versusDropItemCount; i++) {
        if (group == dropItemGroupAt(m_versusDropItems, i)) {
            stVersusDropItemParamCommon param;
            param = *m_versusDropItems[i];
            // HYPOTHESIS: unk1 marks the default parameters (the constructor sets it), so a found record clears it.
            param.unk1 = 0;
            return param;
        }
    }
    return defaultParam;
}

void stAdventure2::notifyTimmingGameStart() {
    stAdventureInfoEmCorps* corps = stAdventureInfoMediation::getInstance()->getEmCorps();
    corps->init();
    u32 observerNum = ((stTriggerMngObserverView*)(m_triggerMng))->m_observerNum;
    u32 popCount = 0;
    for (u32 i = 0; i < observerNum; i++) {
        popCount += m_triggerMng->getEntryEnemyCountForEmGen(i, GmGetAdventureGameLevel());
    }
    if (m_advData != NULL && m_advData->m_mode == 1) {
        corps->setEmPopCount(static_cast<u8>(popCount));
    }
    if (static_cast<u8>(popCount) == 0 && m_advData != NULL) {
        if (m_advData->m_mode != 1 && m_advData->m_mode != 2 && m_advData->m_mode != 3) {
            g_ftManager->unk6c_80 = false;
        }
    }
}

void stAdventure2::stAdventureEventGetItem(int entryId, itKind kind, int itVariation, int genParamId, int instanceId) {
    // HYPOTHESIS: the trigger record is filled in by the grounds; only its keep kind byte is read here.
    struct {
        u16 m_triggerId;
        u8 m_flags;
        u8 m_keepKind;
    } triggerData;
    triggerData.m_keepKind = stTriggerData::Keep_None;
    u32 groundNum = getGroundNum();
    for (u32 i = 0; i < groundNum; i++) {
        getGround(i)->adventureEventGetItem(genParamId, ((stTriggerData*)(&triggerData)));
    }
    g_stTriggerMng->advEventGetItem(genParamId, &triggerData);
    if (kind == 0x17 || kind == 0x33 || kind == 0xB || kind == 0x46) {
        stAdventure2KeepItemEntry entry;
        entry.m_kind = kind;
        entry.m_variation = itVariation;
        if (triggerData.m_keepKind == stTriggerData::Keep_Global || kind == 0xB) {
            entry.m_keep = true;
        } else {
            entry.m_keep = false;
        }
        fn_8015A434(adKeepManager::getInstance(), &entry);
    }
}

void stAdventure2::notifyScrollLockStart() {
    if (m_versusItemDrop != NULL && m_versusItemDrop->isReady()) {
        m_versusItemDrop->start();
    }
}

void stAdventure2::notifyScrollLockEnd() {
    if (m_versusItemDrop != NULL && m_versusItemDrop->isStarted()) {
        m_versusItemDrop->end();
    }
}

void stAdventure2::updateStagePositions() {
    Stage::updateStagePositions();
    switch (m_unk52C) {
    case 0:
    case 1:
        break;
    case 2:
        Stage::getFighterReStartPos(&m_unk56C, 0);
        break;
    }
}

void stAdventure2::getItemPac(gfArchive** brres, gfArchive** param, itKind itemID, int variantID) {
    *brres = NULL;
    *param = NULL;
    struct ItemPacTable {
        int resId;
        int itemKind;
    };
    ItemPacTable brresTable[6] = {
        { 11, 80 },
        { 12, 71 },
        { 13, 81 },
        { 13, 82 },
        { 14, 72 },
        { 15, 73 },
    };
    ItemPacTable paramTable[7] = {
        { 16, 80 },
        { 17, 71 },
        { 18, 81 },
        { 19, 82 },
        { 20, 72 },
        { 21, 73 },
        { 22, 70 },
    };
    int brresResId = -1;
    for (int i = 0; i < 6; i++) {
        if (itemID == brresTable[i].itemKind) {
            brresResId = brresTable[i].resId;
            break;
        }
    }
    if (brresResId == -1 && itemID != 70) {
        OSReport(lbl_40_data_704, itemID);
    }
    int paramResId = -1;
    for (int i = 0; i < 7; i++) {
        if (itemID == paramTable[i].itemKind) {
            paramResId = paramTable[i].resId;
            break;
        }
    }
    if (paramResId == -1) {
        OSReport(lbl_40_data_704, itemID);
    }
    gfArchive* brresArc;
    if (itemID == 70) {
        brresArc = m_figureArchives[variantID];
    } else {
        if (m_itemPacArchives[brresResId - 11] != NULL) {
            brresArc = m_itemPacArchives[brresResId - 11];
        } else {
            int size;
            void* data = m_commonFileData->getData(Data_Type_Misc, brresResId, &size, 0xFFFE);
            brresArc = new (Heaps::StageInstance) gfArchive();
            brresArc->setFileImage(data, size, Heaps::StageResource);
            m_itemPacArchives[brresResId - 11] = brresArc;
        }
    }
    gfArchive* paramArc;
    if (m_itemPacArchives[paramResId - 11] != NULL) {
        paramArc = m_itemPacArchives[paramResId - 11];
    } else {
        int size;
        void* data = m_commonFileData->getData(Data_Type_Misc, paramResId, &size, 0xFFFE);
        paramArc = new (Heaps::StageInstance) gfArchive();
        paramArc->setFileImage(data, size, Heaps::StageResource);
        m_itemPacArchives[paramResId - 11] = paramArc;
    }
    *brres = brresArc;
    *param = paramArc;
}

void stAdventure2::getItemPacEnemyFigure(gfArchive** archive) {
    if (m_itemPacArchives[12] == NULL) {
        int size;
        void* data = m_commonFileData->getData(Data_Type_Misc, 23, &size, 0xFFFE);
        *archive = new (Heaps::StageInstance) gfArchive();
        (*archive)->setFileImage(data, size, Heaps::StageResource);
        m_itemPacArchives[12] = *archive;
    } else {
        *archive = m_itemPacArchives[12];
    }
}

void stAdventure2::getItemGenPac(gfArchive** archive) {
    *archive = &m_itemSheetArchive;
}

void stAdventure2::getEnemyPac(gfArchive** brres, gfArchive** param, gfArchive** enmCommon, gfArchive** primFaceBrres, EnemyKind enemyKind) {
    *brres = NULL;
    *param = NULL;
    *enmCommon = NULL;
    *primFaceBrres = NULL;
    int baseIdx = enemyKind * 2;
    int brresIdx = baseIdx + 1;
    gfArchive* brresArc = m_enemyArchives[brresIdx];
    if (brresArc == NULL) {
        int size;
        void* data;
        if (isCommonEnemyPac(enemyKind)) {
            data = m_commonFileData->getData(Data_Type_Misc, brresIdx, &size, 0xFFFE);
        } else {
            data = m_secondaryFileData->getData(Data_Type_Misc, brresIdx, &size, 0xFFFE);
        }
        brresArc = new (Heaps::StageInstance) gfArchive();
        brresArc->setFileImage(data, size, Heaps::StageResource);
        m_enemyArchives[brresIdx] = brresArc;
    }
    gfArchive* paramArc = m_enemyArchives[baseIdx];
    if (paramArc == NULL) {
        int size;
        void* data;
        if (isCommonEnemyPac(enemyKind)) {
            data = m_commonFileData->getData(Data_Type_Misc, baseIdx, &size, 0xFFFE);
        } else {
            data = m_secondaryFileData->getData(Data_Type_Misc, baseIdx, &size, 0xFFFE);
        }
        paramArc = new (Heaps::StageInstance) gfArchive();
        paramArc->setFileImage(data, size, Heaps::StageResource);
        m_enemyArchives[baseIdx] = paramArc;
    }
    if (m_enmCommonArchive == NULL) {
        int size;
        void* data = m_commonFileData->getData(Data_Type_Misc, 300, &size, 0xFFFE);
        m_enmCommonArchive = new (Heaps::StageInstance) gfArchive();
        m_enmCommonArchive->setFileImage(data, size, Heaps::StageResource);
    }
    *enmCommon = m_enmCommonArchive;
    if (isCommonEnemyPac(enemyKind)) {
        int faceId = (m_advData->unk618 + 19) % 20 + 200;
        if (m_primFaceArchive == NULL) {
            int size;
            void* data = m_commonFileData->getData(Data_Type_Misc, faceId, &size, 0xFFFE);
            m_primFaceArchive = new (Heaps::StageInstance) gfArchive();
            m_primFaceArchive->setFileImage(data, size, Heaps::StageResource);
        }
        *primFaceBrres = m_primFaceArchive;
    }
    *brres = brresArc;
    *param = paramArc;
}

void stAdventure2::getAdvRadarData(gfArchive** out1, gfArchive** out2) {
    *out1 = NULL;
    *out2 = NULL;
    int size1;
    *out1 = static_cast<gfArchive*>(m_commonFileData->getData(Data_Type_Misc, 7, &size1, 0xFFFE));
    int size2;
    *out2 = static_cast<gfArchive*>(m_commonFileData->getData(Data_Type_Model, 0, &size2, 0xFFFE));
}
