[!INCLUDE "LinSM_Common.m"!][!//
[!CALL "LinSM_InitModel"!][!//
[!CALL "LinSM_FileHeader", "fileName"="'LinSM_Cfg.c'"!][!//

#define LINSM_CFG_SOURCE

/**********************************************************************************************************************
 * MISRA JUSTIFICATION
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "LinSM_Cfg.h"

/**********************************************************************************************************************
  LOCAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: LOCAL DATA PROTOTYPES
**********************************************************************************************************************/


/**********************************************************************************************************************
  LOCAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: LOCAL DATA
**********************************************************************************************************************/


/**********************************************************************************************************************
  GLOBAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
[!IF "$g_ChCfgHasStructFields = 'true'"!][!//
/**********************************************************************************************************************
  LinSM_ChannelConfig
**********************************************************************************************************************/
#define LINSM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinSM_ChannelConfigType, LINSM_CONST) LinSM_ChannelConfig[[!"num:i($g_NumChannels)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_ci" = "num:i(0)"!][!//
[!LOOP "text:split($g_ChRecords, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_cPath" = "text:split(., '~')[3]"!][!//
[!VAR "_cmSym" = "text:split(., '~')[4]"!][!//
[!VAR "_confT" = "text:split(., '~')[7]"!][!//
[!VAR "_isMst" = "text:split(., '~')[8]"!][!//
[!VAR "_schEnd" = "text:split(., '~')[9]"!][!//
[!VAR "_silT" = "text:split(., '~')[10]"!][!//
[!VAR "_slp" = "text:split(., '~')[11]"!][!//
[!VAR "_trcvSym" = "text:split(., '~')[12]"!][!//
[!VAR "_sep" = "''"!][!//
  { /* [!"$_ci"!] */ [!//
[!IF "$g_ConfToOn = 'true' and $g_ConfToIsDef = 'false' and $g_ConfToType = 'uint32'"!][!"$_sep"!][!"$_confT"!]u[!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_SilToOn = 'true' and $g_SilToIsDef = 'false' and $g_SilToType = 'uint32'"!][!"$_sep"!][!"$_silT"!]u[!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_ConfToOn = 'true' and $g_ConfToIsDef = 'false' and $g_ConfToType = 'uint16'"!][!"$_sep"!][!"$_confT"!]u[!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_SilToOn = 'true' and $g_SilToIsDef = 'false' and $g_SilToType = 'uint16'"!][!"$_sep"!][!"$_silT"!]u[!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_ComMChIsDef = 'false'"!][!"$_sep"!][!"$_cmSym"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_ConfToOn = 'true' and $g_ConfToIsDef = 'false' and $g_ConfToType = 'uint8'"!][!"$_sep"!][!"$_confT"!]u[!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_SilToOn = 'true' and $g_SilToIsDef = 'false' and $g_SilToType = 'uint8'"!][!"$_sep"!][!"$_silT"!]u[!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_MasterNodeIsDef = 'false'"!][!"$_sep"!][!"$_isMst"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_SchedEndOn = 'true' and $g_SchedEndIsDef = 'false'"!][!"$_sep"!][!"$_schEnd"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_SleepSupOn = 'true' and $g_SleepSupIsDef = 'false'"!][!"$_sep"!][!"$_slp"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_TrcvOn = 'true' and $g_TrcvIsDef = 'false'"!][!"$_sep"!][!"$_trcvSym"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
 }[!IF "$_ci < ($g_NumChannels - 1)"!],[!ENDIF!]  /* [[!"$_cPath"!]] */
[!VAR "_ci" = "num:i($_ci + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINSM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_PbCfgHasStructFields = 'true'"!][!//
/**********************************************************************************************************************
  LinSM_ChannelPostBuildConfig
**********************************************************************************************************************/
#define LINSM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinSM_ChannelPostBuildConfigType, LINSM_CONST) LinSM_ChannelPostBuildConfig[[!"num:i($g_NumChannels)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_pi" = "num:i(0)"!][!//
[!LOOP "text:split($g_ChRecords, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_pi"!] */ [!"text:split(., '~')[14]"!]u }[!IF "$_pi < ($g_NumChannels - 1)"!],[!ENDIF!]  /* [[!"text:split(., '~')[3]"!]] */
[!VAR "_pi" = "num:i($_pi + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINSM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!//
/**********************************************************************************************************************
  LinSM_ComMToLinSMChannel
**********************************************************************************************************************/
#define LINSM_START_SEC_CONST_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinSM_ComMToLinSMChannelType, LINSM_CONST) LinSM_ComMToLinSMChannel[[!"num:i($g_ComMIdRange)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     ComMToLinSMChannel               Referable Keys */
[!VAR "_mi" = "num:i(0)"!][!//
[!LOOP "text:split($g_ComMToLinSMEntries, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_mVal" = "text:split(., '~')[2]"!][!//
[!VAR "_mKey" = "text:split(., '~')[3]"!][!//
  /*     [!"$_mi"!] */  [!IF "$_mVal = 'NO'"!]LINSM_NO_COMMTOLINSMCHANNEL[!ELSE!][!"$_mVal"!]u[!ENDIF!][!IF "$_mi < ($g_ComMIdRange - 1)"!],[!ENDIF!]  /* [[!"$_mKey"!]] */
[!VAR "_mi" = "num:i($_mi + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINSM_STOP_SEC_CONST_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!CALL "LinSM_EmitDefVarUnion", "sec"="'UNSPECIFIED'", "cType"="'LinSM_ComStateUType'", "sym"="'LinSM_ComState'"!]
[!IF "$g_RamConfTimerOn = 'true'"!][!//
[!CALL "LinSM_EmitDefVarUnion", "sec"="$g_ConfToMemSec", "cType"="'LinSM_ConfirmationTimerUType'", "sym"="'LinSM_ConfirmationTimer'"!]
[!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!//
[!CALL "LinSM_EmitDefVarUnion", "sec"="'8BIT'", "cType"="'LinSM_DesiredConfirmationUType'", "sym"="'LinSM_DesiredConfirmation'"!]
[!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!//
/**********************************************************************************************************************
  LinSM_Initialized
**********************************************************************************************************************/
#define LINSM_START_SEC_VAR_ZERO_INIT_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(LinSM_InitializedType, LINSM_VAR_ZERO_INIT) LinSM_Initialized = FALSE;  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define LINSM_STOP_SEC_VAR_ZERO_INIT_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!//
[!CALL "LinSM_EmitDefVarUnion", "sec"="'8BIT'", "cType"="'LinSM_NegativeConfirmationUType'", "sym"="'LinSM_NegativeConfirmation'"!]
[!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!//
[!CALL "LinSM_EmitDefVarUnion", "sec"="'8BIT'", "cType"="'LinSM_RequestedComModeUType'", "sym"="'LinSM_RequestedComMode'"!]
[!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!//
[!CALL "LinSM_EmitDefVarUnion", "sec"="$g_SilToMemSec", "cType"="'LinSM_SilenceAfterWakeupTimerUType'", "sym"="'LinSM_SilenceAfterWakeupTimer'"!]
[!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!//
[!CALL "LinSM_EmitDefVarUnion", "sec"="'8BIT'", "cType"="'LinSM_WakeUpRetryCounterUType'", "sym"="'LinSM_WakeUpRetryCounter'"!]
[!ENDIF!][!//


/**********************************************************************************************************************
  GLOBAL FUNCTIONS
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTIONS
**********************************************************************************************************************/


/**********************************************************************************************************************
  END OF FILE: LinSM_Cfg.c
**********************************************************************************************************************/