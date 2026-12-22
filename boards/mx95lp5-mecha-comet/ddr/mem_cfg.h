/*
 * Copyright 2026 Mecha Systems
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef MEM_CFG_H
#define MEM_CFG_H

/*
 * Read the MEM_CONFIG GPIO and copy the matching DDR configuration
 * into dram_timing.  Call from BOARD_InitHardware(), before Ddrc_Init().
 */
void BOARD_SelectDdrTiming(void);

#endif /* MEM_CFG_H */
