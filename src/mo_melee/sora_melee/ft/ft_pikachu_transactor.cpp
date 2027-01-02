// Use the article definitions so dynamic_cast emits the full weapon and builder RTTI.
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT
#define WN_PIKACHU_THUNDER_JOLT2_UNIT
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define SO_ARTICLE_EVENT_OBSERVER_FULL
#define SO_COLLISION_GROUP_ALIGNED
#define FT_PIKACHU_TRANSACTOR_COPY_ABILITY_BASE
#include <wn/wn_module_accesser_builder.h>
#include <StaticAssert.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/pikachu/ft_pikachu_transactor.h>
#include <mt/mt_matrix.h>
#include <so/so_module_accesser.h>
#include <so/team/so_team.h>
#include <wn/pikachu/wn_pikachu_thunder_jolt2.h>
#include <wn/pikachu/wn_pikachu_thunder_jolt.h>

ftPikachuTransactor::ftPikachuTransactor() { }
ftPikachuTransactor::~ftPikachuTransactor() { }

// The Thunder Jolt is article 0xd (started with Pikachu's Kirby resource id) and its ground-travelling second stage 0xe.
bool ftPikachuTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() == 0xd) {
        wnPikachuThunderJolt* jolt = dynamic_cast<wnPikachuThunderJolt*>(article);
        if (jolt == NULL) {
            return false;
        }
        ftResourceIdAccesserImpl& resources = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
        return activeArticle(jolt, acc, resources.getKirbyResId(Fighter_Pikachu));
    } else if (article->getArticleId() == 0xe) {
        wnPikachuThunderJolt2* jolt2 = dynamic_cast<wnPikachuThunderJolt2*>(article);
        if (jolt2 == NULL) {
            return false;
        }
        return wnPikachuThunderJolt::activeArticle(jolt2, acc);
    }
    return false;
}

// The jolt starts from the top node, offset by the ground or air spawn constants, at the ground's depth.
bool ftPikachuTransactor::activeArticle(wnPikachuThunderJolt* weapon, soModuleAccesser* acc, u32 etcResId) {
    // BYTES: the task id is declared first and assigned at the end; that gives the original's saved-register order.
    int founderTaskId;
    Vec3f offset;
    if (acc->getSituationModule().getKind() == 0) {
        offset.m_x = 0.0f;
        offset.m_y = acc->getConstantFloatKirby(0xfa1);
        offset.m_z = acc->getConstantFloatKirby(0xfa0);
    } else {
        offset.m_x = 0.0f;
        offset.m_y = acc->getConstantFloatKirby(0xfa3);
        offset.m_z = acc->getConstantFloatKirby(0xfa2);
    }
    Matrix mtx(true);
    acc->getModelModule().getNodeGlobalMtx(0, &mtx, false);
    Vec3f pos;
    mtx.mulPos(&offset, &pos);
    pos.m_z = acc->getGroundModule().getZ();
    int kind = 3;
    if (acc->getStageObject().soGetSubKind() == Fighter_Kirby) {
        kind = 0xe;
    }
    // BYTES: the team module reference is bound before the task id read (load order of the original).
    soTeamModule& team = acc->getTeamModule();
    founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, etcResId, pos, team.getTeam()->getNo(), kind, acc->getPostureModule().getLr());
    return false;
}
