[!/* Render the file list before writing. Keep user-owned type declarations on regeneration. */!][!//
[!IF "$ContractOnly = 0"!][!//
include/Rte.h include/Rte.h
include/Rte_Cfg.h include/Rte_Cfg.h
include/Rte_Main.h include/Rte_Main.h
include/Rte_Cbk.h include/Rte_Cbk.h
[!LOOP "bsw_modules/*[integration_order=0]"!][!//
include/SchM.h include/SchM_[!"api_name"!].h [!"node:path(.)"!]
include/SchM_Type.h include/SchM_[!"api_name"!]_Type.h [!"node:path(.)"!]
[!ENDLOOP!][!//
[!ENDIF!][!//
include/Rte_UserTypes.h include/Rte_UserTypes.h preserve
[!IF "$GenerateType = 1"!][!//
include/Rte_Type.h include/Rte_Type.h
[!ENDIF!][!//
[!IF "$IncludePhase23 = 1 or $ContractOnly = 1"!][!//
include/Rte_Hook.h include/Rte_Hook.h
include/Rte_Compiler_Cfg.h include/Rte_Compiler_Cfg.h
include/Rte_DataHandleType.h include/Rte_DataHandleType.h
[!IF "$ContractOnly=0"!][!//
src/Rte.c src/Rte.c
[!LOOP "os_applications/*"!][!//
[!VAR "partition" = "."!][!//
[!IF "count(../../task_schedules/*[os_application=$partition]) + count(../../swc_components/*[os_application=$partition]) > 0"!][!//
src/Rte_OsApplication.c src/Rte_[!"$partition"!].c [!"node:path(.)"!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!LOOP "swc_components/*"!][!//
include/Components/Swc.h include/Components/Rte_[!"swc_type_name"!].h [!"node:path(.)"!]
include/Components/Swc_Type.h include/Components/Rte_[!"swc_type_name"!]_Type.h [!"node:path(.)"!]
[!IF "generate_memmap_file='true'"!][!//
include/Components/Swc_MemMap.h include/Components/[!"swc_type_name"!]_MemMap.h [!"node:path(.)"!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
