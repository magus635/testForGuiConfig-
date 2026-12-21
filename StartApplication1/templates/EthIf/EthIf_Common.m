[!NOCODE!][!/* Shared helper macros for EthIf (If_AsrIfEth 18.07.03) pure-EB templates */!][!//
[!MACRO "EthIf_LastSegment", "p_path"!][!//
  [!VAR "ethif_last_seg" = "''"!][!//
  [!LOOP "text:split($p_path, '/')"!][!//
    [!VAR "ethif_last_seg" = "."!][!//
  [!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "EthIf_SecondSegment", "p_path"!][!//
  [!VAR "ethif_seg_idx" = "0"!][!//
  [!VAR "ethif_second_seg" = "''"!][!//
  [!LOOP "text:split($p_path, '/')"!][!//
    [!VAR "ethif_seg_idx" = "num:i($ethif_seg_idx + 1)"!][!//
    [!IF "$ethif_seg_idx = 2"!][!//
      [!VAR "ethif_second_seg" = "."!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "EthIf_NormalizeHex4", "p_val"!][!//
  [!VAR "ethif_hex_raw" = "substring-after(num:inttohex(num:i($p_val)), '0x')"!][!//
  [!IF "string-length($ethif_hex_raw) = 0"!][!//
    [!VAR "ethif_hex_raw" = "string(num:inttohex(num:i($p_val)))"!][!//
  [!ENDIF!][!//
  [!VAR "ethif_hex_raw" = "translate($ethif_hex_raw, 'abcdef', 'ABCDEF')"!][!//
  [!IF "string-length($ethif_hex_raw) = 1"!][!//
    [!VAR "ethif_hex4" = "concat('0x000', $ethif_hex_raw, 'u')"!][!//
  [!ELSEIF "string-length($ethif_hex_raw) = 2"!][!//
    [!VAR "ethif_hex4" = "concat('0x00', $ethif_hex_raw, 'u')"!][!//
  [!ELSEIF "string-length($ethif_hex_raw) = 3"!][!//
    [!VAR "ethif_hex4" = "concat('0x0', $ethif_hex_raw, 'u')"!][!//
  [!ELSE!][!//
    [!VAR "ethif_hex4" = "concat('0x', $ethif_hex_raw, 'u')"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "EthIf_BoolMacro", "p_flag"!][!//
  [!IF "$p_flag = 'true' or $p_flag = '1' or $p_flag = 'STD_ON'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "EthIf_ResolveDrvPrefixFromDef", "p_mod_name", "p_def_ref"!][!//
  [!VAR "ethif_drv_prefix" = "$p_mod_name"!][!//
  [!IF "$p_mod_name = 'Eth_Wrapper' or contains($p_def_ref, 'Eth_30_Wrapper')"!][!//
    [!VAR "ethif_drv_prefix" = "'Eth_30_Wrapper'"!][!//
  [!ELSEIF "contains($p_def_ref, 'EthTrcv_Tja1100')"!][!//
    [!VAR "ethif_drv_prefix" = "'EthTrcv_30_Tja1100'"!][!//
  [!ELSEIF "contains($p_def_ref, 'EthTrcv_')"!][!//
    [!VAR "ethif_tmp_after" = "substring-after($p_def_ref, 'EthTrcv_')"!][!//
    [!IF "contains($ethif_tmp_after, '/')"!][!//
      [!VAR "ethif_tmp_after" = "substring-before($ethif_tmp_after, '/')"!][!//
    [!ENDIF!][!//
    [!IF "starts-with($ethif_tmp_after, '30_')"!][!//
      [!VAR "ethif_drv_prefix" = "concat('EthTrcv_', $ethif_tmp_after)"!][!//
    [!ELSE!][!//
      [!VAR "ethif_drv_prefix" = "concat('EthTrcv_30_', $ethif_tmp_after)"!][!//
    [!ENDIF!][!//
  [!ELSEIF "contains($p_def_ref, 'Eth_30_')"!][!//
    [!VAR "ethif_tmp_after" = "substring-after($p_def_ref, 'Eth_30_')"!][!//
    [!IF "contains($ethif_tmp_after, '/')"!][!//
      [!VAR "ethif_tmp_after" = "substring-before($ethif_tmp_after, '/')"!][!//
    [!ENDIF!][!//
    [!VAR "ethif_drv_prefix" = "concat('Eth_30_', $ethif_tmp_after)"!][!//
  [!ELSEIF "$p_mod_name = 'Eth'"!][!//
    [!VAR "ethif_drv_prefix" = "'Eth'"!][!//
  [!ELSEIF "$p_mod_name = 'EthTrcv'"!][!//
    [!VAR "ethif_drv_prefix" = "'EthTrcv'"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "EthIf_ResolveEthCtrlTarget", "p_phys_ctrl_node"!][!//
  [!VAR "ethif_target_ref" = "''"!][!//
  [!IF "node:exists($p_phys_ctrl_node/EthIfEthWrapperCtrlRef) and string($p_phys_ctrl_node/EthIfEthWrapperCtrlRef) != ''"!][!//
    [!VAR "ethif_cand_ref" = "string($p_phys_ctrl_node/EthIfEthWrapperCtrlRef)"!][!//
    [!IF "node:refvalid($p_phys_ctrl_node/EthIfEthWrapperCtrlRef)"!][!//
      [!VAR "ethif_target_ref" = "$ethif_cand_ref"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!IF "$ethif_target_ref = '' and node:exists($p_phys_ctrl_node/EthIfEthCtrlRef) and string($p_phys_ctrl_node/EthIfEthCtrlRef) != ''"!][!//
    [!VAR "ethif_target_ref" = "string($p_phys_ctrl_node/EthIfEthCtrlRef)"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "EthIf_LookupEthCtrlMeta", "p_ref"!][!//
  [!CALL "EthIf_SecondSegment", "p_path" = "$p_ref"!][!//
  [!VAR "ethif_eth_mod" = "$ethif_second_seg"!][!//
  [!CALL "EthIf_LastSegment", "p_path" = "$p_ref"!][!//
  [!VAR "ethif_eth_ctrl_name" = "$ethif_last_seg"!][!//
  [!VAR "ethif_eth_def" = "''"!][!//
  [!VAR "ethif_eth_tx_buf_total" = "0"!][!//
  [!VAR "ethif_eth_snv" = "concat('EthConf_EthCtrlConfig_', $ethif_eth_ctrl_name)"!][!//
  [!VAR "ethif_eth_drv_prefix" = "'Eth'"!][!//
  [!VAR "ethif_eth_mib_api" = "'false'"!][!//
  [!VAR "ethif_eth_spi_api" = "'false'"!][!//
  [!VAR "ethif_eth_ts_api" = "'false'"!][!//
  [!VAR "ethif_eth_hdr_api" = "'false'"!][!//
  [!VAR "ethif_eth_zc_api" = "'false'"!][!//
  [!VAR "ethif_eth_upd_filter_api" = "'true'"!][!//
  [!IF "$ethif_eth_mod = 'Eth_Wrapper'"!][!//
    [!VAR "ethif_eth_drv_prefix" = "'Eth_30_Wrapper'"!][!//
  [!ENDIF!][!//
  [!IF "node:exists(as:modconf('Eth_Wrapper')) and $ethif_eth_mod = 'Eth_Wrapper'"!][!//
    [!VAR "ethif_eth_def" = "'/MICROSAR/Eth_30_Wrapper/Eth'"!][!//
    [!VAR "ethif_eth_drv_prefix" = "'Eth_30_Wrapper'"!][!//
    [!IF "node:exists(as:modconf('Eth_Wrapper')/EthGeneral/EthEnableMibCounter) and as:modconf('Eth_Wrapper')/EthGeneral/EthEnableMibCounter = 'true'"!][!VAR "ethif_eth_mib_api" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth_Wrapper')/EthGeneral/EthEnableHeaderAccessApi) and as:modconf('Eth_Wrapper')/EthGeneral/EthEnableHeaderAccessApi = 'true'"!][!VAR "ethif_eth_hdr_api" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth_Wrapper')/EthGeneral/EthEnableZeroCopyExtensions) and as:modconf('Eth_Wrapper')/EthGeneral/EthEnableZeroCopyExtensions = 'true'"!][!VAR "ethif_eth_zc_api" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth_Wrapper')/EthGeneral/EthUpdatePhysAddrFilter) and as:modconf('Eth_Wrapper')/EthGeneral/EthUpdatePhysAddrFilter = 'false'"!][!VAR "ethif_eth_upd_filter_api" = "'false'"!][!ENDIF!][!//
    [!LOOP "as:modconf('Eth_Wrapper')/EthConfigSet/EthCtrlConfig/*"!][!//
      [!IF "node:name(.) = $ethif_eth_ctrl_name"!][!//
        [!IF "node:exists(EthTxBufTotal)"!][!//
          [!VAR "ethif_eth_tx_buf_total" = "num:i(EthTxBufTotal)"!][!//
        [!ENDIF!][!//
        [!IF "node:exists(EthCtrlEnablePtp) and EthCtrlEnablePtp = 'true'"!][!//
          [!VAR "ethif_eth_ts_api" = "'true'"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ELSEIF "node:exists(as:modconf('Eth')) and ($ethif_eth_mod = 'Eth' or $ethif_eth_mod = '')"!][!//
    [!VAR "ethif_eth_drv_prefix" = "'Eth'"!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthEnableMibCounter) and as:modconf('Eth')/EthGeneral/EthEnableMibCounter = 'true'"!][!VAR "ethif_eth_mib_api" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthEnableHeaderAccessApi) and as:modconf('Eth')/EthGeneral/EthEnableHeaderAccessApi = 'true'"!][!VAR "ethif_eth_hdr_api" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthEnableZeroCopyExtensions) and as:modconf('Eth')/EthGeneral/EthEnableZeroCopyExtensions = 'true'"!][!VAR "ethif_eth_zc_api" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthUpdatePhysAddrFilter) and as:modconf('Eth')/EthGeneral/EthUpdatePhysAddrFilter = 'false'"!][!VAR "ethif_eth_upd_filter_api" = "'false'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthGetTxStatsApi) and as:modconf('Eth')/EthGeneral/EthGetTxStatsApi = 'true'"!][!VAR "ethif_eth_mib_api" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthGetRxStatsApi) and as:modconf('Eth')/EthGeneral/EthGetRxStatsApi = 'true'"!][!VAR "ethif_eth_mib_api" = "'true'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('Eth')/EthGeneral/EthEnableSpiStatusApi) and as:modconf('Eth')/EthGeneral/EthEnableSpiStatusApi = 'true'"!][!VAR "ethif_eth_spi_api" = "'true'"!][!ENDIF!][!//
    [!LOOP "as:modconf('Eth')/EthConfigSet/EthCtrlConfig/*"!][!//
      [!IF "node:name(.) = $ethif_eth_ctrl_name"!][!//
        [!IF "node:exists(EthTxBufTotal)"!][!//
          [!VAR "ethif_eth_tx_buf_total" = "num:i(EthTxBufTotal)"!][!//
        [!ELSEIF "node:exists(EthCtrlTxBufTotal)"!][!//
          [!VAR "ethif_eth_tx_buf_total" = "num:i(EthCtrlTxBufTotal)"!][!//
        [!ENDIF!][!//
        [!IF "node:exists(EthCtrlEnablePtp) and EthCtrlEnablePtp = 'true'"!][!//
          [!VAR "ethif_eth_ts_api" = "'true'"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!IF "$ethif_eth_tx_buf_total = 0"!][!//
    [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfMaxTxBufsTotal)"!][!//
      [!VAR "ethif_eth_tx_buf_total" = "num:i(as:modconf('EthIf')/EthIfGeneral/EthIfMaxTxBufsTotal)"!][!//
    [!ELSE!][!//
      [!VAR "ethif_eth_tx_buf_total" = "2"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "EthIf_LookupTrcvMeta", "p_ref"!][!//
  [!CALL "EthIf_SecondSegment", "p_path" = "$p_ref"!][!//
  [!VAR "ethif_trcv_mod" = "$ethif_second_seg"!][!//
  [!CALL "EthIf_LastSegment", "p_path" = "$p_ref"!][!//
  [!VAR "ethif_trcv_name" = "$ethif_last_seg"!][!//
  [!VAR "ethif_trcv_snv" = "concat('EthTrcvConf_EthTrcvConfig_', $ethif_trcv_name)"!][!//
  [!VAR "ethif_trcv_drv_prefix" = "'EthTrcv'"!][!//
  [!VAR "ethif_trcv_baud_api" = "'true'"!][!//
  [!VAR "ethif_trcv_duplex_api" = "'true'"!][!//
  [!VAR "ethif_trcv_link_api" = "'true'"!][!//
  [!VAR "ethif_trcv_get_mode_api" = "'true'"!][!//
  [!VAR "ethif_trcv_set_mode_api" = "'true'"!][!//
  [!VAR "ethif_trcv_autoneg_api" = "'false'"!][!//
  [!VAR "ethif_trcv_wakeup_support" = "'false'"!][!//
  [!VAR "ethif_trcv_sigq_api" = "'true'"!][!//
  [!VAR "ethif_trcv_cablediag_api" = "'true'"!][!//
  [!VAR "ethif_trcv_runcablediag_api" = "'false'"!][!//
  [!VAR "ethif_trcv_loopback_api" = "'true'"!][!//
  [!VAR "ethif_trcv_testmode_api" = "'true'"!][!//
  [!VAR "ethif_trcv_txmode_api" = "'true'"!][!//
  [!IF "node:exists(as:modconf('EthTrcv'))"!][!//
    [!IF "contains(node:path(as:modconf('EthTrcv')), 'Tja1100') or node:exists(as:modconf('EthTrcv')/EthTrcvConfigSet/EthTrcvConfig/*[1]/EthTrcvDerivative)"!][!//
      [!VAR "ethif_trcv_drv_prefix" = "'EthTrcv_30_Tja1100'"!][!//
    [!ELSE!][!//
      [!VAR "ethif_trcv_drv_prefix" = "'EthTrcv'"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvGetBaudRateApi)"!][!VAR "ethif_trcv_baud_api" = "string(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvGetBaudRateApi)"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvGetDuplexModeApi)"!][!VAR "ethif_trcv_duplex_api" = "string(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvGetDuplexModeApi)"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvGetLinkStateApi)"!][!VAR "ethif_trcv_link_api" = "string(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvGetLinkStateApi)"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvGetTransceiverModeApi)"!][!VAR "ethif_trcv_get_mode_api" = "string(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvGetTransceiverModeApi)"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvSetTransceiverModeApi)"!][!VAR "ethif_trcv_set_mode_api" = "string(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvSetTransceiverModeApi)"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvStartAutoNegotiationApi)"!][!VAR "ethif_trcv_autoneg_api" = "string(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvStartAutoNegotiationApi)"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvWakeUpSupport) and as:modconf('EthTrcv')/EthTrcvGeneral/EthTrcvWakeUpSupport != 'ETHTRCV_WAKEUP_NOT_SUPPORTED'"!][!VAR "ethif_trcv_wakeup_support" = "'true'"!][!ENDIF!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "EthIf_CollectModel"!][!//
  [!// General switches
  [!VAR "ethif_dev_error_report" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfDevErrorDetect) and as:modconf('EthIf')/EthIfGeneral/EthIfDevErrorDetect = 'false'"!][!VAR "ethif_dev_error_report" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "ethif_safe_bsw" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfSafeBswChecks) and as:modconf('EthIf')/EthIfGeneral/EthIfSafeBswChecks = 'true'"!][!VAR "ethif_safe_bsw" = "'STD_ON'"!][!ENDIF!][!//
  [!IF "$ethif_dev_error_report = 'STD_ON' or $ethif_safe_bsw = 'STD_ON'"!][!VAR "ethif_dev_error_detect" = "'STD_ON'"!][!ELSE!][!VAR "ethif_dev_error_detect" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "ethif_rx_irq" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfEnableRxInterrupt) and as:modconf('EthIf')/EthIfGeneral/EthIfEnableRxInterrupt = 'false'"!][!VAR "ethif_rx_irq" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "ethif_tx_irq" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfEnableTxInterrupt) and as:modconf('EthIf')/EthIfGeneral/EthIfEnableTxInterrupt = 'false'"!][!VAR "ethif_tx_irq" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "ethif_version_info" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfVersionInfoApi) and as:modconf('EthIf')/EthIfGeneral/EthIfVersionInfoApi = 'true'"!][!VAR "ethif_version_info" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_upd_phys_filter" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfUpdatePhysAddrFilter) and as:modconf('EthIf')/EthIfGeneral/EthIfUpdatePhysAddrFilter = 'true'"!][!VAR "ethif_upd_phys_filter" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_main_fn_state" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfEnableMainFunctionState) and as:modconf('EthIf')/EthIfGeneral/EthIfEnableMainFunctionState = 'true'"!][!VAR "ethif_main_fn_state" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_sigq_api" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfEnableSignalQualityApi) and as:modconf('EthIf')/EthIfGeneral/EthIfEnableSignalQualityApi = 'true'"!][!VAR "ethif_sigq_api" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_zc_ext" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfEnableZeroCopyExtensions) and as:modconf('EthIf')/EthIfGeneral/EthIfEnableZeroCopyExtensions = 'true'"!][!VAR "ethif_zc_ext" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_hdr_access" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfEnableHeaderAccessApi) and as:modconf('EthIf')/EthIfGeneral/EthIfEnableHeaderAccessApi = 'true'"!][!VAR "ethif_hdr_access" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_global_time" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfGlobalTimeSupport) and as:modconf('EthIf')/EthIfGeneral/EthIfGlobalTimeSupport = 'true'"!][!VAR "ethif_global_time" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_wakeup" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfWakeupSupport) and as:modconf('EthIf')/EthIfGeneral/EthIfWakeupSupport = 'true'"!][!VAR "ethif_wakeup" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_dts" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfDynamicTrafficShapingSupport) and as:modconf('EthIf')/EthIfGeneral/EthIfDynamicTrafficShapingSupport = 'true'"!][!VAR "ethif_dts" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_swt_pg_mode" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfSwitchPortGroupModeRequestSupport) and as:modconf('EthIf')/EthIfGeneral/EthIfSwitchPortGroupModeRequestSupport = 'true'"!][!VAR "ethif_swt_pg_mode" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_fw" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfFirewallSupport) and as:modconf('EthIf')/EthIfGeneral/EthIfFirewallSupport = 'true'"!][!VAR "ethif_fw" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_meas" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfGetAndResetMeasurementDataApi) and as:modconf('EthIf')/EthIfGeneral/EthIfGetAndResetMeasurementDataApi = 'true'"!][!VAR "ethif_meas" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_sev" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfEnableSecurityEventReporting) and as:modconf('EthIf')/EthIfGeneral/EthIfEnableSecurityEventReporting = 'true'"!][!VAR "ethif_sev" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_mc" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfMultiCoreSupport) and as:modconf('EthIf')/EthIfGeneral/EthIfMultiCoreSupport = 'true'"!][!VAR "ethif_mc" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_macsec" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfEnableMacSecApi) and as:modconf('EthIf')/EthIfGeneral/EthIfEnableMacSecApi = 'true'"!][!VAR "ethif_macsec" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_phc" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfPhcSupport) and as:modconf('EthIf')/EthIfGeneral/EthIfPhcSupport = 'true'"!][!VAR "ethif_phc" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethif_ar_ver" = "'AR_4_3_0'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfAutosarCallbackSignatureVersion)"!][!//
    [!VAR "ethif_ar_ver" = "string(as:modconf('EthIf')/EthIfGeneral/EthIfAutosarCallbackSignatureVersion)"!][!//
  [!ENDIF!][!//
  [!// Collect unique physical Eth controllers & drivers
  [!VAR "ethif_phys_cnt" = "0"!][!//
  [!VAR "ethif_eth_ctrl_keys" = "'|'"!][!//
  [!VAR "ethif_eth_ctrl_cnt" = "0"!][!//
  [!VAR "ethif_eth_drv_keys" = "'|'"!][!//
  [!VAR "ethif_eth_drv_cnt" = "0"!][!//
  [!VAR "ethif_tx_ctx_total" = "0"!][!//
  [!VAR "ethif_max_tx_buf" = "0"!][!//
  [!VAR "ethif_eth_ctrl_struct_fields" = "''"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfPhysController/*"!][!//
    [!VAR "ethif_phys_cnt" = "num:i($ethif_phys_cnt + 1)"!][!//
    [!CALL "EthIf_ResolveEthCtrlTarget", "p_phys_ctrl_node" = "."!][!//
    [!IF "$ethif_target_ref != '' and not(contains($ethif_eth_ctrl_keys, concat('|', $ethif_target_ref, '|')))"!][!//
      [!VAR "ethif_eth_ctrl_keys" = "concat($ethif_eth_ctrl_keys, $ethif_target_ref, '|')"!][!//
      [!VAR "ethif_eth_ctrl_cnt" = "num:i($ethif_eth_ctrl_cnt + 1)"!][!//
      [!CALL "EthIf_LookupEthCtrlMeta", "p_ref" = "$ethif_target_ref"!][!//
      [!VAR "ethif_tx_ctx_total" = "num:i($ethif_tx_ctx_total + $ethif_eth_tx_buf_total)"!][!//
      [!IF "$ethif_eth_tx_buf_total > $ethif_max_tx_buf"!][!//
        [!VAR "ethif_max_tx_buf" = "$ethif_eth_tx_buf_total"!][!//
      [!ENDIF!][!//
      [!VAR "ethif_eth_ctrl_struct_fields" = "concat($ethif_eth_ctrl_struct_fields, $ethif_eth_ctrl_name, ':', $ethif_eth_tx_buf_total, ';')"!][!//
      [!IF "not(contains($ethif_eth_drv_keys, concat('|', $ethif_eth_drv_prefix, '|')))"!][!//
        [!VAR "ethif_eth_drv_keys" = "concat($ethif_eth_drv_keys, $ethif_eth_drv_prefix, '|')"!][!//
        [!VAR "ethif_eth_drv_cnt" = "num:i($ethif_eth_drv_cnt + 1)"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!// Collect EthIfControllers and unique EthTrcvs
  [!VAR "ethif_ctrl_cnt" = "0"!][!//
  [!VAR "ethif_trcv_keys" = "'|'"!][!//
  [!VAR "ethif_trcv_cnt" = "0"!][!//
  [!VAR "ethif_trcv_drv_keys" = "'|'"!][!//
  [!VAR "ethif_trcv_drv_cnt" = "0"!][!//
  [!VAR "ethif_ctrl_of_trcv_cnt" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfController/*"!][!//
    [!VAR "ethif_ctrl_cnt" = "num:i($ethif_ctrl_cnt + 1)"!][!//
    [!IF "node:exists(EthIfTransceiverRef) and string(EthIfTransceiverRef) != ''"!][!//
      [!VAR "ethif_t_ref" = "string(EthIfTransceiverRef)"!][!//
      [!VAR "ethif_ctrl_of_trcv_cnt" = "num:i($ethif_ctrl_of_trcv_cnt + 1)"!][!//
      [!IF "not(contains($ethif_trcv_keys, concat('|', $ethif_t_ref, '|')))"!][!//
        [!VAR "ethif_trcv_keys" = "concat($ethif_trcv_keys, $ethif_t_ref, '|')"!][!//
        [!VAR "ethif_trcv_cnt" = "num:i($ethif_trcv_cnt + 1)"!][!//
        [!CALL "EthIf_LookupTrcvMeta", "p_ref" = "$ethif_t_ref"!][!//
        [!IF "not(contains($ethif_trcv_drv_keys, concat('|', $ethif_trcv_drv_prefix, '|')))"!][!//
          [!VAR "ethif_trcv_drv_keys" = "concat($ethif_trcv_drv_keys, $ethif_trcv_drv_prefix, '|')"!][!//
          [!VAR "ethif_trcv_drv_cnt" = "num:i($ethif_trcv_drv_cnt + 1)"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!// Collect FrameOwnerConfigs (users), RxIndications, TxConfirmations, LinkStateChgIndications
  [!VAR "ethif_user_cnt" = "0"!][!//
  [!VAR "ethif_user_bsw_keys" = "'|'"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfFrameOwnerConfig/*"!][!//
    [!VAR "ethif_user_cnt" = "num:i($ethif_user_cnt + 1)"!][!//
    [!IF "node:exists(EthIfBswModuleRef) and string(EthIfBswModuleRef) != ''"!][!//
      [!CALL "EthIf_LastSegment", "p_path" = "string(EthIfBswModuleRef)"!][!//
      [!IF "$ethif_last_seg != '' and not(contains($ethif_user_bsw_keys, concat('|', $ethif_last_seg, '|')))"!][!//
        [!VAR "ethif_user_bsw_keys" = "concat($ethif_user_bsw_keys, $ethif_last_seg, '|')"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "ethif_rx_ind_cnt" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfRxIndicationConfig/*"!][!//
    [!VAR "ethif_rx_ind_cnt" = "num:i($ethif_rx_ind_cnt + 1)"!][!//
  [!ENDLOOP!][!//
  [!VAR "ethif_tx_conf_cnt" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfTxConfirmationConfig/*"!][!//
    [!VAR "ethif_tx_conf_cnt" = "num:i($ethif_tx_conf_cnt + 1)"!][!//
  [!ENDLOOP!][!//
  [!VAR "ethif_link_chg_cnt" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfTrcvLinkStateChgConfig/*"!][!//
    [!IF "node:exists(EthIfTrcvLinkStateChgFunction) and string(EthIfTrcvLinkStateChgFunction) != 'EthSM_TrcvLinkStateChg'"!][!//
      [!VAR "ethif_link_chg_cnt" = "num:i($ethif_link_chg_cnt + 1)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!// WakeupMap
  [!VAR "ethif_wakeup_cnt" = "0"!][!//
  [!IF "$ethif_wakeup = 'STD_ON'"!][!//
    [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfWakeupMap/*"!][!//
      [!VAR "ethif_wakeup_cnt" = "num:i($ethif_wakeup_cnt + 1)"!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!// RxFrameCnt (only in Rx polling mode)
  [!IF "$ethif_rx_irq = 'STD_OFF'"!][!//
    [!VAR "ethif_rx_frame_cnt_size" = "$ethif_eth_ctrl_cnt"!][!//
  [!ELSE!][!//
    [!VAR "ethif_rx_frame_cnt_size" = "0"!][!//
  [!ENDIF!][!//
  [!// Scalar PCConfig values
  [!VAR "ethif_set_ctrl_timeout" = "1000"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfSetControllerModeTimeout)"!][!//
    [!VAR "ethif_set_ctrl_timeout" = "num:i(as:modconf('EthIf')/EthIfGeneral/EthIfSetControllerModeTimeout)"!][!//
  [!ENDIF!][!//
  [!VAR "ethif_link_reload" = "5"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfTrcvLinkStateChgMainReload)"!][!//
    [!VAR "ethif_link_reload" = "num:i(as:modconf('EthIf')/EthIfGeneral/EthIfTrcvLinkStateChgMainReload)"!][!//
  [!ENDIF!][!//
  [!VAR "ethif_max_frame_rx" = "5"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfRxIndicationIterations)"!][!//
    [!VAR "ethif_max_frame_rx" = "num:i(as:modconf('EthIf')/EthIfGeneral/EthIfRxIndicationIterations)"!][!//
  [!ENDIF!][!//
  [!VAR "ethif_main_period" = "0.005"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfMainFunctionPeriod)"!][!//
    [!VAR "ethif_main_period" = "number(as:modconf('EthIf')/EthIfGeneral/EthIfMainFunctionPeriod)"!][!//
  [!ENDIF!][!//
  [!VAR "ethif_port_startup_time" = "0.5"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfPortStartupActiveTime)"!][!//
    [!VAR "ethif_port_startup_time" = "number(as:modconf('EthIf')/EthIfGeneral/EthIfPortStartupActiveTime)"!][!//
  [!ENDIF!][!//
  [!IF "$ethif_main_period > 0"!][!//
    [!VAR "ethif_port_startup_freq" = "num:i($ethif_port_startup_time div $ethif_main_period + 0.5)"!][!//
  [!ELSE!][!//
    [!VAR "ethif_port_startup_freq" = "0"!][!//
  [!ENDIF!][!//
  [!VAR "ethif_sigq_reload" = "0"!][!//
  [!IF "$ethif_sigq_api = 'STD_ON'"!][!//
    [!IF "node:exists(as:modconf('EthIf')/EthIfGeneral/EthIfSignalQualityChgMainReload)"!][!//
      [!VAR "ethif_sigq_reload" = "num:i(as:modconf('EthIf')/EthIfGeneral/EthIfSignalQualityChgMainReload)"!][!//
    [!ELSE!][!//
      [!VAR "ethif_sigq_reload" = "1"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!// Swt switches (not used in org2)
  [!VAR "ethif_swt_cnt" = "0"!][!//
  [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfSwitch/*"!][!//
    [!VAR "ethif_swt_cnt" = "num:i($ethif_swt_cnt + 1)"!][!//
  [!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
