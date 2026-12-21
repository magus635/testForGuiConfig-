[!INCLUDE "LinTp_Common.m"!][!//
[!CALL "LinTp_InitModel"!][!//
[!CALL "LinTp_FileHeader", "fileName"="'LinTp_Lcfg.c'"!][!//


#define LINTP_LCFG_SOURCE

/**********************************************************************************************************************
 *  MISRA
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  Includes
 *********************************************************************************************************************/
#include "LinIf.h"
#include "PduR_LinTp.h"

/**********************************************************************************************************************
  LOCAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: LOCAL DATA PROTOTYPES
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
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
  CONFIGURATION CLASS: LINK
  SECTION: LOCAL DATA
**********************************************************************************************************************/



/**********************************************************************************************************************
  GLOBAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  LinTp_ChannelConfig
**********************************************************************************************************************/
#define LINTP_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinTp_ChannelConfigType, LINTP_CONST) LinTp_ChannelConfig[[!"num:i($g_NumTpCh)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_ci" = "num:i(0)"!][!//
[!LOOP "text:split($g_TpChRecords, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_tcIdx" = "text:split(., '~')[1]"!][!//
[!VAR "_tcPath" = "text:split(., '~')[5]"!][!//
[!VAR "_dropNad" = "text:split(., '~')[6]"!][!//
[!VAR "_schedDiag" = "text:split(., '~')[7]"!][!//
[!VAR "_p2T" = "text:split(., '~')[8]"!][!//
[!VAR "_p2MaxT" = "text:split(., '~')[9]"!][!//
[!VAR "_indS" = "num:i(0)"!][!VAR "_indE" = "num:i(0)"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
[!LOOP "text:split($g_TpChIndRanges, ';')"!][!//
[!IF ". != '' and text:split(., '~')[1] = $_tcIdx"!][!//
[!VAR "_indS" = "num:i(text:split(., '~')[2])"!][!//
[!VAR "_indE" = "num:i(text:split(., '~')[3])"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "_sep" = "''"!][!//
  { /*     [!"$_ci"!] */ [!//
[!IF "$g_HasMasterTp = 'true' and $g_P2MaxTimeType = 'uint16'"!][!"$_sep"!][!CALL "LinTp_Hex", "val"="$_p2MaxT", "width"="4"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_HasMasterTp = 'true' and $g_P2TimeType = 'uint16'"!][!"$_sep"!][!CALL "LinTp_Hex", "val"="$_p2T", "width"="4"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_HasMasterTp = 'true'"!][!"$_sep"!][!"$_schedDiag"!], [!"$_dropNad"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_HasMasterTp = 'true' and $g_P2TimeType = 'uint8'"!][!"$_sep"!][!CALL "LinTp_Hex", "val"="$_p2T", "width"="2"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_HasMasterTp = 'true' and $g_P2MaxTimeType = 'uint8'"!][!"$_sep"!][!CALL "LinTp_Hex", "val"="$_p2MaxT", "width"="2"!][!VAR "_sep" = "', '"!][!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!"$_sep"!][!"$_indE"!]u, [!"$_indS"!]u[!VAR "_sep" = "', '"!][!ENDIF!][!//
 }[!IF "$_ci < ($g_NumTpCh - 1)"!],[!ENDIF!]  /* [[!"$_tcPath"!]] */
[!VAR "_ci" = "num:i($_ci + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINTP_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  LinTp_LinIfToLinTpChannel
**********************************************************************************************************************/
#define LINTP_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinTp_LinIfToLinTpChannelType, LINTP_CONST) LinTp_LinIfToLinTpChannel[[!"num:i($g_NumLinIfCh)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_li" = "num:i(0)"!][!//
[!LOOP "text:split($g_LinIfChRecords, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_ifSn" = "text:split(., '~')[2]"!][!//
[!VAR "_tpIdx" = "text:split(., '~')[5]"!][!//
  { /*     [!"$_li"!] */ [!IF "$_tpIdx = 'NO'"!]0xFFu[!ELSE!][!CALL "LinTp_Hex", "val"="$_tpIdx", "width"="2"!] /* LinIfConf_LinIfChannel_[!"$_ifSn"!] */[!ENDIF!] }[!IF "$_li < ($g_NumLinIfCh - 1)"!],[!ENDIF!]
[!VAR "_li" = "num:i($_li + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINTP_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  LinTp_RxNSdu
**********************************************************************************************************************/
#define LINTP_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinTp_RxNSduType, LINTP_CONST) LinTp_RxNSdu[[!"num:i($g_NumRxNSdu)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_ri" = "num:i(0)"!][!//
[!LOOP "text:split($g_RxNSduRecords, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_rv" = "text:split(., '~')[2]"!][!//
[!VAR "_rPath" = "text:split(., '~')[4]"!][!//
[!VAR "_rIfIdx" = "text:split(., '~')[5]"!][!//
[!VAR "_rIfPath" = "text:split(., '~')[7]"!][!//
[!VAR "_rUlSym" = "text:split(., '~')[8]"!][!//
[!VAR "_rNad" = "text:split(., '~')[9]"!][!//
[!VAR "_rNcr" = "text:split(., '~')[10]"!][!//
[!VAR "_rCfgNad" = "text:split(., '~')[11]"!][!//
[!VAR "_rMd" = "text:split(., '~')[12]"!][!//
[!VAR "_rInv" = "'TRUE'"!][!IF "$_rv = 'true'"!][!VAR "_rInv" = "'FALSE'"!][!ENDIF!][!//
  { /*     [!"$_ri"!] */ [!"$_rUlSym"!][!IF "$g_NcrType = 'uint16'"!], [!CALL "LinTp_Hex", "val"="$_rNcr", "width"="4"!][!ENDIF!][!IF "$g_HasSlaveTp = 'true'"!], [!"$_rCfgNad"!][!ENDIF!], [!"$_rIfIdx"!]u[!IF "$g_RxHasInvalidHnd = 'true'"!], [!"$_rInv"!][!ENDIF!][!IF "$g_MetaDataSup = 'true'"!], [!"$_rMd"!][!ENDIF!], [!CALL "LinTp_Hex", "val"="$_rNad", "width"="2"!][!IF "$g_NcrType = 'uint8'"!], [!CALL "LinTp_Hex", "val"="$_rNcr", "width"="2"!][!ENDIF!] }[!IF "$_ri < ($g_NumRxNSdu - 1)"!],[!ENDIF!][!IF "$_rv = 'true'"!]  /* [[!"$_rPath"!], [!"$_rIfPath"!]] */[!ENDIF!]
[!VAR "_ri" = "num:i($_ri + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINTP_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!//
/**********************************************************************************************************************
  LinTp_RxNSduInd
**********************************************************************************************************************/
#define LINTP_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinTp_RxNSduIndType, LINTP_CONST) LinTp_RxNSduInd[[!"num:i($g_RxNSduIndCount)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_ii" = "num:i(0)"!][!//
[!LOOP "text:split($g_RxNSduIndRecords, ';')"!][!//
[!IF ". != ''"!][!//
  /*     [!"$_ii"!] */ [!"text:split(., '~')[2]"!]u[!IF "$_ii < ($g_RxNSduIndCount - 1)"!],[!ENDIF!]  /* [[!"text:split(., '~')[3]"!]] */
[!VAR "_ii" = "num:i($_ii + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINTP_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  LinTp_TxNSdu
**********************************************************************************************************************/
#define LINTP_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinTp_TxNSduType, LINTP_CONST) LinTp_TxNSdu[[!"num:i($g_NumTxNSdu)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "_ti" = "num:i(0)"!][!//
[!LOOP "text:split($g_TxNSduRecords, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_tv" = "text:split(., '~')[2]"!][!//
[!VAR "_tPath" = "text:split(., '~')[4]"!][!//
[!VAR "_tIfIdx" = "text:split(., '~')[5]"!][!//
[!VAR "_tUlSym" = "text:split(., '~')[6]"!][!//
[!VAR "_tAssocId" = "text:split(., '~')[7]"!][!//
[!VAR "_tAssocCmt" = "text:split(., '~')[8]"!][!//
[!VAR "_tNad" = "text:split(., '~')[9]"!][!//
[!VAR "_tNas" = "text:split(., '~')[10]"!][!//
[!VAR "_tNcs" = "text:split(., '~')[11]"!][!//
[!VAR "_tCfgNad" = "text:split(., '~')[12]"!][!//
[!VAR "_tMd" = "text:split(., '~')[13]"!][!//
[!VAR "_tInv" = "'TRUE'"!][!IF "$_tv = 'true'"!][!VAR "_tInv" = "'FALSE'"!][!ENDIF!][!//
  { /*     [!"$_ti"!] */ [!"$_tUlSym"!][!IF "$g_NasType = 'uint16'"!], [!CALL "LinTp_Hex", "val"="$_tNas", "width"="4"!][!ENDIF!][!IF "$g_NcsType = 'uint16'"!], [!CALL "LinTp_Hex", "val"="$_tNcs", "width"="4"!][!ENDIF!], [!"$_tAssocId"!]u[!IF "$g_HasSlaveTp = 'true'"!], [!"$_tCfgNad"!][!ENDIF!], [!"$_tIfIdx"!]u[!IF "$g_TxHasInvalidHnd = 'true'"!], [!"$_tInv"!][!ENDIF!][!IF "$g_MetaDataSup = 'true'"!], [!"$_tMd"!][!ENDIF!], [!CALL "LinTp_Hex", "val"="$_tNad", "width"="2"!][!IF "$g_NasType = 'uint8'"!], [!CALL "LinTp_Hex", "val"="$_tNas", "width"="2"!][!ENDIF!][!IF "$g_NcsType = 'uint8'"!], [!CALL "LinTp_Hex", "val"="$_tNcs", "width"="2"!][!ENDIF!] }[!IF "$_ti < ($g_NumTxNSdu - 1)"!],[!ENDIF!]  /* [[!"$_tAssocCmt"!]] */[!IF "$_tv = 'true'"!]  /* [[!"$_tPath"!]] */[!ENDIF!]
[!VAR "_ti" = "num:i($_ti + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINTP_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  LinTp_Ctrl
**********************************************************************************************************************/
#define LINTP_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(LinTp_CtrlUType, LINTP_VAR_NO_INIT) LinTp_Ctrl;  /* PRQA S 0759, 1514, 1533 */  /* MD_CSL_Union, MD_CSL_ObjectOnlyAccessedOnce, MD_CSL_ObjectOnlyAccessedOnce */  /* Data structure per LinIf channel */
  /* Index        Referable Keys */
[!VAR "_ci2" = "num:i(0)"!][!//
[!LOOP "text:split($g_LinIfChRecords, ';')"!][!//
[!IF ". != ''"!][!//
  /*     [!"$_ci2"!] */  /* [[!"text:split(., '~')[2]"!]] */
[!VAR "_ci2" = "num:i($_ci2 + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

#define LINTP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL DATA
**********************************************************************************************************************/