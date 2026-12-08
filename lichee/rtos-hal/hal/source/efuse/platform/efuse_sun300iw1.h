/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __EFUSE_SUN300IW1_H
#define __EFUSE_SUN300IW1_H

/*
Important Note:
0x80FFFF00 from bsp/configs/linux-5.4-ansc/sun300iw1p1.dtsi:
efuse_ram_reserved: efuse_ram@80ffff00 {
    reg = <0x0 0x80FFFF00 0x0 0x100>;
    no-map;
};
Because this address is theoretically fixed.
In order to save code resources, We do not dynamically obtain.
If sun300iw1p1.dtsi has been modified, please modify it manually.
*/
#define EFUSE_DRAM (0x80FFFF00)
#define EFUSE_BIT_NUM (2048)
#define CHIPID_OFFSET 0
#define CHIPID_BIT_LEN 128

#define PMC_ENABLE_OFFSET 637
#define PMC_ENABLE_BIT_LEN 2
#define PMC_ENABLE_BIT_PWR_AON 0

#endif
