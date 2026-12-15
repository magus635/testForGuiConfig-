[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Ioc.m"!][!//
#ifndef OS_IOC_LCFG_H
# define OS_IOC_LCFG_H
# include "Std_Types.h"
# include "Os_Ioc_Types.h"
[!IF "$hasIoc='true'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIoc/OsIocCommunication/*)"!][!//
[!CALL "IocChannel"!][!//
[!IF "$recvCore=$core"!][!//
extern CONST(Os_IocReadConfigType, OS_CONST) OsCfg_IocRecv_[!"$channel"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(as:modconf('Os')/OsIoc/OsIocCommunication/*)"!][!//
[!CALL "IocChannel"!][!//
[!IF "$sendCore=$core"!][!//
extern CONST(Os_IocWriteConfigType, OS_CONST) OsCfg_IocSend_[!"$channel"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#endif /* OS_IOC_LCFG_H */
