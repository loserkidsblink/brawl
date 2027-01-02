#define WN_ANIM_CMD_UNIQ_STACK_OF_UNIT0
#define SO_OTHER_ANIM_CTOR
#define SO_EVENT_OBSERVER_MANAGE_S16
// Use the article definitions so dynamic_cast emits the full weapon and builder RTTI.
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT
#define WN_POKE_FUSHIGISOU_SEED_UNIT
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define SO_INSTANCE_MANAGER_SIMPLE_NATIVE
#define FT_POOL_ROOT_NONPOLYMORPHIC
#include <wn/wn_module_accesser_builder.h>
#include <StaticAssert.h>
#include <ft/ft_entry.h>
#include <ft/poke/ft_poke_fushigisou_transactor.h>
#include <wn/poke/wn_poke_fushigisou_seed.h>
#include <so/so_module_accesser.h>
#include <so/team/so_team.h>

ftPokeFushigisouTransactor::ftPokeFushigisouTransactor() { }
ftPokeFushigisouTransactor::~ftPokeFushigisouTransactor() { }

// The seed is the only article the transactor starts (kind true for Kirby's copy).
bool ftPokeFushigisouTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    wnPokeFushigisouSeed* seed = dynamic_cast<wnPokeFushigisouSeed*>(article);
    return activeArticle1(seed, acc, true);
}

// The seed leaves the mouth node (Kirby's own node for the copy), raised by the height constant, on the stage plane.
bool ftPokeFushigisouTransactor::activeArticle1(wnPokeFushigisouSeed* weapon, soModuleAccesser* acc, bool kind) {
    float speed = acc->getConstantFloatKirby(0xfa0);
    float lr = acc->getPostureModule().getLr();
    Vec3f pos;
    if (acc->getStageObject().soGetSubKind() == Fighter_Kirby) {
        pos = acc->getModelModule().getNodeGlobalPosition(0x19b, false);
    } else {
        pos = acc->getModelModule().getNodeGlobalPosition(0x21, false);
    }
    pos.m_y += acc->getConstantFloatKirby(0xfa1);
    pos.m_z = 0.0f;
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, acc->getTeamModule().getTeam()->getNo(), &pos, -1, kind, lr, speed);
    return false;
}
