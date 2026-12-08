#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
解析 V821 SRAM C 占用预算 —— 只分析 SRAM(0x02000000, 135KB),与 DRAM 无关的统计已移除。

原理与 platops.c 的 debug_memory_backup_info() 完全一致(代码里 sram_backup_size 的累加):
  sram_backup_size = ① firmware_size      = _standby_stack_top - _sram_standby_head_start   [standby.map]
                   + ② flash_driver_size  = flash_driver_end - flash_driver_start            [rt_system.map]
                   + ③ efuse_size                                                              [运行时,Linux rpmsg 下发]
                   + ④ data_size          = __data_end__ - __data_start__                     [rt_system.map]
                   + ⑤ bss_size           = __bss_end__ - __bss_start__                       [rt_system.map]
                   + ⑥ data_saved_size    = __stby_saved_data_end__ - __stby_saved_data_start__[rt_system.map]
                   + ⑦ bss_saved_size     = __stby_saved_bss_end__ - __stby_saved_bss_start__  [rt_system.map]
                   + ⑧ heap_backup_size   = heap_info->backup_size                            [运行时,只备份已用块+空闲块头]

用法:
  python3 sram_usage.py <standby.map> [rt_system.map]
    - 只给 standby.map : 只输出固件静态 + 备份池容量
    - 两个都给         : 输出完整 sram_backup_size 分解(和串口打印逐项对应)
    - rt_system.map 只是用来抠备份段大小(这些段拷进 SRAM 池),不统计它自己的 DRAM 区域。

SRAM C 布局(standby.lds):
  [0x02000000 ~ sram_stack_top)           standby 固件(param+text+rodata+data+bss+1KB栈)
  [sram_stack_top ~ _dram_backup_end)     DRAM 备份池,standby 时存上面 ②~⑧
  _dram_backup_end = 0x02021c00 = SRAM C 顶端
