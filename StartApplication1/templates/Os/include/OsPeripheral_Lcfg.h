[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_PERIPHERAL_LCFG_H
# define OS_PERIPHERAL_LCFG_H
# include "Std_Types.h"
# include "Os_Peripheral_Types.h"
# include "Os_Lcfg.h"
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_PeripheralConfigType, OS_CONST, OS_CONST) OsCfg_PeripheralRefs[OS_PERIPHERALID_COUNT + 1];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_PERIPHERAL_LCFG_H */
