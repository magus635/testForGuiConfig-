[!INCLUDE "WdgM_Common.m"!][!//
[!SELECT "as:modconf('WdgM')[1]"!][!//

/* PRQA S 0883 EOF */ /* MD_WdgM_0883 */

[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!VAR "_coreSePaths" = "'|'"!][!//
[!LOOP "WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0)"!][!//
[!VAR "_coreSePaths" = "concat($_coreSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
/**********************************************************************************************************************
 *  Memory sections for core [!"$_coreId"!]
 *********************************************************************************************************************/
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
[!VAR "_seId" = "num:i(WdgMSupervisedEntityId)"!][!//
[!VAR "_seApp" = "'Invalid_Application'"!][!//
[!IF "node:exists(WdgMAppTaskRef) and (string-length(string(WdgMAppTaskRef)) > 0)"!][!//
[!VAR "_seApp" = "node:name(node:ref(WdgMAppTaskRef))"!][!//
[!ENDIF!][!//
/* Memory section(s) for supervised entity '[!"node:name(.)"!]' */
#ifdef WDGM_SE[!"$_seId"!]_START_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE
# undef WDGM_SE[!"$_seId"!]_START_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE /* PRQA S 0841 */ /* MD_MSR_Undef */
# define [!CALL "WdgM_MemMapPrefix", "hasCoreRef"="$wdgmHasOsAppCoreRef", "appName"="$_seApp", "isStart"="true()"!]_VAR_NOINIT_UNSPECIFIED
#endif /* ifdef WDGM_SE[!"$_seId"!]_START_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE */

#ifdef WDGM_SE[!"$_seId"!]_STOP_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE
# undef WDGM_SE[!"$_seId"!]_STOP_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE /* PRQA S 0841 */ /* MD_MSR_Undef */
# define [!CALL "WdgM_MemMapPrefix", "hasCoreRef"="$wdgmHasOsAppCoreRef", "appName"="$_seApp", "isStart"="false()"!]_VAR_NOINIT_UNSPECIFIED
#endif /* ifdef WDGM_SE[!"$_seId"!]_STOP_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE */

[!IF "contains($wdgmAliveSeSeen, concat('|', $_seId, '|'))"!][!//
/* Supervised entity '[!"node:name(.)"!]' has an alive counter */
#ifdef WDGM_SE[!"$_seId"!]_START_SEC_VAR_NOINIT_32BIT_CORE[!"$_coreId"!]_PRIVATE
# undef WDGM_SE[!"$_seId"!]_START_SEC_VAR_NOINIT_32BIT_CORE[!"$_coreId"!]_PRIVATE /* PRQA S 0841 */ /* MD_MSR_Undef */
# define [!CALL "WdgM_MemMapPrefix", "hasCoreRef"="$wdgmHasOsAppCoreRef", "appName"="$_seApp", "isStart"="true()"!]_VAR_NOINIT_32BIT
#endif /* ifdef WDGM_SE[!"$_seId"!]_START_SEC_VAR_NOINIT_32BIT_CORE[!"$_coreId"!]_PRIVATE */

#ifdef WDGM_SE[!"$_seId"!]_STOP_SEC_VAR_NOINIT_32BIT_CORE[!"$_coreId"!]_PRIVATE
# undef WDGM_SE[!"$_seId"!]_STOP_SEC_VAR_NOINIT_32BIT_CORE[!"$_coreId"!]_PRIVATE /* PRQA S 0841 */ /* MD_MSR_Undef */
# define [!CALL "WdgM_MemMapPrefix", "hasCoreRef"="$wdgmHasOsAppCoreRef", "appName"="$_seApp", "isStart"="false()"!]_VAR_NOINIT_32BIT
#endif /* ifdef WDGM_SE[!"$_seId"!]_STOP_SEC_VAR_NOINIT_32BIT_CORE[!"$_coreId"!]_PRIVATE */

[!ENDIF!][!//

[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_globApp" = "'Invalid_Application'"!][!//
[!IF "node:exists(WdgMMode/WdgMGlobalMemoryAppTaskRef) and (string-length(string(WdgMMode/WdgMGlobalMemoryAppTaskRef)) > 0)"!][!//
[!VAR "_globApp" = "node:name(node:ref(WdgMMode/WdgMGlobalMemoryAppTaskRef))"!][!//
[!ENDIF!][!//
/**********************************************************************************************************************
 *  Memory section(s) for core specific global data - core [!"$_coreId"!]
 *********************************************************************************************************************/
/*
 * Read by all modules (tasks), written by WdgM_MainFunction() and WdgM_Init() only
 */
#ifdef WDGM_GLOBAL_START_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE
# undef WDGM_GLOBAL_START_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE /* PRQA S 0841 */ /* MD_MSR_Undef */
# define [!CALL "WdgM_MemMapPrefix", "hasCoreRef"="$wdgmHasOsAppCoreRef", "appName"="$_globApp", "isStart"="true()"!]_VAR_NOINIT_UNSPECIFIED
#endif /* ifdef WDGM_GLOBAL_START_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE */

#ifdef WDGM_GLOBAL_STOP_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE
# undef WDGM_GLOBAL_STOP_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE /* PRQA S 0841 */ /* MD_MSR_Undef */
# define [!CALL "WdgM_MemMapPrefix", "hasCoreRef"="$wdgmHasOsAppCoreRef", "appName"="$_globApp", "isStart"="false()"!]_VAR_NOINIT_UNSPECIFIED
#endif /* ifdef WDGM_GLOBAL_STOP_SEC_VAR_NOINIT_UNSPECIFIED_CORE[!"$_coreId"!]_PRIVATE */

[!IF "$wdgmIsMulticore"!][!//
#ifdef WDGM_GLOBAL_START_SEC_VAR_32BIT_CORE[!"$_coreId"!]_PRIVATE
# undef WDGM_GLOBAL_START_SEC_VAR_32BIT_CORE[!"$_coreId"!]_PRIVATE /* PRQA S 0841 */ /* MD_MSR_Undef */
# define [!CALL "WdgM_MemMapPrefix", "hasCoreRef"="$wdgmHasOsAppCoreRef", "appName"="$_globApp", "isStart"="true()"!]_VAR_32BIT
#endif /* ifdef WDGM_GLOBAL_START_SEC_VAR_32BIT_CORE[!"$_coreId"!]_PRIVATE */

#ifdef WDGM_GLOBAL_STOP_SEC_VAR_32BIT_CORE[!"$_coreId"!]_PRIVATE
# undef WDGM_GLOBAL_STOP_SEC_VAR_32BIT_CORE[!"$_coreId"!]_PRIVATE /* PRQA S 0841 */ /* MD_MSR_Undef */
# define [!CALL "WdgM_MemMapPrefix", "hasCoreRef"="$wdgmHasOsAppCoreRef", "appName"="$_globApp", "isStart"="false()"!]_VAR_32BIT
#endif /* ifdef WDGM_GLOBAL_STOP_SEC_VAR_32BIT_CORE[!"$_coreId"!]_PRIVATE */

[!ENDIF!][!//


[!ENDLOOP!][!//
[!IF "$wdgmIsMulticore"!][!ELSE!][!//
/**********************************************************************************************************************
 *  Global memory sections for single core usage
 *********************************************************************************************************************/
#ifdef WDGM_GLOBAL_START_SEC_VAR_32BIT
# undef WDGM_GLOBAL_START_SEC_VAR_32BIT /* PRQA S 0841 */ /* MD_MSR_Undef */
# define WDGM_START_SEC_VAR_32BIT
#endif /* ifdef WDGM_GLOBAL_START_SEC_VAR_32BIT */

#ifdef WDGM_GLOBAL_STOP_SEC_VAR_32BIT
# undef WDGM_GLOBAL_STOP_SEC_VAR_32BIT /* PRQA S 0841 */ /* MD_MSR_Undef */
# define WDGM_STOP_SEC_VAR_32BIT
#endif /* ifdef WDGM_GLOBAL_STOP_SEC_VAR_32BIT */

[!ENDIF!][!//
/**********************************************************************************************************************
 *  Memory section for WdgM global shared data
 *********************************************************************************************************************/
/*
 * Read and write by all modules (tasks)
 * WdgM read:  WdgM_CheckpointReached() and WdgM_MainFunction()
 * WdgM write: WdgM_CheckpointReached() and WdgM_Init()
 * Variables which are accessed by multiple cores must not be cached.
 */
#ifdef WDGM_GLOBAL_SHARED_START_SEC_VAR_NOINIT_UNSPECIFIED
# undef WDGM_GLOBAL_SHARED_START_SEC_VAR_NOINIT_UNSPECIFIED /* PRQA S 0841 */ /* MD_MSR_Undef */
[!IF "$wdgmHasOsAppCoreRef"!][!//
# define OS_START_SEC_GLOBALSHARED_VAR_NOCACHE_NOINIT_UNSPECIFIED
[!ELSE!][!//
# define GlobalShared_START_SEC_VAR_NOINIT_UNSPECIFIED
[!ENDIF!][!//
#endif /* ifdef WDGM_GLOBAL_SHARED_START_SEC_VAR_NOINIT_UNSPECIFIED */
#ifdef WDGM_GLOBAL_SHARED_STOP_SEC_VAR_NOINIT_UNSPECIFIED
# undef WDGM_GLOBAL_SHARED_STOP_SEC_VAR_NOINIT_UNSPECIFIED /* PRQA S 0841 */ /* MD_MSR_Undef */
[!IF "$wdgmHasOsAppCoreRef"!][!//
# define OS_STOP_SEC_GLOBALSHARED_VAR_NOCACHE_NOINIT_UNSPECIFIED
[!ELSE!][!//
# define GlobalShared_STOP_SEC_VAR_NOINIT_UNSPECIFIED
[!ENDIF!][!//
#endif /* ifdef WDGM_GLOBAL_SHARED_STOP_SEC_VAR_NOINIT_UNSPECIFIED */

/**********************************************************************************************************************
 *  END OF FILE: WdgM_OsMemMap.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
