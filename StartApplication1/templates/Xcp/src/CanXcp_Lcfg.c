[!INCLUDE "Xcp_Model.m"!][!//
[!INCLUDE "CanXcp_Channel.m"!][!//
[!IF "$channelCount>0"!][!//
#define CANXCP_LCFG_SOURCE
#include "CanXcp_Lcfg.h"
#include "CanIf.h"

#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
CONST(CanXcp_XcpPduType, XCP_PBCFG) CanXcp_PduIdField[CANXCP_NUMBER_OF_CHANNELS] =
{
[!VAR "row" = "0"!][!//
[!LOOP "$rx"!][!//
[!CALL "CanPair"!][!//
[!IF "$canPair='true'"!][!//
  {
    XcpConf_XcpRxPdu_[!"as:name(.)"!],
    XcpConf_XcpTxPdu_[!"as:name($peer)"!],
    CanIfConf_CanIfTxPduCfg_[!"as:name($busTx)"!],
    [!"num:i($channelCto)"!]u,
    [!"num:i($channelDto)"!]u,
    [!"num:i($txSize)"!]u
  }[!IF "$row+1<$channelCount"!],[!ENDIF!]
[!VAR "row" = "$row+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
CONST(CanXcp_ConfigType, XCP_PBCFG) CanXcp_Config =
{
  CanXcp_PduIdField,
  NULL_PTR,
  [!"num:i($channelCount)"!]
};
#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
[!ENDIF!][!//
