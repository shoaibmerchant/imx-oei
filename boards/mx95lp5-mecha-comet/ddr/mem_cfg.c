/*
 * Copyright 2026 Mecha Systems
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Select the DDR configuration using GPIOs mapped to AON domain
 *
 * Net          SoC pad            Ball  GPIO1 bit
 * -----------  -----------------  ----  ---------
 * MEM_CONFIG0  SAI1_TXC           J28   12
 * MEM_CONFIG1  SAI1_RXD0          K29   14
 * MEM_CONFIG2  PDM_CLK            H29    8
 * MEM_CONFIG3  PDM_BIT_STREAM0    H28    9
 *
 * MEM_CONFIG2 and MEM_CONFIG3 are reserved, so each density covers four
 * codes:
 *
 *   MEM_CONFIG0  MEM_CONFIG1   RAM
 *   -----------  -----------   ------
 *        0            0         2 GB
 *        0            1         4 GB
 *        1            0         8 GB
 *        1            1        16 GB
 *
 */

#include <stdint.h>
#include <stdio.h>

#include "oei.h"
#include "ddr.h"
#include "ddr_shared.h"
#include "fsl_iomuxc.h"
#include "mem_cfg.h"

#define MEM_CFG_TRACE(...)   printf("MEM_CFG: " __VA_ARGS__)

/* RGPIO1 (AONMIX).  Port registers start at offset 0x40. */
#define GPIO1_BASE     0x47400000U
#define GPIO1_PDIR     (*(volatile uint32_t *)(GPIO1_BASE + 0x50U))
#define GPIO1_PDDR     (*(volatile uint32_t *)(GPIO1_BASE + 0x54U))
#define GPIO1_PIDR     (*(volatile uint32_t *)(GPIO1_BASE + 0x58U))

#define MEM_CFG0_BIT   12U   /* SAI1_TXC        */
#define MEM_CFG1_BIT   14U   /* SAI1_RXD0       */
#define MEM_CFG2_BIT    8U   /* PDM_CLK         */
#define MEM_CFG3_BIT    9U   /* PDM_BIT_STREAM0 */

#define MEM_CFG_MASK   ((1U << MEM_CFG0_BIT) | (1U << MEM_CFG1_BIT) | \
                        (1U << MEM_CFG2_BIT) | (1U << MEM_CFG3_BIT))

#define MEM_CFG_WEAK   __attribute__((weak))

extern struct dram_timing_info dram_timing_2gb  MEM_CFG_WEAK;
extern struct dram_timing_info dram_timing_4gb  MEM_CFG_WEAK;
extern struct dram_timing_info dram_timing_8gb  MEM_CFG_WEAK;
extern struct dram_timing_info dram_timing_16gb MEM_CFG_WEAK;

struct dram_timing_info dram_timing;

struct mem_variant
{
    const char              *name;
    struct dram_timing_info *timing;
};

typedef char mem_cfg_size_check[
    ((sizeof(struct dram_timing_info) % sizeof(uint32_t)) == 0U) ? 1 : -1];

static const struct mem_variant s_var2gb  = { "2GB",  &dram_timing_2gb  };
static const struct mem_variant s_var4gb  = { "4GB",  &dram_timing_4gb  };
static const struct mem_variant s_var8gb  = { "8GB",  &dram_timing_8gb  };
static const struct mem_variant s_var16gb = { "16GB", &dram_timing_16gb };


/* Set with MEM_CFG_FALLBACK=<size> */
#if defined(MEM_CFG_FALLBACK_2GB)
#define MEM_CFG_FALLBACK  (&s_var2gb)
#elif defined(MEM_CFG_FALLBACK_8GB)
#define MEM_CFG_FALLBACK  (&s_var8gb)
#elif defined(MEM_CFG_FALLBACK_16GB)
#define MEM_CFG_FALLBACK  (&s_var16gb)
#else
#define MEM_CFG_FALLBACK  (&s_var4gb)
#endif

/* Set with MEM_CFG_ONLY=<size> */
#if defined(MEM_CFG_ONLY_2GB)
#define MEM_CFG_FORCED  (&s_var2gb)
#elif defined(MEM_CFG_ONLY_4GB)
#define MEM_CFG_FORCED  (&s_var4gb)
#elif defined(MEM_CFG_ONLY_8GB)
#define MEM_CFG_FORCED  (&s_var8gb)
#elif defined(MEM_CFG_ONLY_16GB)
#define MEM_CFG_FORCED  (&s_var16gb)
#endif

