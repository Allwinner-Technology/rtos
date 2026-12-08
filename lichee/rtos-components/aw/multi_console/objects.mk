# SPDX-License-Identifier: MIT
#
# Copyright (C) 2020-2026 Allwinner Technology Co., Ltd.

include $(DBUILD_ROOT).dbuild/package.mk

obj-$(CONFIG_MUILTI_CONSOLE) += console.o
obj-$(CONFIG_MUILTI_CONSOLE) += porting.o
obj-$(CONFIG_MUILTI_CONSOLE) += uart_console.o
obj-$(CONFIG_MUILTI_CONSOLE) += doexit.o

$(eval $(call BuildPackage,multi_console))
