[!INCLUDE "WdgM_Common.m"!][!//
[!SELECT "as:modconf('WdgM')[1]"!][!//
[!IF "$wdgmStatusMechanism = 'WDGM_USE_NOTIFICATIONS'"!][!//
[!VAR "_globParamType" = "'WdgM_GlobalStatusType'"!][!//
[!VAR "_locParamType" = "'WdgM_LocalStatusType'"!][!//
[!ELSE!][!//
[!VAR "_globParamType" = "'WdgMMode'"!][!//
[!VAR "_locParamType" = "'WdgMMode'"!][!//
[!ENDIF!][!//
[!LOOP "node:order(WdgMConfigSet/*, 'num:i(WdgMMode/WdgMModeCoreAssignment)')"!][!//
[!CALL "WdgM_CheckCoreNotification", "cfgSetPath"="node:path(.)"!][!//
[!IF "$wdgmCoreNeedNotifFile"!][!//
[!VAR "_coreId" = "num:i(WdgMMode/WdgMModeCoreAssignment)"!][!//
[!VAR "_rteHeader" = "'WdgM'"!][!//
[!IF "node:exists(WdgMMode/WdgMGlobalMemoryAppTaskRef) and (string-length(string(WdgMMode/WdgMGlobalMemoryAppTaskRef)) > 0)"!][!//
[!VAR "_rteHeader" = "concat('WdgM_', node:name(node:ref(WdgMMode/WdgMGlobalMemoryAppTaskRef)))"!][!//
[!ENDIF!][!//
[!VAR "_coreSePaths" = "'|'"!][!//
[!LOOP "WdgMMode/WdgMLocalStatusParams/*"!][!//
[!IF "node:exists(WdgMLocalStatusSupervisedEntityRef) and (string-length(string(WdgMLocalStatusSupervisedEntityRef)) > 0)"!][!//
[!VAR "_coreSePaths" = "concat($_coreSePaths, node:path(node:ref(WdgMLocalStatusSupervisedEntityRef)), '|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
@@FILE WdgM_StatusNotifications_Core[!"$_coreId"!].c
#define WDGM_STATUS_NOTIFICATIONS_CORE_[!"$_coreId"!]_C

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "Rte_[!"$_rteHeader"!].h" 

#define WDGM_START_SEC_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!SELECT "WdgMMode"!][!//
[!CALL "WdgM_HasNonEmptyParam", "paramName"="'WdgMGlobalStateChangeCbk'"!][!//
[!IF "$wdgmHasNonEmpty"!][!ELSE!][!IF "WdgMReportStatusViaRte = 'true'"!][!//

/**********************************************************************************************************************
 *  WdgM_GlobalStatusChangeNotificationCore[!"$_coreId"!]
 **********************************************************************************************************************/
/*! \brief      This intern notification function is called by main function of the WdgM if the global status of core [!"$_coreId"!]
 *              changes.
 **********************************************************************************************************************/
FUNC(void, WDGM_CODE) WdgM_GlobalStatusChangeNotificationCore[!"$_coreId"!]([!"$_globParamType"!] status)
{
[!IF "$wdgmStatusMechanism = 'WDGM_USE_MODE_SWITCH_PORTS'"!][!//
  (void) Rte_Switch_globalmode_Core[!"$_coreId"!]_currentMode(status);
[!ELSE!][!//
  (void) Rte_Call_globalStateChangeCbk_Core[!"$_coreId"!]_GlobalStatusCallback(status);
[!ENDIF!][!//
}
[!ENDIF!][!ENDIF!][!//
[!ENDSELECT!][!//
[!LOOP "node:order(as:modconf('WdgM')[1]/WdgMGeneral/WdgMSupervisedEntity/*, 'num:i(WdgMSupervisedEntityId)')"!][!//
[!IF "contains($_coreSePaths, concat('|', node:path(.), '|'))"!][!//
[!CALL "WdgM_HasNonEmptyParam", "paramName"="'WdgMLocalStateChangeCbk'"!][!//
[!IF "$wdgmHasNonEmpty"!][!ELSE!][!IF "WdgMReportStatusViaRte = 'true'"!][!//
[!VAR "_seId" = "num:i(WdgMSupervisedEntityId)"!][!//
[!VAR "_seName" = "node:name(.)"!][!//

/**********************************************************************************************************************
 *  WdgM_LocalStatusChangeNotificationSE[!"$_seId"!]
 **********************************************************************************************************************/
/*! \brief      This intern notification function is called by main function of the WdgM if the local status of
 *              [!"$_seName"!] changes.
 **********************************************************************************************************************/
FUNC(void, WDGM_CODE) WdgM_LocalStatusChangeNotificationSE[!"$_seId"!]([!"$_locParamType"!] status)
{
[!IF "$wdgmStatusMechanism = 'WDGM_USE_MODE_SWITCH_PORTS'"!][!//
  (void) Rte_Switch_mode_[!"$_seName"!]_currentMode(status);
[!ELSE!][!//
  (void) Rte_Call_localStateChangeCbk_[!"$_seName"!]_LocalStatusCallback(status);
[!ENDIF!][!//
}
[!ENDIF!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

#define WDGM_STOP_SEC_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  END OF FILE: WdgM_StatusNotifications_Core[!"$_coreId"!].c
 *********************************************************************************************************************/
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//
