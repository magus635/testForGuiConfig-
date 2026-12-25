[!INCLUDE "WdgM_Common.m"!][!//
[!SELECT "as:modconf('WdgM')[1]"!][!//
#if !defined (WDGM_CFG_FEATURES_H)
# define WDGM_CFG_FEATURES_H

/**********************************************************************************************************************
 *  AUTOSAR feature defines
 *********************************************************************************************************************/
# define WDGM_VERSION_INFO_API                [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMVersionInfoApi = 'true')"!]
# define WDGM_DEV_ERROR_DETECT                [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMDevErrorDetect = 'true')"!]
# define WDGM_DEFENSIVE_BEHAVIOR              [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMDefensiveBehavior = 'true')"!]
# define WDGM_IMMEDIATE_RESET                 [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMImmediateReset = 'true')"!]
# define WDGM_OFF_MODE_ENABLED                [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMOffModeEnabled = 'true')"!]

/**********************************************************************************************************************
 *  WDGM-specific feature defines (user-defined)
 *********************************************************************************************************************/
# define WDGM_USE_OS_SUSPEND_INTERRUPT        [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMUseOsSuspendInterrupt = 'true')"!]
# define WDGM_TIMEBASE_SOURCE         [!"$wdgmTimebaseSource"!]
# define WDGM_SECOND_RESET_PATH               [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMSecondResetPath = 'true')"!]
# define WDGM_TICK_OVERRUN_CORRECTION         [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMTickOverrunCorrection = 'true')"!]
# define WDGM_ENTITY_DEACTIVATION_ENABLED     [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMEntityDeactivationEnabled = 'true')"!]
# define WDGM_STATUS_REPORTING_MECHANISM [!"$wdgmStatusMechanism"!]
# define WDGM_USE_RTE                         [!CALL "WdgM_BoolStd", "val"="$wdgmUseRte"!]
# define WDGM_DEM_SUPERVISION_REPORT          [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMDemSupervisionReport = 'true')"!]
# define WDGM_FIRSTCYCLE_ALIVECOUNTER_RESET   [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMFirstCycleAliveCounterReset = 'true')"!]
# define WDGM_AUTOSAR_DEBUGGING               [!CALL "WdgM_BoolStd", "val"="(WdgMGeneral/WdgMAutosarDebugging = 'true')"!]
# define WDGM_DEM_REPORT                      [!CALL "WdgM_BoolStd", "val"="$wdgmDemReport"!]
# define WDGM_NOTIFY_DETECTED_VIOLATIONS      [!CALL "WdgM_BoolStd", "val"="$wdgmNotifyDetectedViolations"!]

/**********************************************************************************************************************
 *  WDGM-specific feature defines (automatically computed)
 *********************************************************************************************************************/
# define WDGM_GLOBAL_TRANSITIONS              [!CALL "WdgM_BoolStd", "val"="$wdgmHasGlobalTransFeature"!]
# define WDGM_MULTIPLE_TRIGGER_MODES          [!CALL "WdgM_BoolStd", "val"="$wdgmMultiTriggerModes"!]

/**********************************************************************************************************************
 *  WDGM-specific feature defines for multi-core systems
 *  (all automatically computed except for OS core identification usage)
 *********************************************************************************************************************/
[!IF "$wdgmIsMulticore"!][!//
[!VAR "_coresUsed" = "'|'"!][!//
[!LOOP "WdgMConfigSet/*"!][!//
[!VAR "_coresUsed" = "concat($_coresUsed, num:i(WdgMMode/WdgMModeCoreAssignment), '|')"!][!//
[!ENDLOOP!][!//
# define WDGM_MULTICORE_USAGE                 STD_ON
# define WDGM_USE_OS_CORE_IDENTIFICATION      [!CALL "WdgM_BoolStd", "val"="$wdgmUseOsCoreId"!]
# define WDGM_CORE0_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|0|')"!]
# define WDGM_CORE1_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|1|')"!]
# define WDGM_CORE2_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|2|')"!]
# define WDGM_CORE3_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|3|')"!]
# define WDGM_CORE4_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|4|')"!]
# define WDGM_CORE5_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|5|')"!]
# define WDGM_CORE6_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|6|')"!]
# define WDGM_CORE7_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|7|')"!]
# define WDGM_CORE8_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|8|')"!]
# define WDGM_CORE9_USED                      [!CALL "WdgM_BoolStd", "val"="contains($_coresUsed, '|9|')"!]
[!ELSE!][!//
# define WDGM_MULTICORE_USAGE                 STD_OFF
[!ENDIF!][!//

/**********************************************************************************************************************
 *  INCLUDES for Dem
 *********************************************************************************************************************/
[!IF "$wdgmConfigSetCount > 0"!][!//
[!IF "$wdgmDemReport"!][!//
# include "Dem.h"
[!SELECT "WdgMConfigSet/*[1]"!][!//
[!IF "node:exists(WdgMDemEventParameterRefs/WDGM_E_MONITORING) and (string-length(string(WdgMDemEventParameterRefs/WDGM_E_MONITORING)) > 0)"!][!//
# define WDGM_E_MONITORING       DemConf_DemEventParameter_[!"node:name(node:ref(WdgMDemEventParameterRefs/WDGM_E_MONITORING))"!]
[!ENDIF!][!//
[!IF "node:exists(WdgMDemEventParameterRefs/WDGM_E_IMPROPER_CALLER) and (string-length(string(WdgMDemEventParameterRefs/WDGM_E_IMPROPER_CALLER)) > 0)"!][!//
# define WDGM_E_IMPROPER_CALLER  DemConf_DemEventParameter_[!"node:name(node:ref(WdgMDemEventParameterRefs/WDGM_E_IMPROPER_CALLER))"!]
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ELSE!][!//
/* Intentionally left empty. Preprocessor switch WDGM_DEM_REPORT is STD_OFF */
[!ENDIF!][!//
[!ENDIF!][!//


#endif /* WDGM_CFG_FEATURES_H */

/**********************************************************************************************************************
 *  END OF FILE: WdgM_Cfg_Features.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
