[!INCLUDE "Fee_30_FlexNor_Model.m"!][!//
[!CALL "Fee_FileHeader", "fileName"="'Fee_30_FlexNor_Lcfg.c'"!][!//


#define FEE_30_FLEXNOR_LCFG_SOURCE

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "Fee_30_FlexNor_Cfg.h"

/**********************************************************************************************************************
 *  LOCAL CONSTANT MACROS
 *********************************************************************************************************************/
 
[!SELECT "as:modconf('Fee')[1]"!][!//
[!LOOP "FeePartitionConfiguration/*"!][!//
[!VAR "_pName" = "node:name(.)"!][!//
[!VAR "_pPath" = "node:path(.)"!][!//
[!VAR "_maxBlkId" = "num:i(0)"!][!//
[!VAR "_blkCnt" = "num:i(0)"!][!//
[!LOOP "../../FeeBlockConfiguration/*"!][!//
  [!IF "(node:refvalid(FeePartition) and node:name(node:ref(FeePartition)) = $_pName) or (not(node:refvalid(FeePartition)) and (string(node:value(FeePartition)) = $_pPath))"!][!//
    [!VAR "_blkCnt" = "$_blkCnt + 1"!][!//
    [!VAR "_bid" = "num:i(FeeBlockId)"!][!//
    [!IF "$_bid > $_maxBlkId"!][!//
      [!VAR "_maxBlkId" = "$_bid"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$g_BootloaderMode = 'true'"!][!//
  [!VAR "_lutSize" = "num:i(FeeLookupTableSize)"!][!//
[!ELSEIF "$_blkCnt > 0"!][!//
  [!VAR "_lutSize" = "num:i($_maxBlkId + 1)"!][!//
[!ELSE!][!//
  [!VAR "_lutSize" = "num:i(0)"!][!//
[!ENDIF!][!//
#define FeeConf_FeePartitionConfiguration_[!"$_pName"!]_LookupTableSize  ([!"num:i($_lutSize)"!]u) 
[!ENDLOOP!][!//

[!LOOP "FeePartitionConfiguration/*"!][!//
[!VAR "_pName" = "node:name(.)"!][!//
[!VAR "_pPath" = "node:path(.)"!][!//
[!VAR "_maxBlkId" = "num:i(0)"!][!//
[!VAR "_blkCnt" = "num:i(0)"!][!//
[!LOOP "../../FeeBlockConfiguration/*"!][!//
  [!IF "(node:refvalid(FeePartition) and node:name(node:ref(FeePartition)) = $_pName) or (not(node:refvalid(FeePartition)) and (string(node:value(FeePartition)) = $_pPath))"!][!//
    [!VAR "_blkCnt" = "$_blkCnt + 1"!][!//
    [!VAR "_bid" = "num:i(FeeBlockId)"!][!//
    [!IF "$_bid > $_maxBlkId"!][!//
      [!VAR "_maxBlkId" = "$_bid"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$g_BootloaderMode = 'true'"!][!//
  [!VAR "_lutSize" = "num:i(FeeLookupTableSize)"!][!//
[!ELSEIF "$_blkCnt > 0"!][!//
  [!VAR "_lutSize" = "num:i($_maxBlkId + 1)"!][!//
[!ELSE!][!//
  [!VAR "_lutSize" = "num:i(0)"!][!//
[!ENDIF!][!//
[!VAR "_flagsSize" = "num:i(($_lutSize + 7) div 8)"!][!//
#define FeeConf_FeePartitionConfiguration_[!"$_pName"!]_LookupTableFlagsSize  ([!"num:i($_flagsSize)"!]u) 
[!ENDLOOP!][!//


/**********************************************************************************************************************
 *  LOCAL FUNCTION MACROS
 *********************************************************************************************************************/
#if !defined (FEE_30_FLEXNOR_LOCAL) /* COV_FEE_30_FLEXNOR_COMPATIBILITY */
# define FEE_30_FLEXNOR_LOCAL static
#endif

#if !defined (FEE_30_FLEXNOR_LOCAL_INLINE) /* COV_FEE_30_FLEXNOR_COMPATIBILITY */
# define FEE_30_FLEXNOR_LOCAL_INLINE LOCAL_INLINE
#endif

/**********************************************************************************************************************
 *  LOCAL DATA TYPES AND STRUCTURES
 *********************************************************************************************************************/

#define FEE_30_FLEXNOR_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!VAR "_pLoop" = "num:i(0)"!][!//
[!LOOP "FeePartitionConfiguration/*"!][!//
[!VAR "_pName" = "node:name(.)"!][!//
FEE_30_FLEXNOR_LOCAL VAR(Fee_30_FlexNor_ChunkLocationType, AUTOMATIC) FeeConf_FeePartitionConfiguration_[!"$_pName"!]_LookupTable[FeeConf_FeePartitionConfiguration_[!"$_pName"!]_LookupTableSize];

FEE_30_FLEXNOR_LOCAL VAR(Fee_30_FlexNor_FlagContainerType, AUTOMATIC) FeeConf_FeePartitionConfiguration_[!"$_pName"!]_ChunkReallocationFlags[FeeConf_FeePartitionConfiguration_[!"$_pName"!]_LookupTableFlagsSize];
[!IF "$_pLoop < $g_PartitionCount - 1"!]
[!ENDIF!][!//
[!VAR "_pLoop" = "$_pLoop + 1"!][!//
[!ENDLOOP!][!//

#define FEE_30_FLEXNOR_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

#define FEE_30_FLEXNOR_START_SEC_CONST_UNSPECIFIED
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

[!VAR "_pLoop" = "num:i(0)"!][!//
[!LOOP "FeePartitionConfiguration/*"!][!//
[!VAR "_pName" = "node:name(.)"!][!//
[!VAR "_pPath" = "node:path(.)"!][!//
[!VAR "_blkCnt" = "num:i(0)"!][!//
[!LOOP "../../FeeBlockConfiguration/*"!][!//
  [!IF "(node:refvalid(FeePartition) and node:name(node:ref(FeePartition)) = $_pName) or (not(node:refvalid(FeePartition)) and (string(node:value(FeePartition)) = $_pPath))"!][!//
    [!VAR "_blkCnt" = "$_blkCnt + 1"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
FEE_30_FLEXNOR_LOCAL CONST(Fee_30_FlexNor_BlockConfigType, AUTOMATIC) FeeConf_FeePartitionConfiguration_[!"$_pName"!]_Blocks[[!"num:i($_blkCnt)"!]u] = {
[!VAR "_blkIdx" = "num:i(0)"!][!//
[!LOOP "../../FeeBlockConfiguration/*"!][!//
  [!IF "(node:refvalid(FeePartition) and node:name(node:ref(FeePartition)) = $_pName) or (not(node:refvalid(FeePartition)) and (string(node:value(FeePartition)) = $_pPath))"!][!//
    [!VAR "_blkIdx" = "$_blkIdx + 1"!][!//
    [!VAR "_imm" = "'false'"!][!//
    [!IF "node:exists(FeeImmediateData) and node:value(FeeImmediateData) = 'true'"!][!VAR "_imm" = "'true'"!][!ENDIF!][!//
  { /*  [!"node:name(.)"!]  */ 
    [!CALL "Fee_HexU", "val"="FeeBlockId", "width"="4"!] /*  Id  */ , 
    [!CALL "Fee_HexU", "val"="FeeBlockNumber", "width"="4"!] /*  Number  */ , 
    [!CALL "Fee_HexU", "val"="FeeBlockSize", "width"="4"!] /*  Length  */ , 
    [!CALL "Fee_TrueFalse", "cond"="$_imm"!] /*  HasImmediateData  */ 
  }[!IF "$_blkIdx < $_blkCnt"!],[!ENDIF!] 
  [!ENDIF!][!//
[!ENDLOOP!][!//
};
[!IF "$_pLoop < $g_PartitionCount - 1"!]
[!ENDIF!][!//
[!VAR "_pLoop" = "$_pLoop + 1"!][!//
[!ENDLOOP!][!//

[!VAR "_pLoop" = "num:i(0)"!][!//
[!LOOP "FeePartitionConfiguration/*"!][!//
[!VAR "_pName" = "node:name(.)"!][!//
[!VAR "_secCnt" = "num:i(count(FeeSectorConfiguration/*))"!][!//
FEE_30_FLEXNOR_LOCAL CONST(Fee_30_FlexNor_SectorConfigType, AUTOMATIC) FeeConf_FeePartitionConfiguration_[!"$_pName"!]_Sectors[[!"num:i($_secCnt)"!]u] = {
[!VAR "_secIdx" = "num:i(0)"!][!//
[!LOOP "FeeSectorConfiguration/*"!][!//
  [!VAR "_secIdx" = "$_secIdx + 1"!][!//
  { /*  [!"node:name(.)"!]  */ 
    [!CALL "Fee_HexU", "val"="FeeSectorAddress", "width"="8"!] /*  StartAddress  */  /* PRQA S 1257 */ /* MD_Fee_30_FlexNor_IntegerSuffixedWithLOrLL */, 
    [!CALL "Fee_HexU", "val"="FeeSectorSize", "width"="8"!] /*  Length  */        /* PRQA S 1257 */ /* MD_Fee_30_FlexNor_IntegerSuffixedWithLOrLL */
  }[!IF "$_secIdx < $_secCnt"!],[!ENDIF!] 
[!ENDLOOP!][!//
};
[!IF "$_pLoop < $g_PartitionCount - 1"!]
[!ENDIF!][!//
[!VAR "_pLoop" = "$_pLoop + 1"!][!//
[!ENDLOOP!][!//

FEE_30_FLEXNOR_LOCAL CONST(Fee_30_FlexNor_PartitionConfigType, AUTOMATIC) Fee_30_FlexNor_PartitionConfig[FEE_30_FLEXNOR_CONFIGURED_PARTITIONS] = 
{
[!VAR "_pIdx" = "num:i(0)"!][!//
[!LOOP "FeePartitionConfiguration/*"!][!//
[!VAR "_pName" = "node:name(.)"!][!//
[!VAR "_pPath" = "node:path(.)"!][!//
[!VAR "_secCnt" = "num:i(count(FeeSectorConfiguration/*))"!][!//
[!VAR "_blkCnt" = "num:i(0)"!][!//
[!VAR "_payloadSum" = "num:i(0)"!][!//
[!LOOP "../../FeeBlockConfiguration/*"!][!//
  [!IF "(node:refvalid(FeePartition) and node:name(node:ref(FeePartition)) = $_pName) or (not(node:refvalid(FeePartition)) and (string(node:value(FeePartition)) = $_pPath))"!][!//
    [!VAR "_blkCnt" = "$_blkCnt + 1"!][!//
    [!VAR "_payloadSum" = "$_payloadSum + num:i(FeeBlockSize)"!][!//
  [!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "not(node:exists(FeePartitionLayout)) or node:value(FeePartitionLayout) = 'SecureLayout'"!][!//
  [!VAR "_layoutStr" = "'FEE_30_FLEXNOR_SECURELAYOUT'"!][!//
[!ELSE!][!//
  [!VAR "_layoutStr" = "'FEE_30_FLEXNOR_SLIMLAYOUT'"!][!//
[!ENDIF!][!//
[!VAR "_bcReq" = "'false'"!][!//
[!IF "node:exists(FeeBlankCheckRequired) and node:value(FeeBlankCheckRequired) = 'true'"!][!VAR "_bcReq" = "'true'"!][!ENDIF!][!//
  { /*  [!"$_pName"!]  */ 
    [!"num:i($_pIdx)"!]u /*  PartitionId  */ , 
    [!"$_layoutStr"!] /*  Layout  */ , 
    [!CALL "Fee_TrueFalse", "cond"="$_bcReq"!] /*  BlankCheckRequired  */ , 
    [!"num:i(FeePageAlignment)"!]u /*  PageAlignment  */ , 
    [!"num:i(FeeInterferenceFreeAlignment)"!]u /*  InterferenceFreeAlignment  */ , 
    [!CALL "Fee_GetPartitionErasedValue"!] /*  ErasedValue  */ , 
    FeeConf_FeePartitionConfiguration_[!"$_pName"!]_Sectors /*  Sectors  */ , 
    [!"num:i($_secCnt)"!]u /*  SectorCount  */ , 
    FeeConf_FeePartitionConfiguration_[!"$_pName"!]_Blocks /*  Blocks  */ , 
    [!"num:i($_blkCnt)"!]u /*  BlockCount  */ , 
    FeeConf_FeePartitionConfiguration_[!"$_pName"!]_LookupTable /*  LookupTable  */ , 
    FeeConf_FeePartitionConfiguration_[!"$_pName"!]_ChunkReallocationFlags /*  ChunkReallocationFlags  */ , 
    FeeConf_FeePartitionConfiguration_[!"$_pName"!]_LookupTableSize /*  LookupTableSize  */ , 
    [!CALL "Fee_HexU", "val"="$_payloadSum", "width"="8"!] /*  TotalConfiguredPayloadSize  */ 
  }[!IF "$_pIdx < $g_PartitionCount - 1"!],[!ENDIF!] 
[!VAR "_pIdx" = "$_pIdx + 1"!][!//
[!ENDLOOP!][!//
};

#define FEE_30_FLEXNOR_STOP_SEC_CONST_UNSPECIFIED
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  LOCAL DATA PROTOTYPES
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  GLOBAL DATA
 *********************************************************************************************************************/

#define FEE_30_FLEXNOR_START_SEC_CONST_UNSPECIFIED
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

CONST(Fee_30_FlexNor_ConfigType, AUTOMATIC) Fee_30_FlexNor_Config = {
    [!CALL "Fee_TrueFalse", "cond"="$g_BootloaderMode"!], /*  BootloaderModeEnabled  */
    Fee_30_FlexNor_PartitionConfig,
    FEE_30_FLEXNOR_CONFIGURED_PARTITIONS
};

#define FEE_30_FLEXNOR_STOP_SEC_CONST_UNSPECIFIED
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

#define FEE_30_FLEXNOR_START_SEC_VAR_NO_INIT_8
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

Fee_30_FlexNor_DataType Fee_30_FlexNor_InternalBuffer[FEE_30_FLEXNOR_INTERNALBUFFER_SIZE];

#define FEE_30_FLEXNOR_STOP_SEC_VAR_NO_INIT_8
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  LOCAL FUNCTION PROTOTYPES
 *********************************************************************************************************************/
#define FEE_30_FLEXNOR_START_SEC_CODE
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  LOCAL FUNCTIONS
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  GLOBAL FUNCTIONS
 *********************************************************************************************************************/

#define FEE_30_FLEXNOR_STOP_SEC_CODE
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
  END OF FILE: Fee_30_FlexNor_Lcfg.c
**********************************************************************************************************************/
[!ENDSELECT!][!//
