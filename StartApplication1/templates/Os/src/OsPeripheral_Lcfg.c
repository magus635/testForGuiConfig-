[!INCLUDE "Os_Common.m"!][!//
#define OS_PERIPHERAL_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_Peripheral_Lcfg.h"
#include "Os_Peripheral.h"

[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONSTP2CONST(Os_PeripheralConfigType, OS_CONST, OS_CONST) OsCfg_PeripheralRefs[OS_PERIPHERALID_COUNT + 1] =
{
  NULL_PTR
};
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
