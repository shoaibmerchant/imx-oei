## SPDX-License-Identifier: BSD-3-Clause
##
## Copyright 2026 Mecha Systems
##

# Density to fall back on when the GPIO mapped on the board has no timing data
MEM_CFG_FALLBACK ?= 4gb

# Force build for a single density, ignoring the GPIO mapped on the board.
MEM_CFG_ONLY ?=

MEM_CFG_SIZES := 2GB 4GB 8GB 16GB

OBJS += $(OUT)/mem_cfg.o

ifeq ($(MEM_CFG_ONLY),)

OBJS += $(OUT)/var_2gb.o $(OUT)/var_4gb.o $(OUT)/var_8gb.o $(OUT)/var_16gb.o

else

MEM_CFG_ONLY_UC := $(shell echo $(MEM_CFG_ONLY) | tr '[:lower:]' '[:upper:]')
ifeq ($(filter $(MEM_CFG_ONLY_UC),$(MEM_CFG_SIZES)),)
$(error MEM_CFG_ONLY=$(MEM_CFG_ONLY) is not one of: 2gb 4gb 8gb 16gb)
endif
OBJS += $(OUT)/var_$(MEM_CFG_ONLY).o

FLAGS += -DMEM_CFG_ONLY_$(MEM_CFG_ONLY_UC)
$(OUT)/var_$(MEM_CFG_ONLY).o: CFLAGS += -DDDR_VARIANT_STANDALONE

endif

MEM_CFG_FALLBACK_UC := $(shell echo $(MEM_CFG_FALLBACK) | tr '[:lower:]' '[:upper:]')
ifeq ($(filter $(MEM_CFG_FALLBACK_UC),$(MEM_CFG_SIZES)),)
$(error MEM_CFG_FALLBACK=$(MEM_CFG_FALLBACK) is not one of: 2gb 4gb 8gb 16gb)
endif
FLAGS += -DMEM_CFG_FALLBACK_$(MEM_CFG_FALLBACK_UC)

$(info DDR: fallback=$(MEM_CFG_FALLBACK)$(if $(MEM_CFG_ONLY), only=$(MEM_CFG_ONLY)))

INCLUDE += -I$(ROOT_DIR)/boards/$(SOM)/ddr

VPATH += boards/$(SOM)/ddr
