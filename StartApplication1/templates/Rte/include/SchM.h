[!INCLUDE "Rte_ExclusiveArea.m"!][!//
[!CALL "BswProtection"!][!//
[!VAR "prefix" = "upper_prefix"!][!//
#ifndef SCHM_[!"$prefix"!]_H
# define SCHM_[!"$prefix"!]_H
# ifdef __cplusplus
extern "C" {
# endif
# include "SchM_[!"$eaApi"!]_Type.h"
[!IF "requires_os_header = 'true' and $eaExternal = 0"!][!//
# include "Os.h"
[!ENDIF!][!//
[!IF "count(schedulable_entities/*) > 0"!][!//

# define [!"$prefix"!]_START_SEC_CODE
# include "[!"memmap_header"!]"
[!LOOP "schedulable_entities/*"!][!//
FUNC([!"return_type"!], [!"$prefix"!]_CODE) [!"entry_name"!](void);
[!ENDLOOP!][!//
# define [!"$prefix"!]_STOP_SEC_CODE
# include "[!"memmap_header"!]"
[!ENDIF!][!//
[!IF "count(exclusive_areas/*[generate_function='true' or $eaExternal > 0 or mechanism='CUSTOM']) > 0"!][!//

# define RTE_START_SEC_CODE
# include "Rte_MemMap.h"
[!CALL "BswExclusiveFunctions", "declare"="'yes'"!][!//
# define RTE_STOP_SEC_CODE
# include "Rte_MemMap.h"
[!ENDIF!][!//
[!LOOP "exclusive_areas/*[generate_function='false' and $eaExternal=0 and mechanism!='CUSTOM']"!][!//
# define SchM_Enter_[!"$eaApi"!]_[!"short_name"!]() [!CALL "EaOperation", "enter"="'Enter'"!]
# define SchM_Exit_[!"$eaApi"!]_[!"short_name"!]() [!CALL "EaOperation", "enter"="'Exit'"!]
[!ENDLOOP!][!//
# ifdef __cplusplus
}
# endif
#endif /* SCHM_[!"$prefix"!]_H */
