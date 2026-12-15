[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_XSignal.m"!][!//
#ifndef OS_XSIGNAL_CFG_H
# define OS_XSIGNAL_CFG_H
# include "Std_Types.h"
[!CALL "Flag", "name"="'XSIGNAL'", "on"="$hasXSig"!][!//
[!CALL "Flag", "name"="'XSIG_USEASYNC'", "on"="OsOS/OsUseXSignalAsyncApiCalls='true'"!][!//
[!IF "$hasXSig='true'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "XSReceivers"!][!//
# define OS_CFG_NUM_XSIG_[!"$coreUpper"!]_ISRS ([!"num:i($isrCount)"!]u)
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
[!IF "$xsFrom=$core"!][!//
# define [!"$xsBuffer"!] ([!"$xsSize"!]u)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($isrNames,' ')"!][!//
[!VAR "rxIsr" = "."!][!//
[!VAR "portCount" = "0"!][!//
[!LOOP "text:split($xsChannels,' ')"!][!//
[!IF "text:split(.,'|')[3]=$rxIsr"!][!VAR "portCount" = "$portCount+1"!][!ENDIF!][!//
[!ENDLOOP!][!//
# define OS_CFG_NUM_ISR_[!"text:toupper($rxIsr)"!]_PORTS ([!"num:i($portCount)"!]u)
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#endif /* OS_XSIGNAL_CFG_H */
