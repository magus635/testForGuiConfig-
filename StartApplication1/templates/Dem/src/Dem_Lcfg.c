[!INCLUDE "../Dem_CslMacros.m"!][!//
[!CALL "Dem_FileHeader", "filename"="'Dem_Lcfg.c'"!][!//

/* configuration, interrupt handling implementations differ from the
 * source identification define used here. The naming
 * schemes for those files can be taken from this list:
 *
 * Dem.c:         DEM_SOURCE
 * Dem_Lcfg.c:    DEM_LCFG_SOURCE
 * Dem_PBcfg.c:   DEM_PBCFG_SOURCE */
#define DEM_LCFG_SOURCE


/**********************************************************************************************************************
  MISRA JUSTIFICATIONS
**********************************************************************************************************************/

/* PRQA S 0828 EOF */ /* MD_MSR_1.1_828 */
/* PRQA S 0857 EOF */ /* MD_MSR_1.1_857 */
/* PRQA S 0779 EOF */ /* MD_MSR_Rule5.2 */
/* PRQA S 0612 EOF */ /* MD_DEM_1.1_612 */
/* PRQA S 0613 EOF */ /* MD_DEM_613 */


/**********************************************************************************************************************
  INCLUDES
**********************************************************************************************************************/

#include "Dem.h"
#include "Os.h"
#if (DEM_CFG_USE_NVM == STD_ON)
# include "NvM.h"                                                               /* get: symbolic names for NvM block IDs */
#endif
#if (DEM_CFG_SUPPORT_J1939 == STD_ON)
# include "J1939Nm.h"                                                           /* get: symbolic names for J1939Nm node IDs */
#endif
#if (DEM_CFG_USE_RTE == STD_ON)
/* DEM used with RTE */
# include "Rte_DemMaster_[!"$g_MasterPartition"!].h"
#endif
#include "Dem_AdditionalIncludeCfg.h"                                           /* additional, configuration defined files */

/**********************************************************************************************************************
  GLOBAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
/**********************************************************************************************************************
  Dem_Cfg_CycleIdTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_CycleIdTableType, DEM_CONST) Dem_Cfg_CycleIdTable[[!"$g_CycleCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_CycleCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_CycleCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_CycIsDef_UsedForAging != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_CycCol_UsedForAging, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_CycIsDef_EndsOnInit != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_CycCol_EndsOnInit, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_CycIsDef_OpType != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_CycCol_OpType, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$_flds = ''"!][!VAR "_flds" = "'0u'"!][!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_DataCollectionTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_DataCollectionTableType, DEM_CONST) Dem_Cfg_DataCollectionTable[[!"$g_CollCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_CollCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_CollCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_DcIsDef_Id != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DcCol_Id, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DcIsDef_Size != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DcCol_Size, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DcIsDef_End != 'true'"!][!//
    [!VAR "_ev" = "text:split($g_DcCol_End, '|')[position() = $_i]"!][!//
    [!VAR "_evOut" = "node:when($_ev = '255u', 'DEM_CFG_NO_DATAELEMENTTABLECOL2ELMTINDENDIDXOFDATACOLLECTIONTABLE', $_ev)"!][!//
    [!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), $_evOut)"!][!//
  [!ENDIF!][!//
  [!IF "$g_DcIsDef_Start != 'true'"!][!//
    [!VAR "_sv" = "text:split($g_DcCol_Start, '|')[position() = $_i]"!][!//
    [!VAR "_svOut" = "node:when($_sv = '255u', 'DEM_CFG_NO_DATAELEMENTTABLECOL2ELMTINDSTARTIDXOFDATACOLLECTIONTABLE', $_sv)"!][!//
    [!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), $_svOut)"!][!//
  [!ENDIF!][!//
  [!IF "$g_DcIsDef_StoKind != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DcCol_StoKind, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DcIsDef_Trig != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DcCol_Trig, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DcIsDef_Upd != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DcCol_Upd, '|')[position() = $_i])"!][!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "num:i($g_Ffm2CollCount) > 0"!][!//
/**********************************************************************************************************************
  Dem_Cfg_DataCollectionTableFfm2CollInd
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_DataCollectionTableFfm2CollIndType, DEM_CONST) Dem_Cfg_DataCollectionTableFfm2CollInd[[!"$g_Ffm2CollCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_Ffm2CollCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_Ffm2CollCount), ',', ' ')"!][!//
  /* [!"num:i($_i - 1)"!] */ [!"text:split($g_Ffm2CollInd, '|')[position() = $_i]"!]u[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Dem_Cfg_DataElementTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_DataElementTableType, DEM_CONST) Dem_Cfg_DataElementTable[[!"$g_DataElmtCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_DataElmtCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_DataElmtCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_DeIsDef_Type != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DeCol_Type, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DeIsDef_Kind != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DeCol_Kind, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DeIsDef_Size != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DeCol_Size, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DeIsDef_Func != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), '(Dem_ReadDataFPtrType) /* PRQA S 0313 */ /* MD_DEM_11.1 */ ', text:split($g_DeCol_Func, '|')[position() = $_i])"!][!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "num:i($g_Col2ElmtCount) > 0"!][!//
/**********************************************************************************************************************
  Dem_Cfg_DataElementTableCol2ElmtInd
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_DataElementTableCol2ElmtIndType, DEM_CONST) Dem_Cfg_DataElementTableCol2ElmtInd[[!"$g_Col2ElmtCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_Col2ElmtCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_Col2ElmtCount), ',', ' ')"!][!//
  /* [!"num:i($_i - 1)"!] */ [!"text:split($g_Col2ElmtIndList, '|')[position() = $_i]"!]u[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Dem_Cfg_DebounceIndexTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_DebounceIndexTableType, DEM_CONST) Dem_Cfg_DebounceIndexTable[[!"$g_TotalEventCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_TotalEventCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_TotalEventCount), ',', ' ')"!][!//
  [!IF "$g_DebIsDef_Idx = 'true'"!][!//
  { /* [!"num:i($_i - 1)"!] */ 0u }[!"$_comma"!]
  [!ELSE!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"text:split($g_EvCol_DebIdx, '|')[position() = $_i]"!] }[!"$_comma"!]
  [!ENDIF!][!//
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_DebounceTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_DebounceTableType, DEM_CONST) Dem_Cfg_DebounceTable[[!"$g_DebCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_DebCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_DebCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_DebIsDef_Mask != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DebCol_Mask, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DebIsDef_Dec != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DebCol_Dec, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DebIsDef_Fail != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DebCol_Fail, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DebIsDef_Inc != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DebCol_Inc, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DebIsDef_JDownVal != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DebCol_JDownVal, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DebIsDef_Pass != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DebCol_Pass, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DebIsDef_JUpVal != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DebCol_JUpVal, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$_flds = ''"!][!VAR "_flds" = "'0u'"!][!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_DtcCalibTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_DtcCalibTableType, DEM_CONST) Dem_Cfg_DtcCalibTable[[!"$g_DtcCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_DtcCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_DtcCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_DtcCalIsDef_Uds != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DtcCol_Uds, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DtcCalIsDef_Prio != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DtcCol_Prio, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_DtcCalIsDef_Sev != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_DtcCol_Sev, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$_flds = ''"!][!VAR "_flds" = "'0u'"!][!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_DtcFunctionalUnitTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_DtcFunctionalUnitTableType, DEM_CONST) Dem_Cfg_DtcFunctionalUnitTable[[!"$g_DtcFuCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_DtcFuCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_DtcFuCount), ',', ' ')"!][!//
  [!IF "$g_DtcFuIsDef = 'true'"!][!//
  { /* [!"num:i($_i - 1)"!] */ 0u }[!"$_comma"!]
  [!ELSE!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"text:split($g_DtcFuValues, '|')[position() = $_i]"!] }[!"$_comma"!]
  [!ENDIF!][!//
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_EventCalibTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_EventCalibTableType, DEM_CONST) Dem_Cfg_EventCalibTable[[!"$g_EvCalCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_EvCalCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_EvCalCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_EvCalIsDef_FailThresh != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCalCol_FailThresh, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_EvCalIsDef_OpCycle != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCalCol_OpCycleSym, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$_flds = ''"!][!VAR "_flds" = "'0u'"!][!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "num:i($g_PrimaryMemSize) > 0"!][!//
/**********************************************************************************************************************
  Dem_Cfg_EventEntryIndexToNvBlockIndex
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_NvBlockIndexType, DEM_CONST) Dem_Cfg_EventEntryIndexToNvBlockIndex[[!"$g_EventEntryCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
  /* [!"$_pi"!] */ [!"num:i($g_NvFirstPrimaryIdx + $_pi)"!]u,
[!ENDFOR!][!//
  /* [!"$g_PrimaryMemSize"!] */ DEM_CFG_INVALID_NVBLOCK_INDEX
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_EventEntryPtr
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_SharedEventEntryPtrType, DEM_CONST) Dem_Cfg_EventEntryPtr[[!"$g_EventEntryCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
  /* [!"$_pi"!] */ &Dem_Cfg_GetPrimaryEntry_[!"$_pi"!]() /* PRQA S 0310 */ /* MD_DEM_11.4_nvm */,
[!ENDFOR!][!//
  /* [!"$g_PrimaryMemSize"!] */ &Dem_Cfg_GetReadoutBuffer(0).ReadOutBufferData[0].Data /* PRQA S 0310 */ /* MD_DEM_11.4_nvm */
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "num:i($g_EvtIndCount) > 0"!][!//
/**********************************************************************************************************************
  Dem_Cfg_EventIndicatorData
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_EventIndicatorDataType, DEM_CONST) Dem_Cfg_EventIndicatorData[[!"$g_EvtIndCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_EvtIndCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_EvtIndCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_EvIndIsDef_Heal != 'true'"!][!VAR "_flds" = "concat($_flds, text:split($g_EvtIndHealList, '|')[position() = $_i], ', ')"!][!ENDIF!][!//
  [!VAR "_flds" = "concat($_flds, '{ ', text:split($g_EvtIndAttrList, '|')[position() = $_i], ' }')"!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Dem_Cfg_EventPrecompileDataTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_EventPrecompileDataTableType, DEM_CONST) Dem_Cfg_EventPrecompileDataTable[[!"$g_TotalEventCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_TotalEventCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_TotalEventCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_EvIsDef_InitMonIdx != 'true'"!][!//
    [!VAR "_imv" = "text:split($g_EvCol_InitMonIdx, '|')[position() = $_i]"!][!//
    [!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), $_imv)"!][!//
  [!ENDIF!][!//
  [!IF "$g_EvIsDef_PcMask != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_PcMask, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_EvIsDef_SatInfoIdx != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_SatInfoIdx, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$_flds = ''"!][!VAR "_flds" = "'0u'"!][!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_EventTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_EventTableType, DEM_CONST) Dem_Cfg_EventTable[[!"$g_TotalEventCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_TotalEventCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_TotalEventCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_EvIsDef_AgingThresh != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_AgingThresh, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_EvIsDef_AgingCycle != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_AgingCycle, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_EvIsDef_DtcFuIdx != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_DtcFuIdx, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_EvIsDef_DtcTableIdx != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_DtcTableIdx, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_EvIsDef_EvCalibIdx != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_EvCalibIdx, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_EvIsDef_EvDest != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_EvDest, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_EvIsDef_EvIndIdx != 'true'"!][!//
    [!VAR "_eiv" = "text:split($g_EvCol_EvIndIdx, '|')[position() = $_i]"!][!//
    [!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), node:when($_eiv = '255u', 'DEM_CFG_NO_EVENTINDICATORDATAIDXOFEVENTTABLE', $_eiv))"!][!//
  [!ENDIF!][!//
  [!IF "$g_EvIsDef_ExtDataIdx != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_ExtDataIdx, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_EvIsDef_FfStdIdx != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EvCol_FfStdIdx, '|')[position() = $_i])"!][!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_ExtendedDataTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_ExtendedDataTableType, DEM_CONST) Dem_Cfg_ExtendedDataTable[[!"$g_ExtDataCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_ExtDataCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_ExtDataCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_EdIsDef_End != 'true'"!][!//
    [!VAR "_eev" = "text:split($g_EdCol_End, '|')[position() = $_i]"!][!//
    [!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), node:when($_eev = '255u', 'DEM_CFG_NO_DATACOLLECTIONTABLEEDR2COLLINDENDIDXOFEXTENDEDDATATABLE', $_eev))"!][!//
  [!ENDIF!][!//
  [!IF "$g_EdIsDef_Start != 'true'"!][!//
    [!VAR "_esv" = "text:split($g_EdCol_Start, '|')[position() = $_i]"!][!//
    [!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), node:when($_esv = '255u', 'DEM_CFG_NO_DATACOLLECTIONTABLEEDR2COLLINDSTARTIDXOFEXTENDEDDATATABLE', $_esv))"!][!//
  [!ENDIF!][!//
  [!IF "$g_EdIsDef_MaxSize != 'true' and $g_EdMaxSizeIsId != 'true'"!][!//
    [!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_EdCol_MaxSize, '|')[position() = $_i])"!][!//
  [!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_FreezeFrameTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_FreezeFrameTableType, DEM_CONST) Dem_Cfg_FreezeFrameTable[[!"$g_FFCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_FFCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_FFCount), ',', ' ')"!][!//
  [!VAR "_flds" = "''"!][!//
  [!IF "$g_FfIsDef_End != 'true'"!][!//
    [!VAR "_fev" = "text:split($g_FfCol_End, '|')[position() = $_i]"!][!//
    [!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), node:when($_fev = '255u', 'DEM_CFG_NO_DATACOLLECTIONTABLEFFM2COLLINDENDIDXOFFREEZEFRAMETABLE', $_fev))"!][!//
  [!ENDIF!][!//
  [!IF "$g_FfIsDef_Start != 'true'"!][!//
    [!VAR "_fsv" = "text:split($g_FfCol_Start, '|')[position() = $_i]"!][!//
    [!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), node:when($_fsv = '255u', 'DEM_CFG_NO_DATACOLLECTIONTABLEFFM2COLLINDSTARTIDXOFFREEZEFRAMETABLE', $_fsv))"!][!//
  [!ENDIF!][!//
  [!IF "$g_FfIsDef_RecSize != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_FfCol_RecSize, '|')[position() = $_i])"!][!ENDIF!][!//
  [!IF "$g_FfIsDef_RecSizeUds != 'true'"!][!VAR "_flds" = "concat($_flds, node:when($_flds != '', ', ', ''), text:split($g_FfCol_RecSizeUds, '|')[position() = $_i])"!][!ENDIF!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"$_flds"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "num:i($g_IndAttrCount) > 0"!][!//
/**********************************************************************************************************************
  Dem_Cfg_IndicatorAttributeTable
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_IndicatorAttributeTableType, DEM_CONST) Dem_Cfg_IndicatorAttributeTable[[!"$g_IndAttrCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_IndAttrCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_IndAttrCount), ',', ' ')"!][!//
  { /* [!"num:i($_i - 1)"!] */ [!"text:split($g_IndAttrCol_Behav, '|')[position() = $_i]"!], [!"text:split($g_IndAttrCol_Id, '|')[position() = $_i]"!] }[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Dem_Cfg_InitMonitorForEvent
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_InitMonitorForEventFPtrType, DEM_CONST) Dem_Cfg_InitMonitorForEvent[[!"$g_InitMonCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_InitMonCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_InitMonCount), ',', ' ')"!][!//
  /* [!"num:i($_i - 1)"!] */ [!"text:split($g_InitMonList, '|')[position() = $_i]"!][!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_MemoryEntryInit
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_PrimaryEntryType, DEM_CONST) Dem_Cfg_MemoryEntryInit = { 0 };  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "num:i($g_NvTotalCount) > 0"!][!//
/**********************************************************************************************************************
  Dem_Cfg_NvBlockDataPtr
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_NvDataPtrType, DEM_CONST) Dem_Cfg_NvBlockDataPtr[[!"$g_NvTotalCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_NvTotalCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_NvTotalCount), ',', ' ')"!][!//
  /* [!"num:i($_i - 1)"!] */ (Dem_NvDataPtrType) [!"text:split($g_NvDataPtrList, '|')[position() = $_i]"!] /* PRQA S 0310 */ /* MD_DEM_11.4_nvm */[!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_NvBlockDataSize
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_16
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_NvBlockDataSizeType, DEM_CONST) Dem_Cfg_NvBlockDataSize[[!"$g_NvTotalCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_NvTotalCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_NvTotalCount), ',', ' ')"!][!//
  /* [!"num:i($_i - 1)"!] */ (Dem_Cfg_NvBlockDataSizeType) [!"text:split($g_NvDataSizeList, '|')[position() = $_i]"!][!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_16
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_NvBlockId
**********************************************************************************************************************/
#define DEM_START_SEC_CONST_16
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Dem_Cfg_NvBlockIdType, DEM_CONST) Dem_Cfg_NvBlockId[[!"$g_NvTotalCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!FOR "_i" = "1" TO "num:i($g_NvTotalCount)"!][!//
  [!VAR "_comma" = "node:when($_i < num:i($g_NvTotalCount), ',', ' ')"!][!//
  /* [!"num:i($_i - 1)"!] */ [!"text:split($g_NvIdSymList, '|')[position() = $_i]"!][!"$_comma"!]
[!ENDFOR!][!//
};
#define DEM_STOP_SEC_CONST_16
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Dem_Cfg_AdminData
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_AdminDataType, DEM_NVM_DATA_NO_INIT) Dem_Cfg_AdminData;  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_ClearDTCTable
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_ClearDTC_DataType, DEM_VAR_NO_INIT) Dem_Cfg_ClearDTCTable[[!"$g_ClientCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_CommitBuffer
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_CommitBufferType, DEM_VAR_NO_INIT) Dem_Cfg_CommitBuffer;  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* PRQA S 0759 */  /* MD_MSR_Union */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_DTCSelectorTable
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_DTCSelector_DataType, DEM_VAR_NO_INIT) Dem_Cfg_DTCSelectorTable[[!"$g_ClientCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_EnableConditionFulfilled
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_EnableConditionFulfilledType, DEM_VAR_NO_INIT) Dem_Cfg_EnableConditionFulfilled[[!"$g_EnableCondAllCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* PRQA S 0777 */  /* MD_MSR_Rule5.1 */
#define DEM_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_EnableConditionGroupCounter
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_EnableConditionGroupCounterType, DEM_VAR_NO_INIT) Dem_Cfg_EnableConditionGroupCounter[[!"num:i($g_EnCondGrpCount + 1)"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* PRQA S 0777 */  /* MD_MSR_Rule5.1 */
#define DEM_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_EnableConditionGroupState
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
volatile VAR(Dem_Cfg_EnableConditionGroupStateType, DEM_VAR_NO_INIT) Dem_Cfg_EnableConditionGroupState[[!"num:i($g_EnCondGrpCount + 1)"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* PRQA S 0777 */  /* MD_MSR_Rule5.1 */
#define DEM_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_EventDataCommitNumber
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
volatile VAR(Dem_Cfg_EventDataCommitNumberType, DEM_VAR_NO_INIT) Dem_Cfg_EventDataCommitNumber[[!"$g_TotalEventCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_EventInternalStatus
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
volatile VAR(Dem_Event_InternalStatusType, DEM_VAR_NO_INIT) Dem_Cfg_EventInternalStatus[[!"$g_TotalEventCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_ExtendedDataRecordIteratorTable
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_ExtendedDataRecordIterator_FilterType, DEM_VAR_NO_INIT) Dem_Cfg_ExtendedDataRecordIteratorTable[[!"$g_ClientCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* PRQA S 0777 */  /* MD_MSR_Rule5.1 */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_FilterInfoTable
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_FilterData_InfoType, DEM_VAR_NO_INIT) Dem_Cfg_FilterInfoTable[[!"$g_ClientCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_FreezeFrameIteratorTable
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_FreezeFrameIterator_FilterType, DEM_VAR_NO_INIT) Dem_Cfg_FreezeFrameIteratorTable[[!"$g_ClientCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* PRQA S 0777 */  /* MD_MSR_Rule5.1 */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_MemoryCurrentCount
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_MemoryCurrentCountType, DEM_VAR_NO_INIT) Dem_Cfg_MemoryCurrentCount[1];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "num:i($g_NvTotalCount) > 0"!][!//
/**********************************************************************************************************************
  Dem_Cfg_MemoryStatus
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_MemoryStatusType, DEM_VAR_NO_INIT) Dem_Cfg_MemoryStatus[[!"$g_MemStatusCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Dem_Cfg_PrimaryChronology
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_EntryIndexType, DEM_VAR_NO_INIT) Dem_Cfg_PrimaryChronology[[!"$g_PrimaryChronoCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!FOR "_pi" = "0" TO "num:i($g_PrimaryMemSize - 1)"!][!//
/**********************************************************************************************************************
  Dem_Cfg_PrimaryEntry_[!"$_pi"!]
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_PrimaryEntryType, DEM_NVM_DATA_NO_INIT) Dem_Cfg_PrimaryEntry_[!"$_pi"!];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDFOR!][!//
/**********************************************************************************************************************
  Dem_Cfg_ReadoutBuffer
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_ReadoutBufferEntryType, DEM_VAR_NO_INIT) Dem_Cfg_ReadoutBuffer[[!"$g_ClientCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_ReportedEventsOfFilter
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_ReportedEventsType, DEM_VAR_NO_INIT) Dem_Cfg_ReportedEventsOfFilter[[!"$g_ClientCount"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "num:i($g_EvtIndCount) > 0"!][!//
/**********************************************************************************************************************
  Dem_Cfg_RequestedEventIndicatorBits
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_32
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_RequestedEventIndicatorBitsType, DEM_VAR_NO_INIT) Dem_Cfg_RequestedEventIndicatorBits[[!"$g_RequestedIndBitsWords"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* PRQA S 0777 */  /* MD_MSR_Rule5.1 */
#define DEM_STOP_SEC_VAR_NO_INIT_32
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Dem_Cfg_RequestedIndicatorAttributes
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_EventIndicatorAttributeBitFieldType, DEM_VAR_NO_INIT) Dem_Cfg_RequestedIndicatorAttributes;  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* PRQA S 0777 */  /* MD_MSR_Rule5.1 */
#define DEM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!LOOP "text:split($g_SatNames, '|')"!][!//
[!IF ". != ''"!][!//
/**********************************************************************************************************************
  Dem_Cfg_SatelliteInfo[!"."!]
**********************************************************************************************************************/
#define DEM_START_SEC_[!"text:toupper(.)"!]_VAR_CLEARED_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_SatelliteInfoType[!"."!], DEM_VAR_CLEARED) Dem_Cfg_SatelliteInfo[!"."!];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* PRQA S 0777 */  /* MD_MSR_Rule5.1 */
#define DEM_STOP_SEC_[!"text:toupper(.)"!]_VAR_CLEARED_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!ENDLOOP!][!//
/**********************************************************************************************************************
  Dem_Cfg_StatusData
**********************************************************************************************************************/
#define DEM_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(Dem_Cfg_StatusDataType, DEM_NVM_DATA_NO_INIT) Dem_Cfg_StatusData;  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
#define DEM_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "Dem_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */


/**********************************************************************************************************************
  END OF FILE: Dem_Lcfg.c
**********************************************************************************************************************/
