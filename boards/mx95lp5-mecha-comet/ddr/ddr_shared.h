/*
 * Copyright 2026 Mecha Systems
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef DDR_SHARED_H
#define DDR_SHARED_H

#include "ddr.h"

/*
 * ddr_ddrphy_trained_csr is shared between all densities to
 * optimize the OEI bin size. 4GB is used as as the base.
 */
#if !defined(DDR_SHARED_PROVIDER)
extern struct ddrphy_cfg_param ddr_shared_trained_csr[];
#endif

extern const unsigned int ddr_shared_trained_csr_num;

#endif /* DDR_SHARED_H */
