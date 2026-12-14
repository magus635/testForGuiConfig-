[!NOCODE!][!//
[!/* One queue ID per receiving endpoint. The sending endpoint follows the same binding. */!][!//
[!MACRO "QueueIdentity"!][!NOCODE!][!//
[!VAR "qid" = "concat(component_name,'_',port_name,'_',data_element_name)"!][!//
[!VAR "qApp" = "../../os_application"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "QueueConfiguration"!][!//
[!IF "$qCount>0"!][!//
[!IF "$qCount>255 or count(swc_components/*/reads/*[is_queued='true'])!=$qCount"!][!//
[!ERROR "Expected one receiving endpoint per local RTE queue, up to 255 queues"!][!//
[!ENDIF!][!//
[!IF "$partition=''"!][!//
#define RTE_START_SEC_VAR_NOINIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!LOOP "swc_components/*/reads/*[is_queued='true']"!][!//
[!CALL "QueueIdentity"!][!//
[!IF "queue_length<1 or queue_length>255"!][!ERROR!]Invalid queue length for [!"$qid"!].[!ENDERROR!][!ENDIF!]
VAR([!"c_type"!], RTE_VAR_NOINIT) Rte_Q_[!"$qid"!][[!"queue_length"!]];
[!ENDLOOP!][!//
#define RTE_STOP_SEC_VAR_NOINIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!ENDIF!][!//
#define RTE_Q_OK ((Rte_QReturnType)0)
#define RTE_Q_EMPTY ((Rte_QReturnType)1)
#define RTE_Q_FULL ((Rte_QReturnType)2)
[!VAR "qIndex" = "0"!][!//
[!LOOP "swc_components/*/reads/*[is_queued='true']"!][!//
[!CALL "QueueIdentity"!][!//
#define RTE_Q_[!"$qid"!] ([!"num:i($qIndex)"!])
[!VAR "qIndex" = "$qIndex+1"!][!//
[!ENDLOOP!][!//
[!IF "$partition=''"!][!//
[!LOOP "os_cores/*"!][!//
[!CALL "CoreContext"!][!//
[!VAR "localCount" = "count(../../swc_components/*[core_id=$core]/reads/*[is_queued='true'])"!][!//
[!IF "$localCount>0"!][!//
[!VAR "first" = "0"!][!//
[!VAR "end" = "0"!][!//
[!VAR "found" = "0"!][!//
[!LOOP "as:modconf('RteModel')/swc_components/*/reads/*[is_queued='true']"!][!//
[!IF "../../core_id=$core"!][!//
[!IF "$end>0"!][!ERROR "Queues on a core must occupy a contiguous index range"!][!ENDIF!][!//
[!VAR "found" = "1"!][!//
[!ELSEIF "$found=0"!][!//
[!VAR "first" = "$first+1"!][!//
[!ELSE!][!VAR "end" = "1"!][!ENDIF!][!//
[!ENDLOOP!][!//
#define Rte_QInit[!"$coreName"!]() (Rte_MemClr(&Rte_QRamInfo[[!"num:i($first)"!]], [!"num:i($localCount)"!]U * sizeof(Rte_QRamInfoType)))
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSEIF "count(swc_components/*[os_application=$partition]/reads/*[is_queued='true'])>0"!][!//
typedef uint8 Rte_QReturnType;
typedef uint8 Rte_QIndexType;
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"
RTE_LOCAL FUNC(Rte_QReturnType, RTE_CODE) Rte_QAddElement[!"$partition"!](Rte_QIndexType q, P2CONST(void, AUTOMATIC, RTE_APPL_DATA) pData);
RTE_LOCAL FUNC(Rte_QReturnType, RTE_CODE) Rte_QUnqueueElement[!"$partition"!](Rte_QIndexType q, P2VAR(void, AUTOMATIC, RTE_APPL_VAR) pData);
#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"
[!ENDIF!][!//
[!LOOP "os_applications/*"!][!//
[!VAR "localApp" = "."!][!//
[!VAR "bit" = "0"!][!//
[!LOOP "../../swc_components/*[os_application=$localApp]/reads/*[is_queued='true']"!][!//
[!CALL "QueueIdentity"!][!//
#define Rte_QOverflow_[!"$qid"!] (Rte_[!"$qApp"!]_QOverflow.Rte_b[!"num:i($bit)"!])
[!VAR "bit" = "$bit+1"!][!//
[!ENDLOOP!][!//
[!IF "$bit>0 and $partition=''"!][!//
#define Rte_[!"$localApp"!]_QOverflowInit() (Rte_MemClr(&Rte_[!"$localApp"!]_QOverflow, sizeof(Rte_[!"$localApp"!]_QOverflow)))
[!ELSEIF "$bit>0 and $partition=$localApp"!][!//
#define RTE_START_SEC_VAR_[!"$localApp"!]_NOINIT_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_[!"$localApp"!]_QOverflowType, RTE_VAR_NOINIT) Rte_[!"$localApp"!]_QOverflow;
#define RTE_STOP_SEC_VAR_[!"$localApp"!]_NOINIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$partition=''"!][!//
#define RTE_START_SEC_VAR_NOINIT_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_QRamInfoType, RTE_VAR_NOINIT) Rte_QRamInfo[[!"$qCount"!]];
#define RTE_STOP_SEC_VAR_NOINIT_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_START_SEC_CONST_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_QRomInfoType, RTE_CONST) Rte_QRomInfo[[!"$qCount"!]] =
{
[!VAR "remaining" = "$qCount"!][!//
[!LOOP "swc_components/*/reads/*[is_queued='true']"!][!//
[!CALL "QueueIdentity"!][!//
[!VAR "remaining" = "$remaining - 1"!][!//
  {
    (P2VAR(void, AUTOMATIC, RTE_VAR_NOINIT))&Rte_Q_[!"$qid"!][0],
    sizeof([!"c_type"!]),
    [!"queue_length"!]
  }[!IF "$remaining>0"!],[!ENDIF!]
[!ENDLOOP!][!//
};
#define RTE_STOP_SEC_CONST_UNSPECIFIED
#include "Rte_MemMap.h"
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "QueueFunctions"!][!//
[!IF "count(swc_components/*[os_application=$partition]/reads/*[is_queued='true'])>0"!][!//
[!VAR "ring" = "count(queue_buffers/*[owner_os_application=$partition and queue_length>1])"!][!//
RTE_LOCAL FUNC(Rte_QReturnType, RTE_CODE) Rte_QAddElement[!"$partition"!](Rte_QIndexType q, P2CONST(void, AUTOMATIC, RTE_APPL_DATA) pData)
{
  Rte_QReturnType ret = RTE_Q_FULL;
  P2VAR(Rte_QRamInfoType, AUTOMATIC, RTE_VAR_NOINIT) pRamI = &(Rte_QRamInfo[q]);
  P2CONST(Rte_QRomInfoType, AUTOMATIC, RTE_CONST) pRomI = &(Rte_QRomInfo[q]);
  SuspendOSInterrupts();
  if (pRamI->Rte_ElementCtr < pRomI->Rte_MaxElements)
  {
[!IF "$ring>0"!][!//
    uint8_least writeCtr = pRamI->Rte_WriteCtr;
    pRamI->Rte_WriteCtr = (uint8)((writeCtr + 1U) % pRomI->Rte_MaxElements);
[!ELSE!][!//
    uint8_least writeCtr = 0U;
    pRamI->Rte_WriteCtr = (uint8)writeCtr;
[!ENDIF!][!//
    pRamI->Rte_ElementCtr++;
    Rte_MemCpy((void *)&((uint8 *)pRomI->Rte_BasePtr)[writeCtr * pRomI->Rte_BytesPerElement], pData, pRomI->Rte_BytesPerElement);
    ret = RTE_Q_OK;
  }
  ResumeOSInterrupts();
  return(ret);
}

RTE_LOCAL FUNC(Rte_QReturnType, RTE_CODE) Rte_QUnqueueElement[!"$partition"!](Rte_QIndexType q, P2VAR(void, AUTOMATIC, RTE_APPL_VAR) pData)
{
  Rte_QReturnType ret = RTE_Q_EMPTY;
  P2VAR(Rte_QRamInfoType, AUTOMATIC, RTE_VAR_NOINIT) pRamI = &(Rte_QRamInfo[q]);
  P2CONST(Rte_QRomInfoType, AUTOMATIC, RTE_CONST) pRomI = &(Rte_QRomInfo[q]);
  SuspendOSInterrupts();
  if (0U < pRamI->Rte_ElementCtr)
  {
[!IF "$ring>0"!][!//
    uint8_least readCtr = pRamI->Rte_ReadCtr;
    pRamI->Rte_ReadCtr = (uint8)((readCtr + 1U) % pRomI->Rte_MaxElements);
[!ELSE!][!//
    uint8_least readCtr = 0U;
    pRamI->Rte_ReadCtr = (uint8)readCtr;
[!ENDIF!][!//
    pRamI->Rte_ElementCtr--;
    Rte_MemCpy(pData, (void *)&((uint8 *)pRomI->Rte_BasePtr)[readCtr * pRomI->Rte_BytesPerElement], pRomI->Rte_BytesPerElement);
    ret = RTE_Q_OK;
  }
  ResumeOSInterrupts();
  return(ret);
}
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
