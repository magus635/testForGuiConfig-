[!INCLUDE "Dcm_Tables.m"!][!//
/* Dcm pre-compile interface. Values and dimensions follow the active ECUC set. */
#if !defined(DCM_CFG_H)
# define DCM_CFG_H
[!CALL "DcmVersion", "part"="'CFG'"!][!//
[!INCLUDE "Dcm_Switches.m"!][!//
[!VAR "emit" = "'size'"!][!//

/* AUTOSAR interface and the Vector extension identifier. */
# define DCM_RUNTIME_USAGE_ITERATIONS [!"num:i(DcmConfigSet/DcmGeneral/DcmMaxNumberIterationsPerTask)"!]u
# define DCM_DCM_AR_VERSION_421 0x0421u
# define DCM_DCM_AR_VERSION_422 0x0422u
# define DCM_DCM_AR_VERSION_450 0x0450u
# define DCM_DCM_AR_VERSION [!IF "DcmConfigSet/DcmGeneral/DcmAutosarVersion='AUTOSAR_4_02_01'"!]0x0421u[!ELSEIF "DcmConfigSet/DcmGeneral/DcmAutosarVersion='AUTOSAR_4_05_00'"!]0x0450u[!ELSE!]0x0422u[!ENDIF!]
# define DCM_EXTENSION_ID 0x96ACD543u
# define DCM_DEBUG_SEV_INVALID 0xFFFFu
[!LOOP "text:split('AUTHENTICATION_SUCCESSFUL CERTIFICATE_FAILURE CLEAR_DTC_SUCCESSFUL COMMUNICATION_CONTROL_SWITCHED_OFF DTC_SETTING_SWITCHED_OFF ECU_RESET ECU_UNLOCK_SUCCESSFUL INCORRECT_MESSAGE_LENGTH_OR_FORMAT REQUEST_DOWNLOAD REQUEST_OUT_OF_RANGE REQUEST_SEQUENCE_ERROR REQUESTED_ACTIONS_REQUIRES_AUTHENTICATION SECURITY_ACCESS_DENIED SECURITY_ACCESS_INVALID_KEY SECURITY_ACCESS_NUMBER_OF_ATTEMPTS_EXCEEDED SECURITY_ACCESS_REQUIRED_TIME_DELAY_NOT_EXPIRED SERVICE_NOT_SUPPORTED SUBFUNCTION_NOT_SUPPORTED WRITE_DATA WRITE_INV_DATA',' ')"!][!//
# define DCM_DEBUG_SEV_[!"."!] DCM_DEBUG_SEV_INVALID
[!ENDLOOP!][!//
[!LOOP "text:split('VERIFY_CERTIFICATE_UNIDIRECTIONAL_FAILURE VERIFY_CERTIFICATE_BIDIRECTIONAL_FAILURE PROOFOFOWNERSHIP_FAILURE TRANSMIT_CERTIFICATE_FAILURE ECU_UNLOCK_SUCCESSFUL ECU_UNLOCK_FAILURE',' ')"!][!//
# define DCM_DEBUG_SEV_[!"."!]_WITH_CONTEXTDATA DCM_DEBUG_SEV_INVALID
[!ENDLOOP!][!//

/* Network and symbolic handles. */
# define DCM_PDUR_API_AR_VERSION 0x412
# define DCM_NET_NUM_BUFFERS [!"num:i($bufferCount)"!]u
# define DCM_NET_MAX_NUM_COMM_CHANNELS [!"num:i($channelCount)"!]u
# define DCM_NET_MAX_NUM_CHANNELS [!"num:i($connCount)"!]u
# define DCM_NET_MAX_NUM_PERIODIC_TX_OBJ [!"num:i($periodicCount)"!]u
# define DCM_NET_PERIODIC_BUFFER_SIZE [!"num:i($periodicSize)"!]u
# define DCM_NET_PERIODIC_MSG_PADDING_PATTERN [!IF "$pad='true'"!]0x[!"text:toupper(substring-after(num:inttohex(DcmConfigSet/DcmDsl/DcmDslDiagResp/DcmDslDiagRespPeriodicMsgPaddingPattern,2),'0x'))"!]u[!ELSE!]0xAAu[!ENDIF!]
# define DCM_NET_MAX_BUFFER_SIZE [!"num:i($bufferMax)"!]u
# define DCM_NET_MAX_NUM_CONNECTIONS [!"num:i($connCount)"!]u
# define DCM_NET_MAX_NUM_ALL_COMM_CHANNELS [!"num:i($channelCount)"!]u
# define DCM_NET_DEFAULT_DEM_CLIENTID [!"$defaultDem"!]
# define DCM_NET_DELAY_BULK_TRANSMISSION [!IF "$periodic='true' and $periodicCount>1"!]2u[!ELSE!]0u[!ENDIF!]
# define DCM_SVC2A_MAX_RESPONSE_LEN [!IF "$periodicSize>0"!][!"num:i($periodicSize - 1)"!]u[!ELSE!]0u[!ENDIF!]
[!CALL "TablesNetBuffer"!][!//
[!LOOP "text:split(concat($protoDefines,$rxDefines,$periodicDefines,$txDefines),';')"!][!//
# define DcmConf_[!"."!]
[!ENDLOOP!][!//
# define DCM_NET_NUM_RX_PDUIDS [!"num:i($rxCount)"!]u
# define DCM_NET_NUM_TX_PDUIDS [!"num:i($txCount)"!]u
# define DCM_NET_NUM_PROTOCOLS [!"num:i($protocolCount)"!]u
# define DCM_NET_CANTP_RX_PDUID_MIN 0u
# define DCM_NET_CANTP_RX_PDUID_MAX 0u
# define DCM_NET_NUM_CANTP_RX_PDUIDS 0u
[!CALL "Table", "symbol"="'NetRxPduInfo'", "type"="'Dcm_CfgNetRxPduInfoType'", "rows"="$rxRows"!][!//
[!CALL "Table", "symbol"="'NetTxPduInfo'", "type"="'Dcm_NetConnRefMemType'", "rows"="$txRows"!][!//
[!CALL "Table", "symbol"="'NetConnectionInfo'", "type"="'Dcm_CfgNetConnectionInfoType'", "rows"="$connRows"!][!//
[!CALL "Table", "symbol"="'NetProtocolInfo'", "type"="'Dcm_CfgNetProtocolInfoType'", "rows"="$protocolRows"!][!//
[!CALL "Table", "symbol"="'NetAllComMChannelMap'", "type"="'NetworkHandleType'", "rows"="$networkRows"!][!//
[!CALL "Table", "symbol"="'NetConnComMChannelMap'", "type"="'Dcm_CfgNetNetIdRefMemType'", "rows"="$connHandles"!][!//
[!CALL "Table", "symbol"="'NetNetworkHandleLookUpTable'", "type"="'NetworkHandleType'", "rows"="$networkLookup"!][!//
[!CALL "Table", "symbol"="'NetComCtrlChannelListAll'", "type"="'Dcm_CfgNetNetIdRefMemType'", "rows"="$allMap"!][!//

/* State manager. */
# define DCM_PAGEDBUFFER_PADDING_FUNC_REF 1u
# define DCM_MODE_CTRLDTCSETTING_MONITOR_MODERULE_REF 0u
# define DCM_MODE_COMMCTRL_MONITOR_MODERULE_REF 0u
# define DCM_MODE_AUTH_SEND_GENERAL_NRC_MODERULE_REF 0u
# define DCM_MODE_AUTH_PERSIST_STATE_MODERULE_REF 0u
# define DCM_STATE_TIME_S3 [!"num:i(floor(DcmConfigSet/DcmDsp/DcmDspSession/DcmDspSessionTimerS3Server div $tick))"!]u
# define DCM_STATE_NUM_SESSION [!"$sessionCount"!]u
# define DCM_STATE_NUM_SECURITY [!IF "$secCount>0"!][!"num:i($secCount+1)"!]u[!ELSE!]0u[!ENDIF!]
# define DCM_STATE_SECURITY_NUM_LEVELS [!"$secCount"!]u
[!CALL "TablesState"!][!//
[!LOOP "node:order(DcmConfigSet/DcmDsp/DcmDspSession/DcmDspSessionRow/*,'DcmDspSessionLevel')"!][!//
# define DcmConf_DcmDspSessionRow_[!"as:name(.)"!] [!"num:i(DcmDspSessionLevel)"!]u
[!ENDLOOP!][!//
[!IF "$secCount>0"!][!//
# define DcmConf_DcmDspSecurity_Locked 0u
[!LOOP "node:order(DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityRow/*,'DcmDspSecurityLevel')"!][!//
# define DcmConf_DcmDspSecurityRow_[!"as:name(.)"!] [!"num:i(DcmDspSecurityLevel)"!]u
[!ENDLOOP!][!//
[!ENDIF!][!//

/* Identifiers, routines and memory transfer. */
# define DCM_NUM_DID_RANGES 0u
# define DCM_DIDMGR_READ_PAGE_SIZE [!"num:i(DcmConfigSet/DcmDsp/DcmDspReadPagedDataPageSize)"!]u
# define DCM_NUM_DYNDID_ITEMS 0u
# define DCM_NUM_DYNDIDS 0u
# define DCM_NUM_IODIDS [!"num:i($ioCount)"!]u
# define DCM_DIDMGR_IODID_MAX_EXT_CEMR_SIZE 1u
[!VAR "gap" = "text:toupper(substring-after(num:inttohex(DcmConfigSet/DcmDsp/DcmDspGapPaddingPattern,2),'0x'))"!][!//
# define DCM_DIDMGR_GAP_SIGNAL_PADDING_PATTERN 0x[!"$gap"!]u
# define DCM_DIDMGR_SECURE_CODING_BUFFER_SIZE 1u
[!CALL "TablesDid16"!][!//
[!CALL "TablesDidData"!][!//
# define DCM_CFGRIDMGR_INVALID_ROUTINEINFOBYTE 0u
# define DCM_RIDMGR_GAP_SIGNAL_PADDING_PATTERN 0x[!"$gap"!]u
[!CALL "TablesRid16"!][!//
[!CALL "TablesRidData"!][!//
# define DCM_MEMMGR_NUM_MEMORY_OPERATIONS 0u
# define DCM_MEMMGR_MEMMAP_NUM_ENTRIES 0u
# define DCM_PROCESS_REQUEST_DOWNLOAD Dcm_ProcessRequestDownload
# define DCM_PROCESS_TRANSFER_DATA_WRITE Dcm_ProcessTransferDataWrite
# define DCM_PROCESS_REQUEST_UPLOAD Dcm_ProcessRequestUpload
# define DCM_PROCESS_TRANSFER_DATA_READ Dcm_ProcessTransferDataRead
# define DCM_PROCESS_REQUEST_TRANSFER_EXIT Dcm_ProcessRequestTransferExit
[!CALL "TablesFbl8"!][!//

/* Dispatcher and variant constants. */
# define DCM_TASK_CYCLE_MS [!"$taskMs"!]u
# define DCM_NET_KEEP_ALIVE_TIME [!"$keepAlive"!]u
# define DCM_NUM_THREADS [!"num:i(DcmConfigSet/DcmGeneral/DcmMaxNumberOfThreads)"!]u
# define DCM_DIAG_RCRRP_LIMIT_COUNT [!"$rcrrp"!]u
# define DCM_DIAG_CANCEL_OP_NRC DCM_E_GENERALREJECT
# define DCM_DIAG_SERVICEINFO_REPEATEREND_IDX [!"$nService"!]u
[!CALL "TablesDiag8"!][!//
[!CALL "TablesDiag"!][!//
# define DCM_VARMGR_NUM_CFG_VARIANTS 1u
# define DCM_CFG_FINAL_MAGIC_NUMBER 0x3530u
# define DCM_CFG_GEN_COMPATIBILITY_VERSION 0x6200u
# define DCM_RSRCMGR_DID_LOCK_LIST_SIZE 1u
# define DCM_AUTHMGR_DEAUTHENTICATED_ROLE 0x00000000u
# define DCM_AUTHMGR_DEFAULT_SESSION_TIMEOUT 0u
# define DCM_AUTHMGR_CHALLENGE_MAX_SIZE 0u
# define DCM_AUTHMGR_CERT_ROLE_SIZE 0u
[!LOOP "text:split('DID MEM RID SERVICE',' ')"!][!//
# define DCM_AUTHMGR_NUM_[!"."!]_WL_ELEMENTS 0u
[!ENDLOOP!][!//
# define DCM_AUTHMGR_NUM_AUTH_CONNECTIONS 0u
# define DCM_AUTHMGR_INVALID_WL_KEYM_ELEMENT_ID 65535u
# define DCM_AUTHMGR_INVALID_AUTH_INFO_REF 0xFFu
# define DCM_AUTHMGR_GENERAL_NRC 0x00u
# define DCM_AUTHMGR_SECURE_CODING_CSM_JOB_ID

/* Service-specific limits and the matching subfunction tables. */
[!LOOP "text:split('10 11 14 19 22 27 28 2C 31 3E 85',' ')"!][!//
[!VAR "item" = "."!][!//
[!IF "$item='11' and $svc11='true'"!][!//
# define DCM_SVC_11_POWERDOWNTIME [!"num:i(as:modconf('Dcm')/DcmConfigSet/DcmDsp/DcmDspPowerDownTime)"!]u
[!ELSEIF "$item='14' or $item='19'"!][!//
# define DCM_SVC_[!"$item"!]_USER_MEM_ID 0x00u
# define DCM_SVC_[!"$item"!]_USERMEM_ID_PRECON_REF 0u
[!ELSEIF "$item='22' and $svc22='true'"!][!//
# define DCM_SVC_22_MAX_DID_LIST_LEN [!"num:i(as:modconf('Dcm')/DcmConfigSet/DcmDsp/DcmDspMaxDidToRead)"!]u
[!ELSEIF "$item='27'"!][!//
# define DCM_SVC_27_NUM_ATTEMPT_COUNTERS [!"$attCount"!]u
# define DCM_SVC_27_NUM_DELAY_TIMERS [!"$delayCount"!]u
# define DCM_SAFEBSW_SVC27_MAX_SEED_LENGTH [!"num:i($maxSeed)"!]u
[!ELSEIF "$item='2C'"!][!//
# define DCM_SVC_2C_READ_BUFFER_SIZE 0u
[!ELSEIF "$item='31'"!][!//
# define DCM_SVC_31_INTEGRITY_BUFFER_SIZE 1u
[!ELSEIF "$item='85' and $svc85='true'"!][!//
# define DCM_SVC_85_REQ_LENGTH 1u
[!ENDIF!][!//
[!IF "contains($withSubTable,concat('|',$item,'|')) and contains($serviceKeys,concat('|',$item,'|'))"!][!//
[!LOOP "$services"!][!//
[!IF "text:toupper(substring-after(num:inttohex(DcmDsdSidTabServiceId,2),'0x'))=$item"!][!//
[!CALL "SubFunctions"!][!//
[!CALL "SubLookup"!][!//
[!CALL "SubDetails"!][!//
[!CALL "ComCtrlLookup"!][!//
[!CALL "ComCtrlInfo"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
#endif /* DCM_CFG_H */
