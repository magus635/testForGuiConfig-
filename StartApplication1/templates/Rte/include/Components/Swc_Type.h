[!VAR "swc" = "swc_type_name"!][!//
[!VAR "prefix" = "text:toupper($swc)"!][!//
#ifndef RTE_[!"$prefix"!]_TYPE_H
# define RTE_[!"$prefix"!]_TYPE_H
# ifdef __cplusplus
extern "C"
{
# endif
# include "Rte_Type.h"

# ifndef RTE_CORE
[!/* Keep type ordering stable across all interfaces using the same CompuMethod. */!][!//
[!IF "count(compu_literals/*) > 0"!][!//
[!VAR "literals" = "concat('|',text:join(compu_literals/*/item0,'|'),'|')"!][!//
[!VAR "emitted" = "'|'"!][!//
[!VAR "masks" = "'|'"!][!//
[!LOOP "node:order(../../rte_type_defs/*[count(enum_literals/*)>0],'name')"!][!//
[!LOOP "enum_literals/*"!][!//
[!IF "contains($literals,concat('|',item0,'|')) and not(contains($emitted,concat('|',item0,'|')))"!][!//
[!VAR "emitted" = "concat($emitted,item0,'|')"!][!//
#  ifndef [!"item0"!]
#   define [!"item0"!] ([!"item1"!][!IF "item1 >= 0"!]U[!ENDIF!])
#  endif
[!VAR "symbol" = "item0"!][!//
[!LOOP "../../bit_masks/*[item0=$symbol]"!][!//
[!IF "item2 > 0 and not(contains($masks,concat('|',item1,'|')))"!][!//
[!VAR "masks" = "concat($masks,item1,'|')"!][!//
[!VAR "bits" = "num:i(item2)"!][!//
[!VAR "shift" = "0"!][!//
[!VAR "width" = "0"!][!//
[!FOR "n" = "0" TO "63"!][!//
[!IF "$bits = 0"!][!BREAK!][!ENDIF!][!//
[!IF "$bits mod 2 = 1"!][!//
[!VAR "width" = "$width + 1"!][!//
[!ELSEIF "$width = 0"!][!//
[!VAR "shift" = "$shift + 1"!][!//
[!ENDIF!][!//
[!VAR "bits" = "floor($bits div 2)"!][!//
[!ENDFOR!][!//
#  ifndef [!"item1"!]_BflMask
#   define [!"item1"!]_BflMask [!"item2"!]U
#  endif
#  ifndef [!"item1"!]_BflPn
#   define [!"item1"!]_BflPn [!"num:i($shift)"!]U
#  endif
#  ifndef [!"item1"!]_BflLn
#   define [!"item1"!]_BflLn [!"num:i($width)"!]U
#  endif
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!LOOP "type_limits/*"!][!//
#  define [!"item0"!] ([!"item1"!])
[!ENDLOOP!][!//
# endif /* !RTE_CORE */

[!/* An access and a switch point can share a declaration group. */!][!//
[!VAR "groups" = "'|'"!][!//
[!LOOP "mode_points/* | extra_mode_type_groups/*"!][!//
[!VAR "group" = "mode_decl_group_name"!][!//
[!IF "not(contains($groups,concat('|',$group,'|')))"!][!//
[!VAR "groups" = "concat($groups,$group,'|')"!][!//
# ifndef RTE_MODETYPE_[!"$group"!]
#  define RTE_MODETYPE_[!"$group"!]
typedef [!"mode_c_type"!] Rte_ModeType_[!"$group"!];
# endif
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "groups" = "'|'"!][!//
[!LOOP "mode_points/* | extra_mode_type_groups/*"!][!//
[!VAR "group" = "mode_decl_group_name"!][!//
[!IF "not(contains($groups,concat('|',$group,'|')))"!][!//
[!VAR "groups" = "concat($groups,$group,'|')"!][!//
[!LOOP "mode_values/*"!][!//
# define RTE_MODE_[!"$swc"!]_[!"$group"!]_[!"item0"!] ([!"item1"!]U)
# ifndef RTE_MODE_[!"$group"!]_[!"item0"!]
#  define RTE_MODE_[!"$group"!]_[!"item0"!] ([!"item1"!]U)
# endif
[!ENDLOOP!][!//
[!VAR "transition" = "on_transition_value"!][!//
[!IF "string-length($transition) = 0"!][!VAR "transition" = "num:i(count(mode_values/*))"!][!ENDIF!][!//
# define RTE_TRANSITION_[!"$swc"!]_[!"$group"!] ([!"$transition"!]U)
# ifndef RTE_TRANSITION_[!"$group"!]
#  define RTE_TRANSITION_[!"$group"!] ([!"$transition"!]U)
# endif
[!ENDIF!][!//
[!ENDLOOP!][!//
# ifdef __cplusplus
}
# endif
#endif /* RTE_[!"$prefix"!]_TYPE_H */
