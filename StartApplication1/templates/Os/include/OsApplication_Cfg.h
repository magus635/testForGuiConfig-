[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_APPLICATION_CFG_H
# define OS_APPLICATION_CFG_H
# include "Std_Types.h"
[!LOOP "node:order(OsApplication/*)"!][!//
[!VAR "id" = "text:toupper(as:name(.))"!][!//
# define OS_CFG_NUM_APP_[!"$id"!]_ALARMS ([!"num:i(count(OsAppAlarmRef/*))"!]u)
# define OS_CFG_NUM_APP_[!"$id"!]_COUNTERS ([!"num:i(count(OsAppCounterRef/*))"!]u)
# define OS_CFG_NUM_APP_[!"$id"!]_HOOKS (0u)
# define OS_CFG_NUM_APP_[!"$id"!]_ISRS ([!"num:i(count(node:refs(OsAppIsrRef/*)[OsIsrCategory='CATEGORY_2']))"!]u)
# define OS_CFG_NUM_APP_[!"$id"!]_CAT1ISRS ([!"num:i(count(node:refs(OsAppIsrRef/*)[OsIsrCategory='CATEGORY_1']))"!]u)
# define OS_CFG_NUM_APP_[!"$id"!]_SCHTS ([!"num:i(count(OsAppScheduleTableRef/*))"!]u)
# define OS_CFG_NUM_APP_[!"$id"!]_TASKS ([!"num:i(count(OsAppTaskRef/*))"!]u)
# define OS_CFG_NUM_APP_[!"$id"!]_SERVICES (0u)
[!ENDLOOP!][!//
#endif /* OS_APPLICATION_CFG_H */
