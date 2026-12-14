[!/* Component memory classes are keyed by type, ordered by the instance path. */!][!//
#ifndef RTE_COMPILER_CFG_H
# define RTE_COMPILER_CFG_H
# define RTE_CODE
# define RTE_VAR_NOINIT
# define RTE_VAR_ZERO_INIT
# define RTE_VAR_INIT
# define RTE_CONST
# define RTE_APPL_DATA
# define RTE_APPL_VAR
# define RTE_APPL_CODE
# define RTE_INSTANCECONSTP2CONST CONSTP2CONST
[!IF "meta/enable_multi_core = 'true'"!][!//
# define RTE_VAR_NOINIT_NOCACHE
# define RTE_VAR_ZERO_INIT_NOCACHE
# define RTE_VAR_INIT_NOCACHE
[!ENDIF!][!//
[!LOOP "node:order(swc_components/*,'instance_name')"!][!//
[!VAR "type" = "swc_type_name"!][!//
[!VAR "prefix" = "text:toupper($type)"!][!//

# define RTE_[!"$prefix"!]_APPL_VAR
# define RTE_[!"$prefix"!]_APPL_DATA
# define RTE_[!"$prefix"!]_APPL_CODE
# define RTE_[!"$prefix"!]_APPL_CONST
# define [!"$type"!]_CODE
# define [!"$type"!]_CONST
# define [!"$type"!]_VAR_NOINIT
# define [!"$type"!]_VAR_INIT
# define [!"$type"!]_VAR_ZERO_INIT
[!ENDLOOP!][!//
[!IF "count(swc_components/*/pims/*) > 0"!][!//
# define RTE_VAR_DEFAULT_RTE_PIM_GROUP
[!ENDIF!][!//
#endif /* RTE_COMPILER_CFG_H */
