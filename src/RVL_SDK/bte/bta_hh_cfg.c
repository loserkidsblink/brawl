#include <bta_hh_int.h>

static tBTA_HH_SPT_TOD bta_hh_spt_tod[] = {
    {0x20, 1}, {0x10, 2}, {0x01, 3}, {0x31, 2},
};

static const tBTA_HH_CFG bta_hh_cfg = {4, bta_hh_spt_tod, 1024};
tBTA_HH_CFG* p_bta_hh_cfg = (tBTA_HH_CFG*)&bta_hh_cfg;
