[!INCLUDE "Os_Spinlocks.m"!][!//
#ifndef OS_TYPES_LCFG_H
# define OS_TYPES_LCFG_H
# include "Std_Types.h"
[!LOOP "node:order(OsApplication/*)"!][!//
#define [!"as:name(.)"!] [!"as:name(.)"!]
[!ENDLOOP!][!//
[!LOOP "node:order(OsTask/*)"!][!//
#define [!"as:name(.)"!] [!"as:name(.)"!]
[!ENDLOOP!][!//
[!LOOP "node:order(OsIsr/*)"!][!//
#define [!"as:name(.)"!] [!"as:name(.)"!]
[!ENDLOOP!][!//
[!LOOP "node:order(OsAlarm/*)"!][!//
#define [!"as:name(.)"!] [!"as:name(.)"!]
[!ENDLOOP!][!//
[!LOOP "node:order(OsCounter/*)"!][!//
#define [!"as:name(.)"!] [!"as:name(.)"!]
[!ENDLOOP!][!//
[!LOOP "node:order(OsScheduleTable/*)"!][!//
#define [!"as:name(.)"!] [!"as:name(.)"!]
[!ENDLOOP!][!//
[!LOOP "node:order(OsResource/*)"!][!//
#define [!"as:name(.)"!] [!"as:name(.)"!]
[!ENDLOOP!][!//

[!LOOP "node:order(OsSpinlock/*)"!][!//
[!IF "not(contains($systemLocks,concat('|',as:name(.),'|')))"!][!//
#define [!"as:name(.)"!] [!"as:name(.)"!]
[!ENDIF!][!//
[!ENDLOOP!][!//
typedef uint32 Os_AppAccessMaskType;
typedef enum
{
[!VAR "id" = "0"!][!//
[!LOOP "node:order(OsApplication/*)"!][!//
  [!"as:name(.)"!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDLOOP!][!//
  OS_APPID_COUNT = [!"num:i($id)"!],
  INVALID_OSAPPLICATION = OS_APPID_COUNT
} ApplicationType;
typedef enum
{
  OS_TRUSTEDFUNCTIONID_COUNT = 0
} TrustedFunctionIndexType;
typedef enum
{
  OS_NONTRUSTEDFUNCTIONID_COUNT = 0
} Os_NonTrustedFunctionIndexType;
typedef enum
{
  OS_FASTTRUSTEDFUNCTIONID_COUNT = 0
} Os_FastTrustedFunctionIndexType;

typedef enum
{
[!VAR "id" = "0"!][!//
[!LOOP "node:order(OsTask/*)"!][!//
  [!"as:name(.)"!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDLOOP!][!//
  OS_TASKID_COUNT = [!"num:i($id)"!],
  INVALID_TASK = OS_TASKID_COUNT
} TaskType;

typedef enum
{
[!VAR "id" = "0"!][!//
[!LOOP "node:order(OsIsr/*)"!][!//
  [!"as:name(.)"!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDLOOP!][!//
  OS_ISRID_COUNT = [!"num:i($id)"!],
  INVALID_ISR = OS_ISRID_COUNT
} ISRType;

typedef enum
{
[!VAR "id" = "0"!][!//
[!LOOP "node:order(OsAlarm/*)"!][!//
  [!"as:name(.)"!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDLOOP!][!//
  OS_ALARMID_COUNT = [!"num:i($id)"!]
} AlarmType;

typedef enum
{
[!VAR "id" = "0"!][!//
[!LOOP "node:order(OsCounter/*)"!][!//
  [!"as:name(.)"!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDLOOP!][!//
  OS_COUNTERID_COUNT = [!"num:i($id)"!]
} CounterType;

typedef enum
{
[!VAR "id" = "0"!][!//
[!LOOP "node:order(OsScheduleTable/*)"!][!//
  [!"as:name(.)"!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDLOOP!][!//
  OS_SCHTID_COUNT = [!"num:i($id)"!]
} ScheduleTableType;

typedef enum
{
[!VAR "id" = "0"!][!//
[!LOOP "node:order(OsResource/*)"!][!//
  [!"as:name(.)"!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDLOOP!][!//
  OS_RESOURCEID_COUNT = [!"num:i($id)"!]
} ResourceType;
typedef enum
{
[!VAR "id" = "0"!][!//
[!LOOP "node:order(OsSpinlock/*)"!][!//
[!IF "not(contains($systemLocks,concat('|',as:name(.),'|')))"!][!//
  [!"as:name(.)"!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
  OS_SPINLOCKID_COUNT = [!"num:i($id)"!],
  INVALID_SPINLOCK = OS_SPINLOCKID_COUNT
} SpinlockIdType;
typedef enum
{
  OS_PERIPHERALID_COUNT = 0
} Os_PeripheralIdType;
typedef enum
{
  OS_BARRIERID_COUNT = 0
} Os_BarrierIdType;
typedef enum
{
  OS_TRACE_APPID_COUNT = 0,
  OS_TRACE_INVALID_APPLICATION = OS_TRACE_APPID_COUNT + 1
} Os_TraceAppIdType;
typedef enum
{
  OS_TRACE_THREADID_COUNT = 0,
  OS_TRACE_INVALID_THREAD = OS_TRACE_THREADID_COUNT + 1
} Os_TraceThreadIdType;
typedef enum
{
  OS_TRACE_NUMBER_OF_CONFIGURED_SPINLOCKS = 0,
  OS_TRACE_NUMBER_OF_ALL_SPINLOCKS = 0,
  OS_TRACE_INVALID_SPINLOCK = OS_TRACE_NUMBER_OF_ALL_SPINLOCKS + 1
} Os_TraceSpinlockIdType;
#endif /* OS_TYPES_LCFG_H */
