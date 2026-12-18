[!INCLUDE "Os_Common.m"!][!//
#define OS_ERROR_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Error_Cfg.h"
#include "Os_Error_Lcfg.h"
#include "Os_Error.h"

[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
OS_LOCAL CONST(Os_LinkerSectionLabelsType, OS_CONST) OsCfg_OsCode_Section0 =
{
  (Os_AddressOfConstType)(&_OS_CODE_START),
  (Os_AddressOfConstType)(&_OS_CODE_LIMIT)
};
CONSTP2CONST(Os_LinkerSectionLabelsType, OS_CONST, OS_CONST) OsCfg_OsCode_Sections[OS_CFG_NUM_OSCODE_SECTIONS + 1u] =
{
  &OsCfg_OsCode_Section0,
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
