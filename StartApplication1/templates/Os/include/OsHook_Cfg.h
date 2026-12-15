[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Hooks.m"!][!//
#ifndef OS_HOOK_CFG_H
# define OS_HOOK_CFG_H
# include "Std_Types.h"
[!CALL "Flag", "name"="'STARTUPHOOKS'", "on"="OsOS/OsHooks/OsStartupHook='true'"!][!//
[!CALL "Flag", "name"="'SHUTDOWNHOOKS'", "on"="OsOS/OsHooks/OsShutdownHook='true'"!][!//
[!CALL "Flag", "name"="'ERRORHOOKS'", "on"="$withErrorHook"!][!//
[!CALL "Flag", "name"="'PROTECTIONHOOK'", "on"="$protection"!][!//
# define OS_CFG_NUM_HOOKS ([!"num:i($coreCount*$hooksPerCore)"!]u)
#endif /* OS_HOOK_CFG_H */
