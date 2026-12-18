[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_ERROR_CFG_H
# define OS_ERROR_CFG_H
# include "Std_Types.h"
# define OS_CFG_ASSERTIONS (STD_OFF)
[!CALL "Flag", "name"="'EXTENDED_STATUS'", "on"="OsOS/OsStatus='EXTENDED'"!][!//
[!CALL "Flag", "name"="'KILLING'", "on"="OsOS/OsForcibleTermination='true'"!][!//
[!CALL "Flag", "name"="'SERVICE_PROTECTION'", "on"="OsOS/OsServiceProtection='true'"!][!//
# define OS_CFG_INTERNAL_EXCEPTION_DETECTION (STD_ON)
# define OS_CFG_NUM_OSCODE_SECTIONS (1u)
#endif /* OS_ERROR_CFG_H */
