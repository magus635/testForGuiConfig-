[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_HAL_LCFG_H
# define OS_HAL_LCFG_H
# include "Std_Types.h"
# include "Os_Cfg.h"
# include "Os_Types.h"
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
#define OS_CORE_ID_[!"$cid"!] OS_CORE_ID_[!"$cid"!]
[!ENDLOOP!][!//
typedef enum
{
  OS_CORE_ID_MASTER = [!"num:i(node:ref(node:ref(OsOS/OsMasterCore)/OsCoreEcucCoreRef)/EcucCoreId)"!],
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
  OS_CORE_ID_[!"$cid"!] = [!"$cid"!],
[!ENDLOOP!][!//
  OS_COREID_COUNT = [!"$coreCount"!]
} CoreIdType;
typedef uint32 Os_Hal_AddressType;
typedef uint32 Os_Hal_StackType;
#define OS_HAL_STACK_FILL_PATTERN (Os_Hal_StackType) 0xAAAAAAAAuL
#endif /* OS_HAL_LCFG_H */
