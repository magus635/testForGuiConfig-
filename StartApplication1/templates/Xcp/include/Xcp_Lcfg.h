[!INCLUDE "Xcp_Model.m"!][!//
#if !defined(XCP_LCFG_H)
#define XCP_LCFG_H
#include "Xcp_Types.h"
#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
#if( XCP_DAQ == STD_ON )
extern CONSTP2VAR(uint8, XCP_VAR_NO_INIT, AUTOMATIC) Xcp_SendQueueRef[XCP_NUMBER_OF_CORES];
extern CONST(uint32, XCP_CONST) Xcp_SendQueueSize[XCP_NUMBER_OF_CORES];
extern CONST(Xcp_ECcIDType, XCP_CONST) Xcp_ECcIdMapping[XCP_MAX_EVENT];
#endif
[!IF "string-length($station)>0"!][!//
extern CONST(uint8, XCP_CONST) kXcpStationId[[!"num:i(string-length($station)+1)"!]];
[!ENDIF!][!//
extern CONST(Xcp_TlApiType, XCP_CONST) Xcp_TlApi[[!"num:i($layerCount)"!]];
[!IF "$eventInfo='true'"!][!//
[!VAR "idx" = "0"!][!//
[!LOOP "$events"!][!//
extern CONST(uint8, XCP_CONST) kXcpEventName_[!"num:i($idx)"!][[!"num:i(string-length(as:name(.))+1)"!]];
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
extern CONSTP2CONST(uint8, XCP_CONST, XCP_CONST) kXcpEventName[[!"$eventCount"!]];
extern CONST(uint8, XCP_CONST) kXcpEventNameLength[[!"$eventCount"!]];
extern CONST(uint8, XCP_CONST) kXcpEventCycle[[!"$eventCount"!]];
extern CONST(uint8, XCP_CONST) kXcpEventUnit[[!"$eventCount"!]];
extern CONST(uint8, XCP_CONST) kXcpEventDirection[[!"$eventCount"!]];
extern CONST(uint8, XCP_CONST) kXcpEventNumDaq[[!"$eventCount"!]];
[!ENDIF!][!//
[!LOOP "node:order(XcpConfig/XcpEventChannel/*,'SHORT-NAME')"!][!//
#define XcpConf_XcpEventChannel_[!"as:name(.)"!] [!"num:i(XcpEventChannelNumber)"!]
[!ENDLOOP!][!//
[!IF "$pgm='true' and $sectorCount>0"!][!//
[!VAR "idx" = "0"!][!//
[!LOOP "$sectors"!][!//
extern CONST(uint8, XCP_CONST) kXcpSectorName_[!"num:i($idx)"!][[!"num:i(string-length(as:name(.))+1)"!]];
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
extern CONSTP2CONST(uint8, XCP_CONST, XCP_CONST) kXcpSectorName[[!"$sectorCount"!]];
extern CONST(uint8, XCP_CONST) kXcpSectorNameLength[[!"$sectorCount"!]];
extern CONST(uint32, XCP_CONST) kXcpProgramSectorStart[[!"$sectorCount"!]];
extern CONST(uint32, XCP_CONST) kXcpProgramSectorEnd[[!"$sectorCount"!]];
[!ENDIF!][!//
#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
#endif
