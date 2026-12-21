[!INCLUDE "NvM_Common.m"!][!//
[!INCLUDE "NvM_Platform.m"!][!//
/* NvM 10.04.00 public configuration and symbolic block IDs. */
#if (!defined NVM_CFG_H_PUBLIC)
#define NVM_CFG_H_PUBLIC

#define NVM_CFG_MAJOR_VERSION (10u)
#define NVM_CFG_MINOR_VERSION (4u)
#define NVM_CFG_PATCH_VERSION (0u)
#include "Std_Types.h"

#define NVM_DEV_ERROR_DETECT ([!CALL "Std", "value"="$detDetect"!])
#define NVM_DYNAMIC_CONFIGURATION ([!CALL "Std", "value"="NvMCommon/NvMDynamicConfiguration='true'"!])
#define NVM_API_CONFIG_CLASS_1 (1u)
#define NVM_API_CONFIG_CLASS_2 (3u)
#define NVM_API_CONFIG_CLASS_3 (7u)
#define NVM_API_CONFIG_CLASS ([!"NvMCommon/NvMApiConfigClass"!])
#define NVM_JOB_PRIORISATION [!CALL "Std", "value"="NvMCommon/NvMJobPrioritization='true'"!]
#define NVM_COMPILED_CONFIG_ID ([!"num:i(NvMCommon/NvMCompiledConfigId)"!]u)
#define NVM_DRV_MODE_SWITCH ([!CALL "Std", "value"="NvMCommon/NvMDrvModeSwitch='true'"!])
#define NVM_POLLING_MODE ([!CALL "Std", "value"="NvMCommon/NvMPollingMode='true'"!])
#define NVM_DATA_INTEGRITY_INT_BUFFER ([!CALL "Std", "value"="$vendorBuffer"!])
#define NVM_TOTAL_NUM_OF_NVRAM_BLOCKS ([!"$total"!]u)
#define NVM_INTERNAL_BUFFER_LENGTH [!IF "$stdMax=0"!](1u)[!ELSE!][!"num:i($stdMax)"!]u[!ENDIF!]
#define NVM_INTERNAL_IMMEDIATE_DATA_BUFFER_LENGTH [!IF "$immediateMax=0"!](1u)[!ELSE!][!"num:i($immediateMax)"!]u[!ENDIF!]
#define NVM_VERSION_INFO_API ([!CALL "Std", "value"="NvMCommon/NvMVersionInfoApi='true'"!])
#define NVM_SET_RAM_BLOCK_STATUS_API ([!CALL "Std", "value"="$ramStatus"!])
#define NVM_KILL_WRITEALL_API ([!CALL "Std", "value"="NvMCommonVendorParams/NvMKillWriteAllApi='true'"!])
#define NVM_REPAIR_REDUNDANT_BLOCKS_API ([!CALL "Std", "value"="$repair"!])
#define NVM_PRE_READALL_API ([!CALL "Std", "value"="NvMCommonVendorParams/NvMPreReadAllApi='true'"!])
#define NVM_DATASET_SELECTION_BITS ([!"num:i(NvMCommon/NvMDatasetSelectionBits)"!]u)
#define NVM_JOB_FORWARDING_TO_MEMORY_CORE ([!CALL "Std", "value"="$forward"!])
#define NVM_DCM_BLOCK_OFFSET 0x8000u
#define NVM_CRC_USE_INTERNAL_EXPLICIT_SYNC_BUFFER ([!CALL "Std", "value"="$syncMax>0"!])
#define NVM_USE_ASR440_CALLBACK_INTERFACE ([!CALL "Std", "value"="$asr440"!])
# define NVM_DEV_ERROR_REPORT ([!CALL "Std", "value"="$detReport"!])
[!IF "$syncMax>0"!][!//
#define NVM_CRC_INTERNAL_EXPLICIT_SYNC_BUFFER_LENGTH 0x[!"text:toupper(substring-after(num:inttohex($syncMax,8),'0x'))"!]u
[!ENDIF!][!//
#define NVM_INTERNAL_IMMEDIATE_DATA_BUFFER ([!CALL "Std", "value"="$hasImmediate"!])
#define NvM_GetDcmBlockId(MyApplBlockId) ((MyApplBlockId) | NVM_DCM_BLOCK_OFFSET)

/* The public value is also the index in NvM_BlockDescriptorTable_at. */
#define NvMConf___MultiBlockRequest (0u)
[!LOOP "$blocks"!][!//
#define NvMConf_NvMBlockDescriptor_[!"as:name(.)"!] ([!"num:i(NvMNvramBlockIdentifier)"!]u)
[!ENDLOOP!][!//

[!CALL "PlatformDefines"!][!//
#endif /* NVM_CFG_H_PUBLIC */
