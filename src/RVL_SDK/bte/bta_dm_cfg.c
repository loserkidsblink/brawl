#include <bta_dm_int.h>

const tBTA_DM_CFG bta_dm_cfg = {{0x40, 0x02, 0x04}, 0x000f, 0x2000, 5000};

static const tBTA_DM_RM bta_dm_rm_cfg[] = {
    {0, 2, 1},
    {14, 1, 2},
    {14, 2, 2},
    {18, BTA_ALL_APP_ID, 1},
};

static const tBTA_DM_COMPRESS bta_dm_compress_cfg[] = {
    {0, 5, 0},
    {10, BTA_ALL_APP_ID, 1},
    {8, BTA_ALL_APP_ID, 1},
    {6, BTA_ALL_APP_ID, 1},
    {7, BTA_ALL_APP_ID, 1},
    {18, BTA_ALL_APP_ID, 2},
};

static const tBTA_DM_PM_CFG bta_dm_pm_cfg[] = {{0, 0, 0}};

static const tBTA_DM_PM_SPEC bta_dm_pm_spec[] = {
    {3, {
        {{2, 5000}},
        {{16, 0}},
        {{0, 0}},
        {{0, 0}},
        {{0, 0}},
        {{2, 5000}},
        {{0, 0}},
        {{0, 0}},
        {{8, 5000}},
    }},
};

static const tBTM_PM_PWR_MD bta_dm_pm_md[] = {
    {400, 200, 4, 4, 2},
    {800, 400, 0, 0, 3},
};

tBTA_DM_RM* p_bta_dm_rm_cfg = (tBTA_DM_RM*)bta_dm_rm_cfg;
tBTA_DM_COMPRESS* p_bta_dm_compress_cfg = (tBTA_DM_COMPRESS*)bta_dm_compress_cfg;
tBTA_DM_PM_CFG* p_bta_dm_pm_cfg = (tBTA_DM_PM_CFG*)bta_dm_pm_cfg;
tBTA_DM_PM_SPEC* p_bta_dm_pm_spec = (tBTA_DM_PM_SPEC*)bta_dm_pm_spec;
tBTM_PM_PWR_MD* p_bta_dm_pm_md = (tBTM_PM_PWR_MD*)bta_dm_pm_md;
