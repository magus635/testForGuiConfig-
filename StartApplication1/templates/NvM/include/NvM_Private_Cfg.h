[!INCLUDE "NvM_Common.m"!][!//
/* NvM 10.04.00 private interface. Keep the descriptor fields in the
 * same order as the initializers in NvM_Tables.m. */
#if (!defined NVM_CFG_H_PRIVATE)
# define NVM_CFG_H_PRIVATE
#include "NvM_Cfg.h"
#include "NvM_Types.h"
# define NVM_BLOCK_FROM_DCM_ID(blockId)   ((NvM_BlockIdType)((blockId) & ((NVM_DCM_BLOCK_OFFSET) ^ 0xFFFFu)))
#include "MemIf.h"
typedef unsigned int NvM_BitFieldType;
typedef struct
{
    NvM_BitFieldType CalcRamBlockCrcEnabled : 1;
    NvM_BitFieldType BlockWriteProtEnabled : 1;
    NvM_BitFieldType BlockWriteBlockOnceEnabled : 1;
    NvM_BitFieldType ResistantToChangedSwEnabled : 1;
    NvM_BitFieldType SelectBlockForReadAllEnabled : 1;
    NvM_BitFieldType SelectBlockForPreReadAllEnabled : 1;
    NvM_BitFieldType SelectBlockForWriteAllEnabled : 1;
    NvM_BitFieldType InvokeCallbacksForReadAllEnabled : 1;
    NvM_BitFieldType InvokeCallbacksForWriteAllEnabled : 1;
    NvM_BitFieldType BlockUseSetRamBlockStatusEnabled : 1;
    NvM_BitFieldType BlockCheckLossOfRedundancyEnabled : 1;
    NvM_BitFieldType NotifyBswM : 1;
} NvM_BlockDescriptorFlagsType ;
typedef NvM_BitFieldType NvM_DataIntegrityType;
#define NVM_BLOCK_NATIVE        0x00u
#define NVM_BLOCK_REDUNDANT     0x01u
#define NVM_BLOCK_DATASET       0x02u

[!VAR "requestArg" = "'NvM_ServiceIdType ServiceId'"!][!//
[!IF "$asr440='true'"!][!VAR "requestArg" = "'NvM_BlockRequestType BlockRequest'"!][!ENDIF!][!//
typedef P2FUNC(Std_ReturnType, NVM_APPL_CODE, NvM_JobEndCbkPtrType) ([!"$requestArg"!], NvM_RequestResultType JobResult);
typedef P2FUNC(Std_ReturnType, NVM_APPL_CODE, NvM_JobEndCbkExtPtrType) (NvM_BlockIdType BlockId, [!"$requestArg"!], NvM_RequestResultType JobResult);
typedef P2FUNC(Std_ReturnType, NVM_APPL_CODE, NvM_InitCbkPtrType)(void);
typedef P2FUNC(Std_ReturnType, NVM_APPL_CODE, NvM_InitCbkExtPtrType)(NvM_BlockIdType BlockId, P2VAR(void, AUTOMATIC, NVM_APPL_DATA) BufferPtr, uint16 Length);
typedef P2FUNC(Std_ReturnType, NVM_APPL_CODE, NvM_WriteRamToNvMCbkPtrType)(P2VAR(void, AUTOMATIC, NVM_APPL_DATA) NvMBuffer);
typedef P2FUNC(Std_ReturnType, NVM_APPL_CODE, NvM_ReadRamFromNvMCbkPtrType)(P2CONST(void, AUTOMATIC, NVM_APPL_DATA) NvMBuffer);
typedef P2FUNC(void, NVM_APPL_CODE, NvM_PreWriteTransformCbkPtrType)(NvM_BlockIdType BlockId, P2VAR(void, AUTOMATIC, NVM_APPL_DATA) BufferPtr, uint16 Length);
typedef P2FUNC(Std_ReturnType, NVM_APPL_CODE, NvM_PostReadTransformCbkPtrType)(NvM_BlockIdType BlockId, P2VAR(void, AUTOMATIC, NVM_APPL_DATA) BufferPtr, uint16 Length);
typedef P2VAR(uint8, AUTOMATIC, NVM_APPL_DATA) NvM_RamAddressType;
typedef P2CONST(uint8, AUTOMATIC, NVM_APPL_CONST) NvM_RomAddressType;
#define NVM_CALC_RAM_CRC_USED [!CALL "Std", "value"="$calcRamCrc"!]
typedef P2VAR(uint8, AUTOMATIC, NVM_PRIVATE_DATA) NvM_RamDataIntegrityAddressType;
#define NVM_BLOCK_DATA_INTEGRITY_OFF             (0u)
#define NVM_BLOCK_CRC_8_ON                       (1u)
#define NVM_BLOCK_CRC_16_ON                      (2u)
#define NVM_BLOCK_CRC_32_ON                      (3u)
#define NVM_BLOCK_MAC_ON                         (4u)
#define NVM_CALC_RAM_BLOCK_CRC_ON                (1u)
#define NVM_CALC_RAM_BLOCK_CRC_OFF               (0u)
#define NVM_BLOCK_WRITE_PROT_ON                  (1u)
#define NVM_BLOCK_WRITE_PROT_OFF                 (0u)
#define NVM_BLOCK_WRITE_BLOCK_ONCE_ON            (1u)
#define NVM_BLOCK_WRITE_BLOCK_ONCE_OFF           (0u)
#define NVM_RESISTANT_TO_CHANGED_SW_ON           (1u)
#define NVM_RESISTANT_TO_CHANGED_SW_OFF          (0u)
#define NVM_SELECT_BLOCK_FOR_READALL_ON          (1u)
#define NVM_SELECT_BLOCK_FOR_READALL_OFF         (0u)
#define NVM_SELECT_BLOCK_FOR_PRE_READALL_ON      (1u)
#define NVM_SELECT_BLOCK_FOR_PRE_READALL_OFF     (0u)
#define NVM_SELECT_BLOCK_FOR_WRITEALL_ON         (1u)
#define NVM_SELECT_BLOCK_FOR_WRITEALL_OFF        (0u)
#define NVM_INVOKE_CALLBACKS_FOR_READALL_ON      (1u)
#define NVM_INVOKE_CALLBACKS_FOR_READALL_OFF     (0u)
#define NVM_INVOKE_CALLBACKS_FOR_WRITEALL_ON     (1u)
#define NVM_INVOKE_CALLBACKS_FOR_WRITEALL_OFF    (0u)
#define NVM_BLOCK_USE_SET_RAM_BLOCK_STATUS_ON    (1u)
#define NVM_BLOCK_USE_SET_RAM_BLOCK_STATUS_OFF   (0u)
#define NVM_BLOCK_CHECK_LOSS_OF_REDUNDANCY_ON    (1u)
#define NVM_BLOCK_CHECK_LOSS_OF_REDUNDANCY_OFF   (0u)
#define NVM_BLOCK_NOTIFY_BSWM_ON                 (1u)
#define NVM_BLOCK_NOTIFY_BSWM_OFF                (0u)
typedef struct
{
    NvM_RamAddressType              RamBlockDataAddr_t;
    NvM_RomAddressType              RomBlockDataAddr_pt;
    NvM_InitCbkPtrType              InitCbkFunc_pt;
    NvM_InitCbkExtPtrType           InitCbkExtFunc_pt;
    NvM_JobEndCbkPtrType            JobEndCbkFunc_pt;
    NvM_JobEndCbkExtPtrType         JobEndCbkExtFunc_pt;
    NvM_ReadRamFromNvMCbkPtrType    CbkGetMirrorFunc_pt;
    NvM_WriteRamToNvMCbkPtrType     CbkSetMirrorFunc_pt;
    NvM_PreWriteTransformCbkPtrType CbkPreWriteTransform;
    NvM_PostReadTransformCbkPtrType CbkPostReadTransform;
#if (NVM_DATA_INTEGRITY_INT_BUFFER == STD_ON)
    NvM_RamDataIntegrityAddressType RamBlockDataIntegrityAddr_t;
#endif
    NvM_RamDataIntegrityAddressType DataIntegrityRecordCompMechanismBuffer;
    NvM_BlockDescriptorFlagsType    Flags;
    uint16                          NvIdentifier_u16;
    uint16                          NvBlockLength_u16;
    uint16                          NvBlockNVRAMDataLength;
    uint8                           NvCryptoReference;
    uint16                          MacSize;
    uint8                           MacReference;
    uint8                           NvBlockCount_u8;
    uint8                           BlockPrio_u8;
    NvM_BitFieldType                DeviceId_u8           :4;
    NvM_BitFieldType                MngmtType_t           :2;
    NvM_DataIntegrityType           DataIntegritySettings :3;
} NvM_BlockDescriptorType;

[!IF "$numCrypto>0 or $numMac>0"!][!//
# include "Csm.h"
[!ENDIF!][!//
#define NVM_NR_OF_CSM_CRYPTO_JOBS [!"$numCrypto"!]u
#define NVM_NR_OF_CSM_MAC_JOBS    [!"$numMac"!]u
[!IF "$numCrypto>0 or $numMac>0"!][!//
#define NVM_CRYPTO_BUFFER_LENGTH [!"num:i($cryptoLength)"!]u
#define NVM_MAC_BUFFER_LENGTH [!"num:i($maxMac)"!]u
#define NVM_CSM_OP_MODE CRYPTO_OPERATIONMODE_SINGLECALL
#define NVM_CSM_RETRY_COUNT [!"num:i(node:fallback(NvMCommon/NvMCsmRetryCounter,0))"!]u
[!ENDIF!][!//
typedef uint32 NvM_CsmJobIdType;
typedef struct
{
  NvM_CsmJobIdType EncryptJobId;
  NvM_CsmJobIdType DecryptJobId;
} NvM_CsmCryptoJobType;
typedef struct
{
  NvM_CsmJobIdType GenerateJobId;
  NvM_CsmJobIdType VerifyJobId;
} NvM_CsmMacJobType;
typedef P2CONST(NvM_BlockDescriptorType, AUTOMATIC, NVM_CONFIG_CONST) NvM_BlockDescrPtrType;
typedef enum
{
    NVM_INT_FID_WRITE_BLOCK = 0u,
    NVM_INT_FID_READ_BLOCK,
    NVM_INT_FID_RESTORE_DEFAULTS,
    NVM_INT_FID_INVALIDATE_NV_BLOCK,
    NVM_INT_FID_ERASE_BLOCK,
    NVM_INT_FID_WRITE_ALL,
    NVM_INT_FID_READ_ALL,
    NVM_INT_FID_PRE_READ_ALL,
    NVM_INT_FID_REPAIR_REDUNDANT_BLOCKS,
    NVM_INT_FID_NO_JOB_PENDING
} NvM_InternalServiceIdType;
typedef uint8 NvM_QueueEntryRefType;
typedef struct
{
    NvM_RamAddressType          RamAddr_t;
    NvM_BlockIdType             BlockId;
    NvM_InternalServiceIdType   ServiceId;
    NvM_QueueEntryRefType       NextEntry;
    NvM_QueueEntryRefType       PrevEntry;
#if (NVM_JOB_PRIORISATION == STD_ON)
    uint8                       JobPrio;
#endif
} NvM_QueueEntryType;

#define NVM_SIZE_STANDARD_JOB_QUEUE  ([!"$standardQueue"!]u)
#define NVM_SIZE_IMMEDIATE_JOB_QUEUE ([!"$immediateQueue"!]u)
#define NVM_USE_BLOCK_ID_CHECK [!CALL "Std", "value"="$checkId"!]

#define NVM_START_SEC_CODE
#include "NvM_MemMap.h"
extern FUNC(void, NVM_PRIVATE_CODE) NvM_EnterCriticalSection(void);
extern FUNC(void, NVM_PRIVATE_CODE) NvM_ExitCriticalSection(void);
#define NVM_STOP_SEC_CODE
#include "NvM_MemMap.h"
#define NVM_START_SEC_VAR_INTERNAL_BUFFER
#include "NvM_MemMap.h"
#if ((NVM_DATA_INTEGRITY_INT_BUFFER == STD_ON) || (NVM_REPAIR_REDUNDANT_BLOCKS_API == STD_ON) \
    || (NVM_JOB_FORWARDING_TO_MEMORY_CORE == STD_ON) || (NVM_SET_RAM_BLOCK_STATUS_API == STD_ON))
extern VAR(uint8, NVM_PRIVATE_DATA) NvM_InternalBuffer_au8[];
[!IF "$hasImmediate='true'"!][!//
extern VAR(uint8, NVM_PRIVATE_DATA) NvM_InternalImmediateDataBuffer[];
[!ENDIF!][!//
#endif
[!IF "$numCrypto>0"!][!//
extern VAR(uint8, NVM_PRIVATE_DATA) NvM_CipheredDataBuffer[NVM_CRYPTO_BUFFER_LENGTH];
[!ENDIF!][!//
#define NVM_STOP_SEC_VAR_INTERNAL_BUFFER
#include "NvM_MemMap.h"
#define NVM_START_SEC_VAR_NO_INIT_8
#include "NvM_MemMap.h"
[!IF "$syncMax>0"!][!//
extern VAR(uint8, NVM_PRIVATE_DATA) NvM_CrcInternalExplicitSyncBuffer[];
[!ENDIF!][!//
#define NVM_STOP_SEC_VAR_NO_INIT_8
#include "NvM_MemMap.h"
#if(NVM_API_CONFIG_CLASS != NVM_API_CONFIG_CLASS_1)
# define NVM_START_SEC_VAR_NO_INIT_UNSPECIFIED
# include "NvM_MemMap.h"
extern VAR(NvM_QueueEntryType, NVM_PRIVATE_DATA) NvM_JobQueue_at[];
# define NVM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
# include "NvM_MemMap.h"
#endif
#define NVM_NOOFWRITEATTEMPTS [!"num:i(NvMCommon/NvMMaxNoOfWriteRetries)"!]u
#define NVM_START_SEC_CONST_16
#include "NvM_MemMap.h"
extern CONST(uint16, NVM_CONFIG_CONST) NvM_NoOfCrcBytes_u16;
extern CONST(uint16, NVM_PRIVATE_CONST) NvM_CrcQueueSize_u16;
#define NVM_STOP_SEC_CONST_16
#include "NvM_MemMap.h"
#include "Crc.h"
#define NVM_USE_CRC16 [!CALL "Std", "value"="$useCrc16"!]
#define NVM_USE_CRC32 [!CALL "Std", "value"="$useCrc32"!]

#define NVM_START_SEC_CONST_UNSPECIFIED
#include "NvM_MemMap.h"
[!IF "$numCrypto>0"!][!//
extern CONST(NvM_CsmCryptoJobType, NVM_PRIVATE_CONST) NvM_CsmCryptoJobs[NVM_NR_OF_CSM_CRYPTO_JOBS];
[!ENDIF!][!//
[!IF "$numMac>0"!][!//
extern CONST(NvM_CsmMacJobType, NVM_PRIVATE_CONST) NvM_CsmMacJobs[NVM_NR_OF_CSM_MAC_JOBS];
[!ENDIF!][!//
extern CONST(NvM_BlockDescriptorType, NVM_CONFIG_CONST) NvM_BlockDescriptorTable_at[];
#define NVM_STOP_SEC_CONST_UNSPECIFIED
#include "NvM_MemMap.h"
#endif