#if !defined(MEM_CFG_FORCED)
/* Indexed by (MEM_CONFIG0 << 3) | (MEM_CONFIG1 << 2) |
 * (MEM_CONFIG2 << 1) | MEM_CONFIG3. */
static const struct mem_variant * const s_memCfgMap[16] =
{
    &s_var2gb,  &s_var2gb,  &s_var2gb,  &s_var2gb,
    &s_var4gb,  &s_var4gb,  &s_var4gb,  &s_var4gb,
    &s_var8gb,  &s_var8gb,  &s_var8gb,  &s_var8gb,
    &s_var16gb, &s_var16gb, &s_var16gb, &s_var16gb,
};
#endif

static int Mem_Cfg_Usable(const struct mem_variant *v)
{
    return ((v->timing != NULL) && (v->timing->ddrc_cfg_num != 0U)) ? 1 : 0;
}

static void Mem_Cfg_CopyTiming(struct dram_timing_info *dst,
                               const struct dram_timing_info *src)
{
    volatile uint32_t *d = (volatile uint32_t *)dst;
    const volatile uint32_t *s = (const volatile uint32_t *)src;
    uint32_t i;

    for (i = 0U; i < (uint32_t)(sizeof(*dst) / sizeof(uint32_t)); i++)
    {
        d[i] = s[i];
    }
}

#if !defined(MEM_CFG_FORCED)
static uint32_t Mem_Cfg_Read(void)
{
    uint32_t pdir;
    volatile uint32_t dly;

    IOMUXC_SetPinMux(IOMUXC_PAD_SAI1_TXC__GPIO1_IO_BIT12, 1U);
    IOMUXC_SetPinMux(IOMUXC_PAD_SAI1_RXD0__GPIO1_IO_BIT14, 1U);
    IOMUXC_SetPinMux(IOMUXC_PAD_PDM_CLK__GPIO1_IO_BIT8, 1U);
    IOMUXC_SetPinMux(IOMUXC_PAD_PDM_BIT_STREAM0__GPIO1_IO_BIT9, 1U);

    IOMUXC_SetPinConfig(IOMUXC_PAD_SAI1_TXC__GPIO1_IO_BIT12, 0U);
    IOMUXC_SetPinConfig(IOMUXC_PAD_SAI1_RXD0__GPIO1_IO_BIT14, 0U);
    IOMUXC_SetPinConfig(IOMUXC_PAD_PDM_CLK__GPIO1_IO_BIT8, 0U);
    IOMUXC_SetPinConfig(IOMUXC_PAD_PDM_BIT_STREAM0__GPIO1_IO_BIT9, 0U);

    GPIO1_PDDR &= ~MEM_CFG_MASK;

    GPIO1_PIDR &= ~MEM_CFG_MASK;

    for (dly = 0U; dly < 1000U; dly++)
    {
        ;
    }

    MEM_CFG_TRACE("reading GPIO1 PDIR\n");
    pdir = GPIO1_PDIR;

    return (((pdir >> MEM_CFG0_BIT) & 1U) << 3) |
           (((pdir >> MEM_CFG1_BIT) & 1U) << 2) |
           (((pdir >> MEM_CFG2_BIT) & 1U) << 1) |
           ((pdir >> MEM_CFG3_BIT) & 1U);
}
#endif /* !MEM_CFG_FORCED */

void BOARD_SelectDdrTiming(void)
{
    const struct mem_variant *v;

#if defined(MEM_CFG_FORCED)
    v = MEM_CFG_FORCED;
    MEM_CFG_TRACE("MEM_CFG_ONLY build: MEM_CONFIG GPIO not read, forcing %s\n",
                  v->name);
#else
    {
        uint32_t code = Mem_Cfg_Read();

        v = s_memCfgMap[code & 0xFU];
        MEM_CFG_TRACE("MEM_CONFIG=%x -> %s\n", (unsigned int)code, v->name);
    }
#endif

    if (Mem_Cfg_Usable(v) == 0)
    {
        MEM_CFG_TRACE("%s unusable (%s), falling back to %s\n",
                      v->name,
                      (v->timing == NULL) ? "not linked" : "no timing data",
                      MEM_CFG_FALLBACK->name);
        v = MEM_CFG_FALLBACK;

        if (Mem_Cfg_Usable(v) == 0)
        {
            MEM_CFG_TRACE("FATAL: fallback %s is unusable too\n", v->name);
            return;
        }
    }

    Mem_Cfg_CopyTiming(&dram_timing, v->timing);
    MEM_CFG_TRACE("using %s\n", v->name);
}
