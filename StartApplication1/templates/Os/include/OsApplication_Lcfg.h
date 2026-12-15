[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_APPLICATION_LCFG_H
# define OS_APPLICATION_LCFG_H
# include "Std_Types.h"
# include "Os_Application_Types.h"
# include "Os_Lcfg.h"
# define OS_APPMASK_BITWIDTH (32u)
# define OS_APPMASK_INDEXBITWIDTH (5u)
typedef uint32 Os_AppMaskType;
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "node:order(as:modconf('Os')/OsApplication/*[OsApplicationCoreRef=$coreRef])"!][!//
extern CONST(Os_AppConfigType, OS_CONST) OsCfg_App_[!"as:name(.)"!];
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_AppConfigType, OS_CONST, OS_CONST) OsCfg_AppRefs[OS_APPID_COUNT + 1];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_APPLICATION_LCFG_H */
