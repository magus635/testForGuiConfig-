[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_XSignal.m"!][!//
#ifndef OS_XSIGNAL_LCFG_H
# define OS_XSIGNAL_LCFG_H
# include "Std_Types.h"
# include "Os_XSignal_Types.h"
# include "Os_Error_Types.h"
# include "OsInt.h"
typedef enum
{
[!VAR "id" = "0"!][!//
[!LOOP "text:order(text:split($apiList,' '))"!][!//
  XSigFunctionIdx_[!"."!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDLOOP!][!//
  OS_XSIGFUNCTIONIDX_USEDCOUNT = [!"num:i($id)"!],
[!LOOP "text:split($unusedApiList,' ')"!][!//
  XSigFunctionIdx_[!"."!] = [!"num:i($id)"!],
[!VAR "id" = "$id+1"!][!//
[!ENDLOOP!][!//
  OS_XSIGFUNCTIONIDX_COUNT = [!"num:i($id)"!]
} Os_XSigFunctionIdx;
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!IF "contains($xsReceivers,concat('|',as:name(.),'|'))"!][!//
extern CONST(Os_XSigFunctionTableConfigType, OS_CONST) OsCfg_Isr_[!"as:name(.)"!]_FuncTable;
extern CONST(Os_XSigRecvPortConfigRefType, OS_CONST) OsCfg_Isr_[!"as:name(.)"!]_PortRefs[OS_CFG_NUM_ISR_[!"text:toupper(as:name(.))"!]_PORTS + 1u];
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$hasXSig='true'"!][!//
extern CONST(Os_XSigConfigType, OS_CONST) OsCfg_XSig_[!"$core"!];
[!ENDIF!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONST(OSServiceIdType, OS_CONST) OsCfg_XSig_ServiceMap[OS_XSIGFUNCTIONIDX_COUNT + 1u];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_XSIGNAL_LCFG_H */
