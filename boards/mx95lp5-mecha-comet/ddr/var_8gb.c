/*
 * Copyright 2026 Mecha Systems
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * 8 GB variant.
 */

#include <stddef.h>

#include "ddr.h"

#if defined(DDR_VARIANT_STANDALONE)
#define DDR_SHARED_PROVIDER
#endif
#include "ddr_shared.h"

#define dram_timing  dram_timing_8gb_gen
#include "training/MIMX95_LPDDR5_8GB_15X15_1866MTS_FW2024.09_timing.c"
#undef dram_timing

#if defined(DDR_SHARED_PROVIDER)
extern __typeof__(ddr_ddrphy_trained_csr) ddr_shared_trained_csr
    __attribute__((alias("ddr_ddrphy_trained_csr")));

const unsigned int ddr_shared_trained_csr_num =
    ARRAY_SIZE(ddr_ddrphy_trained_csr);
#endif

struct dram_timing_info dram_timing_8gb = {
    .ddrc_cfg               = ddr_ddrc_cfg,
    .ddrc_cfg_num           = ARRAY_SIZE(ddr_ddrc_cfg),
    .ddrphy_cfg             = ddr_ddrphy_cfg,
    .ddrphy_cfg_num         = ARRAY_SIZE(ddr_ddrphy_cfg),
    .fsp_msg                = ddr_dram_fsp_msg,
    .fsp_msg_num            = ARRAY_SIZE(ddr_dram_fsp_msg),
    .ddrphy_trained_csr     = ddr_shared_trained_csr,
    .ddrphy_trained_csr_num = ARRAY_SIZE(ddr_ddrphy_trained_csr),
    .ddrphy_pie             = ddr_phy_pie,
    .ddrphy_pie_num         = ARRAY_SIZE(ddr_phy_pie),
    .fsp_table              = { 1866, },
    .fsp_cfg                = ddr_dram_fsp_cfg,
    .fsp_cfg_num            = ARRAY_SIZE(ddr_dram_fsp_cfg),
};
