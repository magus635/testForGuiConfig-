[!NOCODE!][!//
[!/* Both XCP description forms use the same optional command list,
     but the transport-specific section has no TRANSPORT_LAYER_CMD. */!]
[!MACRO "CommunicationMode"!][!//
[!IF "XcpCmdConfig/XcpStandard/XcpBlockUpload='true' or XcpCmdConfig/XcpCalibration/XcpBlockDownload='true'"!][!//
  COMMUNICATION_MODE_SUPPORTED BLOCK[!IF "XcpCmdConfig/XcpStandard/XcpBlockUpload='true'"!] SLAVE[!ENDIF!][!IF "$pgm='true' and XcpCmdConfig/XcpCalibration/XcpBlockDownload='true'"!] MASTER [!"num:i(floor(254 div ($canCto - 2))+1)"!] [!"num:i(XcpCmdConfig/XcpProgramming/XcpMinStPgm)"!][!ENDIF!]
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "Protocol", "can"=""!][!//
/begin PROTOCOL_LAYER
  0x0104
  [!"num:i(XcpGeneral/XcpA2L/XcpTimeoutT1)"!]
  [!"num:i(XcpGeneral/XcpA2L/XcpTimeoutT2)"!]
  [!"num:i(XcpGeneral/XcpA2L/XcpTimeoutT3)"!]
  [!"num:i(XcpGeneral/XcpA2L/XcpTimeoutT4)"!]
  [!"num:i(XcpGeneral/XcpA2L/XcpTimeoutT5)"!]
  [!"num:i(XcpGeneral/XcpA2L/XcpTimeoutT6)"!]
  [!"num:i(XcpGeneral/XcpA2L/XcpTimeoutT7)"!]
[!IF "$can='CAN'"!][!//
  [!"$canCto"!]
  [!"$canDto"!]
[!ELSE!][!//
  [!"num:i($cto)"!]
  [!"num:i($dto)"!]
[!ENDIF!][!//
  BYTE_ORDER_MSB_LAST
  ADDRESS_GRANULARITY_BYTE
[!SELECT "XcpCmdConfig"!][!//
[!IF "XcpStandard/XcpCommunicationModeInfo='true'"!][!//
  OPTIONAL_CMD GET_COMM_MODE_INFO
[!ENDIF!][!//
[!IF "node:exists(as:modconf('Xcp')/XcpGeneral/XcpStationIdentifier) and (XcpStandard/XcpGetIdGeneric='true' or string-length($station)>0)"!][!//
  OPTIONAL_CMD GET_ID
[!ENDIF!][!//
[!IF "$daq='true' and XcpDaqAndStim/XcpResumeMode='true'"!][!//
  OPTIONAL_CMD SET_REQUEST
[!ENDIF!][!//
[!IF "XcpStandard/XcpSeedKey='true'"!][!//
  OPTIONAL_CMD GET_SEED
  OPTIONAL_CMD UNLOCK
[!ENDIF!][!//
  OPTIONAL_CMD SET_MTA
  OPTIONAL_CMD UPLOAD
  OPTIONAL_CMD SHORT_UPLOAD
[!IF "$crc='true'"!][!//
  OPTIONAL_CMD BUILD_CHECKSUM
[!ENDIF!][!//
[!IF "$can='XCP'"!][!//
  OPTIONAL_CMD TRANSPORT_LAYER_CMD
[!ENDIF!][!//
[!IF "XcpStandard/XcpUserDefinedCommand='true'"!][!//
  OPTIONAL_CMD USER_CMD
[!ENDIF!][!//
[!IF "$cal='true'"!][!//
  OPTIONAL_CMD DOWNLOAD
[!IF "XcpCalibration/XcpBlockDownload='true'"!][!//
  OPTIONAL_CMD DOWNLOAD_NEXT
[!ELSE!][!//
  OPTIONAL_CMD DOWNLOAD_MAX
[!ENDIF!][!//
[!IF "XcpCalibration/XcpShortDownload='true'"!][!//
  OPTIONAL_CMD SHORT_DOWNLOAD
[!ENDIF!][!//
[!IF "XcpCalibration/XcpModifyBits='true'"!][!//
  OPTIONAL_CMD MODIFY_BITS
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$page='true'"!][!//
  OPTIONAL_CMD SET_CAL_PAGE
  OPTIONAL_CMD GET_CAL_PAGE
[!IF "XcpPageSwitching/XcpGeneralPagingInfo='true'"!][!//
  OPTIONAL_CMD GET_PAG_PROCESSOR_INFO
  OPTIONAL_CMD GET_PAGE_INFO
[!ENDIF!][!//
[!IF "XcpPageSwitching/XcpFreezeMode='true'"!][!//
  OPTIONAL_CMD SET_SEGMENT_MODE
  OPTIONAL_CMD GET_SEGMENT_MODE
[!ENDIF!][!//
[!IF "XcpPageSwitching/XcpCopyPage='true'"!][!//
  OPTIONAL_CMD COPY_CAL_PAGE
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$daq='true'"!][!//
  OPTIONAL_CMD SET_DAQ_PTR
  OPTIONAL_CMD WRITE_DAQ
  OPTIONAL_CMD SET_DAQ_LIST_MODE
  OPTIONAL_CMD GET_DAQ_LIST_MODE
  OPTIONAL_CMD START_STOP_DAQ_LIST
  OPTIONAL_CMD START_STOP_SYNCH
[!IF "$timestamp!='OFF' and node:exists(as:modconf('Xcp')/XcpGeneral/XcpTimestampType)"!][!//
  OPTIONAL_CMD GET_DAQ_CLOCK
[!ENDIF!][!//
  OPTIONAL_CMD GET_DAQ_PROCESSOR_INFO
[!IF "XcpDaqAndStim/XcpResolutionInfo='true'"!][!//
  OPTIONAL_CMD GET_DAQ_RESOLUTION_INFO
[!ENDIF!][!//
[!IF "$eventInfo='true'"!][!//
  OPTIONAL_CMD GET_DAQ_EVENT_INFO
[!ENDIF!][!//
  OPTIONAL_CMD FREE_DAQ
  OPTIONAL_CMD ALLOC_DAQ
  OPTIONAL_CMD ALLOC_ODT
  OPTIONAL_CMD ALLOC_ODT_ENTRY
[!ENDIF!][!//
[!IF "$pgm='true'"!][!//
  OPTIONAL_CMD PROGRAM_START
  OPTIONAL_CMD PROGRAM_CLEAR
  OPTIONAL_CMD PROGRAM
  OPTIONAL_CMD PROGRAM_RESET
[!IF "$sectorCount>0"!][!//
  OPTIONAL_CMD GET_PGM_PROCESSOR_INFO
  OPTIONAL_CMD GET_SECTOR_INFO
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "as:modconf('Xcp')/XcpGeneral/XcpBootloaderDownload='true'"!][!//
  OPTIONAL_CMD PROGRAM_PREPARE
[!ENDIF!][!//
[!IF "$daq='true' and XcpDaqAndStim/XcpWriteDAQMultiple='true'"!][!//
  OPTIONAL_CMD WRITE_DAQ_MULTIPLE
[!ENDIF!][!//
[!IF "$can='XCP' and $sync='true'"!][!//
  OPTIONAL_CMD TIME_CORRELATION_PROPERTIES
[!ENDIF!][!//
[!ENDSELECT!][!//
[!CALL "CommunicationMode"!][!//
/end PROTOCOL_LAYER
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
