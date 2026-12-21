[!INCLUDE "Xcp_Model.m"!][!//
[!INCLUDE "Xcp_Platform.m"!][!//
/* XCP protocol configuration. Values follow Xcp_CfgHJet and CustomizedModelCreator. */
#if !defined(__XCP_CFG_H__)
#define __XCP_CFG_H__
[!CALL "PlatformDefines"!][!//
#define XCP_DEV_ERROR_DETECT [!CALL "Std", "value"="$detect"!]
#define XCP_DEV_ERROR_REPORT [!CALL "Std", "value"="$report"!]
#define XCP_BOOTLOADER_DOWNLOAD [!CALL "Std", "value"="XcpGeneral/XcpBootloaderDownload='true'"!]
#define XCP_AMD_RUNTIME_MEASUREMENT [!CALL "Std", "value"="XcpGeneral/XcpRuntimeMeasurementSupport='true'"!]
#define XCP_VERSION_INFO_API [!CALL "Std", "value"="XcpGeneral/XcpVersionInfoApi='true'"!]
#define XCP_GET_SESSION_STATUS_API [!CALL "Std", "value"="XcpGeneral/XcpSessionStatusAPI='true'"!]
#define XCP_TYPESAVE_COPY [!CALL "Std", "value"="XcpGeneral/XcpTypeSafeCopy='true'"!]
#define XCP_DAQ_MEM_ACCESS_BY_APPL [!CALL "Std", "value"="XcpGeneral/XcpDAQMemAccessByApplication='true'"!]
#define XCP_DISABLE_UNALIGNED_MEM_ACCESS
#define XCP_ENABLE_SEND_QUEUE

[!SELECT "XcpCmdConfig"!][!//
#define XCP_SERV_TEXT [!CALL "Std", "value"="XcpAsynchMessage/XcpServiceRequestMessage='true'"!]
#define XCP_SEND_EVENT [!CALL "Std", "value"="XcpAsynchMessage/XcpEventCodes='true'"!]
#define XCP_OPEN_COMMAND_IF [!CALL "Std", "value"="XcpOpenCommandInterface='true'"!]
#define XCP_BLOCK_UPLOAD [!CALL "Std", "value"="XcpStandard/XcpBlockUpload='true'"!]
#define XCP_COMM_MODE_INFO [!CALL "Std", "value"="XcpStandard/XcpCommunicationModeInfo='true'"!]
#define XCP_USER_COMMAND [!CALL "Std", "value"="XcpStandard/XcpUserDefinedCommand='true'"!]
#define XCP_SEED_KEY [!CALL "Std", "value"="XcpStandard/XcpSeedKey='true'"!]
#define XCP_READ_PROTECTION [!CALL "Std", "value"="XcpStandard/XcpMemoryReadProtection='true'"!]
#define XCP_GET_ID_GENERIC [!CALL "Std", "value"="XcpStandard/XcpGetIdGeneric='true'"!]
#define kXcpStationIdLength ([!"num:i(string-length($station))"!]u)

#define XCP_CHECKSUM [!CALL "Std", "value"="$crc"!]
[!IF "$crc='true'"!][!//
[!SELECT "XcpStandard/XcpCRC"!][!//
#define XCP_CUSTOM_CRC [!CALL "Std", "value"="XcpCustomCRC='true'"!]
#define XCP_AUTOSAR_CRC_MODULE [!CALL "Std", "value"="XcpAUTOSARCRCModuleSupport='true'"!]
#define kXcpChecksumMethod XCP_CHECKSUM_TYPE_[!"text:replace(XcpCRCCalculationMethod,'_','')"!]
#define kXcpChecksumBlockSize ([!"num:i(XcpCRCBlockSize)"!]u)
[!ENDSELECT!][!//
[!ELSE!][!//
#define XCP_CUSTOM_CRC STD_OFF
#define XCP_AUTOSAR_CRC_MODULE STD_OFF
#define kXcpChecksumMethod XCP_CHECKSUM_TYPE_NONE
#define kXcpChecksumBlockSize (0u)
[!ENDIF!][!//

#define XCP_CALIBRATION [!CALL "Std", "value"="$cal"!]
[!IF "$cal='true'"!][!//
#define XCP_BLOCK_DOWNLOAD [!CALL "Std", "value"="XcpCalibration/XcpBlockDownload='true'"!]
#define XCP_MODIFY_BITS [!CALL "Std", "value"="XcpCalibration/XcpModifyBits='true'"!]
#define XCP_SHORT_DOWNLOAD [!CALL "Std", "value"="XcpCalibration/XcpShortDownload='true'"!]
#define XCP_BLOCK_DOWNLOAD_MIN_ST ([!"num:i(XcpCalibration/XcpMIN_STForBlockDownload)"!]u)
[!ELSE!][!//
#define XCP_BLOCK_DOWNLOAD STD_OFF
#define XCP_MODIFY_BITS STD_OFF
#define XCP_SHORT_DOWNLOAD STD_OFF
#define XCP_BLOCK_DOWNLOAD_MIN_ST (0u)
[!ENDIF!][!//

#define XCP_DAQ [!CALL "Std", "value"="$daq"!]
#define XCP_NUMBER_OF_CORES ([!"$coreCount"!]u)
[!IF "$daq='true'"!][!//
[!SELECT "XcpDaqAndStim"!][!//
#define XCP_DAQ_COMPLEMENTARY_CHANNEL [!CALL "Std", "value"="XcpComplementaryDAQ='true'"!]
#define XCP_STIM [!CALL "Std", "value"="$stim"!]
#define XCP_DAQ_PRESCALER [!CALL "Std", "value"="as:modconf('Xcp')/XcpGeneral/XcpPrescalerSupported='true'"!]
#define XCP_DAQ_OVERRUN_INDICATION [!CALL "Std", "value"="XcpOverrunIndication='true'"!]
#define XCP_WRITE_DAQ_MULTIPLE [!CALL "Std", "value"="XcpWriteDAQMultiple='true' and num:i(XcpMaxNumberOfOdtEntries)>1"!]
#define XCP_DAQ_HDR_LEN ([!IF "XcpDAQMessageHeader='ODT_DAQ8'"!]0x01u[!ELSE!]0x00u[!ENDIF!] + 1U)
#define XCP_DAQ_RESUME [!CALL "Std", "value"="XcpResumeMode='true'"!]
#define XCP_DAQ_PROCESSOR_INFO STD_ON
#define XCP_DAQ_RESOLUTION_INFO [!CALL "Std", "value"="XcpResolutionInfo='true'"!]
#define XCP_DAQ_TIMESYNC [!CALL "Std", "value"="$sync"!]
#define XCP_MAX_DAQ ([!"num:i($sumDaq)"!]U)
#define XCP_MAX_ODT_DAQ ([!"num:i(XcpMaxNumberOfOdtDaq)"!]u)
#define XCP_MAX_ODT_ENTRIES ([!"num:i(XcpMaxNumberOfOdtEntries)"!]u)
#define XCP_MAX_ODT_STIM ([!IF "$stim='true'"!][!"num:i(XcpMaxNumberOfOdtStim)"!][!ELSE!]0[!ENDIF!]u)
#define XCP_DAQ_EVENT_INFO [!CALL "Std", "value"="$eventInfo"!]
#define XCP_MAX_EVENT ([!"$eventCount"!]u)
[!IF "$sync='true'"!][!//
[!VAR "uuid" = "string(XcpTimeSync/XcpUUID)"!][!//
#define XCP_DAQ_CLOCK_UIID { [!FOR "byte"="0" TO "7"!][!IF "$byte>0"!], [!ENDIF!]0x[!"substring($uuid,2*$byte+1,2)"!][!ENDFOR!] }
[!ENDIF!][!//
#define XCP_DAQ_TIMESTAMP_FIXED [!CALL "Std", "value"="XcpFixedTimestamp='true'"!]
[!IF "$timestamp!='OFF' and node:exists(as:modconf('Xcp')/XcpGeneral/XcpTimestampType)"!][!//
#define XCP_DAQ_TIMESTAMP_SIZE XCP_DAQ_TIMESTAMP_[!"$timestamp"!]
#define XCP_DAQ_TIMESTAMP_UNIT XCP_DAQ_[!"as:modconf('Xcp')/XcpGeneral/XcpTimestampUnit"!]
#define XCP_DAQ_TIMESTAMP_TICKS_PER_UNIT ([!"num:i(as:modconf('Xcp')/XcpGeneral/XcpTimestampTicks)"!]u)
[!ELSE!][!//
#define XCP_DAQ_TIMESTAMP_SIZE XCP_DAQ_TIMESTAMP_OFF
#define XCP_DAQ_TIMESTAMP_UNIT XCP_DAQ_TIMESTAMP_UNIT_1MS
#define XCP_DAQ_TIMESTAMP_TICKS_PER_UNIT (1U)
[!ENDIF!][!//
[!IF "$sync='true'"!][!//
#define XCP_DAQ_GMTIMESTAMP_UNIT XCP_DAQ_[!"XcpTimeSync/XcpGMTimestampUnit"!]
#define XCP_DAQ_GMTIMESTAMP_TICKS_PER_UNIT ([!"num:i(XcpTimeSync/XcpGMTimestampTicks)"!]u)
[!ELSE!][!//
#define XCP_DAQ_GMTIMESTAMP_UNIT XCP_DAQ_TIMESTAMP_UNIT_1NS
#define XCP_DAQ_GMTIMESTAMP_TICKS_PER_UNIT (1U)
[!ENDIF!][!//
[!ENDSELECT!][!//
[!ELSE!][!//
#define XCP_DAQ_COMPLEMENTARY_CHANNEL STD_OFF
#define XCP_STIM STD_OFF
#define XCP_DAQ_PRESCALER STD_OFF
#define XCP_DAQ_OVERRUN_INDICATION STD_OFF
#define XCP_WRITE_DAQ_MULTIPLE STD_OFF
#define XCP_DAQ_HDR_ODT_DAQ STD_OFF
#define XCP_DAQ_RESUME STD_OFF
#define XCP_DAQ_PROCESSOR_INFO STD_OFF
#define XCP_DAQ_RESOLUTION_INFO STD_OFF
#define XCP_MAX_DAQ (0u)
#define XCP_MAX_ODT_DAQ (0u)
#define XCP_MAX_ODT_ENTRIES (0u)
#define XCP_MAX_ODT_STIM (0u)
#define XCP_DAQ_EVENT_INFO STD_OFF
#define XCP_MAX_EVENT (0u)
#define XCP_DAQ_TIMESTAMP_FIXED STD_OFF
#define XCP_DAQ_TIMESTAMP_SIZE XCP_DAQ_TIMESTAMP_OFF
#define XCP_DAQ_TIMESTAMP_UNIT XCP_DAQ_TIMESTAMP_UNIT_1MS
#define XCP_DAQ_TIMESTAMP_TICKS_PER_UNIT (1U)
[!ENDIF!][!//

#define XCP_CALIBRATION_PAGE [!CALL "Std", "value"="$page"!]
[!IF "$page='true'"!][!//
#define XCP_MAX_SEGMENT (1u)
#define XCP_PAGE_INFO [!CALL "Std", "value"="XcpPageSwitching/XcpGeneralPagingInfo='true'"!]
#define XCP_MAX_PAGES (2u)
#define XCP_COPY_CAL_PAGE [!CALL "Std", "value"="XcpPageSwitching/XcpCopyPage='true'"!]
#define XCP_PAGE_FREEZE [!CALL "Std", "value"="XcpPageSwitching/XcpFreezeMode='true'"!]
[!ELSE!][!//
#define XCP_PAGE_INFO STD_OFF
#define XCP_MAX_SEGMENT (0u)
#define XCP_MAX_PAGES (0u)
#define XCP_PAGE_FREEZE STD_OFF
#define XCP_COPY_CAL_PAGE STD_OFF
[!ENDIF!][!//
#define XCP_PROGRAM [!CALL "Std", "value"="$pgm"!]
[!IF "$pgm='true'"!][!//
#define kXcpProgramMinStPgm ([!"num:i(XcpProgramming/XcpMinStPgm)"!]u)
#define XCP_PROGRAMMING_WRITE_PROTECTION [!CALL "Std", "value"="XcpProgramming/XcpProgrammingWriteProtection='true'"!]
#define XCP_MAX_SECTOR ([!"$sectorCount"!]u)
#define XCP_PROGRAM_INFO [!CALL "Std", "value"="$sectorCount>0"!]
[!ELSE!][!//
#define XCP_PROGRAMMING_WRITE_PROTECTION STD_OFF
#define XCP_MAX_SECTOR (0u)
#define XCP_PROGRAM_INFO STD_OFF
#define kXcpProgramMinStPgm (0u)
[!ENDIF!][!//
[!ENDSELECT!][!//

#ifndef XCP_AUTOSARVERSION
#define XCP_AUTOSARVERSION (4u)
#endif
#define XCP_CANOE_EMU STD_OFF
#define XCP_MAX_CTO_MAX ([!"num:i($cto)"!]u)
#define XCP_MAX_CTO_MIN (8u)
#define XCP_MAX_DTO_MAX ([!"num:i($dto)"!]u)
#define XCP_MAX_DTO_MIN (8u)
#define XCP_NUMBER_OF_TRANSPORTLAYERS ([!"num:i($layerCount)"!]u)
#define XCP_NUMBER_OF_CHANNELS ([!IF "XcpGeneral/XcpMultiClientSupport='true'"!][!"num:i($layerCount)"!]u[!ELSE!](1U)[!ENDIF!])
[!IF "$canIndex>=0"!][!//
#define XCP_TRANSPORT_LAYER_TYPE_CAN_ASR
#define XCP_TRANSPORT_LAYER_CAN ([!"num:i($canIndex)"!]u)
[!ENDIF!][!//
[!IF "$frIndex>=0"!][!//
#define XCP_TRANSPORT_LAYER_TYPE_FLEXRAY_ASR
#define XCP_TRANSPORT_LAYER_FR ([!"num:i($frIndex)"!]u)
[!ENDIF!][!//
[!IF "$ethIndex>=0"!][!//
#define XCP_TRANSPORT_LAYER_TYPE_TCPIP_ASR
#define XCP_TRANSPORT_LAYER_TCPIP ([!"num:i($ethIndex)"!]u)
[!ENDIF!][!//
[!IF "$cddIndex>=0"!][!//
#define XCP_TRANSPORT_LAYER_TYPE_CDD
#define XCP_TRANSPORT_LAYER_CDD ([!"num:i($cddIndex)"!]u)
[!ENDIF!][!//
[!IF "$frIndex>=0 and XcpConfig/XcpTransportLayer/XcpOnFr/XcpOnFrReadCCConfig='true'"!][!//
#define XCP_READCCCONFIG STD_ON
#define XCP_ADDR_EXT_READCCCONFIG ([!"num:i(XcpConfig/XcpTransportLayer/XcpOnFr/XcpOnFrReadCCConfigExtAddr)"!]u)
[!ELSE!][!//
#define XCP_READCCCONFIG STD_OFF
#define XCP_ADDR_EXT_READCCCONFIG (0u)
[!ENDIF!][!//
[!IF "node:exists(XcpGeneral/XcpUserConfigFile)"!][!//
#include "[!"XcpGeneral/XcpUserConfigFile"!]"
[!ENDIF!][!//
#endif
