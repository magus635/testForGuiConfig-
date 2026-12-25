[!INCLUDE "WdgM_Common.m"!][!//
[!SELECT "as:modconf('WdgM')[1]"!][!//
[!IF "$wdgmUseRte"!][!//
#if !defined (WDGM_RTE_INCLUDES_H)
# define WDGM_RTE_INCLUDES_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
[!VAR "_appSeen" = "'|'"!][!//
[!VAR "_appCount" = "0"!][!//
[!LOOP "WdgMGeneral/WdgMSupervisedEntity/*"!][!//
[!IF "node:exists(WdgMAppTaskRef) and (string-length(string(WdgMAppTaskRef)) > 0)"!][!//
[!VAR "_an" = "node:name(node:ref(WdgMAppTaskRef))"!][!//
[!IF "not(contains($_appSeen, concat('|', $_an, '|')))"!][!//
[!VAR "_appSeen" = "concat($_appSeen, $_an, '|')"!][!//
[!VAR "_appCount" = "$_appCount + 1"!][!//
# include "Rte_WdgM_[!"$_an"!]_Type.h"
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "WdgMConfigSet/*"!][!//
[!IF "node:exists(WdgMMode/WdgMGlobalMemoryAppTaskRef) and (string-length(string(WdgMMode/WdgMGlobalMemoryAppTaskRef)) > 0)"!][!//
[!VAR "_an" = "node:name(node:ref(WdgMMode/WdgMGlobalMemoryAppTaskRef))"!][!//
[!IF "not(contains($_appSeen, concat('|', $_an, '|')))"!][!//
[!VAR "_appSeen" = "concat($_appSeen, $_an, '|')"!][!//
[!VAR "_appCount" = "$_appCount + 1"!][!//
# include "Rte_WdgM_[!"$_an"!]_Type.h"
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$_appCount = 0"!][!//
# include "Rte_WdgM_Type.h"
[!ENDIF!][!//

#endif /* WDGM_RTE_INCLUDES_H */

/**********************************************************************************************************************
 *  END OF FILE: WdgM_Rte_Includes.h
 *********************************************************************************************************************/
[!ENDIF!][!//
[!ENDSELECT!][!//
