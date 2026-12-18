[!NOCODE!][!//
[!/* ESwitchesStandard / ESwitchesCustom for the AUTOSAR 4 Vector profile.
     Keep the service capability catalogue distinct from the active SID table. */!]
[!MACRO "Disabled", "items"=""!][!//
[!LOOP "text:split($items,' ')"!][!//
# define DCM_[!"."!]_ENABLED STD_OFF
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!MACRO "Supported", "items"=""!][!//
[!LOOP "text:split($items,' ')"!][!//
# define DCM_SVC_[!"."!]_SUPPORT_ENABLED [!IF "contains($serviceKeys,concat('|',.,'|')) or contains($subKeys,concat('|',.,'|'))"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!VAR "det" = "DcmConfigSet/DcmGeneral/DcmDevErrorDetect='true'"!][!//
[!VAR "safe" = "DcmConfigSet/DcmGeneral/DcmSafeBswChecks='true'"!][!//
[!VAR "defensive" = "DcmConfigSet/DcmGeneral/DcmDefensiveBehaviorEnabled='true'"!][!//
[!VAR "detOn" = "$det='true' or $safe='true' or $defensive='true'"!][!//
[!VAR "notify" = "DcmConfigSet/DcmGeneral/DcmRequestManufacturerNotificationEnabled='true'"!][!//
[!VAR "supplier" = "DcmConfigSet/DcmGeneral/DcmRequestSupplierNotificationEnabled='true'"!][!//
[!VAR "demVersion" = "DcmConfigSet/DcmGeneral/DcmDemApiVersion"!][!//
[!VAR "rcrrp" = "num:i(DcmConfigSet/DcmDsl/DcmDslDiagResp/DcmDslDiagRespMaxNumRespPend)"!][!//
[!VAR "pad" = "node:exists(DcmConfigSet/DcmDsl/DcmDslDiagResp/DcmDslDiagRespPeriodicMsgPaddingPattern)"!][!//
[!VAR "periodic" = "contains($serviceKeys,'|2A|') and $periodicCount>0"!][!//
[!VAR "keepAlive" = "num:i(0)"!][!//
[!IF "node:exists(DcmConfigSet/DcmGeneral/DcmKeepAliveTime)"!][!//
[!VAR "keepAlive" = "num:i(ceiling(DcmConfigSet/DcmGeneral/DcmKeepAliveTime div $tick))"!][!//
[!ENDIF!][!//
[!VAR "jumpBoot" = "count(DcmConfigSet/DcmDsp/DcmDspSession/DcmDspSessionRow/*[DcmDspSessionForBoot!='DCM_NO_BOOT'])>0"!][!//
[!VAR "rapid" = "contains($subKeys,'|11_04|') or contains($subKeys,'|11_05|')"!][!//
[!VAR "ecuReset" = "contains($subKeys,'|11_01|') or contains($subKeys,'|11_02|') or contains($subKeys,'|11_03|')"!][!//
[!VAR "attCount" = "num:i($secCount)"!][!//
[!VAR "delayCount" = "num:i($secCount)"!][!//
[!IF "$secCount>0 and ($attempts='false' or DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecuritySingleInstanceAttemptMonitor='true')"!][!VAR "attCount" = "num:i(1)"!][!ENDIF!][!//
[!IF "$secCount>0 and ($attempts='false' or DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecuritySingleInstanceDelayTimer='true')"!][!VAR "delayCount" = "num:i(1)"!][!ENDIF!][!//
[!ENDNOCODE!][!//

/* Global diagnostics and network. */
[!CALL "Switch", "feature"="'VERSION_INFO_API'", "on"="DcmConfigSet/DcmGeneral/DcmVersionInfoApi='true'"!][!//
[!CALL "Switch", "feature"="'DEV_ERROR_REPORT'", "on"="$det"!][!//
[!CALL "Switch", "feature"="'DEV_ERROR_DETECT'", "on"="$detOn"!][!//
[!CALL "Switch", "feature"="'DEV_RUNTIME_CHECKS'", "on"="$safe"!][!//
[!CALL "Disabled", "items"="'DEBUG_SECURITY_EVENT_REPORT DEBUG_SECURITY_EVENT_WITH_CONTEXT_DATA'"!][!//
[!CALL "Switch", "feature"="'NET_MULTI_CLIENT_ENABLED'", "on"="DcmConfigSet/DcmDsl/DcmDslDiagResp/DcmDslDiagRespOnSecondDeclinedRequest='true'"!][!//
[!CALL "Switch", "feature"="'NET_COMCTRL_ALLNET_SUPPORT_ENABLED'", "on"="string-length($allMap)>0"!][!//
[!CALL "Switch", "feature"="'NET_PERIODIC_TX_ENABLED'", "on"="$periodic"!][!//
[!CALL "Switch", "feature"="'NET_PERIODIC_MSG_PADDING_ENABLED'", "on"="$pad"!][!//
[!CALL "Switch", "feature"="'NET_UUDT_DELAYTIMER_ENABLED'", "on"="$periodic='true' and $periodicCount>1"!][!//
[!CALL "Switch", "feature"="'NET_MONITOR_FOREIGN_N_TA_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmForeignDiagnosticRequestDetectionEnabled='true'"!][!//
# define DCM_NET_GENERIC_CONNECTION_ENABLED STD_OFF
# define DCM_NET_METADATA_SOURCE_ADDRESS_FIRST STD_ON
[!CALL "Disabled", "items"="'NET_PROTECT_SESSION_OF_CLIENT NET_PROTOCOL_NOTIFICATION'"!][!//
[!CALL "Switch", "feature"="'DEMIF_PAGED_BUFFER_ENABLED'", "on"="$paged"!][!//
[!CALL "Switch", "feature"="'PAGED_BUFFER_ENABLED'", "on"="$paged"!][!//

/* Mode manager and execution state groups. */
# define DCM_MODEMGR_CHECK_SUPPORT_ENABLED STD_OFF
[!CALL "Switch", "feature"="'MODE_RPD_SHTDWN_ENABLED'", "on"="$rapid"!][!//
[!CALL "Switch", "feature"="'MODE_ECU_RESET_ENABLED'", "on"="$ecuReset='true' or $jumpBoot='true'"!][!//
[!CALL "Switch", "feature"="'MODE_CTRLDTCSETTING_ENABLED'", "on"="$svc85"!][!//
# define DCM_MODE_CTRLDTCSETTING_MONITOR_ENABLED STD_OFF
[!CALL "Switch", "feature"="'MODE_COMMCTRL_ENABLED'", "on"="$svc28"!][!//
[!CALL "Disabled", "items"="'MODE_COMMCTRL_MONITOR MODE_SECURITY_ACCESS MODE_ROE MODE_AUTH_GENERAL_NRC'"!][!//
[!CALL "Switch", "feature"="'STATE_SECURITY_ENABLED'", "on"="$secCount>0"!][!//
[!CALL "Switch", "feature"="'STATE_SEC_DELAY_ON_BOOT_ENABLED'", "on"="$hasBoot"!][!//
[!CALL "Switch", "feature"="'STATE_SEC_ATT_CNTR_EXT_STORAGE_ENABLED'", "on"="$hasCounters"!][!//
[!CALL "Disabled", "items"="'STATE_SECURITY_FIXED_BYTES STATE_MULTIPLE_SECURITYFIXEDBYTES STATE_AUTHENTICATION STATE_AUTHENTICATION_BYPASS'"!][!//
[!CALL "Switch", "feature"="'STATE_PROTOCOL_ENABLED'", "on"="$protocolCount>1"!][!//
[!CALL "Switch", "feature"="'STATE_SECURITY_BYPASS_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityBypassEnabled='true'"!][!//
[!CALL "Switch", "feature"="'STATE_SECURITY_RETAIN_ON_SESSION_SELF_TRANSITION_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityRetainOnSessionSelfTransition='true'"!][!//
# define DCM_STATE_SESSION_NOTIFICATION_ENABLED STD_OFF
[!CALL "Switch", "feature"="'STATE_SECURITY_NOTIFICATION_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmSecurityLevelChangeNotificationEnabled='true'"!][!//
[!CALL "Switch", "feature"="'STATE_TIMER_S3_APPL_OVERRIDE_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspSession/DcmDspSessionTimerS3ServerApiOverride='true'"!][!//
[!CALL "Switch", "feature"="'DEMIF_421_ENABLED'", "on"="$useDem='true' and $demVersion='DCM_DEM_API_4_02_01'"!][!//
[!CALL "Switch", "feature"="'DEMIF_430_ENABLED'", "on"="$useDem='true' and $demVersion='DCM_DEM_API_4_03_00'"!][!//
[!CALL "Switch", "feature"="'DEMIF_431_ENABLED'", "on"="$useDem='true' and $demVersion='DCM_DEM_API_4_03_01'"!][!//

/* Data, routine, memory and OBD managers. */
[!CALL "Switch", "feature"="'DIDMGR_SUPPORT_ENABLED'", "on"="$useDid"!][!//
[!CALL "Switch", "feature"="'DIDMGR_EXTENDED_LOOKUP_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspDidLookUpFilterEnabled='true'"!][!//
[!CALL "Disabled", "items"="'DIDMGR_PAGED_SUPPORT DIDMGR_SECURE_CODING DIDMGR_SR_IO_CONTROL DIDMGR_PERIODICDYNDID DIDMGR_PERIODICDID_CLR_ON_STATE_CHG DIDMGR_OP_INFO_ROE DIDMGR_OP_INFO_DEFINE'"!][!//
[!CALL "Switch", "feature"="'DIDMGR_DYNDID_SRCITEM_CHECK_COND_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspDDDidCheckConditionReadPerSourceDid='true'"!][!//
[!CALL "Switch", "feature"="'DIDMGR_DYNDID_SRCITEM_CHECK_STATE_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspDDDidCheckPerSourceDid='true'"!][!//
[!CALL "Switch", "feature"="'DIDMGR_DYNDID_CLR_ON_STATE_CHG_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspDDDidClearOnStateChange='true'"!][!//
[!CALL "Disabled", "items"="'DIDMGR_NVM_READ DIDMGR_NVM_WRITE DIDMGR_DID_F186_READ'"!][!//
[!CALL "Switch", "feature"="'DIDMGR_REPORT_NODIBYTE_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspReadDIDReportsNODIByte='true'"!][!//
[!CALL "Switch", "feature"="'DIDMGR_OPTYPE_READ_ENABLED'", "on"="$anyRead"!][!//
# define DCM_DIDMGR_OPTYPE_RANGE_ISAVAIL_ENABLED STD_OFF
[!CALL "Switch", "feature"="'DIDMGR_OPTYPE_IO_RETCTRL2ECU_ENABLED'", "on"="contains($ioFlags,'ReturnControlToECU;')"!][!//
[!CALL "Switch", "feature"="'DIDMGR_OPTYPE_IO_SHRTTERMADJ_ENABLED'", "on"="contains($ioFlags,'ShortTermAdjustment;')"!][!//
[!CALL "Switch", "feature"="'RIDMGR_SUPPORT_ENABLED'", "on"="$svc31"!][!//
[!CALL "Switch", "feature"="'RIDMGR_EXTENDED_LOOKUP_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspRidLookUpFilterEnabled='true'"!][!//
[!CALL "Disabled", "items"="'RIDMGR_SECURE_CODING MEMMGR_SUPPORT'"!][!//
[!CALL "Switch", "feature"="'FBLMGR_SUPPORT_ENABLED'", "on"="$useFbl"!][!//
[!CALL "Disabled", "items"="'OBDUDSIDMGR_SUPPORT OBDUDSIDMGR_CALIBRATION OBDUDSIDMGR_UDSMID_SUPPORT_BY_DEM OBDUDSIDMGR_UDSMID_SUPPORT_BY_DCM SVC_22_OBD_CALIBRATION SVC_31_OBD_CALIBRATION'"!][!//
[!CALL "Disabled", "items"="'OBDIDMGR_SUPPORT OBDIDMGR_OBDMID_SUPPORT_BY_DEM OBDIDMGR_OBDMID_SUPPORT_BY_DCM OBDDTCMGR_SUPPORT'"!][!//

/* Scheduler, dispatcher and the pre-compile variant. */
[!CALL "Switch", "feature"="'SPLIT_TASKS_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmSplitTasksEnabled='true'"!][!//
[!CALL "Switch", "feature"="'NET_KEEP_ALIVE_TIME_ENABLED'", "on"="$keepAlive>0"!][!//
[!CALL "Switch", "feature"="'NET_KEEP_ALIVE_TIME_START_ON_FUNC_3E_80_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmKeepAliveTimeStartOnFunc3E80='true'"!][!//
[!CALL "Switch", "feature"="'MULTI_THREAD_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmParallelProtocolProcessingEnabled='true'"!][!//
[!CALL "Switch", "feature"="'DIAG_IGNORE_RESPONSE_SID_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmRespondAllRequest='false'"!][!//
[!CALL "Switch", "feature"="'DIAG_JUMPFROMFBL_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmFinalResponseToFblEnabled='true'"!][!//
[!CALL "Switch", "feature"="'DIAG_JUMPTOFBL_ENABLED'", "on"="$jumpBoot"!][!//
# define DCM_DIAG_SUPPRESS_NRC_7F_7E_ENABLED STD_ON
[!CALL "Disabled", "items"="'DIAG_NOTIF_BSWM_APPL_UPDATED DIAG_RST2DEF_ON_FUNC_OBD_REQ'"!][!//
[!CALL "Switch", "feature"="'DIAG_STATE_RECOVERY_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmStateRecoveryAfterResetEnabled='true'"!][!//
[!CALL "Switch", "feature"="'DIAG_RCRRP_LIMIT_ENABLED'", "on"="$rcrrp>0"!][!//
[!CALL "Switch", "feature"="'DIAG_VIRTUAL_REQUEST_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmVirtualRequestEnabled='true'"!][!//
[!CALL "Disabled", "items"="'DIAG_SERVICE_DISPATCHER DIAG_SPECIFIC_CAUSE_CODE'"!][!//
[!CALL "Switch", "feature"="'DIAG_SYSTEM_NOTIFICATION_ENABLED'", "on"="$supplier"!][!//
[!CALL "Switch", "feature"="'DIAG_OEM_NOTIFICATION_ENABLED'", "on"="$notify"!][!//
[!CALL "Switch", "feature"="'DIAG_SVC_INITIALIZERS_ENABLED'", "on"="string-length($init)>0"!][!//
[!CALL "Disabled", "items"="'VARMGR_SUPPORT VARMGR_MULTI_SVC_EXCLUSIVE VARMGR_MULTI_SVC_INCLUSIVE VARMGR_MULTI_COM'"!][!//
# define DCM_VARMGR_MODE_PRECOMPILE_ENABLED STD_ON
[!CALL "Disabled", "items"="'VARMGR_MODE_POSTBUILD_LOAD VARMGR_MODE_POSTBUILD_SELECT AUTHMGR_SUPPORT AUTHMGR_EXT_SETTER AUTHMGR_WHITELIST_SERVICES AUTHMGR_WHITELIST_DID AUTHMGR_WHITELIST_RID AUTHMGR_WHITELIST_MEM AUTHMGR_PERSIST_STATE AUTHMGR_SET_DEAUTH_ROLE AUTHMGR_DEFAULT_SESSION_TIMEOUT AUTHMGR_USER_SPECIFIC_ROLES'"!][!//

/* Supported SIDs and subfunctions. */
[!CALL "Supported", "items"="'01 02 03 04 06 07 08 09 0A 10'"!][!//
[!CALL "Switch", "feature"="'SVC_10_JMP2BOOT_ENABLED'", "on"="$jumpBoot"!][!//
[!CALL "Switch", "feature"="'SVC_10_RST2BOOT_HIS_ENABLED'", "on"="DcmConfigSet/DcmGeneral/DcmResetToFblAfterSessionFinalResponseEnabled='false'"!][!//
[!CALL "Supported", "items"="'11'"!][!//
[!CALL "Switch", "feature"="'SVC_11_ECU_RESET_ENABLED'", "on"="$ecuReset"!][!//
[!CALL "Switch", "feature"="'SVC_11_RAPID_SHTDWN_ENABLED'", "on"="$rapid"!][!//
# define DCM_SVC_11_RST2BOOT_HIS_ENABLED STD_OFF
[!CALL "Supported", "items"="'11_01 11_02 11_03 11_04 11_05 14'"!][!//
[!CALL "Disabled", "items"="'SVC_14_USER_MEM_ID SVC_14_USER_MEM_ID_CHECK'"!][!//
[!CALL "Supported", "items"="'19'"!][!//
[!FOR "id"="1" TO "26"!][!//
[!CALL "Supported", "items"="concat('19_',text:toupper(substring-after(num:inttohex($id,2),'0x')))"!][!//
[!ENDFOR!][!//
[!CALL "Supported", "items"="'19_42 19_55 19_56'"!][!//
[!CALL "Disabled", "items"="'SVC_19_USER_MEM_ID_CHECK SVC_19_PATCH_SUPPORT SVC_19_OBD_UDS_DTC_SEPARATION'"!][!//
[!CALL "Supported", "items"="'22 23 24 27'"!][!//
# define DCM_SVC_27_PB_ENABLED STD_OFF
[!CALL "Switch", "feature"="'SVC_27_MULTI_ATTEMPT_COUNTER_ENABLED'", "on"="$attCount>1"!][!//
[!CALL "Switch", "feature"="'SVC_27_MULTI_DELAY_TIMER_ENABLED'", "on"="$delayCount>1"!][!//
[!CALL "Switch", "feature"="'STATE_SEC_RESET_ATT_CNTR_ON_TIMEOUT_ENABLED'", "on"="DcmConfigSet/DcmDsp/DcmDspSecurity/DcmDspSecurityResetAttemptCounterOnTimeout='true'"!][!//
[!CALL "Supported", "items"="'28'"!][!//
[!CALL "Switch", "feature"="'SVC_28_CURNET_SUPPORT_ENABLED'", "on"="$svc28"!][!//
[!CALL "Supported", "items"="'29 29_01 29_02 29_04 2A 2C 2C_01 2C_02 2C_03'"!][!//
# define DCM_SVC_2C_NVRAM_SUPPORT_ENABLED STD_OFF
[!CALL "Supported", "items"="'2E 2F 31 34 35 36 37 38 3D 3E 85'"!][!//
# define DCM_SVC_85_DTC_GRP_ENABLED STD_OFF
[!CALL "Supported", "items"="'86 86_00 86_01 86_03 86_04 86_05 86_06 86_07 86_09 86_40 86_41 86_43 86_45 86_46'"!][!//
[!CALL "Disabled", "items"="'SVC_86_TIMER SVC_86_RST_ON_DSC SVC_86_NVM_SUPPORT SVC_86_EVTYPE_ONCHGDID SVC_86_EVTYPE_ONCHGDTC'"!][!//
