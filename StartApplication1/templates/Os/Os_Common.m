[!NOCODE!][!//
[!/* Os_CoreGen7 for the Cortex-R52 ASIMD / LLVM HighTec port. */!][!//
[!VAR "cores" = "node:order(as:modconf('Os')/OsCore/*)"!][!//
[!VAR "coreCount" = "num:i(count($cores))"!][!//
[!VAR "hasEvents" = "count(as:modconf('Os')/OsEvent/*)>0"!][!//
[!VAR "hasIoc" = "count(as:modconf('Os')/OsIoc/OsIocCommunication/*)>0"!][!//
[!VAR "withErrorHook" = "as:modconf('Os')/OsOS/OsHooks/OsErrorHook='true'"!][!//
[!VAR "derivative" = "text:toupper(as:name(as:modconf('Os')/OsPublishedInformation/OsDerivativeInformation/*[1]))"!][!//
[!IF "$coreCount=0"!][!ERROR "Os requires at least one configured core"!][!ENDIF!][!//

[!MACRO "Core"!][!NOCODE!][!//
[!VAR "core" = "as:name(.)"!][!//
[!VAR "cid" = "num:i(node:ref(OsCoreEcucCoreRef)/EcucCoreId)"!][!//
[!VAR "physical" = "num:i(node:ref(OsCorePhysicalCoreRef)/OsPhysicalCoreId)"!][!//
[!VAR "coreRef" = "OsCoreEcucCoreRef"!][!//
[!VAR "coreUpper" = "text:toupper($core)"!][!//
[!VAR "tag" = "concat('CORE',$cid)"!][!//
[!VAR "systemApp" = "as:name(node:ref(OsCoreSystemApplication))"!][!//
[!VAR "idle" = "as:name(node:ref(OsCoreIdleTask))"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!MACRO "Section", "action"="", "part"=""!][!//
#define OS_[!"$action"!]_SEC_[!"$part"!]
#include "Os_MemMap_OsSections.h"
[!ENDMACRO!][!//

[!MACRO "Flag", "name"="", "on"=""!][!//
# define OS_CFG_[!"$name"!] ([!IF "$on='true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!])
[!ENDMACRO!][!//

[!MACRO "Access", "refs"="", "home"=""!][!NOCODE!][!//
[!VAR "mask" = "''"!][!//
[!VAR "join" = "''"!][!//
[!VAR "nApps" = "0"!][!//
[!LOOP "node:order(as:modconf('Os')/OsApplication/*)"!][!//
[!VAR "appName" = "as:name(.)"!][!//
[!IF "$appName=$home or contains(concat($refs,'|'),concat('/',$appName,'|'))"!][!//
[!VAR "mask" = "concat($mask,$join,'OS_APPID2MASK(',$appName,')')"!][!//
[!VAR "join" = "' | '"!][!//
[!VAR "nApps" = "$nApps+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$nApps>1"!][!VAR "mask" = "concat('(',$mask,')')"!][!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
