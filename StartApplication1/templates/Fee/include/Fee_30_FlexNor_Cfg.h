[!INCLUDE "Fee_30_FlexNor_Model.m"!][!//
[!CALL "Fee_FileHeader", "fileName"="'Fee_30_FlexNor_Cfg.h'"!][!//

#if !defined (FEE_30_FLEXNOR_CFG_H)
#define FEE_30_FLEXNOR_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "Std_Types.h"
#include "Fee_30_FlexNor_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
#define FEE_30_FLEXNOR_CFG_MAJOR_VERSION (3u) 
#define FEE_30_FLEXNOR_CFG_MINOR_VERSION (3u) 
#define FEE_30_FLEXNOR_CFG_PATCH_VERSION (0u) 


#define FEE_30_FLEXNOR_DEV_ERROR_DETECT                           ([!CALL "Fee_StdOnOff", "cond"="$g_DevErrorDetect"!])
#define FEE_30_FLEXNOR_DEV_ERROR_REPORT                           ([!CALL "Fee_StdOnOff", "cond"="$g_DevErrorReport"!])
#define FEE_30_FLEXNOR_VERSION_INFO_API                           ([!CALL "Fee_StdOnOff", "cond"="$g_VersionInfoApi"!])

#define FEE_30_FLEXNOR_CFG_POLLING_MODE                           ([!CALL "Fee_StdOnOff", "cond"="$g_PollingMode"!])
#define FEE_30_FLEXNOR_CFG_BLANKCHECK_ENABLED                     ([!CALL "Fee_StdOnOff", "cond"="$g_BlankCheckEnabled"!])

[!IF "$g_HasEcuC = 'true'"!][!//
#ifndef FEE_USE_DUMMY_STATEMENT
#define FEE_USE_DUMMY_STATEMENT [!CALL "Fee_StdOnOff", "cond"="$g_UseDummyStatement"!] /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef FEE_DUMMY_STATEMENT
[!IF "$g_UseDummyStatement = 'true'"!][!//
#define FEE_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSE!][!//
#define FEE_DUMMY_STATEMENT(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ENDIF!][!//
#endif
#ifndef FEE_DUMMY_STATEMENT_CONST
[!IF "$g_UseDummyStatement = 'true'"!][!//
#define FEE_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSE!][!//
#define FEE_DUMMY_STATEMENT_CONST(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ENDIF!][!//
#endif
#ifndef FEE_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define FEE_ATOMIC_BIT_ACCESS_IN_BITFIELD [!CALL "Fee_StdOnOff", "cond"="$g_AtomicBitAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef FEE_ATOMIC_VARIABLE_ACCESS
#define FEE_ATOMIC_VARIABLE_ACCESS [!"$g_AtomicVarAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef [!"$g_ProcessorDefine"!]
#define [!"$g_ProcessorDefine"!]
#endif
#ifndef [!"$g_CompilerDefine"!]
#define [!"$g_CompilerDefine"!]
#endif
#ifndef FEE_GEN_GENERATOR_MSR
#define FEE_GEN_GENERATOR_MSR
#endif
#ifndef FEE_CPUTYPE_BITORDER_LSB2MSB
[!IF "$g_BitOrder = 'MSB_to_LSB'"!][!//
#define FEE_CPUTYPE_BITORDER_MSB2LSB /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
[!ELSE!][!//
#define FEE_CPUTYPE_BITORDER_LSB2MSB /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
[!ENDIF!][!//
#endif
#ifndef FEE_CONFIGURATION_VARIANT_PRECOMPILE
#define FEE_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef FEE_CONFIGURATION_VARIANT_LINKTIME
#define FEE_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef FEE_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define FEE_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef FEE_CONFIGURATION_VARIANT
#define FEE_CONFIGURATION_VARIANT [!"$g_ConfigVariantMacro"!]
#endif
#ifndef FEE_POSTBUILD_VARIANT_SUPPORT
#define FEE_POSTBUILD_VARIANT_SUPPORT [!CALL "Fee_StdOnOff", "cond"="$g_PostbuildVariantSupport"!]
#endif
[!ELSE!][!//
#ifndef FEE_DUMMY_STATEMENT
# define FEE_DUMMY_STATEMENT(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#endif
[!ENDIF!][!//


#define FEE_30_FLEXNOR_CONFIGURED_PARTITIONS                      ([!CALL "Fee_HexU", "val"="$g_PartitionCount", "width"="2"!])
#define FEE_30_FLEXNOR_MAX_CONFIGURED_SECTORS                     ([!CALL "Fee_HexU", "val"="$g_MaxSectorCount", "width"="2"!])

#define FEE_30_FLEXNOR_SECURELAYOUT_ENABLED                       ([!CALL "Fee_StdOnOff", "cond"="$g_SecureLayoutEnabled"!])
#define FEE_30_FLEXNOR_SLIMLAYOUT_ENABLED                         ([!CALL "Fee_StdOnOff", "cond"="$g_SlimLayoutEnabled"!])

#define FEE_30_FLEXNOR_LOOKUPTABLE_COMPATIBILITY_MODE             ([!CALL "Fee_StdOnOff", "cond"="$g_LutCompatMode"!])

#define FEE_30_FLEXNOR_INTERNALBUFFER_SIZE                        ([!CALL "Fee_HexU", "val"="$g_InternalBufferSize", "width"="4"!])

#define FEE_30_FLEXNOR_LUTBLOCKID                                 (0x0001u)

/* Block aliases */
[!SELECT "as:modconf('Fee')[1]"!][!//
[!LOOP "FeeBlockConfiguration/*"!][!//
#define FeeConf_FeeBlockConfiguration_[!"node:name(.)"!]                  ([!"num:i(FeeBlockNumber)"!]u) 
[!ENDLOOP!][!//
[!ENDSELECT!][!//


# define FEE_30_FLEXNOR_NVM_POLLING_MODE                                ([!CALL "Fee_StdOnOff", "cond"="$g_NvmPollingMode"!])

# if (FEE_30_FLEXNOR_NVM_POLLING_MODE == STD_OFF)
[!IF "$g_NvmCallbackInclude != ''"!][!//
#  include "[!"$g_NvmCallbackInclude"!]"
[!ELSE!][!//

[!ENDIF!][!//
#  define Fee_30_FlexNor_NvMJobEndNotification()                        [!"$g_NvmJobEndNotification"!]()
#  define Fee_30_FlexNor_NvMJobErrorNotification()                      [!"$g_NvmJobErrorNotification"!]()
# endif

# define FEE_30_FLEXNOR_MEMORY_VARIANT_FLS    (0u)
# define FEE_30_FLEXNOR_MEMORY_VARIANT_MEMACC (1u)

# define FEE_30_FLEXNOR_MEMORY_VARIANT [!"$g_MemoryVariant"!]

/**********************************************************************************************************************
 *  GLOBAL FUNCTION MACROS
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  GLOBAL DATA TYPES AND STRUCTURES
 *********************************************************************************************************************/
/* Block Config Type */
typedef struct{
    Fee_30_FlexNor_BlockIdType Id;
    Fee_30_FlexNor_BlockNumberType Number;
    Fee_30_FlexNor_LengthType Length;
    boolean HasImmediateData;
} Fee_30_FlexNor_BlockConfigType;

typedef P2VAR(Fee_30_FlexNor_BlockConfigType, AUTOMATIC, FEE_30_FLEXNOR_VAR) Fee_30_FlexNor_BlockConfigPtrType;
typedef P2CONST(Fee_30_FlexNor_BlockConfigType, AUTOMATIC, FEE_30_FLEXNOR_VAR) Fee_30_FlexNor_ConstBlockConfigPtrType;

/* Sector Config Type */
typedef struct
{
    Fee_30_FlexNor_AddressType StartAddress;
    Fee_30_FlexNor_LengthType Length;
}Fee_30_FlexNor_SectorConfigType;

typedef P2VAR(Fee_30_FlexNor_SectorConfigType, AUTOMATIC, FEE_30_FLEXNOR_VAR) Fee_30_FlexNor_SectorConfigPtrType;
typedef P2CONST(Fee_30_FlexNor_SectorConfigType, AUTOMATIC, FEE_30_FLEXNOR_VAR) Fee_30_FlexNor_ConstSectorConfigPtrType;

/* Partition Config Type */
typedef struct{
    uint8 PartitionId;
    Fee_30_FlexNor_LayoutOptionType Layout;
    boolean BlankCheckRequired;
    uint16 PageAlignment;
    uint16 InterferenceFreeAlignment;
    uint8 ErasedValue;

    Fee_30_FlexNor_ConstSectorConfigPtrType Sectors;
    uint8 SectorCount;

    Fee_30_FlexNor_ConstBlockConfigPtrType Blocks;
    uint32 BlockCount;

    Fee_30_FlexNor_ChunkLocationPtrType LookupTable;
    Fee_30_FlexNor_FlagContainerPtrType ChunkReallocationFlags;
        
    uint32 LookupTableSize;
    uint32 TotalConfiguredPayloadSize;
} Fee_30_FlexNor_PartitionConfigType;

typedef CONST(Fee_30_FlexNor_PartitionConfigType, AUTOMATIC) Fee_30_FlexNor_ConstPartitionConfigType;
typedef P2VAR(Fee_30_FlexNor_PartitionConfigType, AUTOMATIC, FEE_30_FLEXNOR_VAR) Fee_30_FlexNor_PartitionConfigPtrType;
typedef P2CONST(Fee_30_FlexNor_PartitionConfigType, AUTOMATIC, FEE_30_FLEXNOR_VAR) Fee_30_FlexNor_ConstPartitionConfigPtrType;

/* FEE Config Type */
typedef struct{
	boolean BootloaderModeEnabled;
    Fee_30_FlexNor_ConstPartitionConfigPtrType Partitions;
    uint8 PartitionCount;
} Fee_30_FlexNor_ConfigType;

typedef P2CONST(Fee_30_FlexNor_ConfigType, AUTOMATIC, FEE_30_FLEXNOR_VAR) Fee_30_FlexNor_ConstConfigPtrType;

/**********************************************************************************************************************
 *  GLOBAL DATA PROTOTYPES
 *********************************************************************************************************************/
#define FEE_30_FLEXNOR_START_SEC_CONST_UNSPECIFIED
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

extern CONST(Fee_30_FlexNor_ConfigType, AUTOMATIC) Fee_30_FlexNor_Config;

#define FEE_30_FLEXNOR_STOP_SEC_CONST_UNSPECIFIED
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

#define FEE_30_FLEXNOR_START_SEC_VAR_NO_INIT_8
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

extern Fee_30_FlexNor_DataType Fee_30_FlexNor_InternalBuffer[FEE_30_FLEXNOR_INTERNALBUFFER_SIZE];

#define FEE_30_FLEXNOR_STOP_SEC_VAR_NO_INIT_8
#include "Fee_30_FlexNor_MemMap.h" /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  GLOBAL FUNCTION PROTOTYPES
 *********************************************************************************************************************/

#endif  /* FEE_30_FLEXNOR_CFG_H */
/**********************************************************************************************************************
  END OF FILE: Fee_30_FlexNor_Cfg.h
**********************************************************************************************************************/
