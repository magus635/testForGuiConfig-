[!VAR "partition" = "''"!][!//
[!INCLUDE "Rte_Runtime.m"!][!//
/* Global RTE state, scheduling and BSW callbacks. */
[!CALL "RuntimeIncludes"!][!//
[!CALL "InitStates", "decl"="'no'"!][!//
[!CALL "CompositeDefaults", "decl"="'no'"!][!//
[!CALL "ComProxy"!][!//
[!CALL "RuntimePrototypes"!][!//
[!CALL "QueueConfiguration"!][!//
[!CALL "ModeIndices"!][!//
[!CALL "CounterMacros"!][!//

#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"
[!INCLUDE "Rte_Memory.m"!][!//
[!INCLUDE "Rte_Lifecycle.m"!][!//

/* Function-based scheduler locks. */
[!LOOP "bsw_modules/*[integration_order=0] | node:order(bsw_modules/*[integration_order>0],'integration_order')"!][!//
[!CALL "BswProtection"!][!//
[!CALL "BswExclusiveFunctions", "declare"="'no'"!][!//
[!ENDLOOP!][!//

[!LOOP "com_rx_callbacks/*"!][!//
FUNC(void, RTE_CODE) [!"callback_name"!](void)
{
  if (Rte_InitState == RTE_STATE_INIT)
  {
[!LOOP "targets/*"!][!//
[!IF "string-length(os_event)>0"!][!//
    (void)SetEvent([!"task_name"!], [!"os_event"!]);
[!ELSE!][!//
    (void)ActivateTask([!"task_name"!]);
[!ENDIF!][!//
[!ENDLOOP!][!//
  }
}
[!ENDLOOP!][!//
#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"
