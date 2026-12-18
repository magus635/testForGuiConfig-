[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_Ioc.m"!][!//
#define OS_IOC_LCFG_SOURCE
#include "Std_Types.h"
#include "vstdlib.h"
#include "Os_Ioc_Cfg.h"
#include "Os_Ioc_Lcfg.h"
#include "Os_Ioc_Types.h"
#include "Os_Ioc.h"
#include "Ioc.h"
#include "Os_Fifo08.h"
#include "Os_Fifo16.h"
#include "Os_Fifo32.h"
#include "Os_Hook.h"
#include "Os_Spinlock_Lcfg.h"
#include "OsInt.h"

[!LOOP "OsIoc/OsIocIncludeHeader/*"!][!//
# include "[!"."!]"
[!ENDLOOP!][!//

#define OS_START_SEC_CODE
#include "Os_MemMap_OsCode.h"
[!LOOP "node:order(OsIoc/OsIocCommunication/*)"!][!//
[!CALL "IocChannel"!][!//
OS_LOCAL FUNC(void, OS_CODE) Os_IocCopy_[!"$channel"!]
(
  P2CONST(void, AUTOMATIC, OS_APPL_DATA) Source,
  P2VAR(void, AUTOMATIC, OS_APPL_DATA) Target
);
[!IF "string-length($initial)>0"!][!//
OS_LOCAL FUNC(void, OS_CODE) Os_IocInit_[!"$channel"!]
(
  P2VAR(void, AUTOMATIC, OS_APPL_DATA) Data
);
[!ENDIF!][!//
[!ENDLOOP!][!//
#define OS_STOP_SEC_CODE
#include "Os_MemMap_OsCode.h"

[!LOOP "node:order(OsIoc/OsIocCommunication/*)"!][!//
[!CALL "IocChannel"!][!//
#define OS_START_SEC_[!"$receiver"!]_VAR_NOCACHE_NOINIT_UNSPECIFIED
#include "Os_MemMap.h"
OS_LOCAL VAR(Os_IocReadType, OS_VAR_NOINIT) OsCfg_IocRecv_[!"$channel"!]_Dyn;
#define OS_STOP_SEC_[!"$receiver"!]_VAR_NOCACHE_NOINIT_UNSPECIFIED
#include "Os_MemMap.h"
#define OS_START_SEC_[!"$sender"!]_VAR_NOCACHE_NOINIT_UNSPECIFIED
#include "Os_MemMap.h"
OS_LOCAL VAR(Os_IocWriteType, OS_VAR_NOINIT) OsCfg_IocSend_[!"$channel"!]_Dyn;
OS_LOCAL VAR([!"$ctype"!], OS_APPL_DATA) OsCfg_Ioc_[!"$channel"!]_Buffer_Dyn;
#define OS_STOP_SEC_[!"$sender"!]_VAR_NOCACHE_NOINIT_UNSPECIFIED
#include "Os_MemMap.h"
[!ENDLOOP!][!//

[!MACRO "IocBase", "port"="", "op"="", "app"=""!][!//
  {
[!IF "string-length($spin)>0"!][!//
    &OsCfg_Spinlock_[!"$spin"!],
    OS_IOCLOCKMODE_SPINLOCKS,
[!ELSE!][!//
    NULL_PTR,
    OS_IOCLOCKMODE_INTERRUPTS,
[!ENDIF!][!//
    OS_IOC_CASTDYN_IOC[!"text:toupper($op)"!]_2_IOC(OsCfg_Ioc[!"$port"!]_[!"$channel"!]_Dyn),
    Ioc[!"$op"!],
    OS_APPID2MASK([!"$app"!])
  },
[!ENDMACRO!][!//
[!LOOP "node:order(OsIoc/OsIocCommunication/*)"!][!//
[!CALL "IocChannel"!][!//
[!LOOP "$cores"!][!//
[!IF "as:name(.)=$recvCore"!][!VAR "readTag" = "concat('CORE',num:i(node:ref(OsCoreEcucCoreRef)/EcucCoreId),'_CONST_UNSPECIFIED')"!][!ENDIF!][!//
[!IF "as:name(.)=$sendCore"!][!VAR "writeTag" = "concat('CORE',num:i(node:ref(OsCoreEcucCoreRef)/EcucCoreId),'_CONST_UNSPECIFIED')"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="$readTag"!][!//
CONST(Os_IocReadConfigType, OS_CONST) OsCfg_IocRecv_[!"$channel"!] =
{
[!CALL "IocBase", "port"="'Recv'", "op"="'Read'", "app"="$receiver"!][!//
  &OsCfg_Ioc_[!"$channel"!]_Buffer_Dyn,
  Os_IocCopy_[!"$channel"!]
};
[!CALL "Section", "action"="'STOP'", "part"="$readTag"!][!//
[!CALL "Section", "action"="'START'", "part"="$writeTag"!][!//
CONST(Os_IocWriteConfigType, OS_CONST) OsCfg_IocSend_[!"$channel"!] =
{
[!CALL "IocBase", "port"="'Send'", "op"="'Write'", "app"="$sender"!][!//
  (P2VAR(void, AUTOMATIC, OS_APPL_DATA)) &OsCfg_Ioc_[!"$channel"!]_Buffer_Dyn,
  {
    NULL_PTR,
    OS_CFG_NUM_IOC_[!"text:toupper($channel)"!]_CALLBACKS
  },
  Os_IocCopy_[!"$channel"!],
[!IF "string-length($initial)>0"!][!//
  Os_IocInit_[!"$channel"!]
[!ELSE!][!//
  NULL_PTR
[!ENDIF!][!//
};
[!CALL "Section", "action"="'STOP'", "part"="$writeTag"!][!//
[!ENDLOOP!][!//

#define OS_START_SEC_CODE
#include "Os_MemMap_OsCode.h"
[!LOOP "node:order(OsIoc/OsIocCommunication/*)"!][!//
[!CALL "IocChannel"!][!//
Std_ReturnType IocRead_[!"$channel"!]([!"$ctype"!] *Arg0)
{
  Std_ReturnType status;
  [!"$ctype"!] localVar;
  status = Os_TrapIocRead(FALSE, &OsCfg_IocRecv_[!"$channel"!], (P2VAR(void, AUTOMATIC, OS_APPL_DATA)) &localVar);
  VStdLib_MemCpy(Arg0, &localVar, (VStdLib_CntType) sizeof([!"$ctype"!]));
  return status;
}

Std_ReturnType IocWrite_[!"$channel"!](const [!"$ctype"!] *Arg0)
{
  return Os_TrapIocWrite(FALSE, &OsCfg_IocSend_[!"$channel"!], (P2CONST(void, AUTOMATIC, OS_APPL_DATA)) Arg0);
}

OS_LOCAL FUNC(void, OS_CODE) Os_IocCopy_[!"$channel"!]
(
  P2CONST(void, AUTOMATIC, OS_APPL_DATA) Source,
  P2VAR(void, AUTOMATIC, OS_APPL_DATA) Target
)
{
  VStdLib_MemCpy(Target, Source, (VStdLib_CntType) sizeof([!"$ctype"!]));
}
[!IF "string-length($initial)>0"!][!//
OS_LOCAL FUNC(void, OS_CODE) Os_IocInit_[!"$channel"!]
(
  P2VAR(void, AUTOMATIC, OS_APPL_DATA) Data
)
{
  VStdLib_MemCpy(Data, &[!"$initial"!], (VStdLib_CntType) sizeof([!"$ctype"!]));
}
[!ENDIF!][!//
[!ENDLOOP!][!//
#define OS_STOP_SEC_CODE
#include "Os_MemMap_OsCode.h"
