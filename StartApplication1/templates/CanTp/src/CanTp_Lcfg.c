[!AUTOSPACING!]
[!/* Vector MICROSAR CanTp_Lcfg.c CSL Template */!]
#define CANTP_LCFG_SOURCE

#include "CanTp_Lcfg.h"
#if (CANTP_LOLAYER_CANIF == STD_ON)
# include "CanIf.h"
#endif
#include "PduR_CanTp.h"

[!INCLUDE "CanTp_Render.m"!][!//

#define CANTP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanTp_MemMap.h"
#if(CANTP_USE_INIT_POINTER == STD_ON)
P2CONST(CanTp_PBConfigType, CANTP_VAR_CLEARED, CANTP_PBCFG) CanTp_ConfigDataPtr = (P2CONST(CanTp_PBConfigType, CANTP_VAR_CLEARED, CANTP_PBCFG))NULL_PTR;
#endif
#define CANTP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanTp_MemMap.h"

#define CANTP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CanTp_MemMap.h"
VAR(boolean, CANTP_VAR_NO_INIT) CanTp_PreInitialized;
#define CANTP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CanTp_MemMap.h"

#define CANTP_START_SEC_CONST_UNSPECIFIED
#include "CanTp_MemMap.h"
CONST(CanTp_PartitionIdentifiersType, CANTP_CONST) CanTp_PartitionIdentifiers[1] = {
  {  CanTpSinglePartitionMemory, 0u }
};
#define CANTP_STOP_SEC_CONST_UNSPECIFIED
#include "CanTp_MemMap.h"

[!CALL "CanTp_IndirectionArray", "name" = "'RxPdu2RxSduInd'", "indices" = "$rxPdu2RxSdu", "rows" = "$numRxPdu2RxSdu"!][!//
[!CALL "CanTp_IndirectionArray", "name" = "'RxPdu2TxSduInd'", "indices" = "$rxPdu2TxSdu", "rows" = "$numRxPdu2TxSdu"!][!//
[!CALL "CanTp_ConstTable", "table" = "'RxPduMap'", "fields" = "$rxMapFields", "rows" = "$numRxNPdus"!][!//
[!CALL "CanTp_ConstTable", "table" = "'RxSduCfg'", "fields" = "$rxFields", "rows" = "$numRxSdus"!][!//
[!IF "$numRxSdus > 1"!][!//
#define CANTP_START_SEC_CONST_UNSPECIFIED
#include "CanTp_MemMap.h"
CONST(CanTp_RxSduSnv2HdlType, CANTP_CONST) CanTp_RxSduSnv2Hdl[[!"num:i($numRxSdus)"!]] = {
[!FOR "entry" = "0" TO "$numRxSdus - 1"!][!//
  { [!"num:i($entry)"!]u }[!IF "$entry + 1 < $numRxSdus"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define CANTP_STOP_SEC_CONST_UNSPECIFIED
#include "CanTp_MemMap.h"

[!ENDIF!][!//
[!IF "$numRxSdus > 0 and $canTpConf/CanTpGeneral/CanTpEnableConstantBS != 'false'"!][!//
[!IF "$numRxSdus > 0"!][!//
#define CANTP_START_SEC_VAR_NO_INIT_8
#include "CanTp_MemMap.h"
VAR(CanTp_CalcBSType, CANTP_VAR_NO_INIT) CanTp_CalcBS[[!"num:i($numRxSdus)"!]];
#define CANTP_STOP_SEC_VAR_NO_INIT_8
#include "CanTp_MemMap.h"

[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$numRxSdus > 0"!][!//
#define CANTP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CanTp_MemMap.h"
VAR(CanTp_RxStateType, CANTP_VAR_NO_INIT) CanTp_RxState[[!"num:i($numRxSdus)"!]];
#define CANTP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CanTp_MemMap.h"

[!ENDIF!][!//
[!CALL "CanTp_IndirectionArray", "name" = "'TxPdu2RxSduInd'", "indices" = "$txPdu2RxSdu", "rows" = "$numTxPdu2RxSdu"!][!//
[!CALL "CanTp_IndirectionArray", "name" = "'TxPdu2TxSduInd'", "indices" = "$txPdu2TxSdu", "rows" = "$numTxPdu2TxSdu"!][!//
[!CALL "CanTp_ConstTable", "table" = "'TxPduMap'", "fields" = "$txMapFields", "rows" = "$numTxPduMaps"!][!//
[!CALL "CanTp_ConstTable", "table" = "'TxSduCfg'", "fields" = "$txFields", "rows" = "$numTxSdus"!][!//
[!IF "$numTxSdus > 1"!][!//
#define CANTP_START_SEC_CONST_UNSPECIFIED
#include "CanTp_MemMap.h"
CONST(CanTp_TxSduSnv2HdlType, CANTP_CONST) CanTp_TxSduSnv2Hdl[[!"num:i($numTxSdus)"!]] = {
[!FOR "entry" = "0" TO "$numTxSdus - 1"!][!//
  { [!"num:i($entry)"!]u }[!IF "$entry + 1 < $numTxSdus"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define CANTP_STOP_SEC_CONST_UNSPECIFIED
#include "CanTp_MemMap.h"

[!ENDIF!][!//
[!IF "$numTxPduMaps > 0"!][!//
#define CANTP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CanTp_MemMap.h"
VAR(CanTp_TxSemaphoreType, CANTP_VAR_NO_INIT) CanTp_TxSemaphores[[!"num:i($numTxPduMaps)"!]];
#define CANTP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CanTp_MemMap.h"

[!ENDIF!][!//
[!IF "$numTxSdus > 0"!][!//
#define CANTP_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CanTp_MemMap.h"
VAR(CanTp_TxStateType, CANTP_VAR_NO_INIT) CanTp_TxState[[!"num:i($numTxSdus)"!]];
#define CANTP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "CanTp_MemMap.h"

[!ENDIF!][!//
