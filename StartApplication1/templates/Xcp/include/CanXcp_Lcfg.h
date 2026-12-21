[!INCLUDE "Xcp_Model.m"!][!//
[!IF "$canIndex>=0"!][!//
#if !defined(CANXCP_LCFG_H)
#define CANXCP_LCFG_H
#include "CanXcp_Types.h"
#include "CanXcp_Cfg.h"
#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
extern CONST(CanXcp_XcpPduType, XCP_PBCFG) CanXcp_PduIdField[CANXCP_NUMBER_OF_CHANNELS];
extern CONST(CanXcp_ConfigType, XCP_PBCFG) CanXcp_Config;
#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
#endif
[!ENDIF!][!//
