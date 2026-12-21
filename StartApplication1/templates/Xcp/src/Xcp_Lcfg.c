[!INCLUDE "Xcp_Model.m"!][!//
/* Per-core send queues are shared by all protocol transports. */
#define XCP_LCFG_SOURCE
#include "Xcp.h"
#if ( XCP_DAQ == STD_ON )
# define XCP_START_SEC_VAR_NOCACHE_NO_INIT_32
# include "Xcp_MemMap.h"
[!VAR "idx" = "0"!][!//
[!LOOP "$cores"!][!//
XCP_LOCAL VAR(uint8, XCP_VAR_NO_INIT_NOCACHE) Xcp_SendQueue_Core[!"num:i($idx)"!][XCP_NUMBER_OF_CHANNELS][[!"num:i(XcpSendQueueSize)"!]u];
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
# define XCP_STOP_SEC_VAR_NOCACHE_NO_INIT_32
# include "Xcp_MemMap.h"
#endif

#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
#if( XCP_DAQ == STD_ON )
CONSTP2VAR(uint8, XCP_CONST, XCP_VAR_NO_INIT) Xcp_SendQueueRef[XCP_NUMBER_OF_CORES] =
{
[!FOR "idx" = "0" TO "$coreCount - 1"!][!//
  [!IF "$idx>0"!],[!ENDIF!]&Xcp_SendQueue_Core[!"num:i($idx)"!][0][0]
[!ENDFOR!][!//
};
CONST(uint32, XCP_CONST) Xcp_SendQueueSize[XCP_NUMBER_OF_CORES] =
{
[!FOR "idx" = "0" TO "$coreCount - 1"!][!//
  [!IF "$idx>0"!],[!ENDIF!]sizeof(Xcp_SendQueue_Core[!"num:i($idx)"!][0])
[!ENDFOR!][!//
};
CONST(Xcp_ECcIDType, XCP_CONST) Xcp_ECcIdMapping[XCP_MAX_EVENT] =
{
[!LOOP "$events"!][!//
[!VAR "owner" = "node:path(node:ref(XcpEventChannelCoreRef))"!][!//
[!VAR "idx" = "0"!][!//
[!VAR "ownerIdx" = "-1"!][!//
[!VAR "ecuId" = "0"!][!//
[!LOOP "$cores"!][!//
[!IF "node:path(.)=$owner"!][!//
[!VAR "ownerIdx" = "$idx"!][!//
[!IF "node:refexists(XcpEcuCCoreDefinitionRef)"!][!VAR "ecuId" = "node:ref(XcpEcuCCoreDefinitionRef)/EcucCoreId"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
[!IF "$ownerIdx<0"!][!ERROR "Event does not point to a configured Xcp core"!][!ENDIF!][!//
  {
    [!"num:i($ownerIdx)"!]u,
    [!"num:i($ecuId)"!]u
  }[!IF "num:i(XcpEventChannelNumber)+1<$eventCount"!],[!ENDIF!]
[!ENDLOOP!][!//
};
#endif
[!IF "string-length($station)>0"!][!//
CONST(uint8, XCP_CONST) kXcpStationId[[!"num:i(string-length($station)+1)"!]] = "[!"$station"!]";
[!ENDIF!][!//
CONST(Xcp_TlApiType, XCP_CONST) Xcp_TlApi[[!"num:i($layerCount)"!]] =
{
[!FOR "i"="0" TO "$layerCount - 1"!][!//
[!VAR "api" = "text:split($layers,'|')[num:i($i+1)]"!][!//
[!IF "$api='CddXcp'"!][!VAR "api" = "'ApplXcp'"!][!ENDIF!][!//
  {
    [!"$api"!]_Send,
    [!"$api"!]_SendFlush,
    [!"$api"!]_TLService
  }[!IF "$i+1<$layerCount"!],[!ENDIF!]
[!ENDFOR!][!//
};
[!IF "$eventInfo='true'"!][!//
[!VAR "idx" = "0"!][!//
[!LOOP "$events"!][!//
CONST(uint8, XCP_CONST) kXcpEventName_[!"num:i($idx)"!][[!"num:i(string-length(as:name(.))+1)"!]] = "[!"as:name(.)"!]";
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
CONSTP2CONST(uint8, XCP_CONST, XCP_CONST) kXcpEventName[[!"$eventCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$events"!][!//
  &kXcpEventName_[!"num:i($idx)"!][0][!IF "$idx+1<$eventCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
CONST(uint8, XCP_CONST) kXcpEventNameLength[[!"$eventCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$events"!][!//
  [!"num:i(string-length(as:name(.)))"!]u[!IF "$idx+1<$eventCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
CONST(uint8, XCP_CONST) kXcpEventCycle[[!"$eventCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$events"!][!//
  [!"num:i(XcpEventChannelTimeCycle)"!]u[!IF "$idx+1<$eventCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
CONST(uint8, XCP_CONST) kXcpEventUnit[[!"$eventCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$events"!][!//
  XCP_DAQ_[!"XcpEventChannelTimeUnit"!][!IF "$idx+1<$eventCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
CONST(uint8, XCP_CONST) kXcpEventDirection[[!"$eventCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$events"!][!//
  XCP_DAQ_EVENT_DIRECTION_[!"XcpEventChannelType"!][!IF "$idx+1<$eventCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
CONST(uint8, XCP_CONST) kXcpEventNumDaq[[!"$eventCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$events"!][!//
  [!"concat('0x',text:toupper(substring(num:inttohex(XcpEventChannelMaxDaqList,2),3)))"!]u[!IF "$idx+1<$eventCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
[!ENDIF!][!//
[!IF "$pgm='true' and $sectorCount>0"!][!//
[!VAR "idx" = "0"!][!//
[!LOOP "$sectors"!][!//
CONST(uint8, XCP_CONST) kXcpSectorName_[!"num:i($idx)"!][[!"num:i(string-length(as:name(.))+1)"!]] = "[!"as:name(.)"!]";
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
CONSTP2CONST(uint8, XCP_CONST, XCP_CONST) kXcpSectorName[[!"$sectorCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$sectors"!][!//
  &kXcpSectorName_[!"num:i($idx)"!][0][!IF "$idx+1<$sectorCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
CONST(uint8, XCP_CONST) kXcpSectorNameLength[[!"$sectorCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$sectors"!][!//
  [!"num:i(string-length(as:name(.)))"!]u[!IF "$idx+1<$sectorCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
CONST(uint32, XCP_CONST) kXcpProgramSectorStart[[!"$sectorCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$sectors"!][!//
  [!"concat('0x',text:toupper(substring(num:inttohex(XcpStartAddress,8),3)))"!]u[!IF "$idx+1<$sectorCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
CONST(uint32, XCP_CONST) kXcpProgramSectorEnd[[!"$sectorCount"!]] =
{
[!VAR "idx" = "0"!][!//
[!LOOP "$sectors"!][!//
  [!"concat('0x',text:toupper(substring(num:inttohex(XcpEndAddress,8),3)))"!]u[!IF "$idx+1<$sectorCount"!],[!ENDIF!]
[!VAR "idx" = "$idx+1"!][!//
[!ENDLOOP!][!//
};
[!ENDIF!][!//
#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
