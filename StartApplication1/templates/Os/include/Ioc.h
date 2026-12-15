[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Ioc.m"!][!//
#ifndef IOC_H
# define IOC_H
# include "Std_Types.h"
# include "vstdlib.h"
[!LOOP "OsIoc/OsIocIncludeHeader/*"!][!//
# include "[!"."!]"
[!ENDLOOP!][!//
[!IF "$hasIoc='true'"!][!//
# define IOC_E_OK (RTE_E_OK)
# define IOC_E_NOK ((Std_ReturnType)1)
# define IOC_E_NO_DATA (RTE_E_NO_DATA)
# define IOC_E_LOST_DATA (RTE_E_LOST_DATA)
# define IOC_E_LIMIT (RTE_E_LIMIT)
# define IOC_E_CHANNEL (IOC_E_NOK)
[!ELSE!][!//
# define IOC_E_OK ((Std_ReturnType)0)
# define IOC_E_NOK ((Std_ReturnType)1)
# define IOC_E_NO_DATA ((Std_ReturnType)131)
# define IOC_E_LOST_DATA ((Std_ReturnType)64)
# define IOC_E_LIMIT ((Std_ReturnType)130)
# define IOC_E_CHANNEL ((Std_ReturnType)IOC_E_NOK)
[!ENDIF!][!//
# define OS_START_SEC_CODE
# include "Os_MemMap_OsCode.h"
[!LOOP "node:order(OsIoc/OsIocCommunication/*)"!][!//
[!CALL "IocChannel"!][!//
Std_ReturnType IocRead_[!"$channel"!]
(
  [!"$ctype"!] *Arg0
);
Std_ReturnType IocWrite_[!"$channel"!]
(
  const [!"$ctype"!] *Arg0
);
[!ENDLOOP!][!//
# define OS_STOP_SEC_CODE
# include "Os_MemMap_OsCode.h"
#endif /* IOC_H */
