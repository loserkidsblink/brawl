// Use the article definitions so dynamic_cast emits the full weapon and builder RTTI.
#define WN_MARIO_FIREBALL_UNIT
#define WN_LINK_BOW_FULL_BUILDER
#define WN_LINK_BOW_ARROW_FULL_BUILDER
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
// Use the native Fighter observer override before transitive Fighter includes;
// this preserves the verified primary vtable slot of getOwner.
#define FT_MODULE_BUILDER
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <ft/ft_owner.h>
#include <ft/fighter.h>
#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/link/ft_link_transactor.h>
#include <so/so_module_accesser.h>
#include <wn/link/wn_link_bow.h>
#include <wn/link/wn_link_bow_arrow.h>

ftLinkTransactor::ftLinkTransactor() { }
ftLinkTransactor::~ftLinkTransactor() { }

// The bow is article 0xd and its arrow 0xe; both use Link's Kirby resource id.
bool ftLinkTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    switch (article->getArticleId()) {
    case 0xd: {
        wnLinkBow* bow = dynamic_cast<wnLinkBow*>(article);
        if (bow != NULL) {
            ftResourceIdAccesserImpl& resources = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
            return activeArticle1(bow, acc, resources.getKirbyResId(Fighter_Link));
        }
        break;
    }
    case 0xe: {
        wnLinkBowArrow* arrow = dynamic_cast<wnLinkBowArrow*>(article);
        if (arrow != NULL) {
            ftResourceIdAccesserImpl& resources = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
            return activeArticle2(arrow, acc, resources.getKirbyResId(Fighter_Link), acc->getPostureModule().getLr());
        }
        break;
    }
    }
    return false;
}

bool ftLinkTransactor::activeArticle1(wnLinkBow* weapon, soModuleAccesser* acc, u32 etcResId) {
    weapon->activate(acc->getStageObject().m_taskId, etcResId);
    return true;
}

bool ftLinkTransactor::activeArticle2(wnLinkBowArrow* weapon, soModuleAccesser* acc, u32 etcResId, float lr) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, etcResId, fighter.getOwner()->getTeam(), lr);
    return true;
}

// The arrow is article 0xe.
bool ftLinkTransactor::shootArticle(soArticle* article, soModuleAccesser* acc) {
    switch (article->getArticleId()) {
    case 0xe: {
        wnLinkBowArrow* arrow = dynamic_cast<wnLinkBowArrow*>(article);
        if (arrow != NULL) {
            return shootArticle1(arrow, acc);
        }
        break;
    }
    }
    return false;
}

// Releases the arrow with the charge (work float 0x21000004) scaled by the bow parameter.
bool ftLinkTransactor::shootArticle1(wnLinkBowArrow* weapon, soModuleAccesser* acc) {
    float* param = g_ftCommonDataAccesser.getLinkBowParam(acc->getStageObject().soGetSubKind());
    float charge = acc->getWorkManageModule().getFloat(0x21000004);
    float lr = acc->getPostureModule().getLr();
    weapon->toFly(lr, param[3], charge / param[0]);
    return false;
}
