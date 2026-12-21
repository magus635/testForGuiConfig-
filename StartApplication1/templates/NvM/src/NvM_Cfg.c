[!INCLUDE "NvM_Common.m"!][!//
[!INCLUDE "NvM_Platform.m"!][!//
[!INCLUDE "NvM_Storage.m"!][!//
[!INCLUDE "NvM_Block.m"!][!//
[!INCLUDE "NvM_Flags.m"!][!//
[!INCLUDE "NvM_Tables.m"!][!//
[!INCLUDE "NvM_Buffers.m"!][!//
/* NvM 10.04.00 configuration. The block ID and lower-layer block
 * number belong to different numbering schemes. */
#define NVM_CFG_SOURCE
#define NVM_H_
#define RTE_MICROSAR_PIM_EXPORT
#include "Std_Types.h"
[!IF "$useRte='true'"!][!//
#include "Rte_NvM.h"
[!ENDIF!][!//
#include "NvM_Cfg.h"
#include "NvM_PrivateCfg.h"
[!CALL "BswMInclude"!][!//
[!CALL "CallbackIncludes"!][!//
#if ((NVM_CFG_MAJOR_VERSION != (10u)) \
        || (NVM_CFG_MINOR_VERSION != (4u)))
# error "Version numbers of NvM_Cfg.c and NvM_Cfg.h are inconsistent!"
#endif
#include "SchM_NvM.h"
#define NVM_START_SEC_CONST_16
#include "NvM_MemMap.h"
CONST(uint16, NVM_CONFIG_CONST) NvM_NoOfCrcBytes_u16 = [!"num:i(NvMCommon/NvMCrcNumOfBytes)"!]u;
CONST(uint16, NVM_PRIVATE_CONST) NvM_CrcQueueSize_u16 = NVM_TOTAL_NUM_OF_NVRAM_BLOCKS;
#define NVM_STOP_SEC_CONST_16
#include "NvM_MemMap.h"
#define NVM_START_SEC_VAR_NO_INIT_8
#include "NvM_MemMap.h"
[!CALL "ConfigurationRam"!][!//
#if ((NVM_DATA_INTEGRITY_INT_BUFFER == STD_ON) || (NVM_REPAIR_REDUNDANT_BLOCKS_API == STD_ON))
[!CALL "IntegrityBuffers", "kind"="'Crc'"!][!//
[!CALL "IntegrityBuffers", "kind"="'Mac'"!][!//
#endif
[!IF "$syncMax>0"!][!//
VAR(uint8, NVM_PRIVATE_DATA) NvM_CrcInternalExplicitSyncBuffer[NVM_CRC_INTERNAL_EXPLICIT_SYNC_BUFFER_LENGTH];
[!ENDIF!][!//
[!CALL "IntegrityBuffers", "kind"="'CompCrc'"!][!//
[!CALL "IntegrityBuffers", "kind"="'CompMac'"!][!//
#define NVM_STOP_SEC_VAR_NO_INIT_8
#include "NvM_MemMap.h"
#define NVM_START_SEC_VAR_INTERNAL_BUFFER
#include "NvM_MemMap.h"
#if ((NVM_DATA_INTEGRITY_INT_BUFFER == STD_ON) || (NVM_REPAIR_REDUNDANT_BLOCKS_API == STD_ON) \
    || (NVM_JOB_FORWARDING_TO_MEMORY_CORE == STD_ON) || (NVM_SET_RAM_BLOCK_STATUS_API == STD_ON))
VAR(uint8, NVM_PRIVATE_DATA) NvM_InternalBuffer_au8[NVM_INTERNAL_BUFFER_LENGTH];
[!IF "$hasImmediate='true'"!][!//
VAR(uint8, NVM_PRIVATE_DATA) NvM_InternalImmediateDataBuffer[NVM_INTERNAL_IMMEDIATE_DATA_BUFFER_LENGTH];
[!ENDIF!][!//
#endif
[!IF "$numCrypto>0"!][!//
VAR(uint8, NVM_PRIVATE_DATA) NvM_CipheredDataBuffer[NVM_CRYPTO_BUFFER_LENGTH];
[!ENDIF!][!//
#define NVM_STOP_SEC_VAR_INTERNAL_BUFFER
#include "NvM_MemMap.h"
#define NVM_START_SEC_CONST_UNSPECIFIED
#include "NvM_MemMap.h"

[!IF "$numCrypto>0"!][!//
CONST(NvM_CsmCryptoJobType, NVM_PRIVATE_CONST) NvM_CsmCryptoJobs[NVM_NR_OF_CSM_CRYPTO_JOBS] =
[!CALL "JobTable", "jobs"="$cryptoJobs", "size"="$numCrypto"!][!//
[!ENDIF!][!//
[!IF "$numMac>0"!][!//
CONST(NvM_CsmMacJobType, NVM_PRIVATE_CONST) NvM_CsmMacJobs[NVM_NR_OF_CSM_MAC_JOBS] =
[!CALL "JobTable", "jobs"="$macJobs", "size"="$numMac"!][!//
[!ENDIF!][!//
CONST(NvM_BlockDescriptorType, NVM_CONFIG_CONST) NvM_BlockDescriptorTable_at[NVM_TOTAL_NUM_OF_NVRAM_BLOCKS] =
{
[!CALL "MultiBlock"!][!//
[!LOOP "$blocks"!][!//
[!CALL "Descriptor"!][!//
[!ENDLOOP!][!//
};
typedef unsigned int NvM_LengthCheck;
#define SizeOfRamBlockGreaterThanConfiguredLength(ramBlock, crcLength, blockLength) (((sizeof(ramBlock) - (crcLength)) > (blockLength)) ? -1 : 1)
#define SizeOfRamBlockDoesNotMatchConfiguredLength(ramBlock, crcLength, blockLength) (((sizeof(ramBlock) - (crcLength)) != (blockLength)) ? -1 : 1)
#define SizeOfRamBlockLessThanConfiguredLength(ramBlock, crcLength, blockLength) (((sizeof(ramBlock) - (crcLength)) < (blockLength)) ? -1 : 1)
[!CALL "LengthChecks", "memory"="'RAM'"!][!//
#define SizeOfRomBlockLessThanSizeOfRamBlock(romBlock, ramBlock) ((sizeof(romBlock) < sizeof(ramBlock)) ? -1 : 1)
#define SizeOfRomBlockDoesNotMatchConfiguredLength(romBlock, blockLength) ((sizeof(romBlock) != (blockLength)) ? -1 : 1)
#define SizeOfRomBlockLessThanConfiguredLength(romBlock, blockLength) ((sizeof(romBlock) < (blockLength)) ? -1 : 1)
[!CALL "LengthChecks", "memory"="'ROM'"!][!//
#define NVM_STOP_SEC_CONST_UNSPECIFIED
#include "NvM_MemMap.h"
#define NVM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "NvM_MemMap.h"
#if(NVM_API_CONFIG_CLASS != NVM_API_CONFIG_CLASS_1)
VAR(NvM_QueueEntryType, NVM_PRIVATE_DATA) NvM_JobQueue_at[NVM_SIZE_STANDARD_JOB_QUEUE + NVM_SIZE_IMMEDIATE_JOB_QUEUE];
#endif
#define NVM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "NvM_MemMap.h"
#define NVM_START_SEC_CODE
#include "NvM_MemMap.h"
FUNC(void, NVM_PRIVATE_CODE) NvM_EnterCriticalSection(void)
{
  SchM_Enter_NvM_NVM_EXCLUSIVE_AREA_0();
}
FUNC(void, NVM_PRIVATE_CODE) NvM_ExitCriticalSection(void)
{
  SchM_Exit_NvM_NVM_EXCLUSIVE_AREA_0();
}
#define NVM_STOP_SEC_CODE
#include "NvM_MemMap.h"
