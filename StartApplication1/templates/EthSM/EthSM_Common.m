[!NOCODE!][!/* Shared helper macros for EthSM (Ccl_AsrSmEth, Module ID 143, SW 7.0.0) pure-EB templates */!][!//
[!MACRO "EthSM_LastSegment", "p_path"!][!//
  [!VAR "ethsm_last_seg" = "''"!][!//
  [!LOOP "text:split($p_path, '/')"!][!//
    [!VAR "ethsm_last_seg" = "."!][!//
  [!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "EthSM_CollectModel"!][!//
  [!// General switches
  [!VAR "ethsm_dev_err_rpt" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('EthSM')/EthSMGeneral/EthSMDevErrorDetect) and as:modconf('EthSM')/EthSMGeneral/EthSMDevErrorDetect = 'false'"!][!//
    [!VAR "ethsm_dev_err_rpt" = "'STD_OFF'"!][!//
  [!ENDIF!][!//
  [!VAR "ethsm_safe_bsw" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthSM')/EthSMGeneral/EthSMSafeBswChecks) and as:modconf('EthSM')/EthSMGeneral/EthSMSafeBswChecks = 'true'"!][!//
    [!VAR "ethsm_safe_bsw" = "'STD_ON'"!][!//
  [!ENDIF!][!//
  [!IF "$ethsm_dev_err_rpt = 'STD_ON' or $ethsm_safe_bsw = 'STD_ON'"!][!//
    [!VAR "ethsm_dev_err_det" = "'STD_ON'"!][!//
  [!ELSE!][!//
    [!VAR "ethsm_dev_err_det" = "'STD_OFF'"!][!//
  [!ENDIF!][!//
  [!VAR "ethsm_ver_info" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthSM')/EthSMGeneral/EthSMVersionInfoApi) and as:modconf('EthSM')/EthSMGeneral/EthSMVersionInfoApi = 'true'"!][!//
    [!VAR "ethsm_ver_info" = "'STD_ON'"!][!//
  [!ENDIF!][!//
  [!VAR "ethsm_api_timeout" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthSM')/EthSMGeneral/EthSMEnableEthIfApiTimeout) and as:modconf('EthSM')/EthSMGeneral/EthSMEnableEthIfApiTimeout = 'true'"!][!//
    [!VAR "ethsm_api_timeout" = "'STD_ON'"!][!//
  [!ENDIF!][!//
  [!VAR "ethsm_period_sec" = "0.02"!][!//
  [!IF "node:exists(as:modconf('EthSM')/EthSMGeneral/EthSMMainFunctionPeriod)"!][!//
    [!VAR "ethsm_period_sec" = "number(as:modconf('EthSM')/EthSMGeneral/EthSMMainFunctionPeriod)"!][!//
  [!ENDIF!][!//
  [!VAR "ethsm_period_ms" = "num:i($ethsm_period_sec * 1000.0 + 0.5)"!][!//
  [!// Cross-module switches
  [!VAR "ethsm_tcpip_en" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp'))"!][!VAR "ethsm_tcpip_en" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "ethsm_vector_ethif" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('EthIf'))"!][!VAR "ethsm_vector_ethif" = "'STD_ON'"!][!ENDIF!][!//
  [!// Collect networks and DEM switches + constant deduplication checks
  [!VAR "ethsm_net_cnt" = "num:i(0)"!][!//
  [!VAR "ethsm_link_dem_en" = "'STD_OFF'"!][!//
  [!VAR "ethsm_to_dem_en" = "'STD_OFF'"!][!//
  [!VAR "ethsm_max_conf_to" = "num:i(0)"!][!//
  [!VAR "ethsm_max_retries_max" = "num:i(0)"!][!//
  [!VAR "ethsm_first_comm" = "''"!][!VAR "ethsm_eq_comm" = "'true'"!][!//
  [!VAR "ethsm_first_to" = "''"!][!VAR "ethsm_eq_to" = "'true'"!][!//
  [!VAR "ethsm_first_ctrl" = "''"!][!VAR "ethsm_eq_ctrl" = "'true'"!][!//
  [!VAR "ethsm_first_ret" = "''"!][!VAR "ethsm_eq_ret" = "'true'"!][!//
  [!VAR "ethsm_first_stk" = "''"!][!VAR "ethsm_eq_stk" = "'true'"!][!//
  [!VAR "ethsm_first_ldem" = "''"!][!VAR "ethsm_eq_ldem" = "'true'"!][!//
  [!VAR "ethsm_first_tdem" = "''"!][!VAR "ethsm_eq_tdem" = "'true'"!][!//
  [!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
    [!IF "node:exists(EthSMDemEventParameterRefs/ETHSM_E_LINK_DOWN)"!][!//
      [!VAR "ethsm_link_dem_en" = "'STD_ON'"!][!//
    [!ENDIF!][!//
    [!IF "$ethsm_api_timeout = 'STD_ON' and node:exists(EthSMDemEventParameterRefs/ETHSM_E_TIMEOUT)"!][!//
      [!VAR "ethsm_to_dem_en" = "'STD_ON'"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
    [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMComMNetworkHandleRef)"!][!//
    [!VAR "n_comm" = "concat('ComMConf_ComMChannel_', $ethsm_last_seg)"!][!//
    [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMEthIfControllerRef)"!][!//
    [!VAR "n_ctrl" = "concat('((EthSM_EthIfControllerOfChannelConfigType)EthIfConf_EthIfController_', $ethsm_last_seg, ')')"!][!//
    [!VAR "n_to_sec" = "number(EthSMConfirmationTimeout)"!][!//
    [!VAR "n_to_ms" = "num:i($n_to_sec * 1000.0 + 0.5)"!][!//
    [!VAR "n_to_cyc" = "num:i($n_to_ms div $ethsm_period_ms)"!][!//
    [!IF "$n_to_cyc > $ethsm_max_conf_to"!][!VAR "ethsm_max_conf_to" = "num:i($n_to_cyc)"!][!ENDIF!][!//
    [!VAR "n_to" = "concat(num:i($n_to_cyc), 'u')"!][!//
    [!VAR "n_ret_i" = "num:i(0)"!][!//
    [!IF "node:exists(EthSMMaxNumRetry)"!][!VAR "n_ret_i" = "num:i(EthSMMaxNumRetry)"!][!ENDIF!][!//
    [!IF "$n_ret_i > $ethsm_max_retries_max"!][!VAR "ethsm_max_retries_max" = "num:i($n_ret_i)"!][!ENDIF!][!//
    [!VAR "n_ret" = "concat(num:i($n_ret_i), 'u')"!][!//
    [!VAR "n_stk_up" = "translate(string(EthSMStackType), 'abcdefghijklmnopqrstuvwxyz', 'ABCDEFGHIJKLMNOPQRSTUVWXYZ')"!][!//
    [!VAR "n_stk" = "concat('ETHSM_STACK_TYPE_', $n_stk_up)"!][!//
    [!VAR "n_ldem" = "'DEM_EVENT_INVALID'"!][!//
    [!IF "$ethsm_link_dem_en = 'STD_ON' and node:exists(EthSMDemEventParameterRefs/ETHSM_E_LINK_DOWN)"!][!//
      [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMDemEventParameterRefs/ETHSM_E_LINK_DOWN)"!][!//
      [!VAR "n_ldem" = "concat('((EthSM_LinkDownDemEnabledOfChannelConfigType)DemConf_DemEventParameter_', $ethsm_last_seg, ')')"!][!//
    [!ENDIF!][!//
    [!VAR "n_tdem" = "'DEM_EVENT_INVALID'"!][!//
    [!IF "$ethsm_to_dem_en = 'STD_ON' and node:exists(EthSMDemEventParameterRefs/ETHSM_E_TIMEOUT)"!][!//
      [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMDemEventParameterRefs/ETHSM_E_TIMEOUT)"!][!//
      [!VAR "n_tdem" = "concat('((EthSM_TimeoutDemEnabledOfChannelConfigType)DemConf_DemEventParameter_', $ethsm_last_seg, ')')"!][!//
    [!ENDIF!][!//
    [!IF "$ethsm_net_cnt = 0"!][!//
      [!VAR "ethsm_first_comm" = "$n_comm"!][!//
      [!VAR "ethsm_first_to" = "$n_to"!][!//
      [!VAR "ethsm_first_ctrl" = "$n_ctrl"!][!//
      [!VAR "ethsm_first_ret" = "$n_ret"!][!//
      [!VAR "ethsm_first_stk" = "$n_stk"!][!//
      [!VAR "ethsm_first_ldem" = "$n_ldem"!][!//
      [!VAR "ethsm_first_tdem" = "$n_tdem"!][!//
    [!ELSE!][!//
      [!IF "$n_comm != $ethsm_first_comm"!][!VAR "ethsm_eq_comm" = "'false'"!][!ENDIF!][!//
      [!IF "$n_to != $ethsm_first_to"!][!VAR "ethsm_eq_to" = "'false'"!][!ENDIF!][!//
      [!IF "$n_ctrl != $ethsm_first_ctrl"!][!VAR "ethsm_eq_ctrl" = "'false'"!][!ENDIF!][!//
      [!IF "$n_ret != $ethsm_first_ret"!][!VAR "ethsm_eq_ret" = "'false'"!][!ENDIF!][!//
      [!IF "$n_stk != $ethsm_first_stk"!][!VAR "ethsm_eq_stk" = "'false'"!][!ENDIF!][!//
      [!IF "$n_ldem != $ethsm_first_ldem"!][!VAR "ethsm_eq_ldem" = "'false'"!][!ENDIF!][!//
      [!IF "$n_tdem != $ethsm_first_tdem"!][!VAR "ethsm_eq_tdem" = "'false'"!][!ENDIF!][!//
    [!ENDIF!][!//
    [!VAR "ethsm_net_cnt" = "num:i($ethsm_net_cnt + 1)"!][!//
  [!ENDLOOP!][!//
  [!IF "$ethsm_max_conf_to > 255"!][!//
    [!VAR "ethsm_conf_to_type" = "'uint16'"!][!//
  [!ELSE!][!//
    [!VAR "ethsm_conf_to_type" = "'uint8'"!][!//
  [!ENDIF!][!//
  [!// Determine whether EthSM_ChannelConfig has any non-deduplicated fields
  [!VAR "ethsm_ch_has_struct" = "'false'"!][!//
  [!IF "$ethsm_eq_comm = 'false' or $ethsm_eq_to = 'false' or $ethsm_eq_ctrl = 'false' or $ethsm_eq_ret = 'false' or $ethsm_eq_stk = 'false'"!][!//
    [!VAR "ethsm_ch_has_struct" = "'true'"!][!//
  [!ENDIF!][!//
  [!IF "$ethsm_link_dem_en = 'STD_ON' and $ethsm_eq_ldem = 'false'"!][!VAR "ethsm_ch_has_struct" = "'true'"!][!ENDIF!][!//
  [!IF "$ethsm_to_dem_en = 'STD_ON' and $ethsm_eq_tdem = 'false'"!][!VAR "ethsm_ch_has_struct" = "'true'"!][!ENDIF!][!//
  [!// ComM reverse index table: NetIdxByComMNetwHnd
  [!VAR "ethsm_comm_cnt" = "num:i(0)"!][!//
  [!VAR "ethsm_first_comm_idx" = "''"!][!//
  [!VAR "ethsm_eq_comm_idx" = "'true'"!][!//
  [!IF "node:exists(as:modconf('ComM')/ComMConfigSet/ComMChannel)"!][!//
    [!LOOP "node:order(as:modconf('ComM')/ComMConfigSet/ComMChannel/*, 'ComMChannelId')"!][!//
      [!VAR "ch_name" = "node:name(.)"!][!//
      [!VAR "mapped_idx" = "'ETHSM_NO_NETIDXBYCOMMNETWHND'"!][!//
      [!VAR "scan_i" = "num:i(0)"!][!//
      [!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
        [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMComMNetworkHandleRef)"!][!//
        [!IF "$ethsm_last_seg = $ch_name"!][!VAR "mapped_idx" = "concat(num:i($scan_i), 'u')"!][!ENDIF!][!//
        [!VAR "scan_i" = "num:i($scan_i + 1)"!][!//
      [!ENDLOOP!][!//
      [!IF "$ethsm_comm_cnt = 0"!][!//
        [!VAR "ethsm_first_comm_idx" = "$mapped_idx"!][!//
      [!ELSEIF "$mapped_idx != $ethsm_first_comm_idx"!][!//
        [!VAR "ethsm_eq_comm_idx" = "'false'"!][!//
      [!ENDIF!][!//
      [!VAR "ethsm_comm_cnt" = "num:i($ethsm_comm_cnt + 1)"!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!// EthIf reverse index table: NetIdxByEthIfCtrlIdx
  [!VAR "ethsm_ethif_cnt" = "num:i(0)"!][!//
  [!VAR "ethsm_first_ethif_idx" = "''"!][!//
  [!VAR "ethsm_eq_ethif_idx" = "'true'"!][!//
  [!IF "node:exists(as:modconf('EthIf')/EthIfConfigSet/EthIfController)"!][!//
    [!LOOP "node:order(as:modconf('EthIf')/EthIfConfigSet/EthIfController/*, 'EthIfCtrlIdx')"!][!//
      [!VAR "ec_name" = "node:name(.)"!][!//
      [!VAR "mapped_idx" = "'ETHSM_NO_NETIDXBYETHIFCTRLIDX'"!][!//
      [!VAR "scan_i" = "num:i(0)"!][!//
      [!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
        [!CALL "EthSM_LastSegment", "p_path" = "string(EthSMEthIfControllerRef)"!][!//
        [!IF "$ethsm_last_seg = $ec_name"!][!VAR "mapped_idx" = "concat(num:i($scan_i), 'u')"!][!ENDIF!][!//
        [!VAR "scan_i" = "num:i($scan_i + 1)"!][!//
      [!ENDLOOP!][!//
      [!IF "$ethsm_ethif_cnt = 0"!][!//
        [!VAR "ethsm_first_ethif_idx" = "$mapped_idx"!][!//
      [!ELSEIF "$mapped_idx != $ethsm_first_ethif_idx"!][!//
        [!VAR "ethsm_eq_ethif_idx" = "'false'"!][!//
      [!ENDIF!][!//
      [!VAR "ethsm_ethif_cnt" = "num:i($ethsm_ethif_cnt + 1)"!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//