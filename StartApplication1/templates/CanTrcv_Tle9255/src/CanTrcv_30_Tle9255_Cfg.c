[!SELECT "as:modconf('CanTrcv')[1]"!][!//
[!INCLUDE "CanTrcv_Tle9255_Common.m"!][!//
[!INCLUDE "CanTrcv_Tle9255_Spi.m"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: CanTrcv_30_Tle9255_Cfg.c
 *            Module: CanTrcv
 *         Generator: AUTOSAR BSW Configurator (EB Template)
 *********************************************************************************************************************/

/* PRQA S 0777 EOF */ /* MD_MSR_Rule5.1 */
/* PRQA S 0779 EOF */ /* MD_MSR_Rule5.2 */

/**********************************************************************************************************************
  INCLUDES
**********************************************************************************************************************/
#include "CanTrcv_30_Tle9255.h"

/**********************************************************************************************************************
  VERSION DEFINES (Adapted with: ESCAN00086365)
**********************************************************************************************************************/
#if (DRVTRANS_CAN_30_TLE9255_GENTOOL_CFG5_MAJOR_VERSION != 0x01u)
# error "CanTrcv_30_30_Tle9255_Cfg.c : Incompatible DRVTRANS_30_TLE9255_GENTOOL_CFG5_MAJOR_VERSION in generated File!"
#endif

#if (DRVTRANS_CAN_30_TLE9255_GENTOOL_CFG5_MINOR_VERSION != 0x01u)
# error "CanTrcv_30_30_Tle9255_Cfg.c : Incompatible DRVTRANS_30_TLE9255_GENTOOL_CFG5_MINOR_VERSION in generated File!"
#endif

#if (DRVTRANS_CAN_30_TLE9255_GENTOOL_CFG5_PATCH_VERSION != 0x00u)
# error "CanTrcv_30_30_Tle9255_Cfg.c : Incompatible DRVTRANS_30_TLE9255_GENTOOL_CFG5_PATCH_VERSION in generated File!"
#endif


/**********************************************************************************************************************
    ADDITIONAL (HW SPECIFIC)
**********************************************************************************************************************/

[!IF "$spiAccessSync = 'STD_OFF'"!][!//
/* -----------------------------------------------------------------------------
    &&&~ SPI Indications
 ----------------------------------------------------------------------------- */

#define CANTRCV_30_TLE9255_START_SEC_CODE
/* PRQA S 5087 1 */ /* MD_MSR_19.1 */
#include "MemMap.h"

[!LOOP "$channels"!][!//
FUNC(void, CANTRCV_30_TLE9255_CODE) CanTrcv_30_Tle9255_SpiIndicationN_[!"node:name(.)"!](void)
{
  CanTrcv_30_Tle9255_SpiIndication(CanTrcv_30_Tle9255_[!"node:name(.)"!]);
}


FUNC(void, CANTRCV_30_TLE9255_CODE) CanTrcv_30_Tle9255_SpiIndicationM_[!"node:name(.)"!](void)
{
  CanTrcv_30_Tle9255_SpiIndication(CanTrcv_30_Tle9255_[!"node:name(.)"!]);
}


FUNC(void, CANTRCV_30_TLE9255_CODE) CanTrcv_30_Tle9255_SpiIndicationL_[!"node:name(.)"!](void)
{
  CanTrcv_30_Tle9255_SpiIndication(CanTrcv_30_Tle9255_[!"node:name(.)"!]);
}

[!ENDLOOP!][!//
#define CANTRCV_30_TLE9255_STOP_SEC_CODE
/* PRQA S 5087 1 */ /* MD_MSR_19.1 */
#include "MemMap.h"
[!ENDIF!][!//


/**********************************************************************************************************************
  ComStackLib
**********************************************************************************************************************/
/**********************************************************************************************************************
  LOCAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: LOCAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: LOCAL DATA TYPES AND STRUCTURES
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
[!IF "$useIcu = 'STD_ON'"!][!//
/**********************************************************************************************************************
  CanTrcv_30_Tle9255_Channel
**********************************************************************************************************************/
#define CANTRCV_30_TLE9255_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_ChannelType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_Channel[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     IcuChannelOfChannel                 IcuChannelSetOfChannel */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  [!IF "node:exists(CanTrcvIcuChannelRef) and node:refvalid(CanTrcvIcuChannelRef) = 'true'"!][!//
    [!VAR "icuSym" = "concat('IcuConf_IcuChannel_', node:name(node:ref(CanTrcvIcuChannelRef)))"!][!//
    [!VAR "icuSet" = "'TRUE'"!][!//
  [!ELSE!][!//
  [!VAR "icuSym" = "'(Icu_ChannelType) 0xFFFFFFFFu'"!][!//
    [!VAR "icuSet" = "'FALSE'"!][!//
  [!ENDIF!][!//
  { /* [!"$chIdx"!] */ [!"$icuSym"!], [!"$icuSet"!] }[!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  CanTrcv_30_Tle9255_ChannelUsed
**********************************************************************************************************************/
#define CANTRCV_30_TLE9255_START_SEC_CONST_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_ChannelUsedType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_ChannelUsed[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     ChannelUsed  */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  /* [!"$chIdx"!] */ [!IF "CanTrcvChannelUsed = 'false'"!]FALSE[!ELSE!]TRUE[!ENDIF!][!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  CanTrcv_30_Tle9255_PnCfg
**********************************************************************************************************************/
/** 
  \var    CanTrcv_30_Tle9255_PnCfg
  \details
  Element       Description
  Baudrate      Baudrate register
  CanId0        CAN identifier register 0 [Std: don't care, Ext: ID07..ID00]
  CanId1        CAN identifier register 1 [Std: don't care, Ext: ID15..ID08]
  CanId2        CAN identifier register 2 [Std: ID05..ID00: Ext: ID23..ID16]
  CanId3        CAN identifier register 3 [Std: ID10..ID06, Ext: ID28..ID24]
  CanIdMask0    CAN identifier mask register 0 [Std: don't care, Ext: ID07..ID00]
  CanIdMask1    CAN identifier mask register 1 [Std: don't care, Ext: ID15..ID08]
  CanIdMask2    CAN identifier mask register 2 [Std: ID05..ID00: Ext: ID23..ID16]
  CanIdMask3    CAN identifier mask register 3 [Std: ID10..ID06, Ext: ID28..ID24]
  DlcControl    DLC control register
*/ 
#define CANTRCV_30_TLE9255_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_PnCfgType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_PnCfg[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    Baudrate                       CanId0                               CanId1  CanId2  CanId3  CanIdMask0                            CanIdMask1  CanIdMask2  CanIdMask3  DlcControl */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  [!VAR "baudKbps" = "num:i(500)"!][!//
  [!VAR "baudCode" = "num:i(4)"!][!//
  [!VAR "isExt" = "'false'"!][!//
  [!VAR "canId" = "num:i(0)"!][!//
  [!VAR "canIdMask" = "num:i(0)"!][!//
  [!VAR "dlc" = "num:i(8)"!][!//
  [!IF "node:exists(CanTrcvPartialNetwork)"!][!//
    [!IF "string-length(string(CanTrcvPartialNetwork/CanTrcvBaudRate)) > 0"!][!//
      [!VAR "baudKbps" = "num:i(CanTrcvPartialNetwork/CanTrcvBaudRate)"!][!//
    [!ENDIF!][!//
    [!IF "$baudKbps = 125"!][!VAR "baudCode" = "num:i(2)"!][!//
    [!ELSEIF "$baudKbps = 250"!][!VAR "baudCode" = "num:i(3)"!][!//
    [!ELSEIF "$baudKbps = 500"!][!VAR "baudCode" = "num:i(4)"!][!//
    [!ELSEIF "$baudKbps = 1000"!][!VAR "baudCode" = "num:i(5)"!][!//
    [!ELSE!][!ERROR!]Unsupported TLE9255 PN baudrate [!"$baudKbps"!] kbit/s on [!"node:name(.)"!][!ENDERROR!][!//
    [!ENDIF!][!//
    [!IF "CanTrcvPartialNetwork/CanTrcvPnCanIdIsExtended = 'true'"!][!//
      [!VAR "isExt" = "'true'"!][!//
    [!ENDIF!][!//
    [!IF "string-length(string(CanTrcvPartialNetwork/CanTrcvPnFrameCanId)) > 0"!][!//
      [!VAR "canId" = "num:i(CanTrcvPartialNetwork/CanTrcvPnFrameCanId)"!][!//
    [!ENDIF!][!//
    [!IF "string-length(string(CanTrcvPartialNetwork/CanTrcvPnFrameCanIdMask)) > 0"!][!//
      [!VAR "canIdMask" = "num:i(CanTrcvPartialNetwork/CanTrcvPnFrameCanIdMask)"!][!//
    [!ENDIF!][!//
    [!IF "string-length(string(CanTrcvPartialNetwork/CanTrcvPnFrameDlc)) > 0"!][!//
      [!VAR "dlc" = "num:i(CanTrcvPartialNetwork/CanTrcvPnFrameDlc)"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!VAR "ratioBits" = "num:i(0)"!][!//
  [!IF "CanTrcvBaudrateRatio = 'RATIO_LOWER_EQUALS_10'"!][!//
    [!VAR "ratioBits" = "num:i(16)"!][!//
  [!ENDIF!][!//
  [!VAR "baudReg" = "num:i(bit:or($baudCode, $ratioBits))"!][!//
  [!IF "$isExt = 'true'"!][!//
    [!VAR "id0" = "num:i(bit:and($canId, 255))"!][!//
    [!VAR "id1" = "num:i(bit:and(bit:shr($canId, 8), 255))"!][!//
    [!VAR "id2" = "num:i(bit:and(bit:shr($canId, 16), 255))"!][!//
    [!VAR "id3" = "num:i(bit:or(bit:and(bit:shr($canId, 24), 31), 32))"!][!//
    [!VAR "mask0" = "num:i(bit:and($canIdMask, 255))"!][!//
    [!VAR "mask1" = "num:i(bit:and(bit:shr($canIdMask, 8), 255))"!][!//
    [!VAR "mask2" = "num:i(bit:and(bit:shr($canIdMask, 16), 255))"!][!//
    [!VAR "mask3" = "num:i(bit:and(bit:shr($canIdMask, 24), 31))"!][!//
  [!ELSE!][!//
    [!VAR "id0" = "num:i(0)"!][!//
    [!VAR "id1" = "num:i(0)"!][!//
    [!VAR "id2" = "num:i(bit:and(bit:shl($canId, 2), 252))"!][!//
    [!VAR "id3" = "num:i(bit:and(bit:shr($canId, 6), 31))"!][!//
    [!VAR "mask0" = "num:i(0)"!][!//
    [!VAR "mask1" = "num:i(0)"!][!//
    [!VAR "mask2" = "num:i(bit:and(bit:shl($canIdMask, 2), 252))"!][!//
    [!VAR "mask3" = "num:i(bit:and(bit:shr($canIdMask, 6), 31))"!][!//
  [!ENDIF!][!//
  [!VAR "dlcCtrl" = "num:i(bit:and($dlc, 15))"!][!//
  { /* [!"$chIdx"!] */ [!"$baudReg"!]u  /* (=[!"$baudKbps"!] KBit/s) */, 0x[!"text:toupper(substring-after(num:inttohex($id0, 2), '0x'))"!]u  /* (CanId = 0x[!"text:toupper(substring-after(num:inttohex($canId, 8), '0x'))"!]u) */, 0x[!"text:toupper(substring-after(num:inttohex($id1, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($id2, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($id3, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($mask0, 2), '0x'))"!]u  /* (MASK=0x[!"text:toupper(substring-after(num:inttohex($canIdMask, 8), '0x'))"!]u) */, 0x[!"text:toupper(substring-after(num:inttohex($mask1, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($mask2, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($mask3, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($dlcCtrl, 2), '0x'))"!]u }[!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$hwPnSupport = 'STD_ON'"!][!//
/**********************************************************************************************************************
  CanTrcv_30_Tle9255_PnEnabled
**********************************************************************************************************************/
#define CANTRCV_30_TLE9255_START_SEC_CONST_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_PnEnabledType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_PnEnabled[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     PnEnabled  */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  /* [!"$chIdx"!] */ [!IF "node:exists(CanTrcvPartialNetwork) and CanTrcvPartialNetwork/CanTrcvPnEnabled = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!][!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  CanTrcv_30_Tle9255_PnPayloadCfg
**********************************************************************************************************************/
/** 
  \var    CanTrcv_30_Tle9255_PnPayloadCfg
  \details
  Element      Description
  DataMask0    Data mask register 0
  DataMask1    Data mask register 1
  DataMask2    Data mask register 2
  DataMask3    Data mask register 3
  DataMask4    Data mask register 4
  DataMask5    Data mask register 5
  DataMask6    Data mask register 6
  DataMask7    Data mask register 7
*/ 
#define CANTRCV_30_TLE9255_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_PnPayloadCfgType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_PnPayloadCfg[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    DataMask0  DataMask1  DataMask2  DataMask3  DataMask4  DataMask5  DataMask6  DataMask7 */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  [!VAR "dm0" = "num:i(0)"!][!VAR "dm1" = "num:i(0)"!][!VAR "dm2" = "num:i(0)"!][!VAR "dm3" = "num:i(0)"!][!//
  [!VAR "dm4" = "num:i(0)"!][!VAR "dm5" = "num:i(0)"!][!VAR "dm6" = "num:i(0)"!][!VAR "dm7" = "num:i(0)"!][!//
  [!LOOP "CanTrcvPartialNetwork/CanTrcvPnFrameDataMaskSpec/*"!][!//
    [!VAR "dmIdx" = "num:i(CanTrcvPnFrameDataMaskIndex)"!][!//
    [!VAR "dmVal" = "num:i(bit:and(num:i(CanTrcvPnFrameDataMask), 255))"!][!//
    [!IF "$dmIdx = 0"!][!VAR "dm0" = "$dmVal"!][!//
    [!ELSEIF "$dmIdx = 1"!][!VAR "dm1" = "$dmVal"!][!//
    [!ELSEIF "$dmIdx = 2"!][!VAR "dm2" = "$dmVal"!][!//
    [!ELSEIF "$dmIdx = 3"!][!VAR "dm3" = "$dmVal"!][!//
    [!ELSEIF "$dmIdx = 4"!][!VAR "dm4" = "$dmVal"!][!//
    [!ELSEIF "$dmIdx = 5"!][!VAR "dm5" = "$dmVal"!][!//
    [!ELSEIF "$dmIdx = 6"!][!VAR "dm6" = "$dmVal"!][!//
    [!ELSEIF "$dmIdx = 7"!][!VAR "dm7" = "$dmVal"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  { /* [!"$chIdx"!] */ 0x[!"text:toupper(substring-after(num:inttohex($dm0, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($dm1, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($dm2, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($dm3, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($dm4, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($dm5, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($dm6, 2), '0x'))"!]u, 0x[!"text:toupper(substring-after(num:inttohex($dm7, 2), '0x'))"!]u }[!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  CanTrcv_30_Tle9255_SpiChannelCfg
**********************************************************************************************************************/
/** 
  \var    CanTrcv_30_Tle9255_SpiChannelCfg
  \details
  Element                 Description
  CanTrcvSpiChRWData_0
  CanTrcvSpiChRWData_1
  CanTrcvSpiChRWData_2
*/ 
#define CANTRCV_30_TLE9255_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_SpiChannelCfgType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_SpiChannelCfg[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    CanTrcvSpiChRWData_0             CanTrcvSpiChRWData_1             CanTrcvSpiChRWData_2            */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  [!CALL "CanTrcv_ReadSpiChannels", "role" = "'SeqRWDataLarge'", "expectedJobs" = "3"!][!//
  [!VAR "largeSpiChannelPaths" = "$spiChannelPaths"!][!//
  [!VAR "largeSpiChannelSymbols" = "$spiChannelSymbols"!][!//
  [!CALL "CanTrcv_ReadSpiChannels", "role" = "'SeqRWDataMedium'", "expectedJobs" = "2"!][!//
  [!IF "not(starts-with($largeSpiChannelPaths, $spiChannelPaths))"!][!//
    [!ERROR!]SeqRWDataMedium must use the first two SPI channels of SeqRWDataLarge on [!"node:name(.)"!][!ENDERROR!][!//
  [!ENDIF!][!//
  [!CALL "CanTrcv_ReadSpiChannels", "role" = "'SeqRWDataNormal'", "expectedJobs" = "1"!][!//
  [!IF "not(starts-with($largeSpiChannelPaths, $spiChannelPaths))"!][!//
    [!ERROR!]SeqRWDataNormal must use the first SPI channel of SeqRWDataLarge on [!"node:name(.)"!][!ENDERROR!][!//
  [!ENDIF!][!//
  { /* [!"$chIdx"!] */ [!"$largeSpiChannelSymbols"!] }[!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  CanTrcv_30_Tle9255_SpiSequenceCfg
**********************************************************************************************************************/
/** 
  \var    CanTrcv_30_Tle9255_SpiSequenceCfg
  \details
  Element                   Description
  CanTrcvSeqRWDataLarge 
  CanTrcvSeqRWDataMedium
  CanTrcvSeqRWDataNormal
*/ 
#define CANTRCV_30_TLE9255_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_SpiSequenceCfgType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_SpiSequenceCfg[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    CanTrcvSeqRWDataLarge                  CanTrcvSeqRWDataMedium                  CanTrcvSeqRWDataNormal                 */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  [!SELECT "CanTrcvAccess/CanTrcvSpiSequence"!][!//
    [!VAR "seqL" = "node:ref(CanTrcvSpiSequenceAccess/*[CanTrcvSpiSequenceIdentifier = 'SeqRWDataLarge']/CanTrcvSpiSequenceName)"!][!//
    [!VAR "seqM" = "node:ref(CanTrcvSpiSequenceAccess/*[CanTrcvSpiSequenceIdentifier = 'SeqRWDataMedium']/CanTrcvSpiSequenceName)"!][!//
    [!VAR "seqN" = "node:ref(CanTrcvSpiSequenceAccess/*[CanTrcvSpiSequenceIdentifier = 'SeqRWDataNormal']/CanTrcvSpiSequenceName)"!][!//
  [!ENDSELECT!][!//
  { /* [!"$chIdx"!] */ SpiConf_SpiSequence_[!"node:name($seqL)"!], SpiConf_SpiSequence_[!"node:name($seqM)"!], SpiConf_SpiSequence_[!"node:name($seqN)"!] }[!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  CanTrcv_30_Tle9255_WakeupByBusUsed
**********************************************************************************************************************/
#define CANTRCV_30_TLE9255_START_SEC_CONST_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_WakeupByBusUsedType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_WakeupByBusUsed[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     WakeupByBusUsed  */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  /* [!"$chIdx"!] */ [!IF "CanTrcvWakeupByBusUsed = 'true'"!]TRUE[!ELSE!]FALSE[!ENDIF!][!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  CanTrcv_30_Tle9255_WakeupSource
**********************************************************************************************************************/
#define CANTRCV_30_TLE9255_START_SEC_CONST_[!"$busWakeupBits"!]BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_WakeupSourceType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_WakeupSource[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     WakeupSource  */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  [!CALL "CanTrcv_WakeupMask", "source" = "node:ref(CanTrcvWakeupSourceRef)",
    "required" = "CanTrcvWakeupByBusUsed = 'true' or CanTrcvHwPnSupport = 'true'", "refName" = "'CanTrcvWakeupSourceRef'"!][!//
  /* [!"$chIdx"!] */ 0x[!"text:toupper(substring-after(num:inttohex($wakeMask, num:i($busWakeupBits div 4)), '0x'))"!]u[!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_[!"$busWakeupBits"!]BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$useExtendedWuSrc = 'STD_ON'"!][!//
/**********************************************************************************************************************
  CanTrcv_30_Tle9255_WuSrcPor
**********************************************************************************************************************/
#define CANTRCV_30_TLE9255_START_SEC_CONST_[!"$porWakeupBits"!]BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_WuSrcPorType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_WuSrcPor[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     WuSrcPor  */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  [!CALL "CanTrcv_WakeupMask", "source" = "node:ref(CanTrcvPorWakeupSourceRef)",
    "required" = "'true'", "refName" = "'CanTrcvPorWakeupSourceRef'"!][!//
  /* [!"$chIdx"!] */ 0x[!"text:toupper(substring-after(num:inttohex($wakeMask, num:i($porWakeupBits div 4)), '0x'))"!]u[!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_[!"$porWakeupBits"!]BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  CanTrcv_30_Tle9255_WuSrcSyserr
**********************************************************************************************************************/
#define CANTRCV_30_TLE9255_START_SEC_CONST_[!"$syserrWakeupBits"!]BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(CanTrcv_30_Tle9255_WuSrcSyserrType, CANTRCV_30_TLE9255_CONST) CanTrcv_30_Tle9255_WuSrcSyserr[[!"$channelCount"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     WuSrcSyserr  */
[!VAR "chIdx" = "num:i(0)"!][!//
[!LOOP "$channels"!][!//
  [!CALL "CanTrcv_WakeupMask", "source" = "node:ref(CanTrcvSyserrWakeupSourceRef)",
    "required" = "'true'", "refName" = "'CanTrcvSyserrWakeupSourceRef'"!][!//
  /* [!"$chIdx"!] */ 0x[!"text:toupper(substring-after(num:inttohex($wakeMask, num:i($syserrWakeupBits div 4)), '0x'))"!]u[!IF "$chIdx < ($channelCount - 1)"!],[!ENDIF!]
[!VAR "chIdx" = "num:i($chIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define CANTRCV_30_TLE9255_STOP_SEC_CONST_[!"$syserrWakeupBits"!]BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL DATA
**********************************************************************************************************************/
[!ENDSELECT!][!//
