// The constructor and the key virtual generate both the initial functions and the
// weak observer methods after ftManager's main text. Both runs still use the original object.
// MATCH-ONLY: keeps the original local order of the checks in soEventObserver::addObserverSub (see so_event_presenter.h).
#define SO_EVENT_OBSERVER_CHECK_ORDER
// MATCH-ONLY: the simple instance manager of the event module owns the fixed view of its array (see so_instance_manager.h).
#define SO_INSTANCE_MANAGER_SIMPLE_IS_CONTAIN
// MATCH-ONLY: the two observer bases register through the nested checks without named locals (see so_event_presenter.h).
#define SO_EVENT_OBSERVER_MANAGE_S16
#ifndef FT_MANAGER_THUNKS
// BYTES: the vtables of the observer template come last in .data.
#define SO_EVENT_OBSERVER_CTOR_DTOR_OUT_OF_CLASS
#endif
#include <ai/ai_mgr.h>
#include <ft/ft_manager.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_external_value_accesser.h>
#include <gf/gf_task.h>
#include <gf/gf_task_scheduler.h>
#include <it/it_manager.h>
#include <gf/gf_camera.h>
#include <ft/ft_system.h>
#include <gm/gm_global.h>
#include <mu/menu.h>
#include <snd/snd_system.h>
#include <so/collision/so_collision_manager.h>
#include <ft/ft_audience_manager.h>
#include <ft/ft_kind_conversion.h>
#include <so/so_archive_db.h>
#include <so/so_external_value_accesser.h>
#include <sr/sr_common.h>

template <class T, class U> soInstanceManagerSimpleEntity<T, U>::~soInstanceManagerSimpleEntity() { }
#ifndef FT_MANAGER_THUNKS
// MATCH-ONLY: the manage id of the dispose instance manager's event module (an soEventManageModuleImpl at +0x60)
static inline s16 getDisposeInstanceManageId() {
    return reinterpret_cast<soEventManageModuleImpl*>(reinterpret_cast<u8*>(g_soDisposeInstanceManager) + 0x60)->getManageId();
}

extern char lbl_27_data_26128[];

void ftManager::create() {
    g_ftManager = new (Heaps::System) ftManager(g_ftSystem.unk0, g_ftSystem.unk4);
    ftAudienceManager::initialize();
    aiMgr::create(0);
}

ftManager::ftManager(u32 commonResourceA, u32 commonResourceB) :
    gfTask(lbl_27_data_26128, Category_None, 0, 0, true), m_mode(0), m_paramPattern(0), m_gameRule(0), unk6b(0),
    unk6c_80(false), m_isGameStarted(false), m_isGameSet(false), unk6c_10(false),
    m_isStamina(0),
    m_isTeams(false), m_isTeamAttack(false), m_isDiscretionFinal(false), unk6e_10(true), m_noOnePatternOffsett(true),
    unk6e_04(false), m_noDeadUp(false), m_isHomerun(false),
    unk6f_80(false), unk6f_40(false), m_isWaitingDraw(false), unk6f_10(true),
    m_finalStatus(-1), m_finalEntryId(-1), m_noDiscretionFinalCount(0), unk7c(false),
    unk80(0), unk84(0), unk88(0),
    m_eventManageEntity(), m_eventManageModule(&m_eventManageEntity),
    m_eventUnit(m_eventManageModule.getManageId(), 0) {
    soDisposeInstanceEventObserver::addObserver(getDisposeInstanceManageId(), -1);
    ftOutsideEventObserver::addObserver(m_eventManageModule.getManageId(), -1);
    soArchiveDb::create(0, 0x60);
    m_dataProvider = new (Heaps::System) ftDataProvider;
    m_slotManager = new (Heaps::System) ftSlotManager(9);
    m_entryManager = new (Heaps::System) ftEntryManager(9);
    m_dataProvider->reqCommon(commonResourceA, commonResourceB, 2);
}

void soDisposeInstanceEventObserver::addObserver(short param1, s8 param2) {
    addObserverSubS16(param1, *this, param2);
}

void ftOutsideEventObserver::addObserver(short param1, s8 param2) {
    addObserverSubS16(param1, *this, param2);
}

#else
// BYTES: the key virtual emits this unit's adjustor thunks. Its body is owned by the main unit.
__declspec(weak)
#endif
ftManager::~ftManager() {
    delete m_entryManager;
    m_entryManager = nullptr;
    delete m_slotManager;
    m_slotManager = nullptr;
    delete m_dataProvider;
    m_dataProvider = nullptr;
}

#ifndef FT_MANAGER_THUNKS

// BYTES: inline, which puts it with the other observer functions behind the code of the unit.
// The first argument is ignored: the log observer always registers with the static log event manager.
inline void soLogEventObserver::addObserver(short, s8 param2) {
    s16 manageId = g_soLogEventManager.m_module.getManageId();
    addObserverSub(manageId, this, param2);
}

#endif
