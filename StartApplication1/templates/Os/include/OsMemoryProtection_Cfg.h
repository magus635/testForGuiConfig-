[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_MEMORYPROTECTION_CFG_H
# define OS_MEMORYPROTECTION_CFG_H
# include "Std_Types.h"
[!VAR "mp" = "OsOS/OsScalabilityClass='SC3' or OsOS/OsScalabilityClass='SC4'"!][!//
[!CALL "Flag", "name"="'MEMORY_PROTECTION'", "on"="$mp"!][!//
[!CALL "Flag", "name"="'MEMORY_PROTECTION_FOR_APPLICATIONS'", "on"="$mp"!][!//
# define OS_CFG_MEMORY_PROTECTION_FOR_THREADS (STD_OFF)
#endif /* OS_MEMORYPROTECTION_CFG_H */
