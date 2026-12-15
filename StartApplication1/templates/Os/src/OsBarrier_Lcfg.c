[!INCLUDE "Os_Common.m"!][!//
#define OS_BARRIER_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Barrier_Lcfg.h"
#include "Os_Barrier.h"
#include "Os_Common.h"
#include "Os_Hal_Kernel_Lcfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!VAR "section" = "concat('BARRIER_',$tag,'_VAR_NOCACHE_NOINIT_UNSPECIFIED')"!][!//
[!CALL "Section", "action"="'START'", "part"="$section"!][!//
OS_LOCAL VAR(Os_BarrierBaseType, OS_VAR_NOINIT) OsCfg_Barrier_[!"$core"!]_Dyn;
[!CALL "Section", "action"="'STOP'", "part"="$section"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
OS_LOCAL CONST(Os_BarrierAttendeeRefType, OS_CONST) OsCfg_Barrier_AttendeeRefs[OS_COREASRCOREIDX_COUNT] =
{
[!VAR "pos" = "0"!][!//
[!LOOP "$cores"!][!//
[!VAR "pos" = "$pos+1"!][!//
  &OsCfg_Barrier_[!"as:name(.)"!][!IF "$pos<$coreCount"!],[!ENDIF!]
[!ENDLOOP!][!//
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
CONST(Os_BarrierBaseConfigType, OS_CONST) OsCfg_Barrier_[!"$core"!] =
{
  &OsCfg_Barrier_[!"$core"!]_Dyn,
  OsCfg_Barrier_AttendeeRefs,
  (Os_BarrierAttendeeIdxType)OS_COREASRCOREIDX_COUNT,
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
