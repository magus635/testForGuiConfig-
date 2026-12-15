[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Hooks.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Ioc.m"!][!//
[!INCLUDE "Os_Interrupts.m"!][!//
[!INCLUDE "Os_IsrLevels.m"!][!//
#ifndef OS_CORE_CFG_H
# define OS_CORE_CFG_H
# include "Std_Types.h"
[!CALL "Flag", "name"="'THREAD_FPU_CONTEXT_FOR_ALL_THREADS_ENABLED'", "on"="OsOS/OsFpuUsage='ALL'"!][!//
[!CALL "Flag", "name"="'THREAD_FPU_CONTEXT_ENABLED'", "on"="OsOS/OsFpuUsage!='NONE'"!][!//
# define OS_CFG_OS_PRESTARTTASK (STD_OFF)
# define OS_CFG_NUM_BARRIERS ([!"num:i(count(OsBarrier/*))"!]u)
# define OS_CFG_NUM_ISRLEVELS ([!"$numLevels"!]u)
# define OS_CFG_NUM_SYSTEM_SPINLOCKS ([!"num:i(count(OsSpinlock/*))"!]u)
# define OS_CFG_COREPHYSICALID_COUNT ([!"$coreCount"!]u)
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!VAR "apps" = "count(as:modconf('Os')/OsApplication/*[OsApplicationCoreRef=$coreRef])"!][!//
[!VAR "nRes" = "0"!][!//
[!VAR "nStack" = "0"!][!//
[!VAR "nIoc" = "0"!][!//
[!LOOP "as:modconf('Os')/OsIoc/OsIocCommunication/*"!][!//
[!CALL "IocChannel"!][!//
[!IF "$recvCore=$core"!][!VAR "nIoc" = "$nIoc+1"!][!ENDIF!][!//
[!IF "$sendCore=$core"!][!VAR "nIoc" = "$nIoc+1"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "nIsr" = "0"!][!//
[!LOOP "as:modconf('Os')/OsResource/*"!][!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!VAR "nRes" = "$nRes+1"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "as:modconf('Os')/OsOS/OsStackSummary/OsStack/*"!][!IF "as:name(node:ref(OsStackCore))=$core"!][!VAR "nStack" = "$nStack+1"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "as:modconf('Os')/OsIsr/*[OsIsrCategory='CATEGORY_2']"!][!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!VAR "nIsr" = "$nIsr+1"!][!ENDIF!][!ENDLOOP!][!//
# define OS_CFG_NUM_CORE_[!"$coreUpper"!]_APPS ([!"num:i($apps - 1)"!]u)
# define OS_CFG_NUM_CORE_[!"$coreUpper"!]_HOOKS ([!"$hooksPerCore"!]u)
# define OS_CFG_NUM_CORE_[!"$coreUpper"!]_IOCS ([!"num:i($nIoc)"!]u)
# define OS_CFG_NUM_CORE_[!"$coreUpper"!]_RESOURCES ([!"num:i($nRes)"!]u)
# define OS_CFG_NUM_CORE_[!"$coreUpper"!]_STACKS ([!"num:i($nStack)"!]u)
# define OS_CFG_NUM_CORE_[!"$coreUpper"!]_ISRS ([!"num:i($nIsr)"!]u)
[!ENDLOOP!][!//
#endif /* OS_CORE_CFG_H */
