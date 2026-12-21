[!INCLUDE "MemIf_Model.m"!][!//
[!INCLUDE "MemIf_Platform.m"!][!//
/* MemIf configuration interface. Include through MemIf.h for MemIf_Types.h. */
#if !defined (MEMIF_CFG_H)
# define MEMIF_CFG_H

[!CALL "PlatformDefines"!][!//

# define MEMIF_CFG_MAJOR_VERSION ([!"$cfgMajor"!]u)
# define MEMIF_CFG_MINOR_VERSION ([!"$cfgMinor"!]u)
# define MEMIF_DEV_ERROR_DETECT ([!CALL "Std", "value"="$detect"!])
# define MEMIF_DEV_ERROR_REPORT ([!CALL "Std", "value"="$report"!])
[!IF "$report='true'"!][!//
#include "Det.h"
[!ENDIF!][!//
# define MEMIF_VERSION_INFO_API ([!CALL "Std", "value"="MemIfGeneral/MemIfVersionInfoApi='true'"!])

/* MemIf device handles used by NvM, in dispatch table order. */
[!LOOP "$devices"!][!//
[!CALL "Device"!][!//
#define MEMIF_[!"$api"!] ([!"$deviceId"!]u)
[!ENDLOOP!][!//
# define MEMIF_NUMBER_OF_DEVICES ([!"$deviceCount"!]u)
typedef P2FUNC (Std_ReturnType, MEMIF_CODE, MemIf_ApiReadType) (uint16 BlockNumber, uint16 BlockOffset, MemIf_DataPtr_pu8 DataBufferPtr, uint16 Length);
typedef P2FUNC (Std_ReturnType, MEMIF_CODE, MemIf_ApiWriteType) (uint16 BlockNumber, MemIf_DataPtr_pu8 DataBufferPtr);
typedef P2FUNC (Std_ReturnType, MEMIF_CODE, MemIf_ApiEraseImmediateBlockType) (uint16 BlockNumber);
typedef P2FUNC (Std_ReturnType, MEMIF_CODE, MemIf_ApiInvalidateBlockType) (uint16 BlockNumber);
typedef P2FUNC (void, MEMIF_CODE, MemIf_ApiCancelType)(void);
typedef P2FUNC (MemIf_StatusType, MEMIF_CODE, MemIf_ApiGetStatusType)(void);
typedef P2FUNC (MemIf_JobResultType, MEMIF_CODE, MemIf_ApiGetJobResultType)(void);
typedef P2FUNC (void, MEMIF_CODE, MemIf_ApiSetModeType)(MemIf_ModeType Mode);
typedef struct
{
	MemIf_ApiReadType                   Read;
	MemIf_ApiWriteType                  Write;
	MemIf_ApiEraseImmediateBlockType    EraseImmediateBlock;
	MemIf_ApiInvalidateBlockType        InvalidateBlock;
	MemIf_ApiCancelType                 Cancel;
	MemIf_ApiGetStatusType              GetStatus;
	MemIf_ApiGetJobResultType           GetJobResult;
	MemIf_ApiSetModeType                SetMode;
} MemIf_MemHwAApi_Type;
# define MEMIF_START_SEC_CONST_8
# include "MemIf_MemMap.h"
extern CONST(uint8, MEMIF_CONST) MemIf_NumberOfDevices;
# define MEMIF_STOP_SEC_CONST_8
# include "MemIf_MemMap.h"
# define MEMIF_START_SEC_CONST_32
# include "MemIf_MemMap.h"
extern CONST(MemIf_MemHwAApi_Type, MEMIF_CONST) MemIf_MemHwaApis[MEMIF_NUMBER_OF_DEVICES];
# define MEMIF_STOP_SEC_CONST_32
# include "MemIf_MemMap.h"
#endif
