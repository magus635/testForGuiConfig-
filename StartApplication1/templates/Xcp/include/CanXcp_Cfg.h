[!INCLUDE "Xcp_Model.m"!][!//
[!INCLUDE "CanXcp_Channel.m"!][!//
[!IF "$channelCount>0"!][!//
#if !defined(CANXCP_CFG_H)
#define CANXCP_CFG_H
#include "CanXcp_Types.h"
#if !defined [!"as:name(XcpConfig)"!]
#define [!"as:name(XcpConfig)"!] CanXcp_Config
#endif
[!LOOP "node:order(XcpConfig/XcpPdu/*/XcpTxPdu/*,'SHORT-NAME')"!][!//
[!IF "contains($paired,concat('|',XcpTxPduRef,'|'))"!][!//
#define XcpConf_XcpTxPdu_[!"as:name(.)"!] [!"substring-before(substring-after($txHandles,concat('|',XcpTxPduRef,'=')),'|')"!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "node:order(XcpConfig/XcpPdu/*/XcpRxPdu/*,'SHORT-NAME')"!][!//
[!IF "contains($paired,concat('|',node:ref(XcpTxPduContRef)/XcpTxPduRef,'|'))"!][!//
#define XcpConf_XcpRxPdu_[!"as:name(.)"!] [!"num:i(XcpRxPduId)"!]
[!ENDIF!][!//
[!ENDLOOP!][!//
#ifndef CANXCP_CONFIG_VARIANT
#define CANXCP_CONFIG_VARIANT XCP_CONFIGURATION_VARIANT
#endif
#define CANXCP_DEV_ERROR_DETECT [!CALL "Std", "value"="$detect"!]
#define CANXCP_DEV_ERROR_REPORT [!CALL "Std", "value"="$report"!]
#define CANXCP_VERSION_INFO_API [!CALL "Std", "value"="XcpGeneral/XcpVersionInfoApi='true'"!]
[!SELECT "XcpConfig/XcpTransportLayer/XcpOnCan"!][!//
#define CANXCP_MULTI_CONN_PROT [!CALL "Std", "value"="XcpOnCanMultiConnectionProtection='true'"!]
#define CANXCP_VARIABLE_DLC [!CALL "Std", "value"="XcpOnCanVariableDlc='true'"!]
#define CANXCP_TRANSPORT_LAYER_VERSION 0x0100u
[!IF "$daq='true'"!][!//
#define kXcpSendQueueMinSize 1u
[!ENDIF!][!//
#define CANXCP_ENABLE_CONTROL STD_ON
#define CANXCP_NUMBER_OF_CHANNELS [!"num:i($channelCount)"!]u
#define CANXCP_CONF_TIMEOUT [!"num:i(XcpOnCanConfirmationTimeout)"!]u
#define kCanXcpMaxCTO [!"$canCto"!]u
#define kCanXcpMaxDTO [!"$canDto"!]u
#define CANXCP_PDU_SIZE [!"num:i($canPduSize)"!]u
#define CANXCP_ENABLE_PDUMODE [!CALL "Std", "value"="XcpPduMode='true'"!]
[!IF "node:exists(XcpOnCanUserConfigFile)"!][!//
#include "[!"XcpOnCanUserConfigFile"!]"
[!ENDIF!][!//
[!ENDSELECT!][!//
#endif
[!ENDIF!][!//
