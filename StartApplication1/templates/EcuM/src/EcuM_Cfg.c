[!SELECT "as:modconf('EcuM')[1]"!][!//
[!INCLUDE "EcuM_Layout.m"!][!//
/* EcuM pre-compile configuration data. */
#include "EcuM_Cbk.h"

#define ECUM_PRIVATE_CFG_PARTLY_INCLUDE
#include "EcuM_PrivateCfg.h"
#undef ECUM_PRIVATE_CFG_PARTLY_INCLUDE

#if((ECUM_CHANNELOFCOMMCHANNELREFS == STD_ON) || (ECUM_PNCOFCOMMPNCREFS == STD_ON) || (ECUM_SUPPORT_COMM == STD_ON))
#include "ComM.h"
#endif
[!IF "$sleepCount > 0 or $hasResetReason = 'true'"!][!//
#include "Mcu.h"
[!ENDIF!][!//

#if !defined (ECUM_LOCAL)
# define ECUM_LOCAL static
#endif

#if !defined (ECUM_LOCAL_INLINE)
# define ECUM_LOCAL_INLINE LOCAL_INLINE
#endif

[!CALL "EcuM_EmitCoreStatusVars"!][!//

[!IF "$comMRefCount > 1"!][!//
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
CONST(EcuM_ComMChannelRefsType, ECUM_CONST) EcuM_ComMChannelRefs[[!"num:i($comMRefCount)"!]] = {
[!CALL "EcuM_EmitReferenceRows", "symbols" = "$commSymbols", "count" = "$comMRefCount"!][!//
};
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"

[!ENDIF!][!//
[!IF "$partCount > 1"!][!//
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
CONST(EcuM_CoreStatusArrayType, ECUM_CONST) EcuM_CoreStatus[[!"num:i($partCount)"!]] = {
[!FOR "core" = "1" TO "$partCount"!][!//
  &EcuM_CoreStatus_[!"text:split($coreApps, '|')[num:i($core)]"!][!IF "$core < $partCount"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"

[!ENDIF!][!//
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
CONST(EcuM_DriverInitOneType, ECUM_CONST) EcuM_DriverInitOne[1] = {
  { EcuM_AL_DriverInitOne }
};
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"

[!IF "$partitionDataCount > 0"!][!//
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
CONST(EcuM_PartitionDataType, ECUM_CONST) EcuM_PartitionData[[!"num:i($partitionDataCount)"!]] = {
[!CALL "EcuM_EmitPartitionRows"!][!//
};
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"

[!ENDIF!][!//
[!CALL "EcuM_OptionalData", "declaration" = "''"!][!//
[!CALL "EcuM_FlexData", "declaration" = "''"!][!//
[!IF "$hasWakeTable = 'true'"!][!//
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"
CONST(EcuM_WakeupSourceListType, ECUM_CONST) EcuM_WakeupSourceList[[!"num:i($wkCount)"!]] = {
[!CALL "EcuM_EmitRows", "columns" = "$wakeColumns", "fields" = "$wakeFields", "rowData" = "$wakeRows", "count" = "$wkCount", "emptyRow" = "'FALSE:0u:ECUM_NO_COMMCHANNELREFSENDIDXOFWAKEUPSOURCELIST:ECUM_NO_COMMCHANNELREFSSTARTIDXOFWAKEUPSOURCELIST:ECUM_NO_COMMPNCREFSENDIDXOFWAKEUPSOURCELIST:ECUM_NO_COMMPNCREFSSTARTIDXOFWAKEUPSOURCELIST:255u:FALSE:0u'"!][!//
};
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_MemMap.h"

[!ENDIF!][!//
#define ECUM_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EcuM_MemMap.h"
VAR(EcuM_StateType, ECUM_VAR_NO_INIT) EcuM_ModuleState;
#define ECUM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EcuM_MemMap.h"

[!ENDSELECT!]
