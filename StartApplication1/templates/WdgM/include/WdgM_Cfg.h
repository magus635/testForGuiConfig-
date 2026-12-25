[!INCLUDE "WdgM_Common.m"!][!//
[!SELECT "as:modconf('WdgM')[1]"!][!//
#if !defined (WDGM_CFG_H)
# define WDGM_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "WdgM_Types.h"


/**********************************************************************************************************************
 *  VERSION INFORMATION
 *********************************************************************************************************************/
# define [!"$wdgmGenModName"!]_CFG_MAJOR_VERSION ([!"num:i($wdgmSwMajor)"!]u)
# define [!"$wdgmGenModName"!]_CFG_MINOR_VERSION ([!"num:i($wdgmSwMinor)"!]u)
# define [!"$wdgmGenModName"!]_CFG_PATCH_VERSION ([!"num:i($wdgmSwPatch)"!]u)


/* Module specific general defines */
#ifndef WDGM_USE_DUMMY_STATEMENT
#define WDGM_USE_DUMMY_STATEMENT STD_ON /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef WDGM_DUMMY_STATEMENT
#define WDGM_DUMMY_STATEMENT(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef WDGM_DUMMY_STATEMENT_CONST
#define WDGM_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef WDGM_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define WDGM_ATOMIC_BIT_ACCESS_IN_BITFIELD STD_OFF /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef WDGM_ATOMIC_VARIABLE_ACCESS
#define WDGM_ATOMIC_VARIABLE_ACCESS 32u /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef WDGM_PROCESSOR_GENERIC
#define WDGM_PROCESSOR_GENERIC
#endif
#ifndef WDGM_COMP_ARM
#define WDGM_COMP_ARM
#endif
#ifndef WDGM_GEN_GENERATOR_MSR
#define WDGM_GEN_GENERATOR_MSR
#endif
#ifndef WDGM_CPUTYPE_BITORDER_LSB2MSB
#define WDGM_CPUTYPE_BITORDER_LSB2MSB /* /MICROSAR/EcuC/EcucGeneral/BitOrder */
#endif
#ifndef WDGM_CONFIGURATION_VARIANT_PRECOMPILE
#define WDGM_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef WDGM_CONFIGURATION_VARIANT_LINKTIME
#define WDGM_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef WDGM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define WDGM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef WDGM_CONFIGURATION_VARIANT
#define WDGM_CONFIGURATION_VARIANT WDGM_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef WDGM_POSTBUILD_VARIANT_SUPPORT
#define WDGM_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif

/* Module config related defines */
# define WDGM_NR_OF_CHECKPOINTS           ([!"num:i($wdgmNrOfCheckpoints)"!]u)
# define WDGM_NR_OF_ENTITIES              ([!"num:i($wdgmNrOfEntities)"!]u)
# define WDGM_NR_OF_ALLOWED_CALLERS       ([!"num:i($wdgmNrOfAllowedCallers)"!]u)
# define WDGM_NR_OF_GLOBAL_TRANSITIONS    ([!"num:i($wdgmNrOfGlobalTransitions)"!]u)
# define WDGM_NR_OF_LOCAL_TRANSITIONS     ([!"num:i($wdgmNrOfLocalTransitions)"!]u)
[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!CALL "WdgM_CalcCoreWatchdogs", "modePath"="node:path(WdgMMode)"!][!//
# define WDGM_NR_OF_WATCHDOGS_CORE[!"$_coreId"!]       ([!"num:i($wdgmCoreWdgCount)"!]u)
[!IF "$wdgmCoreWdgCount > 0"!][!//
# define WDGM_NR_OF_TRIGGER_MODES_CORE[!"$_coreId"!]   ([!"num:i($wdgmCoreTrigModeCount)"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//

[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!VAR "_coreSePaths" = "'|'"!][!//
[!LOOP "WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0)"!][!//
[!VAR "_coreSePaths" = "concat($_coreSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$wdgmIsMulticore"!][!//
/* Checkpoints for core [!"$_coreId"!] */
[!ENDIF!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
/* Checkpoints for supervised entity '[!"node:name(.)"!]' */
[!LOOP "node:order(WdgMCheckpoint/*, 'num:i(WdgMCheckpointId)')"!][!//
# define WdgMConf_WdgMCheckpoint_[!"node:name(.)"!] ([!"num:i(WdgMCheckpointId)"!]u)
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

[!ENDLOOP!][!//
[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!VAR "_coreSePaths" = "'|'"!][!//
[!LOOP "WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0)"!][!//
[!VAR "_coreSePaths" = "concat($_coreSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$wdgmIsMulticore"!][!//
/* Supervised entities for core [!"$_coreId"!] */
[!ENDIF!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
# define WdgMConf_WdgMSupervisedEntity_[!"node:name(.)"!] ([!"num:i(WdgMSupervisedEntityId)"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!IF "$wdgmNotifyDetectedViolations"!][!//
/**********************************************************************************************************************
 *  Type definitions
 *********************************************************************************************************************/
typedef struct
{
  /* General Information */
  WdgM_SupervisedEntityIdType supervisedEntityId;
  WdgM_ApplicationType osApplication;
#if (WDGM_MULTICORE_USAGE == STD_ON)
  WdgM_CoreIdType entityCoreId;
#endif

  /* ProgramFlowSupervision status */
  WdgM_SupervisedCycCntType programFlowViolationCount;
  WdgM_SupervisedCycCntType failedProgramFlowRefCycles;
  WdgM_RefCycleType failedProgramFlowRefCycleTol;

  /* DeadlineSupervision status */
  WdgM_SupervisedCycCntType deadlineViolationCnt;
  WdgM_SupervisedCycCntType FailedDeadlineRefCycles;
  WdgM_RefCycleType FailedDeadlineRefCycleTol;

  /* AliveSupervision status */
  WdgM_SupervisedCycCntType FailedSupervisionRefCycles;
  WdgM_RefCycleType FailedSupervisionRefCycleTol;
} WdgM_NotifyDetectedViolationsType;
[!ENDIF!][!//

#define WDGM_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
extern CONST(WdgM_ConfigType, WDGM_CONST) WdgMConfig_Mode[!"num:i(WdgMMode/WdgMModeId)"!]_core[!"num:i(WdgMMode/WdgMModeCoreAssignment)"!];
[!ENDLOOP!][!//

#define WDGM_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!IF "$wdgmStatusMechanism != 'WDGM_USE_NO_STATUS_REPORTING'"!][!//
/*
 * Status reporting (WdgMStatusReportingMechanism) configured to [!"$wdgmStatusMechanism"!]
 */
[!ENDIF!][!//
[!IF "$wdgmStatusMechanism = 'WDGM_USE_NOTIFICATIONS'"!][!//
[!VAR "_globParamType" = "'WdgM_GlobalStatusType'"!][!//
[!VAR "_locParamType" = "'WdgM_LocalStatusType'"!][!//
[!ELSE!][!//
[!VAR "_globParamType" = "'WdgMMode'"!][!//
[!VAR "_locParamType" = "'WdgMMode'"!][!//
[!ENDIF!][!//
[!IF "$wdgmStatusMechanism = 'WDGM_USE_NOTIFICATIONS'"!][!//
#define WDGM_START_SEC_APPL_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!VAR "_coreSePaths" = "'|'"!][!//
[!LOOP "WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0)"!][!//
[!VAR "_coreSePaths" = "concat($_coreSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_printedLocalHdr" = "false()"!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
[!IF "node:exists(WdgMLocalStateChangeCbk)"!][!//
[!IF "string-length(normalize-space(string(WdgMLocalStateChangeCbk))) > 0"!][!//
[!IF "$_printedLocalHdr"!][!ELSE!][!//
[!VAR "_printedLocalHdr" = "true()"!][!//

/*
 * Local user callback routines for core [!"$_coreId"!]
 */
[!ENDIF!][!//
/* Local state callback for supervised entity '[!"node:name(.)"!]' */
FUNC(void, WDGM_APPL_CODE) [!"normalize-space(string(WdgMLocalStateChangeCbk))"!](WdgM_LocalStatusType Status);
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "node:exists(WdgMMode/WdgMGlobalStateChangeCbk)"!][!//
[!IF "string-length(normalize-space(string(WdgMMode/WdgMGlobalStateChangeCbk))) > 0"!][!//

/*
 * Global user callback routine for core [!"$_coreId"!]
 */
FUNC(void, WDGM_APPL_CODE) [!"normalize-space(string(WdgMMode/WdgMGlobalStateChangeCbk))"!](WdgM_GlobalStatusType Status);
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

#define WDGM_STOP_SEC_APPL_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ELSEIF "$wdgmStatusMechanism = 'WDGM_USE_NO_STATUS_REPORTING'"!][!//
/*
 * No status reporting enabled.
 *
 * WdgMStatusReportingMechanism is configured to WDGM_USE_NO_STATUS_REPORTING.
 *
 * To enable status reporting set WdgMStatusReportingMechanism to WDGM_USE_NOTIFICATIONS or WDGM_USE_MODE_SWITCH_PORTS.
 */
[!ENDIF!][!//

[!IF "($wdgmStatusMechanism != 'WDGM_USE_NO_STATUS_REPORTING') and $wdgmUseRte"!][!//
#define WDGM_START_SEC_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!VAR "_coreSePaths" = "'|'"!][!//
[!LOOP "WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0)"!][!//
[!VAR "_coreSePaths" = "concat($_coreSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "_printedRteLocalHdr" = "false()"!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
[!CALL "WdgM_HasNonEmptyParam", "paramName"="'WdgMLocalStateChangeCbk'"!][!//
[!IF "$wdgmHasNonEmpty"!][!ELSE!][!//
[!IF "WdgMReportStatusViaRte = 'true'"!][!//
[!IF "$_printedRteLocalHdr"!][!ELSE!][!//
[!VAR "_printedRteLocalHdr" = "true()"!][!//

/*
 * Local callback routines for mode switch ports of core [!"$_coreId"!]
 */
[!ENDIF!][!//
/* Local state callback for supervised entity '[!"node:name(.)"!]' */
FUNC(void, WDGM_CODE) WdgM_LocalStatusChangeNotificationSE[!"num:i(WdgMSupervisedEntityId)"!]([!"$_locParamType"!] Status); /* PRQA S 0777 */ /* MD_MSR_Rule5.1 */
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!SELECT "WdgMMode"!][!//
[!CALL "WdgM_HasNonEmptyParam", "paramName"="'WdgMGlobalStateChangeCbk'"!][!//
[!IF "$wdgmHasNonEmpty"!][!ELSE!][!//
[!IF "WdgMReportStatusViaRte = 'true'"!][!//

/*
 * Global callback routine for mode switch ports of core[!"$_coreId"!]
 */
FUNC(void, WDGM_CODE) WdgM_GlobalStatusChangeNotificationCore[!"$_coreId"!]([!"$_globParamType"!] Status); /* PRQA S 0777 */ /* MD_MSR_Rule5.1 */
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ENDLOOP!][!//

#define WDGM_STOP_SEC_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//

[!IF "$wdgmNotifyDetectedViolations"!][!//
#define WDGM_START_SEC_APPL_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/*
 * Notification routine for detected violations (WdgMNotifyDetectedViolations).
 * note: Must be implemented in integration code.
 */
FUNC(void, WDGM_APPL_CODE) WdgM_NotifyDetectedViolations(const WdgM_NotifyDetectedViolationsType* infoPtr);

#define WDGM_STOP_SEC_APPL_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//


#endif /* WDGM_CFG_H*/

/**********************************************************************************************************************
 *  END OF FILE: WdgM_Cfg.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
