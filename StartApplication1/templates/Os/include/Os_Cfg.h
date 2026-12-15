[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Target.m"!][!//
#ifndef OS_CFG_H
# define OS_CFG_H
# include "Os_Hal_Cfg.h"
# define OS_CFG_MAJOR_VERSION (2u)
# define OS_CFG_MINOR_VERSION (84u)
# define OS_CFG_PLATFORM_[!"text:toupper(OsPublishedInformation/OsPlatformName)"!] (STD_ON)
# define OS_CFG_DERIVATIVEGROUP_[!"$derivative"!] (STD_ON)
# define OS_CFG_DERIVATIVE_[!"$device"!] (STD_ON)
# define OS_CFG_COMPILER_[!"$compiler"!] (STD_ON)
# define OS_CFG_VIRTUALIZATION (STD_OFF)
[!CALL "Flag", "name"="'ERR_PARAMETERACCESS'", "on"="OsOS/OsUseParameterAccess='true'"!][!//
[!CALL "Flag", "name"="'ERR_GETSERVICEID'", "on"="OsOS/OsUseGetServiceId='true'"!][!//
[!CALL "Flag", "name"="'PRETASKHOOK'", "on"="OsOS/OsHooks/OsPreTaskHook='true'"!][!//
[!CALL "Flag", "name"="'POSTTASKHOOK'", "on"="OsOS/OsHooks/OsPostTaskHook='true'"!][!//
[!CALL "Flag", "name"="'PANICHOOK'", "on"="OsOS/OsHooks/OsPanicHook='true'"!][!//
[!CALL "Flag", "name"="'STARTUPHOOK_SYSTEM'", "on"="OsOS/OsHooks/OsStartupHook='true'"!][!//
[!CALL "Flag", "name"="'SHUTDOWNHOOK_SYSTEM'", "on"="OsOS/OsHooks/OsShutdownHook='true'"!][!//
[!CALL "Flag", "name"="'ERRORHOOK_SYSTEM'", "on"="$withErrorHook"!][!//
[!CALL "Flag", "name"="'PROTECTIONHOOK_SYSTEM'", "on"="OsOS/OsHooks/OsProtectionHook='true'"!][!//
# define OS_CFG_PERIPHERAL_COMPATIBILITY (STD_OFF)
[!CALL "Flag", "name"="'INTERRUPT_ONLY'", "on"="OsOS/OsUseCase='INTERRUPT_ONLY'"!][!//

# define DONOTCARE ((AppModeType)0)
# define OS_APPMODE_NONE ((AppModeType)0)
[!VAR "mode" = "1"!][!//
[!LOOP "node:order(OsAppMode/*)"!][!//
[!IF "as:name(.)!='OS_APPMODE_ANY'"!][!//
# define [!"as:name(.)"!] ((AppModeType)[!"num:i($mode)"!])
[!VAR "mode" = "$mode*2"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
# define OS_APPMODE_ANY ((AppModeType)255)
[!CALL "Flag", "name"="'EVENT'", "on"="$hasEvents"!][!//
[!INCLUDE "Os_Events.m"!][!//
[!LOOP "node:order(OsEvent/*)"!][!//
[!VAR "key" = "concat('|',as:name(.),':')"!][!//
# define [!"as:name(.)"!] ((EventMaskType)[!"substring-before(substring-after($eventMasks,$key),'|')"!]uLL)
[!ENDLOOP!][!//
#endif /* OS_CFG_H */
