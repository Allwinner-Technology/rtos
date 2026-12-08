/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

  .globl _standby_bin_start
  .globl _standby_bin_end

  .align 2
_standby_bin_start:
  .incbin "components/common/aw/pm/plat_sun300iw1p1/firmware/standby.bin"
  .align 2
_standby_bin_end:
  .align 2

