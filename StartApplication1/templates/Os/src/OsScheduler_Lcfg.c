[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Priorities.m"!][!//
#define OS_SCHEDULER_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Scheduler_Cfg.h"
#include "Os_Scheduler_Lcfg.h"
#include "Os_Scheduler.h"
#include "Os_BitArray.h"
#include "Os_Common.h"
#include "Os_Deque.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
OS_LOCAL VAR(Os_SchedulerType, OS_VAR_NOINIT) OsCfg_Scheduler_[!"$core"!]_Dyn;
OS_LOCAL VAR(Os_BitArrayType, OS_VAR_NOINIT) OsCfg_Scheduler_[!"$core"!]_BitArray_Dyn;
OS_LOCAL OS_BITARRAY_DECLARE(OsCfg_Scheduler_[!"$core"!]_BitField_Dyn, OS_CFG_NUM_TASKQUEUES, OS_VAR_NOINIT);
[!FOR "q"="0" TO "$queues - 1"!][!//
OS_LOCAL VAR(Os_DequeType, OS_VAR_NOINIT) OsCfg_TaskQueue[!"$q"!]_[!"$core"!]_Dyn;
OS_LOCAL VAR(Os_DequeNodeType, OS_VAR_NOINIT)
  OsCfg_TaskQueueNodes[!"$q"!]_[!"$core"!]_Dyn[OS_CFG_NUM_TASKQUEUE[!"$q"!]_[!"$coreUpper"!]_SLOTS];
[!ENDFOR!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
OS_LOCAL CONST(Os_DequeConfigType, OS_CONST) OsCfg_Scheduler_[!"$core"!]_TaskQueues[OS_CFG_NUM_TASKQUEUES] =
{
[!FOR "q"="0" TO "$queues - 1"!][!//
  {
    &OsCfg_TaskQueue[!"$q"!]_[!"$core"!]_Dyn,
    OsCfg_TaskQueueNodes[!"$q"!]_[!"$core"!]_Dyn,
    OS_CFG_NUM_TASKQUEUE[!"$q"!]_[!"$coreUpper"!]_SLOTS
  }[!IF "$q+1<$queues"!],[!ENDIF!]
[!ENDFOR!][!//
};
CONST(Os_SchedulerConfigType, OS_CONST) OsCfg_Scheduler_[!"$core"!] =
{
  {
    &OsCfg_Scheduler_[!"$core"!]_BitArray_Dyn,
    OsCfg_Scheduler_[!"$core"!]_BitField_Dyn,
    (uint16)OS_BITARRAY_SIZE(OS_CFG_NUM_TASKQUEUES),
    (uint16)OS_BITARRAY_LENGTH(OS_CFG_NUM_TASKQUEUES),
  },
  &OsCfg_Scheduler_[!"$core"!]_Dyn,
  OsCfg_Scheduler_[!"$core"!]_TaskQueues,
  OS_CFG_NUM_TASKQUEUES
};
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
