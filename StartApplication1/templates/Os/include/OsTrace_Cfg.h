[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_TRACE_CFG_H
# define OS_TRACE_CFG_H
# include "Std_Types.h"
# define OS_CFG_ORTI (STD_OFF)
# define OS_CFG_ORTI_ADDITIONAL (STD_OFF)
# define OS_CFG_OSTIMINGHOOKS (STD_OFF)
[!CALL "Flag", "name"="'ARTI'", "on"="OsOS/OsUseArti='true'"!][!//
[!LOOP "text:split('APPLICATION TASK CAT2ISR SPINLOCK PROTECTIONHOOK SERVICECALLS',' ')"!][!//
# define OS_CFG_ARTI_HOOKS_[!"."!] (STD_OFF)
[!ENDLOOP!][!//
#endif /* OS_TRACE_CFG_H */
