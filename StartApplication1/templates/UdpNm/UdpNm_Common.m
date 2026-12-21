[!NOCODE!][!/* Shared helper macros for UdpNm (Nm_AsrNmUdp, Module ID 33 / 0x21u, SW 7.0.0) pure-EB templates */!][!//
[!MACRO "UdpNm_LastSegment", "p_path"!][!//
  [!VAR "udpnm_last_seg" = "''"!][!//
  [!LOOP "text:split($p_path, '/')"!][!//
    [!VAR "udpnm_last_seg" = "."!][!//
  [!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_Hex2", "p_val"!][!//
  [!VAR "udpnm_h2" = "substring-after(num:inttohex(num:i($p_val)), '0x')"!][!//
  [!IF "string-length($udpnm_h2) = 0"!][!VAR "udpnm_h2" = "string(num:inttohex(num:i($p_val)))"!][!ENDIF!][!//
  [!VAR "udpnm_h2" = "translate($udpnm_h2, 'abcdef', 'ABCDEF')"!][!//
  [!IF "string-length($udpnm_h2) = 1"!][!VAR "udpnm_h2" = "concat('0', $udpnm_h2)"!][!ENDIF!][!//
  [!IF "string-length($udpnm_h2) > 2"!][!VAR "udpnm_h2" = "substring($udpnm_h2, string-length($udpnm_h2) - 1, 2)"!][!ENDIF!][!//
  [!VAR "udpnm_h2" = "concat('0x', $udpnm_h2, 'u')"!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_MapGet", "p_map", "p_key"!][!//
  [!VAR "udpnm_map_val" = "''"!][!//
  [!VAR "umk_pat" = "concat('|', $p_key, '=')"!][!//
  [!IF "contains($p_map, $umk_pat)"!][!//
    [!VAR "udpnm_map_val" = "substring-before(substring-after($p_map, $umk_pat), '|')"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_SecToTicksFloor", "p_sec", "p_period_us"!][!//
  [!VAR "u_us" = "num:i(number($p_sec) * 1000000.0 + 0.5)"!][!//
  [!VAR "udpnm_ticks" = "num:i($u_us div $p_period_us)"!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_WidthForMax", "p_max"!][!//
  [!VAR "umv" = "num:i($p_max)"!][!//
  [!IF "$umv <= 255"!][!//
    [!VAR "udpnm_wtype" = "'uint8'"!][!VAR "udpnm_wmax" = "'255u'"!][!VAR "udpnm_wno" = "'255u'"!][!//
  [!ELSEIF "$umv <= 65535"!][!//
    [!VAR "udpnm_wtype" = "'uint16'"!][!VAR "udpnm_wmax" = "'65535u'"!][!VAR "udpnm_wno" = "'65535u'"!][!//
  [!ELSE!][!//
    [!VAR "udpnm_wtype" = "'uint32'"!][!VAR "udpnm_wmax" = "'4294967295u'"!][!VAR "udpnm_wno" = "'4294967295u'"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_Pow2", "p_bit"!][!//
  [!VAR "udpnm_p2" = "num:i(1)"!][!//
  [!FOR "pb_i" = "1" TO "num:i($p_bit)"!][!//
    [!VAR "udpnm_p2" = "num:i($udpnm_p2 * 2)"!][!//
  [!ENDFOR!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_ResolveEcuCPduLen", "p_ref"!][!//
  [!VAR "udpnm_ecuc_len" = "num:i(0)"!][!//
  [!CALL "UdpNm_LastSegment", "p_path" = "$p_ref"!][!//
  [!VAR "u_pdu_nm" = "$udpnm_last_seg"!][!//
  [!IF "$u_pdu_nm != '' and node:exists(as:modconf('EcuC')/EcucPduCollection/Pdu)"!][!//
    [!LOOP "as:modconf('EcuC')/EcucPduCollection/Pdu/*"!][!//
      [!IF "node:name(.) = $u_pdu_nm and node:exists(PduLength)"!][!//
        [!VAR "udpnm_ecuc_len" = "num:i(PduLength)"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_ResolveSoAdTxSym", "p_ref"!][!//
  [!VAR "udpnm_soad_sym" = "'UDPNM_NO_TXPDUIDOFPBCHANNELCONFIG'"!][!//
  [!CALL "UdpNm_LastSegment", "p_path" = "$p_ref"!][!//
  [!VAR "u_soad_pdu" = "$udpnm_last_seg"!][!//
  [!IF "$u_soad_pdu != '' and node:exists(as:modconf('SoAd')/SoAdConfig/SoAdPduRoute)"!][!//
    [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*"!][!//
      [!IF "node:exists(SoAdTxPduRef)"!][!//
        [!CALL "UdpNm_LastSegment", "p_path" = "string(SoAdTxPduRef)"!][!//
        [!IF "$udpnm_last_seg = $u_soad_pdu"!][!//
          [!VAR "udpnm_soad_sym" = "concat('SoAdConf_SoAdPduRoute_', node:name(.))"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_ResolvePduRDestSym", "p_ref"!][!//
  [!VAR "udpnm_pdur_dest_sym" = "'UDPNM_NO_TXUSERDATAPDUIDOFPBCHANNELCONFIG'"!][!//
  [!CALL "UdpNm_LastSegment", "p_path" = "$p_ref"!][!//
  [!VAR "u_pdur_pdu" = "$udpnm_last_seg"!][!//
  [!IF "$u_pdur_pdu != '' and node:exists(as:modconf('PduR')/PduRRoutingTables)"!][!//
    [!LOOP "as:modconf('PduR')/PduRRoutingTables/*"!][!//
      [!IF "node:exists(PduRRoutingPath)"!][!//
        [!LOOP "PduRRoutingPath/*"!][!//
          [!LOOP "*"!][!//
            [!IF "node:exists(PduRDestPduRef)"!][!//
              [!CALL "UdpNm_LastSegment", "p_path" = "string(PduRDestPduRef)"!][!//
              [!IF "$udpnm_last_seg = $u_pdur_pdu"!][!//
                [!VAR "udpnm_pdur_dest_sym" = "concat('PduRConf_PduRDestPdu_', node:name(.))"!][!//
              [!ENDIF!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDLOOP!][!//
      [!ELSE!][!//
        [!LOOP "*"!][!//
          [!LOOP "*"!][!//
            [!IF "node:exists(PduRDestPduRef)"!][!//
              [!CALL "UdpNm_LastSegment", "p_path" = "string(PduRDestPduRef)"!][!//
              [!IF "$udpnm_last_seg = $u_pdur_pdu"!][!//
                [!VAR "udpnm_pdur_dest_sym" = "concat('PduRConf_PduRDestPdu_', node:name(.))"!][!//
              [!ENDIF!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_ResolvePduRSrcSym", "p_ref", "p_invalid"!][!//
  [!VAR "udpnm_pdur_src_sym" = "$p_invalid"!][!//
  [!CALL "UdpNm_LastSegment", "p_path" = "$p_ref"!][!//
  [!VAR "u_pdur_spdu" = "$udpnm_last_seg"!][!//
  [!IF "$u_pdur_spdu != '' and node:exists(as:modconf('PduR')/PduRRoutingTables)"!][!//
    [!LOOP "as:modconf('PduR')/PduRRoutingTables/*"!][!//
      [!IF "node:exists(PduRRoutingPath)"!][!//
        [!LOOP "PduRRoutingPath/*"!][!//
          [!LOOP "*"!][!//
            [!IF "node:exists(PduRSrcPduRef)"!][!//
              [!CALL "UdpNm_LastSegment", "p_path" = "string(PduRSrcPduRef)"!][!//
              [!IF "$udpnm_last_seg = $u_pdur_spdu"!][!//
                [!VAR "udpnm_pdur_src_sym" = "concat('PduRConf_PduRSrcPdu_', node:name(.))"!][!//
              [!ENDIF!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDLOOP!][!//
      [!ELSE!][!//
        [!LOOP "*"!][!//
          [!LOOP "*"!][!//
            [!IF "node:exists(PduRSrcPduRef)"!][!//
              [!CALL "UdpNm_LastSegment", "p_path" = "string(PduRSrcPduRef)"!][!//
              [!IF "$udpnm_last_seg = $u_pdur_spdu"!][!//
                [!VAR "udpnm_pdur_src_sym" = "concat('PduRConf_PduRSrcPdu_', node:name(.))"!][!//
              [!ENDIF!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_ResolveNmChannelSym", "p_comm_name"!][!//
  [!VAR "udpnm_nm_ch_sym" = "'0u'"!][!//
  [!IF "node:exists(as:modconf('Nm')/NmChannelConfig)"!][!//
    [!LOOP "as:modconf('Nm')/NmChannelConfig/*"!][!//
      [!IF "node:exists(NmComMChannelRef)"!][!//
        [!CALL "UdpNm_LastSegment", "p_path" = "string(NmComMChannelRef)"!][!//
        [!IF "$udpnm_last_seg = $p_comm_name"!][!//
          [!VAR "udpnm_nm_ch_sym" = "concat('NmConf_NmChannelConfig_', node:name(.))"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_CollectModel"!][!//
  [!VAR "ug" = "as:modconf('UdpNm')/UdpNmGlobalConfig"!][!//
  [!// Global options (exact defaults matching BSWMD)
  [!VAR "u_user_data" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmUserDataEnabled) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmUserDataEnabled = 'true'"!][!VAR "u_user_data" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_passive" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPassiveModeEnabled) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPassiveModeEnabled = 'true'"!][!VAR "u_passive" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_ver_info" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmVersionInfoApi) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmVersionInfoApi = 'true'"!][!VAR "u_ver_info" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_pdu_rx_ind" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPduRxIndicationEnabled) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPduRxIndicationEnabled = 'true'"!][!VAR "u_pdu_rx_ind" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_state_chg_ind" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmStateChangeIndEnabled) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmStateChangeIndEnabled = 'true'"!][!VAR "u_state_chg_ind" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_rem_sleep_ind" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmRemoteSleepIndEnabled) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmRemoteSleepIndEnabled = 'true'"!][!VAR "u_rem_sleep_ind" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_bus_sync" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmBusSynchronizationEnabled) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmBusSynchronizationEnabled = 'true'"!][!VAR "u_bus_sync" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_com_user_data" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmComUserDataSupport) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmComUserDataSupport = 'true'"!][!VAR "u_com_user_data" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_coord_sync" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmCoordinatorSyncSupport) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmCoordinatorSyncSupport = 'true'"!][!VAR "u_coord_sync" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_rtm" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmRuntimeMeasurementSupport) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmRuntimeMeasurementSupport = 'true'"!][!VAR "u_rtm" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_rt_err_rpt" = "'STD_ON'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmRuntimeErrorReport) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmRuntimeErrorReport = 'false'"!][!VAR "u_rt_err_rpt" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "u_dev_err_rpt" = "'STD_ON'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmDevErrorDetect) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmDevErrorDetect = 'false'"!][!VAR "u_dev_err_rpt" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "u_safe_bsw" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmSafeBswChecks) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmSafeBswChecks = 'true'"!][!VAR "u_safe_bsw" = "'STD_ON'"!][!ENDIF!][!//
  [!IF "$u_dev_err_rpt = 'STD_ON' or $u_safe_bsw = 'STD_ON'"!][!VAR "u_dev_err_det" = "'STD_ON'"!][!ELSE!][!VAR "u_dev_err_det" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "u_pnsr_err_react_cfg" = "'STD_OFF'"!][!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnSyncShutdownErrorReactionEnabled) and as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnSyncShutdownErrorReactionEnabled = 'true'"!][!VAR "u_pnsr_err_react_cfg" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_pn_eira_exists" = "'false'"!][!VAR "u_pn_eira_cfg" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnEiraCalcEnabled)"!][!//
    [!VAR "u_pn_eira_exists" = "'true'"!][!//
    [!IF "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnEiraCalcEnabled = 'true'"!][!VAR "u_pn_eira_cfg" = "'STD_ON'"!][!ENDIF!][!//
  [!ENDIF!][!//
  [!VAR "u_pn_reset_exists" = "'false'"!][!VAR "u_pn_reset_sec" = "0.0"!][!//
  [!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnResetTime)"!][!//
    [!VAR "u_pn_reset_exists" = "'true'"!][!VAR "u_pn_reset_sec" = "number(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnResetTime)"!][!//
  [!ENDIF!][!//
  [!VAR "u_pnsr_retrans_exists" = "'false'"!][!VAR "u_pnsr_retrans_sec" = "0.0"!][!//
  [!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnShutdownMessageRetransmissionDuration)"!][!//
    [!VAR "u_pnsr_retrans_exists" = "'true'"!][!VAR "u_pnsr_retrans_sec" = "number(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnShutdownMessageRetransmissionDuration)"!][!//
  [!ENDIF!][!//
  [!VAR "u_pnsr_to_exists" = "'false'"!][!VAR "u_pnsr_to_sec" = "0.0"!][!//
  [!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnShutdownMessageTimeoutTime)"!][!//
    [!VAR "u_pnsr_to_exists" = "'true'"!][!VAR "u_pnsr_to_sec" = "number(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnShutdownMessageTimeoutTime)"!][!//
  [!ENDIF!][!//
  [!VAR "u_pn_info_exists" = "'false'"!][!VAR "u_pn_info_len" = "num:i(0)"!][!VAR "u_pn_info_off" = "num:i(0)"!][!//
  [!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnInfo)"!][!//
    [!VAR "u_pn_info_exists" = "'true'"!][!//
    [!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnInfo/UdpNmPnInfoLength)"!][!VAR "u_pn_info_len" = "num:i(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnInfo/UdpNmPnInfoLength)"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnInfo/UdpNmPnInfoOffset)"!][!VAR "u_pn_info_off" = "num:i(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnInfo/UdpNmPnInfoOffset)"!][!ENDIF!][!//
  [!ENDIF!][!//
  [!// Cross-module PduR TxConfirmation
  [!VAR "u_pdur_txconf" = "'STD_OFF'"!][!//
  [!IF "$u_com_user_data = 'STD_ON' and node:exists(as:modconf('PduR')/PduRBswModules)"!][!//
    [!LOOP "as:modconf('PduR')/PduRBswModules/*"!][!//
      [!IF "node:exists(PduRBswModuleRef)"!][!//
        [!CALL "UdpNm_LastSegment", "p_path" = "string(PduRBswModuleRef)"!][!//
        [!IF "$udpnm_last_seg = 'UdpNm' and node:exists(PduRTxConfirmation) and PduRTxConfirmation = 'true'"!][!//
          [!VAR "u_pdur_txconf" = "'STD_ON'"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!// Cross-module Nm BusNmSpecificPduRxIndicationEnabled
  [!VAR "u_busnm_spec_rx" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('Nm')/NmGlobalConfig/NmGlobalFeatures/NmBusNmSpecificPduRxIndicationEnabled) and as:modconf('Nm')/NmGlobalConfig/NmGlobalFeatures/NmBusNmSpecificPduRxIndicationEnabled = 'true'"!][!//
    [!VAR "u_busnm_spec_rx" = "'STD_ON'"!][!//
  [!ENDIF!][!//
  [!// Cross-module ComM PncIdCounting
  [!VAR "u_pnc_id_from_vec" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('ComM')/ComMGeneral/ComMPncIdCounting) and string(as:modconf('ComM')/ComMGeneral/ComMPncIdCounting) = 'COMM_PNC_ID_COUNT_FROM_PNC_VECTOR'"!][!//
    [!VAR "u_pnc_id_from_vec" = "'STD_ON'"!][!//
  [!ENDIF!][!//
  [!// Cross-module ComM channels map (id -> name, gateway type) + max id
  [!VAR "u_comm_id_to_name" = "'|'"!][!//
  [!VAR "u_comm_name_to_id" = "'|'"!][!//
  [!VAR "u_comm_name_to_gw" = "'|'"!][!//
  [!VAR "u_max_comm_id" = "num:i(-1)"!][!//
  [!IF "node:exists(as:modconf('ComM')/ComMConfigSet/ComMChannel)"!][!//
    [!LOOP "as:modconf('ComM')/ComMConfigSet/ComMChannel/*"!][!//
      [!VAR "c_id" = "num:i(ComMChannelId)"!][!//
      [!VAR "c_nm" = "node:name(.)"!][!//
      [!VAR "c_gw" = "'NONE'"!][!//
      [!IF "node:exists(ComMPncGatewayType)"!][!VAR "c_gw" = "string(ComMPncGatewayType)"!][!ENDIF!][!//
      [!VAR "u_comm_id_to_name" = "concat($u_comm_id_to_name, $c_id, '=', $c_nm, '|')"!][!//
      [!VAR "u_comm_name_to_id" = "concat($u_comm_name_to_id, $c_nm, '=', $c_id, '|')"!][!//
      [!VAR "u_comm_name_to_gw" = "concat($u_comm_name_to_gw, $c_nm, '=', $c_gw, '|')"!][!//
      [!IF "$c_id > $u_max_comm_id"!][!VAR "u_max_comm_id" = "$c_id"!][!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!VAR "u_sys_ch_cnt" = "num:i($u_max_comm_id + 1)"!][!//
  [!// Sort UdpNmChannelConfig by ComMChannelId ascending via map
  [!VAR "u_raw_ch_cnt" = "num:i(count(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*))"!][!//
  [!VAR "u_ch_id_to_name" = "'|'"!][!//
  [!VAR "u_ch_name_to_comm_id" = "'|'"!][!//
  [!VAR "u_ch_name_to_comm_nm" = "'|'"!][!//
  [!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
    [!VAR "un_nm" = "node:name(.)"!][!//
    [!CALL "UdpNm_LastSegment", "p_path" = "string(UdpNmComMNetworkHandleRef)"!][!//
    [!VAR "un_cm" = "$udpnm_last_seg"!][!//
    [!CALL "UdpNm_MapGet", "p_map" = "$u_comm_name_to_id", "p_key" = "$un_cm"!][!//
    [!VAR "un_cid" = "num:i($udpnm_map_val)"!][!//
    [!VAR "u_ch_id_to_name" = "concat($u_ch_id_to_name, $un_cid, '=', $un_nm, '|')"!][!//
    [!VAR "u_ch_name_to_comm_id" = "concat($u_ch_name_to_comm_id, $un_nm, '=', $un_cid, '|')"!][!//
    [!VAR "u_ch_name_to_comm_nm" = "concat($u_ch_name_to_comm_nm, $un_nm, '=', $un_cm, '|')"!][!//
  [!ENDLOOP!][!//
  [!// Build ordered channel list & sys_to_nm map
  [!VAR "u_ch_cnt" = "num:i(0)"!][!//
  [!VAR "u_ordered_ch_names" = "''"!][!//
  [!VAR "u_sys_to_nm_map" = "'|'"!][!//
  [!FOR "si" = "0" TO "num:i($u_sys_ch_cnt - 1)"!][!//
    [!CALL "UdpNm_MapGet", "p_map" = "$u_ch_id_to_name", "p_key" = "$si"!][!//
    [!IF "$udpnm_map_val != ''"!][!//
      [!VAR "u_sys_to_nm_map" = "concat($u_sys_to_nm_map, $si, '=', $u_ch_cnt, '|')"!][!//
      [!IF "$u_ch_cnt = 0"!][!VAR "u_ordered_ch_names" = "$udpnm_map_val"!][!ELSE!][!VAR "u_ordered_ch_names" = "concat($u_ordered_ch_names, ',', $udpnm_map_val)"!][!ENDIF!][!//
      [!VAR "u_ch_cnt" = "num:i($u_ch_cnt + 1)"!][!//
    [!ELSE!][!//
      [!VAR "u_sys_to_nm_map" = "concat($u_sys_to_nm_map, $si, '=UDPNM_NO_SYSTONMCHIND|')"!][!//
    [!ENDIF!][!//
  [!ENDFOR!][!//
  [!// Derived feature switches (matching CustomizedModelCreator.java)
  [!VAR "u_pn_feature" = "'STD_OFF'"!][!//
  [!VAR "u_any_pn_en" = "'false'"!][!//
  [!VAR "u_pn_era_en" = "'STD_OFF'"!][!//
  [!VAR "u_pn_eira_en" = "$u_pn_eira_cfg"!][!//
  [!VAR "u_node_id_feat" = "'STD_OFF'"!][!//
  [!VAR "u_node_det_feat" = "'STD_OFF'"!][!//
  [!VAR "u_imm_restart_feat" = "'STD_OFF'"!][!//
  [!VAR "u_imm_nm_tx_feat" = "'STD_OFF'"!][!//
  [!VAR "u_act_wup_feat" = "'STD_OFF'"!][!//
  [!VAR "u_retry_first_feat" = "'STD_OFF'"!][!//
  [!VAR "u_car_wup_rx_feat" = "'STD_OFF'"!][!//
  [!VAR "u_car_wup_flt_feat" = "'STD_OFF'"!][!//
  [!VAR "u_overall_nid" = "'STD_OFF'"!][!//
  [!VAR "u_overall_cbv" = "'STD_OFF'"!][!//
  [!VAR "u_any_trig_msg" = "'false'"!][!//
  [!VAR "u_any_sync_pnc" = "'false'"!][!//
  [!VAR "u_any_active_coord" = "'false'"!][!//
  [!VAR "u_any_passive_coord" = "'false'"!][!//
  [!VAR "u_any_all_keep_awake" = "'false'"!][!//
  [!VAR "u_any_pn_multi_req" = "'false'"!][!//
  [!VAR "u_any_repeat_msg_ind" = "'false'"!][!//
  [!VAR "u_any_com_ctrl" = "'false'"!][!//
  [!VAR "u_any_cri_always" = "'false'"!][!//
  [!VAR "u_pnsr_to_eq_one" = "'STD_OFF'"!][!//
  [!// Max value trackers for dynamic CSL typedef widths
  [!VAR "u_max_imm_cyc" = "num:i(0)"!][!//
  [!VAR "u_max_imm_tx" = "num:i(0)"!][!//
  [!VAR "u_max_to" = "num:i(0)"!][!//
  [!VAR "u_max_wbs" = "num:i(0)"!][!//
  [!VAR "u_max_rmt" = "num:i(0)"!][!//
  [!VAR "u_max_rsi" = "num:i(0)"!][!//
  [!VAR "u_max_msg_cyc" = "num:i(0)"!][!//
  [!VAR "u_max_msg_to" = "num:i(0)"!][!//
  [!VAR "u_max_msg_off" = "num:i(0)"!][!//
  [!VAR "u_max_node_id" = "num:i(0)"!][!//
  [!VAR "u_max_pn_reset" = "num:i(0)"!][!//
  [!VAR "u_max_pnsr_retrans" = "num:i(0)"!][!//
  [!VAR "u_max_pnsr_to" = "num:i(0)"!][!//
  [!VAR "u_tot_tx_bytes" = "num:i(0)"!][!//
  [!VAR "u_tot_rx_bytes" = "num:i(0)"!][!//
  [!VAR "u_max_tx_ch_len" = "num:i(0)"!][!//
  [!VAR "u_max_rx_ch_len" = "num:i(0)"!][!//
  [!VAR "u_max_tx_ud_len" = "num:i(0)"!][!//
  [!VAR "u_max_rx_ud_len" = "num:i(0)"!][!//
  [!// Pre-compute PN feature first (needed for SyncPncShutdown / TriggeredMsg)
  [!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
    [!IF "node:exists(UdpNmPnEnabled) and UdpNmPnEnabled = 'true'"!][!VAR "u_any_pn_en" = "'true'"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!IF "($u_passive = 'STD_ON' or $u_com_user_data = 'STD_ON') and $u_pn_info_exists = 'true' and $u_pn_info_len > 0 and $u_any_pn_en = 'true'"!][!//
    [!VAR "u_pn_feature" = "'STD_ON'"!][!//
  [!ENDIF!][!//
  [!// Scan channels
  [!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
    [!VAR "ch_nm" = "node:name(.)"!][!//
    [!CALL "UdpNm_MapGet", "p_map" = "$u_ch_name_to_comm_nm", "p_key" = "$ch_nm"!][!//
    [!VAR "ch_cm" = "$udpnm_map_val"!][!//
    [!CALL "UdpNm_MapGet", "p_map" = "$u_comm_name_to_gw", "p_key" = "$ch_cm"!][!//
    [!VAR "ch_gw" = "$udpnm_map_val"!][!//
    [!IF "node:exists(UdpNmNodeIdEnabled) and UdpNmNodeIdEnabled = 'true'"!][!VAR "u_node_id_feat" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "$u_passive = 'STD_OFF'"!][!//
      [!IF "node:exists(UdpNmNodeDetectionEnabled) and UdpNmNodeDetectionEnabled = 'true'"!][!VAR "u_node_det_feat" = "'STD_ON'"!][!ENDIF!][!//
      [!IF "node:exists(UdpNmImmediateRestartEnabled) and UdpNmImmediateRestartEnabled = 'true'"!][!VAR "u_imm_restart_feat" = "'STD_ON'"!][!ENDIF!][!//
      [!IF "node:exists(UdpNmImmediateNmTransmissions) and num:i(UdpNmImmediateNmTransmissions) > 0"!][!VAR "u_imm_nm_tx_feat" = "'STD_ON'"!][!ENDIF!][!//
      [!IF "node:exists(UdpNmActiveWakeupBitEnabled) and UdpNmActiveWakeupBitEnabled = 'true'"!][!VAR "u_act_wup_feat" = "'STD_ON'"!][!ENDIF!][!//
      [!IF "node:exists(UdpNmRetryFirstMessageRequest) and UdpNmRetryFirstMessageRequest = 'true'"!][!VAR "u_retry_first_feat" = "'STD_ON'"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "node:exists(UdpNmCarWakeUpRxEnabled) and UdpNmCarWakeUpRxEnabled = 'true'"!][!VAR "u_car_wup_rx_feat" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmCarWakeUpFilterEnabled) and UdpNmCarWakeUpFilterEnabled = 'true'"!][!VAR "u_car_wup_flt_feat" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmPduNidPosition) and string(UdpNmPduNidPosition) != 'UDPNM_PDU_OFF'"!][!VAR "u_overall_nid" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmPduCbvPosition) and string(UdpNmPduCbvPosition) != 'UDPNM_PDU_OFF'"!][!VAR "u_overall_cbv" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmPnEraCalcEnabled) and UdpNmPnEraCalcEnabled = 'true'"!][!VAR "u_pn_era_en" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmAllNmMessagesKeepAwake) and UdpNmAllNmMessagesKeepAwake = 'true'"!][!VAR "u_any_all_keep_awake" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmPnHandleMultipleNetworkRequests) and UdpNmPnHandleMultipleNetworkRequests = 'true'"!][!VAR "u_any_pn_multi_req" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmRepeatMsgIndEnabled) and UdpNmRepeatMsgIndEnabled = 'true'"!][!VAR "u_any_repeat_msg_ind" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmComControlEnabled) and UdpNmComControlEnabled = 'true'"!][!VAR "u_any_com_ctrl" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmCriBitAlwaysEnabled) and UdpNmCriBitAlwaysEnabled = 'true'"!][!VAR "u_any_cri_always" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmUserDataTxPdu/UdpNmAllowTriggeredMsgTransmission) and UdpNmUserDataTxPdu/UdpNmAllowTriggeredMsgTransmission = 'true'"!][!VAR "u_any_trig_msg" = "'true'"!][!ENDIF!][!//
    [!IF "$u_pn_feature = 'STD_ON' and node:exists(UdpNmSynchronizedPncShutdownEnabled) and UdpNmSynchronizedPncShutdownEnabled = 'true'"!][!//
      [!VAR "u_any_sync_pnc" = "'true'"!][!//
      [!IF "$ch_gw = 'COMM_GATEWAY_TYPE_ACTIVE'"!][!VAR "u_any_active_coord" = "'true'"!][!ENDIF!][!//
      [!IF "$ch_gw = 'COMM_GATEWAY_TYPE_PASSIVE'"!][!VAR "u_any_passive_coord" = "'true'"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!// Timings
    [!VAR "p_us" = "num:i(number(UdpNmMainFunctionPeriod) * 1000000.0 + 0.5)"!][!//
    [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmTimeoutTime)", "p_period_us" = "$p_us"!][!IF "$udpnm_ticks > $u_max_to"!][!VAR "u_max_to" = "$udpnm_ticks"!][!ENDIF!][!//
    [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmWaitBusSleepTime)", "p_period_us" = "$p_us"!][!VAR "wbs_v" = "num:i($udpnm_ticks + 1)"!][!IF "$wbs_v > $u_max_wbs"!][!VAR "u_max_wbs" = "$wbs_v"!][!ENDIF!][!//
    [!IF "$u_passive = 'STD_OFF'"!][!//
      [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmRepeatMessageTime)", "p_period_us" = "$p_us"!][!IF "$udpnm_ticks > $u_max_rmt"!][!VAR "u_max_rmt" = "$udpnm_ticks"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "$u_rem_sleep_ind = 'STD_ON'"!][!//
      [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmRemoteSleepIndTime)", "p_period_us" = "$p_us"!][!IF "$udpnm_ticks > $u_max_rsi"!][!VAR "u_max_rsi" = "$udpnm_ticks"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmMsgCycleTime)", "p_period_us" = "$p_us"!][!IF "$udpnm_ticks > $u_max_msg_cyc"!][!VAR "u_max_msg_cyc" = "$udpnm_ticks"!][!ENDIF!][!//
    [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmMsgTimeoutTime)", "p_period_us" = "$p_us"!][!IF "$udpnm_ticks > $u_max_msg_to"!][!VAR "u_max_msg_to" = "$udpnm_ticks"!][!ENDIF!][!//
    [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmMsgCycleOffset)", "p_period_us" = "$p_us"!][!IF "$udpnm_ticks > $u_max_msg_off"!][!VAR "u_max_msg_off" = "$udpnm_ticks"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmImmediateNmCycleTime)"!][!//
      [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "number(UdpNmImmediateNmCycleTime)", "p_period_us" = "$p_us"!][!//
    [!ELSE!][!//
      [!VAR "udpnm_ticks" = "num:i(100000 div $p_us)"!][!//
    [!ENDIF!][!//
    [!IF "$udpnm_ticks > $u_max_imm_cyc"!][!VAR "u_max_imm_cyc" = "$udpnm_ticks"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmImmediateNmTransmissions) and num:i(UdpNmImmediateNmTransmissions) > $u_max_imm_tx"!][!VAR "u_max_imm_tx" = "num:i(UdpNmImmediateNmTransmissions)"!][!ENDIF!][!//
    [!IF "node:exists(UdpNmNodeId) and num:i(UdpNmNodeId) > $u_max_node_id"!][!VAR "u_max_node_id" = "num:i(UdpNmNodeId)"!][!ENDIF!][!//
    [!IF "$u_pn_reset_exists = 'true'"!][!//
      [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "$u_pn_reset_sec", "p_period_us" = "$p_us"!][!IF "$udpnm_ticks > $u_max_pn_reset"!][!VAR "u_max_pn_reset" = "$udpnm_ticks"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "$u_pnsr_retrans_exists = 'true'"!][!//
      [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "$u_pnsr_retrans_sec", "p_period_us" = "$p_us"!][!IF "$udpnm_ticks > $u_max_pnsr_retrans"!][!VAR "u_max_pnsr_retrans" = "$udpnm_ticks"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "$u_pnsr_to_exists = 'true'"!][!//
      [!CALL "UdpNm_SecToTicksFloor", "p_sec" = "$u_pnsr_to_sec", "p_period_us" = "$p_us"!][!//
      [!IF "$udpnm_ticks > $u_max_pnsr_to"!][!VAR "u_max_pnsr_to" = "$udpnm_ticks"!][!ENDIF!][!//
      [!IF "$udpnm_ticks = 1"!][!VAR "u_pnsr_to_eq_one" = "'STD_ON'"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!// Buffer lengths
    [!VAR "ch_tx_len" = "num:i(0)"!][!//
    [!IF "node:exists(UdpNmTxPdu/UdpNmTxPduRef)"!][!//
      [!CALL "UdpNm_ResolveEcuCPduLen", "p_ref" = "string(UdpNmTxPdu/UdpNmTxPduRef)"!][!//
      [!VAR "ch_tx_len" = "$udpnm_ecuc_len"!][!//
    [!ENDIF!][!//
    [!VAR "u_tot_tx_bytes" = "num:i($u_tot_tx_bytes + $ch_tx_len)"!][!//
    [!IF "$ch_tx_len > $u_max_tx_ch_len"!][!VAR "u_max_tx_ch_len" = "$ch_tx_len"!][!ENDIF!][!//
    [!VAR "ch_rx_len" = "num:i(0)"!][!//
    [!IF "node:exists(UdpNmRxPdu)"!][!//
      [!LOOP "UdpNmRxPdu/*"!][!//
        [!IF "node:exists(UdpNmRxPduRef)"!][!//
          [!CALL "UdpNm_ResolveEcuCPduLen", "p_ref" = "string(UdpNmRxPduRef)"!][!//
          [!IF "$udpnm_ecuc_len > $ch_rx_len"!][!VAR "ch_rx_len" = "$udpnm_ecuc_len"!][!ENDIF!][!//
        [!ENDIF!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
    [!VAR "u_tot_rx_bytes" = "num:i($u_tot_rx_bytes + $ch_rx_len)"!][!//
    [!IF "$ch_rx_len > $u_max_rx_ch_len"!][!VAR "u_max_rx_ch_len" = "$ch_rx_len"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!// Dependent feature switches
  [!IF "$u_passive = 'STD_OFF' and ($u_pn_feature = 'STD_ON' or $u_car_wup_rx_feat = 'STD_ON' or $u_any_trig_msg = 'true')"!][!//
    [!VAR "u_trig_msg_feat" = "'STD_ON'"!][!//
  [!ELSE!][!//
    [!VAR "u_trig_msg_feat" = "'STD_OFF'"!][!//
  [!ENDIF!][!//
  [!IF "$u_any_active_coord = 'true'"!][!VAR "u_sync_tx_feat" = "'STD_ON'"!][!ELSE!][!VAR "u_sync_tx_feat" = "'STD_OFF'"!][!ENDIF!][!//
  [!IF "$u_any_passive_coord = 'true'"!][!VAR "u_sync_rx_feat" = "'STD_ON'"!][!ELSE!][!VAR "u_sync_rx_feat" = "'STD_OFF'"!][!ENDIF!][!//
  [!IF "$u_ch_cnt = 1"!][!VAR "u_opt_ch" = "'STD_ON'"!][!ELSE!][!VAR "u_opt_ch" = "'STD_OFF'"!][!ENDIF!][!//
  [!IF "$u_pn_eira_en = 'STD_ON' or $u_pn_era_en = 'STD_ON'"!][!VAR "u_pn_calc_feat" = "'STD_ON'"!][!ELSE!][!VAR "u_pn_calc_feat" = "'STD_OFF'"!][!ENDIF!][!//
  [!IF "$u_pn_eira_exists = 'true'"!][!VAR "u_isdef_pneiracalc" = "'STD_ON'"!][!ELSE!][!VAR "u_isdef_pneiracalc" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "u_isdef_pnenabled_var" = "'STD_ON'"!][!//
  [!// RX message data buffer enabled
  [!IF "$u_node_id_feat = 'STD_ON' or $u_user_data = 'STD_ON' or $u_car_wup_rx_feat = 'STD_ON'"!][!//
    [!VAR "u_rx_buf_en" = "'STD_ON'"!][!//
  [!ELSE!][!//
    [!VAR "u_rx_buf_en" = "'STD_OFF'"!][!//
  [!ENDIF!][!//
  [!// Data switches (matching UdpNmArraysCreator.java & UdpNmGlobalCreator.java)
  [!VAR "sw_ChannelConfig" = "'STD_ON'"!][!//
  [!VAR "sw_ActivePncCoord" = "'STD_OFF'"!][!IF "$u_any_sync_pnc = 'true'"!][!VAR "sw_ActivePncCoord" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_ActiveWupBit" = "$u_act_wup_feat"!][!//
  [!VAR "sw_AllMsgKeepAwake" = "'STD_OFF'"!][!IF "$u_pn_feature = 'STD_ON' and $u_any_all_keep_awake = 'true'"!][!VAR "sw_AllMsgKeepAwake" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_CarWupBitMask" = "$u_car_wup_rx_feat"!][!//
  [!VAR "sw_CarWupBytePos" = "$u_car_wup_rx_feat"!][!//
  [!VAR "sw_CarWupFilterEn" = "$u_car_wup_flt_feat"!][!//
  [!VAR "sw_CarWupFilterNodeId" = "$u_car_wup_flt_feat"!][!//
  [!VAR "sw_CarWupRxEn" = "$u_car_wup_rx_feat"!][!//
  [!VAR "sw_ChannelId" = "'STD_ON'"!][!//
  [!VAR "sw_ComControlEn" = "'STD_OFF'"!][!IF "$u_any_com_ctrl = 'true'"!][!VAR "sw_ComControlEn" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_CriBitAlwaysEn" = "'STD_OFF'"!][!IF "$u_any_cri_always = 'true'"!][!VAR "sw_CriBitAlwaysEn" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_ImmNmCycleTime" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_imm_nm_tx_feat = 'STD_ON'"!][!VAR "sw_ImmNmCycleTime" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_ImmNmTrans" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_imm_nm_tx_feat = 'STD_ON'"!][!VAR "sw_ImmNmTrans" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_ImmRestartEn" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_imm_restart_feat = 'STD_ON'"!][!VAR "sw_ImmRestartEn" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_MsgCycleTime" = "'STD_ON'"!][!//
  [!VAR "sw_MsgTimeoutTime" = "'STD_ON'"!][!//
  [!VAR "sw_NodeDetectionEn" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_node_det_feat = 'STD_ON'"!][!VAR "sw_NodeDetectionEn" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_NodeIdEn" = "$u_node_id_feat"!][!//
  [!VAR "sw_PduCbvPos" = "$u_overall_cbv"!][!//
  [!VAR "sw_PduNidPos" = "$u_overall_nid"!][!//
  [!VAR "sw_PnEraCalcEn" = "$u_pn_era_en"!][!//
  [!VAR "sw_PnEraRxPduId" = "$u_pn_era_en"!][!//
  [!VAR "sw_PnHandleMultiReq" = "'STD_OFF'"!][!IF "$u_pn_feature = 'STD_ON' and $u_any_pn_multi_req = 'true'"!][!VAR "sw_PnHandleMultiReq" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_PnSyncMsgTo" = "'STD_OFF'"!][!IF "$u_any_sync_pnc = 'true' and $u_sync_tx_feat = 'STD_ON'"!][!VAR "sw_PnSyncMsgTo" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_PnSyncRetrans" = "'STD_OFF'"!][!IF "$u_any_sync_pnc = 'true' and $u_sync_tx_feat = 'STD_ON' and $u_pnsr_retrans_exists = 'true'"!][!VAR "sw_PnSyncRetrans" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_RemoteSleepIndTime" = "$u_rem_sleep_ind"!][!//
  [!VAR "sw_RepeatMessageTime" = "'STD_ON'"!][!//
  [!VAR "sw_RepeatMsgIndEn" = "'STD_OFF'"!][!IF "$u_any_repeat_msg_ind = 'true'"!][!VAR "sw_RepeatMsgIndEn" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_RetryFirstMsgReq" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_retry_first_feat = 'STD_ON'"!][!VAR "sw_RetryFirstMsgReq" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_SyncPncShutdownEn" = "'STD_OFF'"!][!IF "$u_any_sync_pnc = 'true'"!][!VAR "sw_SyncPncShutdownEn" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_TimeoutTime" = "'STD_ON'"!][!//
  [!VAR "sw_WaitBusSleepTime" = "'STD_ON'"!][!//
  [!// VAR & Global switches
  [!VAR "sw_CommState" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF'"!][!VAR "sw_CommState" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_CoordReadyToSleepState" = "'STD_ON'"!][!//
  [!VAR "sw_ImmNmMsgCount" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_imm_nm_tx_feat = 'STD_ON'"!][!VAR "sw_ImmNmMsgCount" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_ImmRestartFailedFlag" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_retry_first_feat = 'STD_ON' and $u_imm_restart_feat = 'STD_ON'"!][!VAR "sw_ImmRestartFailedFlag" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_ModuleInitialized" = "$u_dev_err_det"!][!//
  [!VAR "sw_MsgConfirmationFlag" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF'"!][!VAR "sw_MsgConfirmationFlag" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_MsgIndicationFlag" = "'STD_ON'"!][!//
  [!VAR "sw_MsgRequest" = "'STD_OFF'"!][!IF "$u_com_user_data = 'STD_ON' or $u_coord_sync = 'STD_ON'"!][!VAR "sw_MsgRequest" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_MsgTimeoutTimer" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF'"!][!VAR "sw_MsgTimeoutTimer" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_MsgTimer" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF'"!][!VAR "sw_MsgTimer" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_NetworkRestartFlag" = "'STD_ON'"!][!//
  [!VAR "sw_NmState" = "'STD_ON'"!][!//
  [!VAR "sw_PbChannelConfig" = "'STD_ON'"!][!//
  [!VAR "sw_AllowTriggeredMsgTx" = "'STD_OFF'"!][!IF "$u_trig_msg_feat = 'STD_ON' and $u_any_trig_msg = 'true'"!][!VAR "sw_AllowTriggeredMsgTx" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_MsgCycleOffset" = "'STD_ON'"!][!//
  [!VAR "sw_NodeId" = "$u_node_id_feat"!][!//
  [!VAR "sw_PnEnabled" = "$u_pn_feature"!][!//
  [!VAR "sw_PnResetTime" = "$u_pn_calc_feat"!][!//
  [!VAR "sw_TxPduId" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF'"!][!VAR "sw_TxPduId" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_TxUserDataPduId" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_com_user_data = 'STD_ON'"!][!VAR "sw_TxUserDataPduId" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_TxMessageData" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_tot_tx_bytes > 0"!][!VAR "sw_TxMessageData" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_RxMessageData" = "'STD_OFF'"!][!IF "$u_rx_buf_en = 'STD_ON' and $u_tot_rx_bytes > 0"!][!VAR "sw_RxMessageData" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_TxMsg_CBV" = "'STD_OFF'"!][!IF "$sw_TxMessageData = 'STD_ON' and $u_overall_cbv = 'STD_ON'"!][!VAR "sw_TxMsg_CBV" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_TxMsg_NID" = "'STD_OFF'"!][!IF "$sw_TxMessageData = 'STD_ON' and $u_overall_nid = 'STD_ON'"!][!VAR "sw_TxMsg_NID" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_TxMsg_UD" = "$sw_TxMessageData"!][!//
  [!VAR "sw_TxMsg_PnMask" = "'STD_OFF'"!][!IF "$sw_TxMessageData = 'STD_ON' and $u_pn_feature = 'STD_ON'"!][!VAR "sw_TxMsg_PnMask" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_RxMsg_CBV" = "'STD_OFF'"!][!IF "$sw_RxMessageData = 'STD_ON' and $u_overall_cbv = 'STD_ON'"!][!VAR "sw_RxMsg_CBV" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_RxMsg_NID" = "'STD_OFF'"!][!IF "$sw_RxMessageData = 'STD_ON' and $u_overall_nid = 'STD_ON'"!][!VAR "sw_RxMsg_NID" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_RxMsg_UD" = "$sw_RxMessageData"!][!//
  [!VAR "sw_RxMsg_CarWupByte" = "'STD_OFF'"!][!IF "$sw_RxMessageData = 'STD_ON' and $u_car_wup_rx_feat = 'STD_ON'"!][!VAR "sw_RxMsg_CarWupByte" = "'STD_ON'"!][!ENDIF!][!//
  [!// Check if any channel actually has TxUserDataPduId != invalid
  [!IF "$sw_TxUserDataPduId = 'STD_ON'"!][!//
    [!VAR "u_has_ud_tx_pdu" = "'false'"!][!//
    [!LOOP "as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmChannelConfig/*"!][!//
      [!IF "node:exists(UdpNmUserDataTxPdu/UdpNmTxUserDataPduRef)"!][!//
        [!CALL "UdpNm_ResolvePduRDestSym", "p_ref" = "string(UdpNmUserDataTxPdu/UdpNmTxUserDataPduRef)"!][!//
        [!IF "$udpnm_pdur_dest_sym != 'UDPNM_NO_TXUSERDATAPDUIDOFPBCHANNELCONFIG'"!][!VAR "u_has_ud_tx_pdu" = "'true'"!][!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!IF "$u_has_ud_tx_pdu = 'false'"!][!VAR "sw_TxUserDataPduId" = "'STD_OFF'"!][!ENDIF!][!//
  [!ENDIF!][!//
  [!// PN tables
  [!VAR "u_pb_pnc_ext_cnt" = "num:i(0)"!][!//
  [!VAR "sw_PbPncClusterConfigExt" = "'STD_OFF'"!][!//
  [!IF "$u_pn_era_en = 'STD_ON' and $u_pn_info_exists = 'true' and $u_pn_info_len > 0"!][!//
    [!VAR "sw_PbPncClusterConfigExt" = "'STD_ON'"!][!//
    [!VAR "u_pb_pnc_ext_cnt" = "num:i($u_ch_cnt * $u_pn_info_len)"!][!//
  [!ENDIF!][!//
  [!VAR "u_pn_info_cnt" = "num:i(0)"!][!//
  [!VAR "sw_PnInfoByteConfig" = "'STD_OFF'"!][!//
  [!IF "$u_pn_feature = 'STD_ON' and $u_pn_info_exists = 'true' and $u_pn_info_len > 0"!][!//
    [!VAR "sw_PnInfoByteConfig" = "'STD_ON'"!][!//
    [!VAR "u_pn_info_cnt" = "$u_pn_info_len"!][!//
  [!ENDIF!][!//
  [!VAR "sw_PnClusterReq" = "$u_pn_eira_en"!][!//
  [!VAR "sw_PnClusterReqNew" = "$u_pn_eira_en"!][!//
  [!VAR "sw_PnClusterResetTimer" = "$u_pn_eira_en"!][!//
  [!VAR "sw_PnClusterReqExt" = "$u_pn_era_en"!][!//
  [!VAR "sw_PnClusterReqExtNew" = "$u_pn_era_en"!][!//
  [!VAR "sw_PnClusterResetTimerExt" = "$u_pn_era_en"!][!//
  [!VAR "sw_PnEiraCalcEnabled" = "$u_pn_eira_en"!][!//
  [!VAR "sw_PnEiraRxPduId" = "$u_pn_eira_en"!][!//
  [!VAR "u_pn_eira_rx_sym" = "'UDPNM_NO_PNEIRARXPDUID'"!][!//
  [!IF "$sw_PnEiraRxPduId = 'STD_ON' and node:exists(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnEiraRxNSduRef)"!][!//
    [!CALL "UdpNm_ResolvePduRSrcSym", "p_ref" = "string(as:modconf('UdpNm')/UdpNmGlobalConfig/UdpNmPnEiraRxNSduRef)", "p_invalid" = "'UDPNM_NO_PNEIRARXPDUID'"!][!//
    [!VAR "u_pn_eira_rx_sym" = "$udpnm_pdur_src_sym"!][!//
  [!ENDIF!][!//
  [!VAR "sw_PnEnabledInVariant" = "'STD_OFF'"!][!IF "$u_pn_eira_en = 'STD_ON' and $u_any_pn_en = 'true'"!][!VAR "sw_PnEnabledInVariant" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_PnInfoOffset" = "$u_pn_feature"!][!//
  [!VAR "sw_PnInfoLength" = "$u_pn_feature"!][!//
  [!VAR "sw_PnSyncShutdownErrReact" = "'STD_OFF'"!][!IF "$u_pnsr_err_react_cfg = 'STD_ON' and $u_sync_tx_feat = 'STD_ON' and $u_any_sync_pnc = 'true'"!][!VAR "sw_PnSyncShutdownErrReact" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_PnsrMsgTxOngoing" = "'STD_OFF'"!][!IF "$u_any_sync_pnc = 'true'"!][!VAR "sw_PnsrMsgTxOngoing" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_SyncPncShutdownReq" = "'STD_OFF'"!][!IF "$u_any_sync_pnc = 'true'"!][!VAR "sw_SyncPncShutdownReq" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_RemoteSleepIndState" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_rem_sleep_ind = 'STD_ON'"!][!VAR "sw_RemoteSleepIndState" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_RemoteSleepTimer" = "$sw_RemoteSleepIndState"!][!//
  [!VAR "sw_RepeatMsgBitIndFlag" = "'STD_OFF'"!][!IF "$u_node_det_feat = 'STD_ON'"!][!VAR "sw_RepeatMsgBitIndFlag" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_RepeatMsgReqFlag" = "$sw_RepeatMsgBitIndFlag"!][!//
  [!VAR "sw_RepeatMsgTimer" = "'STD_ON'"!][!//
  [!VAR "sw_RetryFirstMsgReqFlag" = "'STD_OFF'"!][!IF "$u_passive = 'STD_OFF' and $u_retry_first_feat = 'STD_ON'"!][!VAR "sw_RetryFirstMsgReqFlag" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "sw_SysToNmChInd" = "'STD_ON'"!][!//
  [!VAR "sw_TimeoutTimer" = "'STD_ON'"!][!//
  [!VAR "sw_TxControlState" = "'STD_ON'"!][!//
  [!VAR "sw_TxControlStateRequest" = "'STD_ON'"!][!//
  [!VAR "sw_WaitBusSleepTimer" = "'STD_ON'"!][!//
  [!// Dynamic typedefs
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_to"!][!VAR "t_TimeoutTime" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_wbs"!][!VAR "t_WaitBusSleepTime" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_rmt"!][!VAR "t_RepeatMessageTime" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_rsi"!][!VAR "t_RemoteSleepIndTime" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_msg_cyc"!][!VAR "t_MsgCycleTime" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_msg_to"!][!VAR "t_MsgTimeoutTime" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_msg_off"!][!VAR "t_MsgCycleOffset" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_imm_cyc"!][!VAR "t_ImmNmCycleTime" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_pn_reset"!][!VAR "t_PnResetTime" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_pnsr_retrans"!][!VAR "t_PnSyncRetrans" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_max_pnsr_to"!][!VAR "t_PnSyncMsgTo" = "$udpnm_wtype"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_tot_tx_bytes"!][!VAR "t_TxBufIdx" = "$udpnm_wtype"!][!VAR "no_TxBufIdx" = "$udpnm_wno"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_tot_rx_bytes"!][!VAR "t_RxBufIdx" = "$udpnm_wtype"!][!VAR "no_RxBufIdx" = "$udpnm_wno"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_pb_pnc_ext_cnt"!][!VAR "t_PbPncExtIdx" = "$udpnm_wtype"!][!VAR "no_PbPncExtIdx" = "$udpnm_wno"!][!//
  [!VAR "u_pn_rst_tot" = "num:i($u_pn_info_cnt * 8)"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_pn_rst_tot"!][!VAR "t_PnRstIdx" = "$udpnm_wtype"!][!VAR "no_PnRstIdx" = "$udpnm_wno"!][!//
  [!VAR "u_pn_rst_ext_tot" = "num:i($u_pb_pnc_ext_cnt * 8)"!][!//
  [!CALL "UdpNm_WidthForMax", "p_max" = "$u_pn_rst_ext_tot"!][!VAR "t_PnRstExtIdx" = "$udpnm_wtype"!][!VAR "no_PnRstExtIdx" = "$udpnm_wno"!][!//
  [!// EcuC / vSet General Defines
  [!VAR "u_dummy_stmt" = "'STD_ON'"!][!VAR "u_dummy_kind" = "'SelfAssignment'"!][!//
  [!IF "node:exists(as:modconf('vSet')/vSetGeneral/vSetDummyStatementKind)"!][!//
    [!VAR "u_dummy_kind" = "string(as:modconf('vSet')/vSetGeneral/vSetDummyStatementKind)"!][!//
  [!ELSEIF "node:exists(as:modconf('EcuC')/EcucGeneral/DummyStatementKind)"!][!//
    [!VAR "u_dummy_kind" = "string(as:modconf('EcuC')/EcucGeneral/DummyStatementKind)"!][!//
  [!ENDIF!][!//
  [!VAR "u_atomic_bf" = "'STD_OFF'"!][!IF "node:exists(as:modconf('EcuC')/EcucGeneral/AtomicBitAccessInBitfield) and as:modconf('EcuC')/EcucGeneral/AtomicBitAccessInBitfield = 'true'"!][!VAR "u_atomic_bf" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "u_atomic_var" = "'32u'"!][!//
  [!IF "node:exists(as:modconf('EcuC')/EcucGeneral/AtomicVariableAccess)"!][!//
    [!VAR "av_s" = "string(as:modconf('EcuC')/EcucGeneral/AtomicVariableAccess)"!][!//
    [!IF "contains($av_s, '8')"!][!VAR "u_atomic_var" = "'8u'"!][!ELSEIF "contains($av_s, '16')"!][!VAR "u_atomic_var" = "'16u'"!][!ELSEIF "contains($av_s, '64')"!][!VAR "u_atomic_var" = "'64u'"!][!ELSE!][!VAR "u_atomic_var" = "'32u'"!][!ENDIF!][!//
  [!ENDIF!][!//
  [!VAR "u_bitorder_macro" = "'UDPNM_CPUTYPE_BITORDER_LSB2MSB'"!][!//
  [!IF "node:exists(as:modconf('vSet')/vSetPlatform/vSetBitOrder) and string(as:modconf('vSet')/vSetPlatform/vSetBitOrder) = 'MSB_to_LSB'"!][!//
    [!VAR "u_bitorder_macro" = "'UDPNM_CPUTYPE_BITORDER_MSB2LSB'"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "UdpNm_ComputeByteSlice", "p_ch_len", "p_cbv_pos", "p_nid_pos", "p_carwup_byte", "p_pn_off", "p_pn_len", "p_is_tx"!][!//
  [!VAR "bs_cbv_rel" = "num:i(-1)"!][!//
  [!VAR "bs_nid_rel" = "num:i(-1)"!][!//
  [!VAR "bs_ud_start" = "num:i(-1)"!][!//
  [!VAR "bs_ud_end" = "num:i(-1)"!][!//
  [!VAR "bs_ud_len" = "num:i(0)"!][!//
  [!VAR "bs_cw_rel" = "num:i(-1)"!][!//
  [!VAR "bs_pm_start" = "num:i(-1)"!][!//
  [!VAR "bs_pm_end" = "num:i(-1)"!][!//
  [!FOR "bi" = "0" TO "num:i($p_ch_len - 1)"!][!//
    [!VAR "is_ud" = "'false'"!][!//
    [!IF "$bi = 0"!][!//
      [!IF "$p_cbv_pos = 'UDPNM_PDU_BYTE_0'"!][!VAR "bs_cbv_rel" = "num:i(0)"!][!//
      [!ELSEIF "$p_nid_pos = 'UDPNM_PDU_BYTE_0'"!][!VAR "bs_nid_rel" = "num:i(0)"!][!//
      [!ELSEIF "$p_cbv_pos = 'UDPNM_PDU_OFF' and $p_nid_pos = 'UDPNM_PDU_OFF'"!][!VAR "is_ud" = "'true'"!][!ENDIF!][!//
    [!ELSEIF "$bi = 1"!][!//
      [!IF "$p_cbv_pos = 'UDPNM_PDU_BYTE_1'"!][!VAR "bs_cbv_rel" = "num:i(1)"!][!//
      [!ELSEIF "$p_nid_pos = 'UDPNM_PDU_BYTE_1'"!][!VAR "bs_nid_rel" = "num:i(1)"!][!//
      [!ELSE!][!VAR "is_ud" = "'true'"!][!ENDIF!][!//
      [!IF "$p_is_tx = 'true' and $p_pn_len > 0 and $bi >= $p_pn_off and $bi < ($p_pn_off + $p_pn_len)"!][!//
        [!IF "$bs_pm_start < 0"!][!VAR "bs_pm_start" = "num:i($bi)"!][!ENDIF!][!//
        [!VAR "bs_pm_end" = "num:i($bi + 1)"!][!//
      [!ENDIF!][!//
    [!ELSE!][!//
      [!VAR "is_ud" = "'true'"!][!//
      [!IF "$p_is_tx = 'true' and $p_pn_len > 0 and $bi >= $p_pn_off and $bi < ($p_pn_off + $p_pn_len)"!][!//
        [!IF "$bs_pm_start < 0"!][!VAR "bs_pm_start" = "num:i($bi)"!][!ENDIF!][!//
        [!VAR "bs_pm_end" = "num:i($bi + 1)"!][!//
      [!ENDIF!][!//
      [!IF "$p_is_tx = 'false' and $p_carwup_byte >= 0 and $bi = $p_carwup_byte"!][!//
        [!VAR "bs_cw_rel" = "num:i($bi)"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
    [!IF "$is_ud = 'true'"!][!//
      [!IF "$bs_ud_start < 0"!][!VAR "bs_ud_start" = "num:i($bi)"!][!ENDIF!][!//
      [!VAR "bs_ud_end" = "num:i($bi + 1)"!][!//
      [!VAR "bs_ud_len" = "num:i($bs_ud_len + 1)"!][!//
    [!ENDIF!][!//
  [!ENDFOR!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
