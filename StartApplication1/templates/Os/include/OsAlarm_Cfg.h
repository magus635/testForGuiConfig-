[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_ALARM_CFG_H
# define OS_ALARM_CFG_H
# include "Std_Types.h"
[!CALL "Flag", "name"="'ALARM_CALLBACK_USED'", "on"="count(OsAlarm/*/OsAlarmAction/OsAlarmCallback/*)>0"!][!//
[!CALL "Flag", "name"="'ALARM_ACTIVATETASK_USED'", "on"="count(OsAlarm/*/OsAlarmAction/OsAlarmActivateTask/*)>0"!][!//
[!CALL "Flag", "name"="'ALARM_SETEVENT_USED'", "on"="count(OsAlarm/*/OsAlarmAction/OsAlarmSetEvent/*)>0"!][!//
[!CALL "Flag", "name"="'ALARM_INCREMENTCOUNTER_USED'", "on"="count(OsAlarm/*/OsAlarmAction/OsAlarmIncrementCounter/*)>0"!][!//
#endif /* OS_ALARM_CFG_H */
