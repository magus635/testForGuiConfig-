[!/* The OS can define applications with no RTE task or component. */!][!//
#ifndef RTE_MAIN_H
# define RTE_MAIN_H
# include "Rte.h"

# define RTE_START_SEC_CODE
# include "Rte_MemMap.h"
FUNC(void, RTE_CODE) SchM_Init(void);
FUNC(void, RTE_CODE) SchM_Start(void);
FUNC(void, RTE_CODE) SchM_StartTiming(void);
[!IF "meta/enable_multi_core = 'true'"!][!//
[!LOOP "os_cores/*"!][!//
FUNC(void, RTE_CODE) SchM_StartTiming[!"."!](void);
[!ENDLOOP!][!//
[!ENDIF!][!//
FUNC(void, RTE_CODE) SchM_Deinit(void);
FUNC(Std_ReturnType, RTE_CODE) Rte_Start(void);
FUNC(Std_ReturnType, RTE_CODE) Rte_Stop(void);
[!IF "meta/disable_rte_init_memory != 'true'"!][!//
FUNC(void, RTE_CODE) Rte_InitMemory(void);
[!LOOP "os_applications/*"!][!//
[!VAR "app" = "."!][!//
[!IF "count(../../task_schedules/*[os_application=$app]) > 0 or count(../../swc_components/*[os_application=$app]) > 0"!][!//
FUNC(void, RTE_CODE) Rte_InitMemory_[!"$app"!](void);
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
# define RTE_STOP_SEC_CODE
# include "Rte_MemMap.h"
#endif /* RTE_MAIN_H */
