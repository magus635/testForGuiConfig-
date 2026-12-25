# BSW 模板进度

> **集成测试列说明**（2026-12-15/16 执行）：`Compiled` = 该模块生成代码复制进集成工程（`StartApplication_Target\Appl\GenData`）后，`m.bat elf -j4` 编译并链接通过；`N/A` = 集成工程中不存在该模块生成文件的对应文件，复制无法落位、未参与编译；`—` = 尚未做集成测试。每个模块的编译日志为 `integration_test\<模块>.log`，结论与未复制文件清单见 `integration_test\<模块>.result.txt`。

| 模块 | 模板进度 | 集成测试 |
| --- | --- | --- |
| BswM | 已完成 | Compiled |
| CanIf | 已完成 | Compiled |
| CanNm | 已完成 | N/A |
| CanSM | 已完成 | Compiled |
| CanTp | 已完成 | Compiled |
| CanTrcv (CanTrcv_Tle9255) | 已完成 | Compiled |
| Cdd | 已完成 | — |
| Com | 已完成 | Compiled |
| ComM | 已完成 | Compiled |
| Crc | 已完成 | Compiled |
| Dcm | 已完成 | Compiled |
| Dem | 已完成 | — |
| Det | 已完成 | Compiled |
| Dlt | 已完成 | — |
| EcuC | 已完成 | N/A |
| EcuM | 已完成 | Compiled |
| EthIf | 已完成 | — |
| EthSM | 已完成 | — |
| Fee | 已完成 | — |
| Fim | 已完成 | — |
| IoHwAb | 已完成 | — |
| IpBase | 已完成 | — |
| LinIf | 已完成 | — |
| LinSM | 已完成 | — |
| LinTp | 已完成 | — |
| MemIf | 已完成 | — |
| MemMap | 已完成 | Compiled |
| Nm | 已完成 | N/A |
| NvM | 已完成 | — |
| Os | 已完成 | Compiled |
| PduR | 已完成 | Compiled |
| Rte | 已完成 | Compiled |
| Sbc (Sbc_Tlf35584) | 已完成 | — |
| SoAd | 已完成 | — |
| TcpIp | 已完成 | — |
| UdpNm | 已完成 | — |
| vBaseEnv | 已完成（无生成物） | N/A |
| vBRS | 已完成 | Compiled |
| vLinkGen | 已完成 | Compiled |
| vSet | 已完成（无生成物） | N/A |
| VTTMemMap | 未完成 | N/A |
| VX1000 | 已完成 | — |
| WdgIf | 已完成 | — |
| Wdg_30_Sbc | 已完成 | — |
| Xcp | 已完成 | — |
---

## 附：MemMap 模板文件使用情况（集成工程未使用部分）

集成测试前用 `copy_source.py --dry-run` 将 gen/MemMap 的每个生成文件按"相对路径 → 根目录同名 → 全树唯一同名"在集成工程 GenData 中定位。MemMap 当前共生成 47 个文件，其中 42 个在集成工程找到对应文件并参与编译，以下 5 个**未使用**（集成工程无对应文件，未复制、未编译）：

| 生成文件 | 未使用原因 |
| --- | --- |
| `include/CanNm_MemMap.h` | 集成工程未集成 CanNm 模块（GenData 中无任何 `CanNm_*` 生成文件） |
| `include/Nm_MemMap.h` | 集成工程未集成 Nm 模块（GenData 中无任何 `Nm_*` 生成文件） |
| `include/Lin_MemMap.h` | 集成工程虽包含 Lin 配置（`include/Lin_Cfg.h`、`include/Lin_PBcfg.h`、`src/Lin_PBcfg.c`），但未使用 Lin 的 MemMap 头 |
| `include/VX1000_MemMap.h` | 集成工程仅有 `VX1000_cfg.h`（平台配置），无 VX1000 的 MemMap 头 |
| `src/MemMap_Cfg.c` | 集成工程的 MemMap 以纯头文件方式使用（GenData 中无 `MemMap_Cfg.c` 源文件，也不参与编译） |

说明：

1. `未使用` 仅指当前集成工程（`StartApplication_Target`）不消费这些文件；它们仍是 MemMap 模板按配置正常生成的合法产物。若集成工程后续集成 CanNm、Nm、VX1000，或改用 `MemMap_Cfg.c` 源文件方式，这些文件可直接复制到位使用。
2. 其它模块也有少量生成文件在集成工程无对应文件（BswM 6 个、Nm 3 个、CanNm 4 个、EcuC 2 个、VTTMemMap 2 个），这些文件未复制、未参与编译，明细见各模块 `.result.txt` 的 copy notes 段。
3. 集成测试运行时的 `MemMap.result.txt` 记录为 13 个无对应文件（当时 gen/MemMap 还包含 `Os_MemMap.h`、`vBRS_MemMap.h`、`vSet_MemMap.h` 等 8 个输出，其后已不再生成）；本文以当前 gen 输出为准。
