[!INCLUDE "Os_Common.m"!][!//
#ifndef OS_ERROR_LCFG_H
# define OS_ERROR_LCFG_H
# include "Std_Types.h"
# include "Os_Error_Cfg.h"
# include "Os_Error_Types.h"
extern uint8 _OS_CODE_START[];
extern uint8 _OS_CODE_LIMIT[];
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
extern CONSTP2CONST(Os_LinkerSectionLabelsType, OS_CONST, OS_CONST) OsCfg_OsCode_Sections[OS_CFG_NUM_OSCODE_SECTIONS + 1u];
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
#endif /* OS_ERROR_LCFG_H */
