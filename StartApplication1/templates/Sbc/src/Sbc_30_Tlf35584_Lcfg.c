[!SELECT "as:modconf('Sbc')[1]"!][!//
[!INCLUDE "Sbc_30_Tlf35584_Common.m"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: Sbc_30_Tlf35584_Lcfg.c
 *            Module: Sbc
 *         Generator: AUTOSAR BSW Configurator (EB Template)
 *********************************************************************************************************************/

/**********************************************************************************************************************
  INCLUDES
**********************************************************************************************************************/
#define SBC_30_TLF35584_LCFG
#define SBC_INTERNAL
#define SBC_30_TLF35584_INTERNAL

#include "Sbc_30_Tlf35584_Cfg.h"

/**********************************************************************************************************************
  LOCAL CONSTANT MACROS
**********************************************************************************************************************/

/**********************************************************************************************************************
  LOCAL FUNCTION MACROS
**********************************************************************************************************************/

/**********************************************************************************************************************
  LOCAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/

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
[!IF "$hasCanTrcv = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_CanTrcvConfig
**********************************************************************************************************************/
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_CanTrcvConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvConfig[[!"$totalCanTrcv"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "trcvIdx" = "num:i(0)"!][!//
[!VAR "pnCursor" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!LOOP "SbcCanTrcvPeripheral/*"!][!//
[!VAR "pnIdxStr" = "'SBC_30_TLF35584_NO_CANTRCVPNCONFIGIDXOFCANTRCVCONFIG'"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork)"!][!//
[!VAR "pnIdxStr" = "concat($pnCursor, 'u')"!][!//
[!VAR "pnCursor" = "num:i($pnCursor + 1)"!][!//
[!ENDIF!][!//
  { /* [!"$trcvIdx"!] */ 2u[!IF "$hasCanTrcvPn = 'true'"!], [!"$pnIdxStr"!][!ENDIF!] }[!IF "num:i($trcvIdx + 1) < $totalCanTrcv"!],[!ENDIF!]  /* [[!"@name"!]] */
[!VAR "trcvIdx" = "num:i($trcvIdx + 1)"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$hasCanTrcvPn = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_CanTrcvPnConfig
**********************************************************************************************************************/
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_CanTrcvPnConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvPnConfig[[!"$totalCanTrcvPn"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "pnIdx" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!LOOP "SbcCanTrcvPeripheral/*"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork)"!][!//
[!VAR "pnStart" = "num:i($pnIdx * 8)"!][!//
[!VAR "pnEnd" = "num:i($pnStart + 8)"!][!//
[!VAR "pnBaud" = "num:i(0)"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvBaudRate)"!][!VAR "pnBaud" = "num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvBaudRate)"!][!ENDIF!][!//
[!VAR "pnExt" = "'FALSE'"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvPnCanIdIsExtended) and SbcCanTrcvPartialNetwork/SbcCanTrcvPnCanIdIsExtended = 'true'"!][!VAR "pnExt" = "'TRUE'"!][!ENDIF!][!//
[!VAR "pnEn" = "'FALSE'"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvPnEnabled) and SbcCanTrcvPartialNetwork/SbcCanTrcvPnEnabled = 'true'"!][!VAR "pnEn" = "'TRUE'"!][!ENDIF!][!//
[!VAR "pnDlc" = "num:i(0)"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameDlc)"!][!VAR "pnDlc" = "num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameDlc)"!][!ENDIF!][!//
[!VAR "pnMask" = "num:i(0)"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanIdMask)"!][!VAR "pnMask" = "num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanIdMask)"!][!ENDIF!][!//
[!VAR "pnId" = "num:i(0)"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanId)"!][!VAR "pnId" = "num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameCanId)"!][!ENDIF!][!//
[!CALL "FmtHex", "val"="$pnDlc", "width"="$pnDlcWidth"!][!VAR "pnDlcHex" = "$hexOut"!][!//
[!CALL "FmtHex", "val"="$pnMask", "width"="$pnMaskWidth"!][!VAR "pnMaskHex" = "$hexOut"!][!//
[!CALL "FmtHex", "val"="$pnId", "width"="$pnIdWidth"!][!VAR "pnIdHex" = "$hexOut"!][!//
  { /* [!"$pnIdx"!] */ [!"$pnBaud"!]u, [!"$pnEnd"!]u, 8u, [!"$pnStart"!]u, [!"$pnExt"!], [!"$pnEn"!], [!"$pnDlcHex"!], [!"$pnMaskHex"!], [!"$pnIdHex"!] }[!IF "num:i($pnIdx + 1) < $totalCanTrcvPn"!],[!ENDIF!]  /* [[!"@name"!]] */
[!VAR "pnIdx" = "num:i($pnIdx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Sbc_30_Tlf35584_CanTrcvPnConfigData
**********************************************************************************************************************/
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_CanTrcvPnConfigDataType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvPnConfigData[[!"$totalCanTrcvPnData"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "dataIdx" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!LOOP "SbcCanTrcvPeripheral/*"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork)"!][!//
[!FOR "byteIdx" = "num:i(0)" TO "num:i(7)"!][!//
[!VAR "byteVal" = "num:i(0)"!][!//
[!LOOP "SbcCanTrcvPartialNetwork/SbcCanTrcvPnFrameDataMaskSpec/*"!][!//
[!IF "num:i(SbcCanTrcvPnFrameDataMaskIndex) = $byteIdx"!][!//
[!VAR "byteVal" = "num:i(SbcCanTrcvPnFrameDataMask)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "FmtHex", "val"="$byteVal", "width"="2"!][!//
  { /* [!"$dataIdx"!] */ [!"$hexOut"!] }[!IF "num:i($dataIdx + 1) < $totalCanTrcvPnData"!],[!ENDIF!]
[!VAR "dataIdx" = "num:i($dataIdx + 1)"!][!//
[!ENDFOR!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  Sbc_30_Tlf35584_CanTrcvPnLlConfig
**********************************************************************************************************************/
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_CanTrcvPnLlConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvPnLlConfig[[!"$totalCanTrcvPn"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "llIdx" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!LOOP "SbcCanTrcvPeripheral/*"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork)"!][!//
[!VAR "pnBaud" = "num:i(0)"!][!//
[!IF "node:exists(SbcCanTrcvPartialNetwork/SbcCanTrcvBaudRate)"!][!VAR "pnBaud" = "num:i(SbcCanTrcvPartialNetwork/SbcCanTrcvBaudRate)"!][!ENDIF!][!//
[!CALL "CalcCanTrcvDataRateReg", "baud"="$pnBaud"!][!//
[!CALL "FmtHex", "val"="$dataRateReg", "width"="2"!][!//
  { /* [!"$llIdx"!] */ [!"$hexOut"!] }[!IF "num:i($llIdx + 1) < $totalCanTrcvPn"!],[!ENDIF!]
[!VAR "llIdx" = "num:i($llIdx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!ENDIF!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_DeviceConfiguration
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_DeviceConfiguration
  \brief  Stores general information about one device.
  \details
  Element              Description
  CtrlLoopMaxCycles    Number of cycles after hardware-dependent loop timeout occurs.
  NumberOfCanTrcv      Specifies the number of CAN Transceivers that are used on this device
  NumberOfLinTrcv      Specifies the number of LIN Transceivers that are used on this device
  NumberOfWdg          Specifies the number of Watchdogs that are used on this device
[!IF "$useDio = 'true'"!][!//
  WaitLoopCycles       Number of cycles to wait until the WDI high level is sampled by the device.
[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
  WdgConfigEndIdx      the end index of the 0:n relation pointing to Sbc_30_Tlf35584_WdgConfig
  WdgConfigStartIdx    the start index of the 0:n relation pointing to Sbc_30_Tlf35584_WdgConfig
[!ENDIF!][!//
  WuSrcPor             The wakeup source that is used to notify power-on wakeup events
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_DeviceConfigurationType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_DeviceConfiguration[[!"$numDevices"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    [!IF "$hasCanTrcv = 'true'"!]CanTrcvConfigEndIdx  CanTrcvConfigStartIdx  [!ENDIF!]CtrlLoopMaxCycles  NumberOfCanTrcv  NumberOfLinTrcv  NumberOfWdg  [!IF "$useDio = 'true'"!]WaitLoopCycles  [!ENDIF!][!IF "$hasWdg = 'true'"!]WdgConfigEndIdx  WdgConfigStartIdx  [!ENDIF!]WuSrcPor        Comment */
[!VAR "devIdx" = "num:i(0)"!][!//
[!VAR "wdgCursor" = "num:i(0)"!][!//
[!VAR "canCursor" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!VAR "ctrlLoop" = "num:i(0)"!][!//
[!IF "node:exists(SbcCtrlLoopMaxCycles)"!][!VAR "ctrlLoop" = "num:i(SbcCtrlLoopMaxCycles)"!][!ENDIF!][!//
[!VAR "nCan" = "num:i(count(SbcCanTrcvPeripheral/*))"!][!//
[!VAR "nLin" = "num:i(count(SbcLinTrcvPeripheral/*))"!][!//
[!VAR "nWdg" = "num:i(count(SbcWatchdogPeripheral/*))"!][!//
[!VAR "waitLoop" = "num:i(0)"!][!//
[!IF "node:exists(SbcDeviceAccess/SbcDioAccess/SbcWaitLoopCycles)"!][!VAR "waitLoop" = "num:i(SbcDeviceAccess/SbcDioAccess/SbcWaitLoopCycles)"!][!ENDIF!][!//
[!VAR "canStartStr" = "'SBC_30_TLF35584_NO_CANTRCVCONFIGSTARTIDXOFDEVICECONFIGURATION'"!][!//
[!VAR "canEndStr" = "'SBC_30_TLF35584_NO_CANTRCVCONFIGENDIDXOFDEVICECONFIGURATION'"!][!//
[!IF "$nCan > 0"!][!//
[!VAR "canStartStr" = "concat($canCursor, 'u')"!][!//
[!VAR "canEndStr" = "concat(num:i($canCursor + $nCan), 'u')"!][!//
[!VAR "canCursor" = "num:i($canCursor + $nCan)"!][!//
[!ENDIF!][!//
[!VAR "wdgStartStr" = "'SBC_30_TLF35584_NO_WDGCONFIGSTARTIDXOFDEVICECONFIGURATION'"!][!//
[!VAR "wdgEndStr" = "'SBC_30_TLF35584_NO_WDGCONFIGENDIDXOFDEVICECONFIGURATION'"!][!//
[!IF "$nWdg > 0"!][!//
[!VAR "wdgStartStr" = "concat($wdgCursor, 'u')"!][!//
[!VAR "wdgEndStr" = "concat(num:i($wdgCursor + $nWdg), 'u')"!][!//
[!VAR "wdgCursor" = "num:i($wdgCursor + $nWdg)"!][!//
[!ENDIF!][!//
[!VAR "wuVal" = "num:i(0)"!][!//
[!IF "node:exists(SbcPorWakeupSourceRef) and node:refvalid(SbcPorWakeupSourceRef) = 'true'"!][!//
[!VAR "wuId" = "num:i(node:ref(SbcPorWakeupSourceRef)/EcuMWakeupSourceId)"!][!//
[!CALL "Pow2", "exp"="$wuId"!][!//
[!VAR "wuVal" = "$pow2Out"!][!//
[!ENDIF!][!//
[!CALL "FmtHex", "val"="$wuVal", "width"="$wuSrcPorWidth"!][!//
  { /*     [!"$devIdx"!] */ [!IF "$hasCanTrcv = 'true'"!][!"$canEndStr"!], [!"$canStartStr"!], [!ENDIF!][!"$ctrlLoop"!]u, [!"$nCan"!]u, [!"$nLin"!]u, [!"$nWdg"!]u, [!IF "$useDio = 'true'"!][!"$waitLoop"!]u, [!ENDIF!][!IF "$hasWdg = 'true'"!][!"$wdgEndStr"!], [!"$wdgStartStr"!], [!ENDIF!][!"$hexOut"!] }[!IF "num:i($devIdx + 1) < $numDevices"!],[!ENDIF!]   /* [[!"@name"!]] */
[!VAR "devIdx" = "num:i($devIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$hasDioChl = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_DioChannel
**********************************************************************************************************************/
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_DioChannelType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_DioChannel[[!"$numDevices"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
[!VAR "devIdx" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!VAR "curDevName" = "string(@name)"!][!//
  { /*     [!"$devIdx"!] */ [!//
[!VAR "cIdx" = "num:i(0)"!][!//
[!LOOP "text:split($dioChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
[!VAR "wantChl" = "string(.)"!][!//
[!VAR "dioSym" = "'0u'"!][!//
[!LOOP "as:modconf('Sbc')[1]/SbcDevice/*[node:name(.) = $curDevName]/SbcDeviceAccess/SbcDioAccess/SbcDioChannel/*"!][!//
[!IF "string(@name) = $wantChl and node:exists(SbcDioChannelRef) and node:refvalid(SbcDioChannelRef) = 'true'"!][!//
[!VAR "dioSym" = "concat('DioConf_DioChannel_', node:name(node:ref(SbcDioChannelRef)))"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$cIdx > 0"!], [!ENDIF!][!"$dioSym"!][!//
[!VAR "cIdx" = "num:i($cIdx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
 }[!IF "num:i($devIdx + 1) < $numDevices"!],[!ENDIF!]
[!VAR "devIdx" = "num:i($devIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_InitConfig
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_InitConfig
  \details
  Element     Description
  SYSPCFG1    A byte value that is used by the driver to configure the SYSPCFG1 register in Sbc initialization sequence.
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_InitConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_InitConfig[[!"$numDevices"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    SYSPCFG1 */
[!VAR "devIdx" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!CALL "CalcSyspcfg1"!][!//
[!CALL "FmtHex", "val"="$regSyspcfg1", "width"="2"!][!//
  { /*     [!"$devIdx"!] */    [!"$hexOut"!] }[!IF "num:i($devIdx + 1) < $numDevices"!],[!ENDIF!]
[!VAR "devIdx" = "num:i($devIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$hasSpiChl = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_SpiChannel
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_SpiChannel
  \details
  Element                    Description
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
  SbcSpiChl_[!"."!]    Spi Channel to access SbcDevice 0
[!ENDIF!][!//
[!ENDLOOP!][!//
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_SpiChannelType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_SpiChannel[[!"$numDevices"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    SbcSpiChl_SbcSpiChannel         */
[!VAR "devIdx" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!VAR "curDevName" = "string(@name)"!][!//
  { /*     [!"$devIdx"!] */ [!//
[!VAR "cIdx" = "num:i(0)"!][!//
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
[!VAR "wantChl" = "string(.)"!][!//
[!VAR "spiChlSym" = "'0u'"!][!//
[!LOOP "as:modconf('Sbc')[1]/SbcDevice/*[node:name(.) = $curDevName]/SbcDeviceAccess/SbcDeviceAccessInterface/SbcSpiAccess/SbcSpiChannel/*"!][!//
[!IF "string(@name) = $wantChl and node:exists(SbcSpiChannelRef) and node:refvalid(SbcSpiChannelRef) = 'true'"!][!//
[!VAR "spiChlSym" = "concat('SpiConf_SpiChannel_', node:name(node:ref(SbcSpiChannelRef)))"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$cIdx > 0"!], [!ENDIF!][!"$spiChlSym"!][!//
[!VAR "cIdx" = "num:i($cIdx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
 }[!IF "num:i($devIdx + 1) < $numDevices"!],[!ENDIF!]
[!VAR "devIdx" = "num:i($devIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_SpiSequence
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_SpiSequence
  \details
  Element                     Description
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
  SbcSpiSeq_[!"."!]    Spi Sequence to access SbcDevice 0
[!ENDIF!][!//
[!ENDLOOP!][!//
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_SpiSequenceType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_SpiSequence[[!"$numDevices"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    SbcSpiSeq_SbcSpiSequence                 */
[!VAR "devIdx" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!VAR "curDevName" = "string(@name)"!][!//
  { /*     [!"$devIdx"!] */ [!//
[!VAR "cIdx" = "num:i(0)"!][!//
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
[!VAR "wantSeq" = "string(.)"!][!//
[!VAR "spiSeqSym" = "'0u'"!][!//
[!LOOP "as:modconf('Sbc')[1]/SbcDevice/*[node:name(.) = $curDevName]/SbcDeviceAccess/SbcDeviceAccessInterface/SbcSpiAccess/SbcSpiSequence/*"!][!//
[!IF "string(@name) = $wantSeq and node:exists(SbcSpiSequenceRef) and node:refvalid(SbcSpiSequenceRef) = 'true'"!][!//
[!VAR "spiSeqSym" = "concat('SpiConf_SpiSequence_', node:name(node:ref(SbcSpiSequenceRef)))"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$cIdx > 0"!], [!ENDIF!][!"$spiSeqSym"!][!//
[!VAR "cIdx" = "num:i($cIdx + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
 }[!IF "num:i($devIdx + 1) < $numDevices"!],[!ENDIF!]
[!VAR "devIdx" = "num:i($devIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_SupplyConfig
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_SupplyConfig
  \details
  Element            Description
  DEVCTRLnormal      A byte value that is used by the driver to configure the DEVCTRL register for SBC_SYS_NORMAL.
  DEVCTRLstandby     A byte value that is used by the driver to configure the DEVCTRL register for SBC_SYS_STANDBY.
  SYSPCFG0normal     A byte value that is used by the driver to configure the SYSPCFG0 register for SBC_SYS_NORMAL.
  SYSPCFG0sleep      A byte value that is used by the driver to configure the SYSPCFG0 register for SBC_SYS_SLEEP.
  SYSPCFG0standby    A byte value that is used by the driver to configure the SYSPCFG0 register for SBC_SYS_STANDBY.
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_SupplyConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_SupplyConfig[[!"$numDevices"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    DEVCTRLnormal  DEVCTRLstandby  SYSPCFG0normal  SYSPCFG0sleep  SYSPCFG0standby */
[!VAR "devIdx" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!VAR "dcNormHex" = "'0x00u'"!][!//
[!VAR "dcStbyHex" = "'0x00u'"!][!//
[!VAR "sp0NormHex" = "'0x00u'"!][!//
[!VAR "sp0SleepHex" = "'0x00u'"!][!//
[!VAR "sp0StbyHex" = "'0x00u'"!][!//
[!SELECT "SbcSystemConfig/SbcEnableSupplyNormal"!][!//
[!CALL "CalcSupplyDevctrl"!][!CALL "FmtHex", "val"="$regDevctrl", "width"="2"!][!VAR "dcNormHex" = "$hexOut"!][!//
[!CALL "CalcSupplySyspcfg0"!][!CALL "FmtHex", "val"="$regSyspcfg0", "width"="2"!][!VAR "sp0NormHex" = "$hexOut"!][!//
[!ENDSELECT!][!//
[!SELECT "SbcSystemConfig/SbcEnableSupplyStandby"!][!//
[!CALL "CalcSupplyDevctrl"!][!CALL "FmtHex", "val"="$regDevctrl", "width"="2"!][!VAR "dcStbyHex" = "$hexOut"!][!//
[!CALL "CalcSupplySyspcfg0"!][!CALL "FmtHex", "val"="$regSyspcfg0", "width"="2"!][!VAR "sp0StbyHex" = "$hexOut"!][!//
[!ENDSELECT!][!//
[!SELECT "SbcSystemConfig/SbcEnableSupplySleep"!][!//
[!CALL "CalcSupplySyspcfg0"!][!CALL "FmtHex", "val"="$regSyspcfg0", "width"="2"!][!VAR "sp0SleepHex" = "$hexOut"!][!//
[!ENDSELECT!][!//
  { /*     [!"$devIdx"!] */         [!"$dcNormHex"!],          [!"$dcStbyHex"!],          [!"$sp0NormHex"!],         [!"$sp0SleepHex"!],           [!"$sp0StbyHex"!] }[!IF "num:i($devIdx + 1) < $numDevices"!],[!ENDIF!]
[!VAR "devIdx" = "num:i($devIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$hasWdg = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_WdgConfig
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_WdgConfig
  \brief  Stores information about the watchdog.
  \details
  Element        Description
[!IF "$hasFwdWdg = 'true'"!][!//
  FWDCFGfast     A byte value that is used by the driver to configure the register FWDCFG for SBC_WDG_MODE_FAST.
  FWDCFGslow     A byte value that is used by the driver to configure the register FWDCFG for SBC_WDG_MODE_SLOW.
[!ENDIF!][!//
  WDCFG0         A byte value that is used by the driver to configure the register WDCFG0.
  WDCFG1         A byte value that is used by the driver to configure the register WDCFG1.
[!IF "$hasWwdWdg = 'true'"!][!//
  WwdCfg0Fast    A byte value that is used by the driver to configure the register WWDCFG0 for SBC_WDG_MODE_FAST.
  WwdCfg0Slow    A byte value that is used by the driver to configure the register WWDCFG0 for SBC_WDG_MODE_SLOW.
  WwdCfg1Fast    A byte value that is used by the driver to configure the register WWDCFG1 for SBC_WDG_MODE_FAST.
  WwdCfg1Slow    A byte value that is used by the driver to configure the register WWDCFG1 for SBC_WDG_MODE_SLOW.
[!ENDIF!][!//
  WdgInitMode    Stores the mode of the watchdog that is set during the initialization.
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(Sbc_30_Tlf35584_WdgConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_WdgConfig[[!"$totalWdg"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    [!IF "$hasFwdWdg = 'true'"!]FWDCFGfast  FWDCFGslow  [!ENDIF!]WDCFG0  WDCFG1  [!IF "$hasWwdWdg = 'true'"!]WwdCfg0Fast  WwdCfg0Slow  WwdCfg1Fast  WwdCfg1Slow  [!ENDIF!]WdgInitMode              Comment                             Referable Keys */
[!VAR "wdgIdx" = "num:i(0)"!][!//
[!LOOP "SbcDevice/*"!][!//
[!VAR "devName" = "string(@name)"!][!//
[!VAR "devDio" = "'false'"!][!//
[!IF "node:exists(SbcDeviceAccess/SbcDioAccess)"!][!VAR "devDio" = "'true'"!][!ENDIF!][!//
[!LOOP "SbcWatchdogPeripheral/*"!][!//
[!CALL "CalcWdgRegs", "devHasDio"="$devDio"!][!//
[!CALL "FmtHex", "val"="$regFwdFast", "width"="2"!][!VAR "fwdFastHex" = "$hexOut"!][!//
[!CALL "FmtHex", "val"="$regFwdSlow", "width"="2"!][!VAR "fwdSlowHex" = "$hexOut"!][!//
[!CALL "FmtHex", "val"="$regWdcfg0", "width"="2"!][!VAR "wdcfg0Hex" = "$hexOut"!][!//
[!CALL "FmtHex", "val"="$regWdcfg1", "width"="2"!][!VAR "wdcfg1Hex" = "$hexOut"!][!//
[!CALL "FmtHex", "val"="$regWwd0Fast", "width"="2"!][!VAR "wwd0FastHex" = "$hexOut"!][!//
[!CALL "FmtHex", "val"="$regWwd0Slow", "width"="2"!][!VAR "wwd0SlowHex" = "$hexOut"!][!//
[!CALL "FmtHex", "val"="$regWwd1Fast", "width"="2"!][!VAR "wwd1FastHex" = "$hexOut"!][!//
[!CALL "FmtHex", "val"="$regWwd1Slow", "width"="2"!][!VAR "wwd1SlowHex" = "$hexOut"!][!//
  { /*     [!"$wdgIdx"!] */ [!IF "$hasFwdWdg = 'true'"!][!"$fwdFastHex"!], [!"$fwdSlowHex"!], [!ENDIF!][!"$wdcfg0Hex"!],  [!"$wdcfg1Hex"!], [!IF "$hasWwdWdg = 'true'"!]      [!"$wwd0FastHex"!],       [!"$wwd0SlowHex"!],       [!"$wwd1FastHex"!],       [!"$wwd1SlowHex"!], [!ENDIF!][!"$wdgInitModeStr"!] }[!IF "num:i($wdgIdx + 1) < $totalWdg"!],[!ENDIF!]   /* [[!"@name"!]] */  /* [/ActiveEcuC/Sbc/[!"$devName"!]] */
[!VAR "wdgIdx" = "num:i($wdgIdx + 1)"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
};
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//


/**********************************************************************************************************************
  LOCAL FUNCTION PROTOTYPES
**********************************************************************************************************************/

/**********************************************************************************************************************
  LOCAL FUNCTIONS
**********************************************************************************************************************/

/**********************************************************************************************************************
  GLOBAL FUNCTIONS
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTIONS
**********************************************************************************************************************/


/**********************************************************************************************************************
  END OF FILE: Sbc_30_Tlf35584_Lcfg.c ; Generated with Version 1.06.00
**********************************************************************************************************************/
[!ENDSELECT!][!//
