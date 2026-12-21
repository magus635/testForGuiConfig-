[!INCLUDE "MemIf_Model.m"!][!//
[!INCLUDE "MemIf_Api.m"!][!//
/* MemIf device services, indexed by MemIfMemHwAId. */
#define MEMIF_CFG_SOURCE
#include "Std_Types.h"
#include "MemIf.h"
[!LOOP "$devices"!][!//
[!CALL "Services"!][!//
#include "[!"$driverHeader"!]"
[!ENDLOOP!][!//

#if (   (MEMIF_CFG_MAJOR_VERSION != ([!"$cfgMajor"!]u)) \
     || (MEMIF_CFG_MINOR_VERSION != ([!"$cfgMinor"!]u)))
# error "Version numbers of MemIf_Cfg.c and MemIf_Cfg.h are inconsistent!"
#endif
#if (   (MEMIF_SW_MAJOR_VERSION != ([!"$swMajor"!]u)) \
     || (MEMIF_SW_MINOR_VERSION != ([!"$swMinor"!]u)))
# error "Version numbers of MemIf_Cfg.c and MemIf.h are inconsistent!"
#endif
#ifndef MEMIF_LOCAL
# define MEMIF_LOCAL static
#endif
#if !defined (MEMIF_LOCAL_INLINE)
# define MEMIF_LOCAL_INLINE LOCAL_INLINE
#endif
#define MEMIF_START_SEC_CONST_8
#include "MemIf_MemMap.h"
CONST(uint8, MEMIF_CONST) MemIf_NumberOfDevices = MEMIF_NUMBER_OF_DEVICES;
#define MEMIF_STOP_SEC_CONST_8
#include "MemIf_MemMap.h"
#define MEMIF_START_SEC_CODE
#include "MemIf_MemMap.h"
[!LOOP "$devices"!][!//
[!CALL "Device"!][!//
MEMIF_LOCAL_INLINE FUNC (Std_ReturnType, MEMIF_PRIVATE_CODE) [!"$wrapper"!](uint16 BlockNumber, MemIf_DataPtr_pu8 DataBufferPtr);
[!ENDLOOP!][!//

[!LOOP "$devices"!][!//
[!CALL "Services"!][!//
MEMIF_LOCAL_INLINE FUNC (Std_ReturnType, MEMIF_PRIVATE_CODE) [!"$wrapper"!](uint16 BlockNumber, MemIf_DataPtr_pu8 DataBufferPtr)
{
    return [!"$writeService"!](BlockNumber, DataBufferPtr);
}
[!ENDLOOP!][!//

#define MEMIF_STOP_SEC_CODE
#include "MemIf_MemMap.h"
#define MEMIF_START_SEC_CONST_32
#include "MemIf_MemMap.h"
CONST(MemIf_MemHwAApi_Type, MEMIF_CONST) MemIf_MemHwaApis[MEMIF_NUMBER_OF_DEVICES] =
{
[!LOOP "$devices"!][!//
[!CALL "Services"!][!//
  { /* [!"$deviceId"!] - [!"$api"!] */
    [!"$readService"!],
    [!"$wrapper"!],
    [!"$eraseService"!],
    [!"$invalidateService"!],
    [!"$cancelService"!],
    [!"$statusService"!],
    [!"$resultService"!],
    [!"$modeService"!]
  }[!IF "$deviceId+1<$deviceCount"!],[!ENDIF!]
[!ENDLOOP!][!//
};
#define MEMIF_STOP_SEC_CONST_32
#include "MemIf_MemMap.h"
