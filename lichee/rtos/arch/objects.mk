# SPDX-License-Identifier: MIT
#
# Copyright (C) 2020-2026 Allwinner Technology Co., Ltd.

ifeq ($(CONFIG_ARCH_ARM), y)
include $(BASE)/arch/arm/armv7a/arch.mk
include $(BASE)/arch/arm/armv8a/arch.mk
endif

ifeq ($(CONFIG_ARCH_RISCV), y)
include $(BASE)/arch/risc-v/arch.mk
endif
