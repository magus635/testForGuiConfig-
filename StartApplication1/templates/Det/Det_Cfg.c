[!SELECT "as:modconf('Det')[1]"!][!//
[!IF "not(node:exists(DetGeneral))"!][!ERROR "DetGeneral container is missing in Det configuration"!][!ENDIF!][!//
[!VAR "detEnabled" = "'true'"!][!//
[!IF "node:exists(DetGeneral/DetEnableDet)"!][!//
[!VAR "detEnabled" = "node:value(DetGeneral/DetEnableDet)"!][!//
[!ENDIF!][!//
[!VAR "errorHookCount" = "num:i(0)"!][!//
[!VAR "runtimeCalloutCount" = "num:i(0)"!][!//
[!VAR "transientCalloutCount" = "num:i(0)"!][!//
[!IF "($detEnabled = 'true') and node:exists(DetNotification)"!][!//
[!VAR "errorHookCount" = "num:i(count(DetNotification/DetErrorHook/*))"!][!//
[!VAR "runtimeCalloutCount" = "num:i(count(DetNotification/DetReportRuntimeErrorCallout/*))"!][!//
[!VAR "transientCalloutCount" = "num:i(count(DetNotification/DetReportTransientFaultCallout/*))"!][!//
[!ENDIF!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: Det_Cfg.c
 *            Module: Det
 *         Generator: AUTOSAR BSW Configurator (EB Template)
 *********************************************************************************************************************/

#define DET_CFG_SOURCE

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "Det.h"


/**********************************************************************************************************************
 * GLOBAL DATA
 *********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
[!IF "$errorHookCount > 0"!][!//
[!VAR "_ehTag" = "'ErrorHookTable'"!][!//
[!VAR "_ehCol" = "num:i(string:length($_ehTag) + 1)"!][!//
[!LOOP "DetNotification/DetErrorHook/*"!][!//
[!VAR "_ehLen" = "num:i(string:length(string:trim(node:value(.))) + 1)"!][!//
[!IF "$_ehLen > $_ehCol"!][!VAR "_ehCol" = "$_ehLen"!][!ENDIF!][!//
[!ENDLOOP!][!//
/**********************************************************************************************************************
  Det_ErrorHookTable
**********************************************************************************************************************/
/**
  \var    Det_ErrorHookTable
  \brief  List of functions to be called by the Default Error Tracer in context of each call of Det_ReportError
*/
#define DET_START_SEC_CONST_UNSPECIFIED
#include "Det_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
CONST(Det_CalloutTableType, DET_CONST) Det_ErrorHookTable[[!"$errorHookCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     [!"$_ehTag"!][!"string:substring('                                                                                                                        ', 1, num:i($_ehCol - string:length($_ehTag) + 1))"!]*/
[!VAR "_ehIdx" = "num:i(0)"!][!//
[!LOOP "DetNotification/DetErrorHook/*"!][!//
[!VAR "_ehVal" = "string:trim(node:value(.))"!][!//
  /* [!"string:substring('     ', 1, num:i(5 - string:length($_ehIdx)))"!][!"num:i($_ehIdx)"!] */ [!"$_ehVal"!][!"string:substring('                                                                                                                        ', 1, num:i($_ehCol - string:length($_ehVal)))"!][!IF "not(node:islast())"!],[!ENDIF!]
[!VAR "_ehIdx" = "num:i($_ehIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define DET_STOP_SEC_CONST_UNSPECIFIED
#include "Det_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$runtimeCalloutCount > 0"!][!//
[!VAR "_rtTag" = "'RuntimeErrorCalloutTable'"!][!//
[!VAR "_rtCol" = "num:i(string:length($_rtTag) + 1)"!][!//
[!LOOP "DetNotification/DetReportRuntimeErrorCallout/*"!][!//
[!VAR "_rtLen" = "num:i(string:length(string:trim(node:value(.))) + 1)"!][!//
[!IF "$_rtLen > $_rtCol"!][!VAR "_rtCol" = "$_rtLen"!][!ENDIF!][!//
[!ENDLOOP!][!//
/**********************************************************************************************************************
  Det_RuntimeErrorCalloutTable
**********************************************************************************************************************/
/**
  \var    Det_RuntimeErrorCalloutTable
  \brief  List of callout functions for the corresponding runtime error handler.
*/
#define DET_START_SEC_CONST_UNSPECIFIED
#include "Det_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
CONST(Det_CalloutTableType, DET_CONST) Det_RuntimeErrorCalloutTable[[!"$runtimeCalloutCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     [!"$_rtTag"!][!"string:substring('                                                                                                                        ', 1, num:i($_rtCol - string:length($_rtTag) + 1))"!]*/
[!VAR "_rtIdx" = "num:i(0)"!][!//
[!LOOP "DetNotification/DetReportRuntimeErrorCallout/*"!][!//
[!VAR "_rtVal" = "string:trim(node:value(.))"!][!//
  /* [!"string:substring('     ', 1, num:i(5 - string:length($_rtIdx)))"!][!"num:i($_rtIdx)"!] */ [!"$_rtVal"!][!"string:substring('                                                                                                                        ', 1, num:i($_rtCol - string:length($_rtVal)))"!][!IF "not(node:islast())"!],[!ENDIF!]
[!VAR "_rtIdx" = "num:i($_rtIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define DET_STOP_SEC_CONST_UNSPECIFIED
#include "Det_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$transientCalloutCount > 0"!][!//
[!VAR "_tfTag" = "'TransientFaultCalloutTable'"!][!//
[!VAR "_tfCol" = "num:i(string:length($_tfTag) + 1)"!][!//
[!LOOP "DetNotification/DetReportTransientFaultCallout/*"!][!//
[!VAR "_tfLen" = "num:i(string:length(string:trim(node:value(.))) + 1)"!][!//
[!IF "$_tfLen > $_tfCol"!][!VAR "_tfCol" = "$_tfLen"!][!ENDIF!][!//
[!ENDLOOP!][!//
/**********************************************************************************************************************
  Det_TransientFaultCalloutTable
**********************************************************************************************************************/
/**
  \var    Det_TransientFaultCalloutTable
  \brief  List of callout functions for the corresponding transient fault handler.
*/
#define DET_START_SEC_CONST_UNSPECIFIED
#include "Det_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
CONST(Det_CalloutTableType, DET_CONST) Det_TransientFaultCalloutTable[[!"$transientCalloutCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     [!"$_tfTag"!][!"string:substring('                                                                                                                        ', 1, num:i($_tfCol - string:length($_tfTag) + 1))"!]*/
[!VAR "_tfIdx" = "num:i(0)"!][!//
[!LOOP "DetNotification/DetReportTransientFaultCallout/*"!][!//
[!VAR "_tfVal" = "string:trim(node:value(.))"!][!//
  /* [!"string:substring('     ', 1, num:i(5 - string:length($_tfIdx)))"!][!"num:i($_tfIdx)"!] */ [!"$_tfVal"!][!"string:substring('                                                                                                                        ', 1, num:i($_tfCol - string:length($_tfVal)))"!][!IF "not(node:islast())"!],[!ENDIF!]
[!VAR "_tfIdx" = "num:i($_tfIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define DET_STOP_SEC_CONST_UNSPECIFIED
#include "Det_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//

[!ENDSELECT!]