"""
import re
import os
import sys

# standby.map 符号: 固件静态 + 备份池边界
SB_SYMBOLS = ("_sram_standby_head_start", "_standby_stack_top",
              "_dram_backup_start", "_dram_backup_end")

# rt_system.map 符号: 备份到 SRAM 的 DRAM 固定段 (拷贝顺序同 suspend_dram)
BACKUP_SEGMENTS = (
    # (名称, 与 C 代码打印一致, 起始符号, 结束符号)
    ("flash_driver", "__flash_driver_start__",     "__flash_driver_end__"),
    ("data",         "__data_start__",              "__data_end__"),
    ("bss",          "__bss_start__",               "__bss_end__"),
    ("data_saved",   "__stby_saved_data_start__",   "__stby_saved_data_end__"),
    ("bss_saved",    "__stby_saved_bss_start__",    "__stby_saved_bss_end__"),
)

def parse_map(mapfile, symbols):
    """解析单个 map 的 MEMORY 区域 + 需要的符号地址。
    返回 dict: mem_name / origin / length / 每个 symbol 的地址(None=没找到)"""
    res = {"mem_name": None, "origin": None, "length": None}
    for s in symbols:
        res[s] = None
    with open(mapfile, "r", errors="replace") as f:
        for line in f:
            # 内存配置行: RAM 0x0000000080860000 0x0000000000440000 xrw
            #             SRAM 0x0000000002000000 0x0000000000021c00 (无属性后缀)
            m = re.match(r"^(\S+)\s+0x([0-9a-fA-F]+)\s+0x([0-9a-fA-F]+)\s*[xrw]*$", line.strip())
            if m and res["origin"] is None:
                res["mem_name"] = m.group(1)
                res["origin"] = int(m.group(2), 16)
                res["length"] = int(m.group(3), 16)
            for s in symbols:
                if res[s] is not None:
                    continue
                m = re.search(r"0x([0-9a-fA-F]+)\s+" + re.escape(s) + r"\b", line)
                if m:
                    res[s] = int(m.group(1), 16)
    return res

def main():
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(1)

    standby_map = sys.argv[1]
    rt_map = sys.argv[2] if len(sys.argv) > 2 else None

    if not os.path.exists(standby_map):
        sys.exit("找不到 standby.map: %s\n请先编译 pm_standby" % standby_map)
    if rt_map and not os.path.exists(rt_map):
        sys.exit("找不到 rt_system.map: %s\n请先编译 mrtos" % rt_map)

    sb = parse_map(standby_map, SB_SYMBOLS)
    if None in (sb["origin"], sb["length"]) or sb["_sram_standby_head_start"] is None:
        sys.exit("解析 standby.map 失败: 缺少区域或 _sram_standby_head_start")

    origin, length = sb["origin"], sb["length"]
    head_start = sb["_sram_standby_head_start"]
    stack_top = sb["_standby_stack_top"]
    pool_start = sb["_dram_backup_start"]
    pool_end = sb["_dram_backup_end"]

    if stack_top is None:
        stack_top = pool_start  # 有 pool 就有 stack_top;兜底
    if pool_start is None or pool_end is None:
        sys.exit("解析 standby.map 失败: 缺少备份池符号 _dram_backup_start/_dram_backup_end")

    firmware_size = stack_top - head_start
    pool = pool_end - pool_start

    print("=" * 74)
    print("## SRAM C 占用预算 (对应 platops.c debug_memory_backup_info) ##")
    print("SRAM C 总量   : 0x%08x ~ 0x%08x   %d B = %.1f KB" %
          (origin, origin + length, length, length / 1024))

    # ① firmware_size
    print("")
    print("  1) firmware_size     = sram_stack_top - sram_head_start")
    print("       0x%08x ~ 0x%08x   %6d B (0x%x)   standby 固件静态(param+text+rodata+data+bss+1KB栈)" %
          (head_start, stack_top, firmware_size, firmware_size))

    if not rt_map:
        print("")
        print("  (未给 rt_system.map,无法分解备份段。传两个 map 得到完整 sram_backup_size。)")
        print("  备份池容量 : 0x%08x ~ 0x%08x   %d B = %.1f KB" %
              (pool_start, pool_end, pool, pool / 1024))
        print("=" * 74)
        return

    rt = parse_map(rt_map, [s for t in BACKUP_SEGMENTS for s in t[1:]])

    # ②④⑤⑥⑦ 备份固定段
    fixed = 0
    print("")
    print("  备份段(DRAM 源 -> SRAM 池,拷贝顺序同 suspend_dram):")
    for name, s, e in BACKUP_SEGMENTS:
        if rt[s] is None or rt[e] is None:
            print("      %-11s [缺符号 %s/%s,未计入]" % (name, s, e))
            continue
        size = rt[e] - rt[s]
        fixed += size
        print("      %-11s 0x%08x ~ 0x%08x   %6d B (0x%x)   2+4+5+6+7 累加" %
              (name, rt[s], rt[e], size, size))
    print("      备份段静态合计(fixed)        %6d B (0x%x)" % (fixed, fixed))

    # ③ efuse / ⑧ heap —— 运行时,map 里没有
    print("")
    print("  3) efuse_memory_size  [运行时] Linux rpmsg 下发 (kernel_chan_flash_info_msg param[2]/[3]),map 里没有")
    print("  8) heap_backup_size   [运行时] heap_backup() 只备份已用块+空闲块头,map 里算不出")

    # 汇总
    static_total = firmware_size + fixed  # sram_backup_size 的编译期确定部分 (1+2+4+5+6+7)
    remain = pool - fixed                  # 留给 efuse + heap_backup 的余量
    print("")
    print("  ---- 汇总 ----")
    print("  sram_backup_size 编译期确定 (1+2+4+5+6+7) : %6d B (0x%x) = %.1f KB (%.1f%%)" %
          (static_total, static_total, static_total / 1024, static_total * 100.0 / length))
    print("  sram_backup_size 含运行时 (1+2+4+5+6+7 + efuse + heap_backup)")
    print("                      = %d B + efuse_size + heap_backup_size" % static_total)
    print("")
    print("  备份池容量   : 0x%08x ~ 0x%08x   %6d B = %.1f KB" %
          (pool_start, pool_end, pool, pool / 1024))
    print("  留给 efuse+堆 : 池容量 - 备份段静态合计 = %d B = %.1f KB" % (remain, remain / 1024))
    print("  硬约束       : standby 时 efuse_size + heap_backup_size <= %d B,否则 heap_backup() 报 SRAM_OVERFLOW" % remain)
    print("=" * 74)

if __name__ == "__main__":
    main()
