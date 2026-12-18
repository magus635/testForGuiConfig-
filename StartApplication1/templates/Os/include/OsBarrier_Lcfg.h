[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_BARRIER_LCFG_H
# define OS_BARRIER_LCFG_H
# include "Std_Types.h"
# include "Os_Barrier_Cfg.h"
# include "Os_Barrier_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
extern CONST(Os_BarrierBaseConfigType, OS_CONST) OsCfg_Barrier_[!"$core"!];
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
#endif /* OS_BARRIER_LCFG_H */
