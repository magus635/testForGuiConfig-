[!VAR "partition" = "."!][!//
[!VAR "partitionSection" = "text:toupper($partition)"!][!//
[!SELECT "as:modconf('RteModel')"!][!//
[!INCLUDE "Rte_Runtime.m"!][!//
[!INCLUDE "Rte_Communication.m"!][!//
/* RTE partition [!"$partition"!]. The OS owns the task entry points. */
[!CALL "RuntimeIncludes"!][!//
[!CALL "PimStorage", "decl"="'no'", "owner"="$partition"!][!//
[!IF "count(shared_buffers/*)>0"!][!//
[!CALL "SharedStorage", "decl"="'no'", "owner"="$partition"!][!//
[!ENDIF!][!//
[!CALL "ComProxy"!][!//
[!IF "count(shared_buffers/*)=0"!][!//
[!CALL "SharedStorage", "decl"="'no'", "owner"="$partition"!][!//
[!ENDIF!][!//
[!CALL "RuntimePrototypes"!][!//
[!CALL "QueueConfiguration"!][!//
[!CALL "ModeStorage", "decl"="'no'", "owner"="$partition"!][!//
[!CALL "CounterMacros"!][!//
[!IF "count(shared_buffers/*)>0"!][!//
#define RTE_START_SEC_VAR_[!"$partition"!]_ZERO_INIT_UNSPECIFIED
#include "Rte_MemMap.h"
#define RTE_STOP_SEC_VAR_[!"$partition"!]_ZERO_INIT_UNSPECIFIED
#include "Rte_MemMap.h"
[!ENDIF!][!//

#define RTE_START_SEC_[!"$partitionSection"!]_CODE
#include "Rte_MemMap.h"
[!CALL "InitializePartition"!][!//
[!LOOP "node:order(swc_components/*[os_application=$partition],'instance_name')"!][!//
[!CALL "SwcContext"!][!//
[!LOOP "writes/*[is_accessed='true' and is_queued='true'] | writes/*[is_accessed='true' and is_queued='false']"!][!//
[!CALL "DataFunction"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!LOOP "node:order(swc_components/*[os_application=$partition],'instance_name')"!][!//
[!CALL "SwcContext"!][!//
[!LOOP "reads/*[is_accessed='true']"!][!//
[!CALL "DataFunction"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!LOOP "node:order(swc_components/*[os_application=$partition],'instance_name')"!][!//
[!CALL "SwcContext"!][!//
[!LOOP "calls/*"!][!//
[!CALL "OperationFunction"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//

[!CALL "QueueFunctions"!][!//
[!LOOP "swc_components/*[os_application=$partition]"!][!//
[!CALL "SwcContext"!][!//
[!LOOP "mode_points/*[mode_switch_ack='true']"!][!//
FUNC(Std_ReturnType, RTE_CODE) Rte_SwitchAck_[!"$swc"!]_[!"port_name"!]_[!"mode_group_name"!](void)
{
  return RTE_E_UNCONNECTED;
}
[!ENDLOOP!][!//
[!LOOP "mode_points/*[kind='SWITCH'] | mode_points/*[kind='ACCESS']"!][!//
[!CALL "ModeFunction"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
#define RTE_STOP_SEC_[!"$partitionSection"!]_CODE
#include "Rte_MemMap.h"

[!INCLUDE "Rte_Tasks.m"!][!//
[!ENDSELECT!][!//
