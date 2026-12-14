[!VAR "component" = "swc_type_name"!][!//
[!VAR "app" = "os_application"!][!//
/* Deliberately re-entrant. Each inclusion maps one component section. */
[!LOOP "text:split('START STOP', ' ')"!][!//
[!VAR "action" = "."!][!//
[!LOOP "text:split('CODE CONST_UNSPECIFIED VAR_NOINIT_UNSPECIFIED VAR_INIT_UNSPECIFIED VAR_ZERO_INIT_UNSPECIFIED', ' ')"!][!//
[!VAR "section" = "concat($component,'_',$action,'_SEC_',.)"!][!//
#ifdef [!"$section"!]
# undef [!"$section"!]
[!IF "starts-with(.,'VAR_') and string-length($app) > 0"!][!//
# define OS_[!"$action"!]_SEC_[!"$app"!]_VAR_[!IF ".='VAR_NOINIT_UNSPECIFIED'"!]NOINIT_[!ENDIF!]UNSPECIFIED
[!ELSEIF ".='CONST_UNSPECIFIED' and $action='STOP'"!][!//
# define STOP_SEC_CONST
[!ELSE!][!//
# define [!"$action"!]_SEC_[!"."!]
[!ENDIF!][!//
# include "MemMap.h"
#endif

[!ENDLOOP!][!//
[!ENDLOOP!][!//
