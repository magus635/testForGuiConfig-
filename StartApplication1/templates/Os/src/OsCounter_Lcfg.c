[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
#define OS_COUNTER_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Counter_Cfg.h"
#include "Os_Counter_Lcfg.h"
#include "Os_Counter.h"
#include "Os_Application_Lcfg.h"
#include "Os_Cfg.h"
#include "Os_Common.h"
#include "Os_Core_Lcfg.h"
#include "Os_CollectionInt.h"
#include "Os_PriorityQueue.h"
#include "Os_ArrayList.h"
#include "Os_Timer.h"
#include "Os_Hal_Cfg.h"
#include "Os_Hal_Timer_Lcfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsCounter/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!VAR "timerName"="as:name(.)"!][!//
OS_LOCAL VAR(Os_CollectionNodeType, OS_VAR_NOINIT)
  OsCfg_Counter_[!"$timerName"!]_PriorityQueue_Collection_Nodes_Dyn[OS_CFG_NUM_COUNTER_[!"text:toupper($timerName)"!]_JOBS + 1u];
OS_LOCAL VAR(Os_CollectionType, OS_VAR_NOINIT) OsCfg_Counter_[!"$timerName"!]_PriorityQueue_Collection_Dyn;
OS_LOCAL VAR(Os_TimerPfrtType, OS_VAR_NOINIT) OsCfg_Counter_[!"$timerName"!]_Dyn;
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsCounter/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!CALL "Object"!][!//
[!CALL "Access", "refs"="text:join(OsCounterAccessingApplication/*,'|')", "home"="$owner"!][!//
CONST(Os_PriorityQueueConfigType, OS_CONST) OsCfg_Counter_[!"$name"!]_PriorityQueue =
{
  OsCfg_Counter_[!"$name"!]_PriorityQueue_Collection_Nodes_Dyn,
  &OsCfg_Counter_[!"$name"!]_PriorityQueue_Collection_Dyn,
  (Os_CollectionNodeIdxType)OS_CFG_NUM_COUNTER_[!"text:toupper($name)"!]_JOBS
};
CONST(Os_TimerPfrtConfigType, OS_CONST) OsCfg_Counter_[!"$name"!] =
{
  {
    {
      {
        OSMAXALLOWEDVALUE_[!"$name"!],
        OS_TIMERPFRT_GETMAXCOUNTINGVALUE(OSMAXALLOWEDVALUE_[!"$name"!]),
        OS_TIMERPFRT_GETMAXDIFFERENTIALVALUE(OSMAXALLOWEDVALUE_[!"$name"!]),
        OSMINCYCLE_[!"$name"!],
        OSTICKSPERBASE_[!"$name"!]
      },
      OS_COUNTER_CASTCONFIG_PRIORITYQUEUE_2_COLLECTION(OsCfg_Counter_[!"$name"!]_PriorityQueue),
      OS_COLLECTIONTYPE_PRIORITYQUEUE,
      OS_TIMERTYPE_PERIODIC_FREE_RUNNING_TIMER,
      &OsCfg_Core_[!"$core"!],
      &OsCfg_App_[!"$owner"!],
      [!"$mask"!]
    },
    OS_ISR_CASTDYN_TIMERSW_2_TIMERPFRT(OsCfg_Counter_[!"$name"!]_Dyn)
  },
  [!"num:i(OsCounterTicksPerBase)"!]UL,
  OS_TIMERPFRT_HARDWAREGETMAXDIFFERENTIALVALUE(1073741823UL),
  OS_TIMERPFRT_HARDWAREGETMAXCOUNTINGVALUE(1073741823UL),
  &OsCfg_Hal_TimerFrt_[!"$name"!]
};
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_CounterConfigType, OS_CONST, OS_CONST) OsCfg_CounterRefs[OS_COUNTERID_COUNT + 1u] =
{
[!LOOP "node:order(OsCounter/*)"!][!//
  OS_COUNTER_CASTCONFIG_TIMERPFRT_2_COUNTER(OsCfg_Counter_[!"as:name(.)"!]),
[!ENDLOOP!][!//
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
