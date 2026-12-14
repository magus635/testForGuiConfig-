[!INCLUDE "Rte_Types.m"!][!//
[!INCLUDE "Rte_Layout.m"!][!//
#ifndef RTE_TYPE_H
# define RTE_TYPE_H
# include "Rte.h"
# include "Rte_Cfg.h"
# ifdef RTE_CORE
[!IF "count(task_schedules/*/os_events/*) > 0"!][!//
typedef EventMaskType Rte_EventMaskType;
[!ELSE!][!//
typedef uint8 Rte_EventMaskType;
[!ENDIF!][!//
# endif

/* Implementation data types and their transitive dependencies. */
[!VAR "definedTypes" = "'|'"!][!//
[!CALL "TypeGroup", "active"="'true'"!][!//
[!IF "count(rte_type_defs/*[referenced='false'])>0"!][!//
# ifndef RTE_SUPPRESS_UNUSED_DATATYPES
[!CALL "TypeGroup", "active"="'false'"!][!//
# endif
[!ENDIF!][!//

[!CALL "CompositeDefaults", "decl"="'yes'"!][!//
# include "Rte_DataHandleType.h"
[!IF "count(swc_components/*/pims/*)>0"!][!//
# ifdef RTE_MICROSAR_PIM_EXPORT
[!LOOP "os_applications/*"!][!//
[!CALL "PimStorage", "decl"="'yes'", "owner"="."!][!//
[!ENDLOOP!][!//
# endif
[!ENDIF!][!//

typedef unsigned int Rte_BitType;
# define RTE_STATE_UNINIT (0U)
# define RTE_STATE_SCHM_START (1U)
# define RTE_STATE_SCHM_INIT (2U)
# define RTE_STATE_INIT (3U)
[!CALL "InitStates", "decl"="'yes'"!][!//

# ifdef RTE_CORE
[!CALL "QueueTypes"!][!//
[!LOOP "os_applications/*"!][!//
[!CALL "SharedStorage", "decl"="'yes'", "owner"="."!][!//
[!CALL "ModeStorage", "decl"="'yes'", "owner"="."!][!//
[!ENDLOOP!][!//
# endif /* RTE_CORE */
#endif /* RTE_TYPE_H */
