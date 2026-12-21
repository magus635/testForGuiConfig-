[!NOCODE!][!//
[!/* Protocol model shared by C, CAN and measurement descriptions.
     Array indices belong to the protocol, not the bus driver. */!]
[!MACRO "Std", "value"=""!][!IF "$value='true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ENDMACRO!]
[!IF "var:defined('implementation_config_variant')"!][!//
[!IF "contains(string($implementation_config_variant),'POST-BUILD')"!][!//
[!ERROR "Xcp post-build configurations are not supported in this THA6206 project"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "report" = "XcpGeneral/XcpDevErrorDetect='true'"!][!//
[!VAR "detect" = "$report='true' or XcpGeneral/XcpSafeBswChecks='true'"!][!//
[!VAR "daq" = "node:exists(XcpCmdConfig/XcpDaqAndStim)"!][!//
[!VAR "stim" = "$daq='true' and XcpCmdConfig/XcpDaqAndStim/XcpSynchronousDataStimulation='true'"!][!//
[!VAR "eventInfo" = "$daq='true' and XcpCmdConfig/XcpDaqAndStim/XcpGetDAQEventInfo='true'"!][!//
[!VAR "sync" = "node:exists(XcpCmdConfig/XcpDaqAndStim/XcpTimeSync)"!][!//
[!VAR "crc" = "node:exists(XcpCmdConfig/XcpStandard/XcpCRC)"!][!//
[!VAR "cal" = "node:exists(XcpCmdConfig/XcpCalibration)"!][!//
[!VAR "page" = "node:exists(XcpCmdConfig/XcpPageSwitching)"!][!//
[!VAR "pgm" = "node:exists(XcpCmdConfig/XcpProgramming)"!][!//
[!VAR "station" = "string(XcpGeneral/XcpStationIdentifier)"!][!//
[!VAR "events" = "node:order(XcpConfig/XcpEventChannel/*,'XcpEventChannelNumber')"!][!//
[!VAR "cores" = "XcpConfig/XcpCoreDefinition/*"!][!//
[!VAR "sectors" = "XcpCmdConfig/XcpProgramming/XcpSector/*"!][!//
[!VAR "eventCount" = "num:i(count($events))"!][!//
[!VAR "coreCount" = "num:i(count($cores))"!][!//
[!VAR "sectorCount" = "num:i(count($sectors))"!][!//
[!VAR "onCan" = "node:exists(XcpConfig/XcpTransportLayer/XcpOnCan)"!][!//
[!VAR "onEth" = "node:exists(XcpConfig/XcpTransportLayer/XcpOnEth)"!][!//
[!VAR "onFr" = "node:exists(XcpConfig/XcpTransportLayer/XcpOnFr)"!][!//
[!VAR "canCto" = "num:i(XcpConfig/XcpTransportLayer/XcpOnCan/XcpOnCanMaxCto)"!][!//
[!VAR "canDto" = "num:i(XcpConfig/XcpTransportLayer/XcpOnCan/XcpOnCanMaxDto)"!][!//
[!VAR "cto" = "8"!][!//
[!VAR "dto" = "8"!][!//
[!IF "$canCto>$cto"!][!VAR "cto" = "$canCto"!][!ENDIF!][!//
[!IF "$canDto>$dto"!][!VAR "dto" = "$canDto"!][!ENDIF!][!//
[!LOOP "XcpConfig/XcpTransportLayer/XcpOnEth/XcpOnEthMaxCto | XcpConfig/XcpTransportLayer/XcpOnFr/XcpOnFrMaxCto"!][!//
[!IF "num:i(.)>$cto"!][!VAR "cto" = "num:i(.)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "XcpConfig/XcpTransportLayer/XcpOnEth/XcpOnEthMaxDto | XcpConfig/XcpTransportLayer/XcpOnFr/XcpOnFrMaxDto"!][!//
[!IF "num:i(.)>$dto"!][!VAR "dto" = "num:i(.)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "string($onCan)!=string(XcpGeneral/XcpOnCanEnabled) or string($onEth)!=string(XcpGeneral/XcpOnEthernetEnabled) or string($onFr)!=string(XcpGeneral/XcpOnFlexRayEnabled)"!][!//
[!ERROR "Xcp transport enable flags must match the configured transport containers"!][!//
[!ENDIF!][!//
[!IF "$onCan='true' and count(as:modconf('CanIf'))=0"!][!ERROR "XcpOnCan requires CanIf"!][!ENDIF!][!//
[!IF "$onCan='true' and XcpConfig/XcpTransportLayer/XcpOnCan/XcpOnCanMultiConnectionProtection='true' and XcpGeneral/XcpSessionStatusAPI!='true'"!][!//
[!ERROR "XcpOnCanMultiConnectionProtection requires XcpSessionStatusAPI"!][!//
[!ENDIF!][!//
[!VAR "rx" = "node:order(XcpConfig/XcpPdu/*/XcpRxPdu/*,'XcpRxPduId')"!][!//
[!VAR "tx" = "XcpConfig/XcpPdu/*/XcpTxPdu/*"!][!//
[!VAR "layers" = "''"!][!//
[!VAR "layerCount" = "0"!][!//
[!VAR "canIndex" = "-1"!][!//
[!VAR "frIndex" = "-1"!][!//
[!VAR "ethIndex" = "-1"!][!//
[!VAR "cddIndex" = "-1"!][!//
[!/* CustomizedModelCreator.buildTransportLayerList registers each CAN
     receive channel. FlexRay has one entry, then each SoAd channel. */!]
[!LOOP "$rx"!][!//
[!IF "not(node:refexists(XcpRxPduRef))"!][!ERROR!]Unresolved XcpRxPduRef on [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!VAR "target" = "string(XcpRxPduRef)"!][!//
[!VAR "matches" = "count(as:modconf('CanIf')/CanIfInitCfg/CanIfRxPduCfg/*[CanIfRxPduRef=$target])"!][!//
[!IF "$matches=1 and $onCan='true'"!][!//
[!IF "$canIndex<0"!][!VAR "canIndex" = "$layerCount"!][!ENDIF!][!//
[!VAR "layers" = "concat($layers,'CanXcp|')"!][!//
[!VAR "layerCount" = "$layerCount+1"!][!//
[!ELSEIF "$matches>0 or ($onFr!='true' and $onEth!='true')"!][!//
[!ERROR!]Expected one CanIf Rx PDU for [!"$target"!].[!ENDERROR!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$onFr='true'"!][!//
[!VAR "frIndex" = "$layerCount"!][!//
[!VAR "layers" = "concat($layers,'FrXcp|')"!][!//
[!VAR "layerCount" = "$layerCount+1"!][!//
[!ENDIF!][!//
[!IF "$onEth='true'"!][!//
[!LOOP "$rx"!][!//
[!VAR "target" = "string(XcpRxPduRef)"!][!//
[!IF "count(as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*/SoAdSocketRouteDest/*[SoAdRxPduRef=$target])=1"!][!//
[!IF "$ethIndex<0"!][!VAR "ethIndex" = "$layerCount"!][!ENDIF!][!//
[!VAR "layers" = "concat($layers,'TcpIpXcp|')"!][!//
[!VAR "layerCount" = "$layerCount+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$layerCount=0 or ($onCan='true' and $canIndex<0) or ($onEth='true' and $ethIndex<0)"!][!ERROR "Xcp requires matching transport PDUs"!][!ENDIF!][!//
[!IF "$coreCount=0"!][!ERROR "Xcp requires at least one XcpCoreDefinition"!][!ENDIF!][!//
[!VAR "coreIds" = "'|'"!][!//
[!LOOP "$cores"!][!//
[!IF "num:i(XcpSendQueueSize) mod 4 != 0 or num:i(XcpSendQueueSize)<2*$dto+4 or num:i(XcpSendQueueSize)<32"!][!//
[!ERROR!]Invalid XcpSendQueueSize on [!"as:name(.)"!]. Align to four bytes and allow at least 2 * MaxDTO + 4 bytes.[!ENDERROR!]
[!ENDIF!][!//
[!IF "$coreCount>1 or node:exists(XcpEcuCCoreDefinitionRef)"!][!//
[!IF "not(node:refexists(XcpEcuCCoreDefinitionRef)) or contains($coreIds,concat('|',XcpEcuCCoreDefinitionRef,'|'))"!][!//
[!ERROR "XcpEcuCCoreDefinitionRef must resolve to a unique EcuC core"!][!//
[!ENDIF!][!//
[!VAR "coreIds" = "concat($coreIds,XcpEcuCCoreDefinitionRef,'|')"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "sumDaq" = "0"!][!//
[!VAR "eventNo" = "0"!][!//
[!LOOP "$events"!][!//
[!IF "num:i(XcpEventChannelNumber)!=$eventNo"!][!ERROR "Xcp event numbers must be contiguous from 0"!][!ENDIF!][!//
[!IF "not(node:refexists(XcpEventChannelCoreRef))"!][!ERROR!]Missing core for Xcp event [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!IF "XcpEventChannelType!='DAQ' and $stim!='true'"!][!ERROR "A STIM event requires synchronous stimulation"!][!ENDIF!][!//
[!VAR "sumDaq" = "$sumDaq+num:i(XcpEventChannelMaxDaqList)"!][!//
[!VAR "eventNo" = "$eventNo+1"!][!//
[!ENDLOOP!][!//
[!IF "($eventCount>0 and $daq!='true') or ($daq='true' and $eventCount=0)"!][!ERROR "Xcp DAQ and event channels must be configured together"!][!ENDIF!][!//
[!IF "$daq='true' and num:i(XcpCmdConfig/XcpDaqAndStim/XcpMaxNumberOfOdtEntries)<num:i(XcpCmdConfig/XcpDaqAndStim/XcpMaxNumberOfOdtDaq)+num:i(XcpCmdConfig/XcpDaqAndStim/XcpMaxNumberOfOdtStim)"!][!//
[!ERROR "XcpMaxNumberOfOdtEntries must cover DAQ and STIM ODTs"!][!//
[!ENDIF!][!//
[!IF "$onCan='true' and ($canCto<8 or $canCto>64 or $canDto<8 or $canDto>64)"!][!//
[!ERROR "CAN XCP CTO and DTO sizes must be in the range 8 to 64"!][!//
[!ENDIF!][!//
[!IF "$crc='true' and XcpCmdConfig/XcpStandard/XcpCRC/XcpCRCCalculationMethod='CRC_32' and XcpCmdConfig/XcpStandard/XcpCRC/XcpAUTOSARCRCModuleSupport!='true'"!][!//
[!ERROR "CRC_32 requires XcpAUTOSARCRCModuleSupport"!][!//
[!ENDIF!][!//
[!IF "$sync='true' and not(text:match(string(XcpCmdConfig/XcpDaqAndStim/XcpTimeSync/XcpUUID),'^[A-Fa-f0-9]{16}$'))"!][!//
[!ERROR "XcpUUID must contain 16 hexadecimal digits"!][!//
[!ENDIF!][!//
[!VAR "timestamp" = "'OFF'"!][!//
[!IF "XcpGeneral/XcpTimestampType='ONE_BYTE'"!][!VAR "timestamp" = "'BYTE'"!][!//
[!ELSEIF "XcpGeneral/XcpTimestampType='TWO_BYTE'"!][!VAR "timestamp" = "'WORD'"!][!//
[!ELSEIF "XcpGeneral/XcpTimestampType='FOUR_BYTE'"!][!VAR "timestamp" = "'DWORD'"!][!ENDIF!][!//
[!ENDNOCODE!][!//
