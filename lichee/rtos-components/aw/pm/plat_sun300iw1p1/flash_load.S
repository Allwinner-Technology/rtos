/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

.section .flash_bin, "ax"
_flash_bin_start:
#ifdef CONFIG_PM_LOAD_STORAGE_TYPE_SPINOR
	.incbin "components/common/aw/pm/plat_sun300iw1p1/drivers/flash/flash_spinor.bin"
#endif
#ifdef CONFIG_PM_LOAD_STORAGE_TYPE_MMC
	.incbin "components/common/aw/pm/plat_sun300iw1p1/drivers/flash/flash_mmc.bin"
#endif
#ifdef CONFIG_PM_LOAD_STORAGE_TYPE_SPINAND
	.incbin "components/common/aw/pm/plat_sun300iw1p1/drivers/flash/flash_spinand.bin"
#endif
_flash_bin_end:
