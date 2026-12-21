[!NOCODE!][!/* Shared pure-EB helper macros for SoAd (If_AsrIfSoAd 23.4.0, Module ID 56) */!][!//
[!MACRO "SoAd_LastSegment", "p_path"!][!//
  [!VAR "soad_last_seg" = "''"!][!//
  [!LOOP "text:split($p_path, '/')"!][!//
    [!VAR "soad_last_seg" = "."!][!//
  [!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "SoAd_Hex2", "p_val"!][!//
  [!VAR "soad_h2" = "substring-after(num:inttohex(num:i($p_val)), '0x')"!][!//
  [!IF "string-length($soad_h2) = 0"!][!VAR "soad_h2" = "string(num:inttohex(num:i($p_val)))"!][!ENDIF!][!//
  [!VAR "soad_h2" = "translate($soad_h2, 'abcdef', 'ABCDEF')"!][!//
  [!IF "string-length($soad_h2) = 1"!][!VAR "soad_h2" = "concat('0', $soad_h2)"!][!ENDIF!][!//
  [!IF "string-length($soad_h2) > 2"!][!VAR "soad_h2" = "substring($soad_h2, string-length($soad_h2) - 1, 2)"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "SoAd_Hex4", "p_val"!][!//
  [!VAR "soad_h4" = "substring-after(num:inttohex(num:i($p_val)), '0x')"!][!//
  [!IF "string-length($soad_h4) = 0"!][!VAR "soad_h4" = "string(num:inttohex(num:i($p_val)))"!][!ENDIF!][!//
  [!VAR "soad_h4" = "translate($soad_h4, 'abcdef', 'ABCDEF')"!][!//
  [!IF "string-length($soad_h4) = 1"!][!VAR "soad_h4" = "concat('000', $soad_h4)"!][!//
  [!ELSEIF "string-length($soad_h4) = 2"!][!VAR "soad_h4" = "concat('00', $soad_h4)"!][!//
  [!ELSEIF "string-length($soad_h4) = 3"!][!VAR "soad_h4" = "concat('0', $soad_h4)"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "SoAd_EncodeIpv4", "p_ip", "p_endian"!][!//
  [!VAR "o1" = "num:i(0)"!][!VAR "o2" = "num:i(0)"!][!VAR "o3" = "num:i(0)"!][!VAR "o4" = "num:i(0)"!][!//
  [!VAR "oi" = "num:i(0)"!][!//
  [!LOOP "text:split($p_ip, '.')"!][!//
    [!VAR "oi" = "num:i($oi + 1)"!][!//
    [!IF "$oi = 1"!][!VAR "o1" = "num:i(.)"!][!//
    [!ELSEIF "$oi = 2"!][!VAR "o2" = "num:i(.)"!][!//
    [!ELSEIF "$oi = 3"!][!VAR "o3" = "num:i(.)"!][!//
    [!ELSEIF "$oi = 4"!][!VAR "o4" = "num:i(.)"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!CALL "SoAd_Hex2", "p_val" = "$o1"!][!VAR "h1" = "$soad_h2"!][!//
  [!CALL "SoAd_Hex2", "p_val" = "$o2"!][!VAR "h2" = "$soad_h2"!][!//
  [!CALL "SoAd_Hex2", "p_val" = "$o3"!][!VAR "h3" = "$soad_h2"!][!//
  [!CALL "SoAd_Hex2", "p_val" = "$o4"!][!VAR "h4" = "$soad_h2"!][!//
  [!IF "$p_endian = 'BIG_ENDIAN'"!][!//
    [!VAR "soad_ipv4_hex" = "concat('0x', $h1, $h2, $h3, $h4, 'u')"!][!//
  [!ELSE!][!//
    [!VAR "soad_ipv4_hex" = "concat('0x', $h4, $h3, $h2, $h1, 'u')"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "SoAd_EncodePort", "p_port", "p_endian"!][!//
  [!VAR "pv" = "num:i($p_port)"!][!//
  [!IF "$pv = 0"!][!//
    [!VAR "soad_port_hex" = "'0x0000u'"!][!//
  [!ELSEIF "$p_endian = 'BIG_ENDIAN'"!][!//
    [!CALL "SoAd_Hex4", "p_val" = "$pv"!][!//
    [!VAR "soad_port_hex" = "concat('0x', $soad_h4, 'u')"!][!//
  [!ELSE!][!//
    [!VAR "lo" = "num:i($pv mod 256)"!][!//
    [!VAR "hi" = "num:i(($pv - $lo) div 256)"!][!//
    [!CALL "SoAd_Hex2", "p_val" = "$lo"!][!VAR "ph1" = "$soad_h2"!][!//
    [!CALL "SoAd_Hex2", "p_val" = "$hi"!][!VAR "ph2" = "$soad_h2"!][!//
    [!VAR "soad_port_hex" = "concat('0x', $ph1, $ph2, 'u')"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "SoAd_SecToCyclesFloor", "p_sec", "p_period_ms"!][!//
  [!VAR "ms_v" = "num:i(number($p_sec) * 1000.0 + 0.5)"!][!//
  [!IF "$ms_v < $p_period_ms"!][!//
    [!VAR "soad_cyc" = "num:i(1)"!][!//
  [!ELSE!][!//
    [!VAR "soad_cyc" = "num:i($ms_v div $p_period_ms)"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "SoAd_SecToCyclesCeil", "p_sec", "p_period_ms"!][!//
  [!VAR "raw_c" = "number($p_sec) * 1000.0 div number($p_period_ms)"!][!//
  [!VAR "int_c" = "num:i($raw_c)"!][!//
  [!IF "$raw_c > $int_c"!][!//
    [!VAR "soad_cyc" = "num:i($int_c + 1)"!][!//
  [!ELSE!][!//
    [!VAR "soad_cyc" = "num:i($int_c)"!][!//
  [!ENDIF!][!//
  [!IF "$soad_cyc < 1"!][!VAR "soad_cyc" = "num:i(1)"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "SoAd_MapGet", "p_map", "p_key"!][!//
  [!VAR "soad_map_val" = "''"!][!//
  [!VAR "mk_pat" = "concat('|', $p_key, '=')"!][!//
  [!IF "contains($p_map, $mk_pat)"!][!//
    [!VAR "soad_map_val" = "substring-before(substring-after($p_map, $mk_pat), '|')"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "SoAd_MapContainsKey", "p_map", "p_key"!][!//
  [!VAR "soad_map_has" = "'false'"!][!//
  [!IF "contains($p_map, concat('|', $p_key, '='))"!][!VAR "soad_map_has" = "'true'"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "SoAd_CollectModel"!][!//
  [!// Byte order & PduLengthTypeEnum from EcuC
  [!VAR "soad_byte_order" = "'LITTLE_ENDIAN'"!][!//
  [!IF "node:exists(as:modconf('EcuC')/EcucGeneral/ByteOrder)"!][!//
    [!VAR "soad_byte_order" = "string(as:modconf('EcuC')/EcucGeneral/ByteOrder)"!][!//
  [!ENDIF!][!//
  [!VAR "soad_pdu_len_enum" = "'UINT16'"!][!//
  [!IF "node:exists(as:modconf('EcuC')/EcucPduCollection/PduLengthTypeEnum)"!][!//
    [!VAR "soad_pdu_len_enum" = "string(as:modconf('EcuC')/EcucPduCollection/PduLengthTypeEnum)"!][!//
  [!ENDIF!][!//
  [!IF "$soad_pdu_len_enum = 'UINT32'"!][!//
    [!VAR "soad_max_pdu_length" = "'SOAD_UINT32'"!][!//
    [!VAR "soad_max_pdu_len" = "'0xFFFFFFFFu'"!][!//
    [!VAR "soad_max_udp_pdu_len" = "'0xFFFFu'"!][!//
  [!ELSEIF "$soad_pdu_len_enum = 'UINT8'"!][!//
    [!VAR "soad_max_pdu_length" = "'SOAD_UINT8OR16'"!][!//
    [!VAR "soad_max_pdu_len" = "'0xFFu'"!][!//
    [!VAR "soad_max_udp_pdu_len" = "'0xFFu'"!][!//
  [!ELSE!][!//
    [!VAR "soad_max_pdu_length" = "'SOAD_UINT8OR16'"!][!//
    [!VAR "soad_max_pdu_len" = "'0x0000FFFFu'"!][!//
    [!VAR "soad_max_udp_pdu_len" = "'0xFFFFu'"!][!//
  [!ENDIF!][!//
  [!// General switches
  [!VAR "soad_ver_info" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdVersionInfoApi) and as:modconf('SoAd')/SoAdGeneral/SoAdVersionInfoApi = 'true'"!][!VAR "soad_ver_info" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "soad_dev_err_rpt" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdDevErrorDetect) and as:modconf('SoAd')/SoAdGeneral/SoAdDevErrorDetect = 'false'"!][!VAR "soad_dev_err_rpt" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "soad_safe_bsw" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdSafeBswChecks) and as:modconf('SoAd')/SoAdGeneral/SoAdSafeBswChecks = 'true'"!][!VAR "soad_safe_bsw" = "'STD_ON'"!][!ENDIF!][!//
  [!IF "$soad_dev_err_rpt = 'STD_ON' or $soad_safe_bsw = 'STD_ON'"!][!VAR "soad_dev_err_det" = "'STD_ON'"!][!ELSE!][!VAR "soad_dev_err_det" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "soad_rt_err_rpt" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdRuntimeErrorReport) and as:modconf('SoAd')/SoAdGeneral/SoAdRuntimeErrorReport = 'false'"!][!VAR "soad_rt_err_rpt" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "soad_tx_dyn_len" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdTxDynamicLengthEnabled) and as:modconf('SoAd')/SoAdGeneral/SoAdTxDynamicLengthEnabled = 'true'"!][!VAR "soad_tx_dyn_len" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "soad_rst_force_rel" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdResetForForceReleaseEnabled) and as:modconf('SoAd')/SoAdGeneral/SoAdResetForForceReleaseEnabled = 'false'"!][!VAR "soad_rst_force_rel" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "soad_single_main" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdMainFunctionSplitEnabled) and as:modconf('SoAd')/SoAdGeneral/SoAdMainFunctionSplitEnabled = 'true'"!][!VAR "soad_single_main" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "soad_mode_chg_q_sz" = "num:i(0)"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdSoConModeChgQueueSize)"!][!VAR "soad_mode_chg_q_sz" = "num:i(as:modconf('SoAd')/SoAdGeneral/SoAdSoConModeChgQueueSize)"!][!ENDIF!][!//
  [!IF "$soad_mode_chg_q_sz > 0"!][!VAR "soad_mode_chg_q_en" = "'STD_ON'"!][!ELSE!][!VAR "soad_mode_chg_q_en" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "soad_rx_tcp_seg_max" = "num:i(0)"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdRxTcpBufferSegmentsMax)"!][!VAR "soad_rx_tcp_seg_max" = "num:i(as:modconf('SoAd')/SoAdGeneral/SoAdRxTcpBufferSegmentsMax)"!][!ENDIF!][!//
  [!VAR "soad_period_sec" = "0.005"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdMainFunctionPeriod)"!][!VAR "soad_period_sec" = "number(as:modconf('SoAd')/SoAdGeneral/SoAdMainFunctionPeriod)"!][!ENDIF!][!//
  [!VAR "soad_period_ms" = "num:i($soad_period_sec * 1000.0 + 0.5)"!][!//
  [!VAR "soad_shutdown_sec" = "240.005"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdShutdownFinishedWaitTime)"!][!VAR "soad_shutdown_sec" = "number(as:modconf('SoAd')/SoAdGeneral/SoAdShutdownFinishedWaitTime)"!][!ENDIF!][!//
  [!VAR "soad_shutdown_ms" = "num:i($soad_shutdown_sec * 1000.0 + 0.5)"!][!//
  [!VAR "soad_shutdown_wait" = "num:i($soad_shutdown_ms div $soad_period_ms)"!][!//
  [!VAR "soad_npdu_retry_cnt" = "num:i(1500 div $soad_period_ms)"!][!//
  [!VAR "soad_api_pfx" = "'TcpIp'"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdSocketApi/SoAdSocketApiPrefix) and string(as:modconf('SoAd')/SoAdGeneral/SoAdSocketApi/SoAdSocketApiPrefix) != ''"!][!//
    [!VAR "soad_api_pfx" = "string(as:modconf('SoAd')/SoAdGeneral/SoAdSocketApi/SoAdSocketApiPrefix)"!][!//
  [!ENDIF!][!//
  [!VAR "soad_api_pfx_up" = "translate($soad_api_pfx, 'abcdefghijklmnopqrstuvwxyz', 'ABCDEFGHIJKLMNOPQRSTUVWXYZ')"!][!//
  [!VAR "soad_vbsd_used" = "'false'"!][!//
  [!IF "node:exists(as:modconf('SoAd')/SoAdGeneral/SoAdSocketApi/SoAdVBsdAdUsed) and as:modconf('SoAd')/SoAdGeneral/SoAdSocketApi/SoAdVBsdAdUsed = 'true'"!][!VAR "soad_vbsd_used" = "'true'"!][!ENDIF!][!//
  [!// Detect TCP, IPv6, DHCPv4/v6, MultiInstance
  [!VAR "soad_tcp_en" = "'STD_OFF'"!][!//
  [!VAR "soad_ipv6_en" = "'STD_OFF'"!][!//
  [!VAR "soad_dhcpv4_en" = "'STD_OFF'"!][!//
  [!VAR "soad_dhcpv6_en" = "'STD_OFF'"!][!//
  [!VAR "soad_tcp_keepalive_any" = "'false'"!][!//
  [!VAR "soad_tcp_msl_any" = "'false'"!][!//
  [!VAR "soad_tcp_autoconn_any" = "'false'"!][!//
  [!VAR "soad_has_pdu_hdr" = "'false'"!][!//
  [!VAR "soad_has_npdu" = "'false'"!][!//
  [!VAR "soad_used_localaddr_keys" = "'|'"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
    [!IF "node:exists(SoAdSocketProtocol/SoAdSocketTcp) or node:exists(SoAdSocketProtocol/*[1]/SoAdSocketTcpInitiate)"!][!//
      [!VAR "soad_tcp_en" = "'STD_ON'"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(SoAdPduHeaderEnable) and SoAdPduHeaderEnable = 'true'"!][!VAR "soad_has_pdu_hdr" = "'true'"!][!ENDIF!][!//
    [!LOOP "SoAdSocketProtocol/*"!][!//
      [!IF "node:exists(SoAdSocketTcpInitiate)"!][!//
        [!VAR "soad_tcp_en" = "'STD_ON'"!][!//
        [!IF "node:exists(SoAdSocketTcpKeepAlive) and SoAdSocketTcpKeepAlive = 'true'"!][!VAR "soad_tcp_keepalive_any" = "'true'"!][!ENDIF!][!//
        [!IF "node:exists(SoAdSocketTcpMsl)"!][!VAR "soad_tcp_msl_any" = "'true'"!][!ENDIF!][!//
        [!IF "node:exists(SoAdSocketTcpAutoConnectTimeout) and number(SoAdSocketTcpAutoConnectTimeout) > 0"!][!VAR "soad_tcp_autoconn_any" = "'true'"!][!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!IF "node:exists(SoAdSocketLocalAddressRef)"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdSocketLocalAddressRef)"!][!//
      [!VAR "la_k" = "$soad_last_seg"!][!//
      [!IF "not(contains($soad_used_localaddr_keys, concat('|', $la_k, '|')))"!][!//
        [!VAR "soad_used_localaddr_keys" = "concat($soad_used_localaddr_keys, $la_k, '|')"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!IF "$soad_tcp_en = 'STD_OFF' and node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpTcpEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpTcpEnabled = 'true'"!][!//
    [!VAR "soad_tcp_en" = "'STD_ON'"!][!//
  [!ENDIF!][!//
  [!// Check used TcpIpLocalAddr domain & DHCP assignment
  [!VAR "soad_used_ctrl_keys" = "'|'"!][!//
  [!VAR "soad_cnt_LocalAddr" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TcpIpCtrl" = "num:i(0)"!][!//
  [!VAR "soad_cnt_LocalAddrIdMap" = "num:i(0)"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr)"!][!//
    [!LOOP "node:order(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*, 'TcpIpAddrId')"!][!//
      [!VAR "soad_cnt_LocalAddrIdMap" = "num:i($soad_cnt_LocalAddrIdMap + 1)"!][!//
      [!VAR "la_nm" = "node:name(.)"!][!//
      [!IF "contains($soad_used_localaddr_keys, concat('|', $la_nm, '|'))"!][!//
        [!VAR "soad_cnt_LocalAddr" = "num:i($soad_cnt_LocalAddr + 1)"!][!//
        [!VAR "la_dom" = "'TCPIP_AF_INET'"!][!//
        [!IF "node:exists(TcpIpDomainType)"!][!VAR "la_dom" = "string(TcpIpDomainType)"!][!ENDIF!][!//
        [!IF "$la_dom = 'TCPIP_AF_INET6'"!][!VAR "soad_ipv6_en" = "'STD_ON'"!][!ENDIF!][!//
        [!LOOP "TcpIpAddrAssignment/*"!][!//
          [!IF "node:exists(TcpIpAssignmentMethod) and string(TcpIpAssignmentMethod) = 'TCPIP_DHCP'"!][!//
            [!IF "$la_dom = 'TCPIP_AF_INET6'"!][!VAR "soad_dhcpv6_en" = "'STD_ON'"!][!ELSE!][!VAR "soad_dhcpv4_en" = "'STD_ON'"!][!ENDIF!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
        [!IF "node:exists(TcpIpCtrlRef)"!][!//
          [!CALL "SoAd_LastSegment", "p_path" = "string(TcpIpCtrlRef)"!][!//
          [!VAR "c_nm" = "$soad_last_seg"!][!//
          [!IF "not(contains($soad_used_ctrl_keys, concat('|', $c_nm, '|')))"!][!//
            [!VAR "soad_used_ctrl_keys" = "concat($soad_used_ctrl_keys, $c_nm, '|')"!][!//
            [!VAR "soad_cnt_TcpIpCtrl" = "num:i($soad_cnt_TcpIpCtrl + 1)"!][!//
          [!ENDIF!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!// Instance count & MultiInstance
  [!VAR "soad_cnt_Instance" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!VAR "soad_cnt_Instance" = "num:i($soad_cnt_Instance + 1)"!][!ENDLOOP!][!//
  [!IF "$soad_cnt_Instance > 1"!][!VAR "soad_multi_inst" = "'STD_ON'"!][!ELSE!][!VAR "soad_multi_inst" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "soad_multi_part" = "'STD_OFF'"!][!//
  [!// Pre-index UpperLayer (SoAdBswModules order)
  [!VAR "soad_cnt_UpperLayer" = "num:i(0)"!][!//
  [!VAR "soad_ul_idx_map" = "'|'"!][!//
  [!VAR "soad_socon_mode_cbk_cnt" = "num:i(0)"!][!//
  [!VAR "soad_ip_chg_cbk_cnt" = "num:i(0)"!][!//
  [!VAR "soad_shutdown_cbk_cnt" = "num:i(0)"!][!//
  [!VAR "soad_dhcp_cbk_cnt" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdBswModules/*"!][!//
    [!VAR "ul_nm" = "node:name(.)"!][!//
    [!VAR "soad_ul_idx_map" = "concat($soad_ul_idx_map, $ul_nm, '=', num:i($soad_cnt_UpperLayer), '|')"!][!//
    [!VAR "soad_cnt_UpperLayer" = "num:i($soad_cnt_UpperLayer + 1)"!][!//
    [!IF "node:exists(SoAdSoConModeChg) and SoAdSoConModeChg = 'true'"!][!VAR "soad_socon_mode_cbk_cnt" = "num:i($soad_socon_mode_cbk_cnt + 1)"!][!ENDIF!][!//
    [!IF "node:exists(SoAdLocalIpAddrAssigmentChg) and SoAdLocalIpAddrAssigmentChg = 'true'"!][!VAR "soad_ip_chg_cbk_cnt" = "num:i($soad_ip_chg_cbk_cnt + 1)"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!LOOP "as:modconf('SoAd')/SoAdGeneral/SoAdAdditionalSoConModeChgCallback/*"!][!VAR "soad_socon_mode_cbk_cnt" = "num:i($soad_socon_mode_cbk_cnt + 1)"!][!ENDLOOP!][!//
  [!LOOP "as:modconf('SoAd')/SoAdGeneral/SoAdAdditionalLocalIpAddrAssignmentChgCallback/*"!][!VAR "soad_ip_chg_cbk_cnt" = "num:i($soad_ip_chg_cbk_cnt + 1)"!][!ENDLOOP!][!//
  [!LOOP "as:modconf('SoAd')/SoAdGeneral/SoAdShutdownFinishedCallback/*"!][!VAR "soad_shutdown_cbk_cnt" = "num:i($soad_shutdown_cbk_cnt + 1)"!][!ENDLOOP!][!//
  [!LOOP "as:modconf('SoAd')/SoAdGeneral/SoAdDhcpEventCallback/*"!][!VAR "soad_dhcp_cbk_cnt" = "num:i($soad_dhcp_cbk_cnt + 1)"!][!ENDLOOP!][!//
  [!// Build ordered SoConGrp & SoCon list: by SoAdInstance -> by TcpIpLocalAddr (in ECUC order of SoConGrp)
  [!// Store maps: socon_grp_idx, socon_idx, socon_to_grp, socon_to_id, max_socon_id
  [!VAR "soad_cnt_SoConGrp" = "num:i(0)"!][!//
  [!VAR "soad_cnt_SoCon" = "num:i(0)"!][!//
  [!VAR "soad_cnt_Socket" = "num:i(0)"!][!//
  [!VAR "soad_cnt_SocketTcp" = "num:i(0)"!][!//
  [!VAR "soad_cnt_SocketUdp" = "num:i(0)"!][!//
  [!VAR "soad_cnt_RemAddrIpV4" = "num:i(0)"!][!//
  [!VAR "soad_cnt_RemAddrIpV6" = "num:i(0)"!][!//
  [!VAR "soad_cnt_RemAddrRcv" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TcpTxQueue" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TcpTxQueueData" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TcpTxQueueMgt" = "num:i(0)"!][!//
  [!VAR "soad_max_socon_id" = "num:i(-1)"!][!//
  [!VAR "soad_best_match_total" = "num:i(0)"!][!//
  [!VAR "soad_socon_name_to_idx" = "'|'"!][!//
  [!VAR "soad_grp_name_to_idx" = "'|'"!][!//
  [!VAR "soad_grp_name_to_socon_range" = "'|'"!][!//
  [!VAR "soad_grp_is_udp_map" = "'|'"!][!//
  [!VAR "soad_grp_is_tcp_map" = "'|'"!][!//
  [!VAR "soad_grp_has_hdr_map" = "'|'"!][!//
  [!VAR "soad_socon_is_udp_map" = "'|'"!][!//
  [!VAR "soad_socon_is_tcp_map" = "'|'"!][!//
  [!VAR "soad_socon_has_hdr_map" = "'|'"!][!//
  [!VAR "soad_socon_to_inst_map" = "'|'"!][!//
  [!VAR "soad_socon_to_grp_map" = "'|'"!][!//
  [!VAR "soad_cnt_TimeoutListUdpAliveConfig" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TimeoutListTcpAutoConnectConfig" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TimeoutListNPduUdpTxConfig" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TriggerBufConfig" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TriggerBuf" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TriggerBufConfigDyn" = "num:i(0)"!][!//
  [!VAR "soad_inst_scan" = "num:i(0)"!][!//
  [!VAR "soad_alive_inst_map" = "'|'"!][!//
  [!VAR "soad_autoconn_inst_map" = "'|'"!][!//
  [!VAR "soad_cnt_udp_alive_socon" = "num:i(0)"!][!//
  [!VAR "soad_cnt_tcp_autoconn_socon" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdInstance/*"!][!//
    [!VAR "inst_ref_keys" = "'|'"!][!//
    [!LOOP "SoAdSocketConnectionGroupRef/*"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!//
      [!VAR "inst_ref_keys" = "concat($inst_ref_keys, $soad_last_seg, '|')"!][!//
    [!ENDLOOP!][!//
    [!LOOP "SoAdIfTriggerTransmitConfig/SoAdIfTriggerTransmitBuffer/*"!][!//
      [!VAR "soad_cnt_TriggerBufConfig" = "num:i($soad_cnt_TriggerBufConfig + 1)"!][!//
      [!VAR "soad_cnt_TriggerBufConfigDyn" = "num:i($soad_cnt_TriggerBufConfigDyn + 1)"!][!//
      [!VAR "tb_sz" = "num:i(0)"!][!//
      [!IF "node:exists(SoAdIfTriggerTransmitBufferSize)"!][!VAR "tb_sz" = "num:i(SoAdIfTriggerTransmitBufferSize)"!][!ENDIF!][!//
      [!VAR "soad_cnt_TriggerBuf" = "num:i($soad_cnt_TriggerBuf + $tb_sz)"!][!//
    [!ENDLOOP!][!//
    [!VAR "inst_bm_max" = "num:i(1)"!][!//
    [!VAR "inst_has_alive" = "'false'"!][!//
    [!VAR "inst_has_autoconn" = "'false'"!][!//
    [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
      [!VAR "g_nm" = "node:name(.)"!][!//
      [!IF "contains($inst_ref_keys, concat('|', $g_nm, '|'))"!][!//
        [!VAR "g_la_dom" = "'TCPIP_AF_INET'"!][!//
        [!IF "node:exists(SoAdSocketLocalAddressRef)"!][!//
          [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdSocketLocalAddressRef)"!][!//
          [!VAR "g_la_nm" = "$soad_last_seg"!][!//
          [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr)"!][!//
            [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*"!][!//
              [!IF "node:name(.) = $g_la_nm and node:exists(TcpIpDomainType)"!][!VAR "g_la_dom" = "string(TcpIpDomainType)"!][!ENDIF!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDIF!][!//
        [!VAR "g_is_tcp" = "'false'"!][!VAR "g_is_udp" = "'false'"!][!//
        [!VAR "g_tcp_init" = "'false'"!][!VAR "g_tcp_ac" = "num:i(0)"!][!//
        [!VAR "g_udp_alive" = "num:i(0)"!][!//
        [!LOOP "SoAdSocketProtocol/*"!][!//
          [!IF "node:exists(SoAdSocketTcpInitiate)"!][!//
            [!VAR "g_is_tcp" = "'true'"!][!//
            [!IF "SoAdSocketTcpInitiate = 'true'"!][!VAR "g_tcp_init" = "'true'"!][!ENDIF!][!//
            [!IF "node:exists(SoAdSocketTcpAutoConnectTimeout) and number(SoAdSocketTcpAutoConnectTimeout) > 0"!][!//
              [!VAR "g_tcp_ac" = "num:i(1)"!][!//
            [!ENDIF!][!//
          [!ELSE!][!//
            [!VAR "g_is_udp" = "'true'"!][!//
            [!IF "node:exists(SoAdSocketUdpAliveSupervisionTimeout) and number(SoAdSocketUdpAliveSupervisionTimeout) > 0"!][!//
              [!VAR "g_udp_alive" = "num:i(1)"!][!//
            [!ENDIF!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
        [!VAR "g_has_hdr" = "'false'"!][!//
        [!IF "node:exists(SoAdPduHeaderEnable) and SoAdPduHeaderEnable = 'true'"!][!VAR "g_has_hdr" = "'true'"!][!ENDIF!][!//
        [!VAR "soad_grp_name_to_idx" = "concat($soad_grp_name_to_idx, $g_nm, '=', num:i($soad_cnt_SoConGrp), '|')"!][!//
        [!VAR "soad_grp_is_udp_map" = "concat($soad_grp_is_udp_map, $g_nm, '=', $g_is_udp, '|')"!][!//
        [!VAR "soad_grp_is_tcp_map" = "concat($soad_grp_is_tcp_map, $g_nm, '=', $g_is_tcp, '|')"!][!//
        [!VAR "soad_grp_has_hdr_map" = "concat($soad_grp_has_hdr_map, $g_nm, '=', $g_has_hdr, '|')"!][!//
        [!VAR "g_sc_start" = "num:i($soad_cnt_SoCon)"!][!//
        [!VAR "g_sc_cnt" = "num:i(0)"!][!//
        [!IF "$g_is_udp = 'true'"!][!//
          [!VAR "soad_cnt_Socket" = "num:i($soad_cnt_Socket + 1)"!][!//
          [!VAR "soad_cnt_SocketUdp" = "num:i($soad_cnt_SocketUdp + 1)"!][!//
        [!ELSE!][!//
          [!VAR "soad_cnt_SocketTcp" = "num:i($soad_cnt_SocketTcp + 1)"!][!//
          [!IF "$g_tcp_init = 'false'"!][!VAR "soad_cnt_Socket" = "num:i($soad_cnt_Socket + 1)"!][!ENDIF!][!//
        [!ENDIF!][!//
        [!LOOP "SoAdSocketConnection/*"!][!//
          [!VAR "sc_nm" = "node:name(.)"!][!//
          [!VAR "sc_id" = "num:i(SoAdSocketId)"!][!//
          [!IF "$sc_id > $soad_max_socon_id"!][!VAR "soad_max_socon_id" = "num:i($sc_id)"!][!ENDIF!][!//
          [!VAR "soad_socon_name_to_idx" = "concat($soad_socon_name_to_idx, $sc_nm, '=', num:i($soad_cnt_SoCon), '|')"!][!//
          [!VAR "soad_socon_is_udp_map" = "concat($soad_socon_is_udp_map, $sc_nm, '=', $g_is_udp, '|')"!][!//
          [!VAR "soad_socon_is_tcp_map" = "concat($soad_socon_is_tcp_map, $sc_nm, '=', $g_is_tcp, '|')"!][!//
          [!VAR "soad_socon_has_hdr_map" = "concat($soad_socon_has_hdr_map, $sc_nm, '=', $g_has_hdr, '|')"!][!//
          [!VAR "soad_socon_to_inst_map" = "concat($soad_socon_to_inst_map, $sc_nm, '=', num:i($soad_inst_scan), '|')"!][!//
          [!VAR "soad_socon_to_grp_map" = "concat($soad_socon_to_grp_map, $sc_nm, '=', num:i($soad_cnt_SoConGrp), '|')"!][!//
          [!IF "$g_is_tcp = 'true'"!][!//
            [!VAR "soad_cnt_Socket" = "num:i($soad_cnt_Socket + 1)"!][!//
            [!VAR "soad_cnt_TcpTxQueue" = "num:i($soad_cnt_TcpTxQueue + 1)"!][!//
            [!VAR "soad_cnt_TcpTxQueueMgt" = "num:i($soad_cnt_TcpTxQueueMgt + 1)"!][!//
            [!VAR "tq_sz" = "num:i(1)"!][!//
            [!IF "node:exists(SoAdTcpTxQueueSize)"!][!VAR "tq_sz" = "num:i(SoAdTcpTxQueueSize)"!][!ENDIF!][!//
            [!VAR "soad_cnt_TcpTxQueueData" = "num:i($soad_cnt_TcpTxQueueData + $tq_sz)"!][!//
            [!IF "$g_tcp_ac = 1"!][!VAR "inst_has_autoconn" = "'true'"!][!VAR "soad_cnt_tcp_autoconn_socon" = "num:i($soad_cnt_tcp_autoconn_socon + 1)"!][!ENDIF!][!//
          [!ELSE!][!//
            [!IF "$g_udp_alive = 1"!][!VAR "inst_has_alive" = "'true'"!][!VAR "soad_cnt_udp_alive_socon" = "num:i($soad_cnt_udp_alive_socon + 1)"!][!ENDIF!][!//
          [!ENDIF!][!//
          [!IF "node:exists(SoAdSocketRemoteAddress)"!][!//
            [!IF "$g_la_dom = 'TCPIP_AF_INET6'"!][!VAR "soad_cnt_RemAddrIpV6" = "num:i($soad_cnt_RemAddrIpV6 + 1)"!][!ELSE!][!VAR "soad_cnt_RemAddrIpV4" = "num:i($soad_cnt_RemAddrIpV4 + 1)"!][!ENDIF!][!//
          [!ENDIF!][!//
          [!IF "node:exists(SoAdSocketGetReceivedRemoteAddressEnabled) and SoAdSocketGetReceivedRemoteAddressEnabled = 'true'"!][!//
            [!VAR "soad_cnt_RemAddrRcv" = "num:i($soad_cnt_RemAddrRcv + 1)"!][!//
          [!ENDIF!][!//
          [!VAR "g_sc_cnt" = "num:i($g_sc_cnt + 1)"!][!//
          [!VAR "soad_cnt_SoCon" = "num:i($soad_cnt_SoCon + 1)"!][!//
        [!ENDLOOP!][!//
        [!VAR "soad_grp_name_to_socon_range" = "concat($soad_grp_name_to_socon_range, $g_nm, '=', num:i($g_sc_start), ':', num:i($soad_cnt_SoCon), '|')"!][!//
        [!IF "$g_sc_cnt > $inst_bm_max"!][!VAR "inst_bm_max" = "num:i($g_sc_cnt)"!][!ENDIF!][!//
        [!VAR "soad_cnt_SoConGrp" = "num:i($soad_cnt_SoConGrp + 1)"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!VAR "soad_best_match_total" = "num:i($soad_best_match_total + $inst_bm_max)"!][!//
    [!IF "$inst_has_alive = 'true'"!][!//
      [!VAR "soad_alive_inst_map" = "concat($soad_alive_inst_map, num:i($soad_inst_scan), '=', num:i($soad_cnt_TimeoutListUdpAliveConfig), '|')"!][!//
      [!VAR "soad_cnt_TimeoutListUdpAliveConfig" = "num:i($soad_cnt_TimeoutListUdpAliveConfig + 1)"!][!//
    [!ENDIF!][!//
    [!IF "$inst_has_autoconn = 'true'"!][!//
      [!VAR "soad_autoconn_inst_map" = "concat($soad_autoconn_inst_map, num:i($soad_inst_scan), '=', num:i($soad_cnt_TimeoutListTcpAutoConnectConfig), '|')"!][!//
      [!VAR "soad_cnt_TimeoutListTcpAutoConnectConfig" = "num:i($soad_cnt_TimeoutListTcpAutoConnectConfig + 1)"!][!//
    [!ENDIF!][!//
    [!VAR "soad_inst_scan" = "num:i($soad_inst_scan + 1)"!][!//
  [!ENDLOOP!][!//
  [!VAR "soad_cnt_SoConMap" = "num:i($soad_max_socon_id + 1)"!][!//
  [!VAR "soad_cnt_InstanceMap" = "num:i($soad_cnt_Instance)"!][!//
  [!VAR "soad_cnt_PartitionIdentifiers" = "num:i(1)"!][!//
  [!VAR "soad_cnt_PartitionDyn" = "num:i(1)"!][!//
  [!VAR "soad_cnt_InstanceDyn" = "num:i($soad_cnt_Instance)"!][!//
  [!VAR "soad_cnt_LocalAddrDyn" = "num:i($soad_cnt_LocalAddr)"!][!//
  [!VAR "soad_cnt_LocalAddrByTcpIpCtrlInd" = "num:i($soad_cnt_LocalAddr)"!][!//
  [!VAR "soad_cnt_TcpKeepAliveGloballyEnabled" = "num:i(1)"!][!//
  [!VAR "soad_cnt_EventQueueIdent" = "num:i($soad_cnt_Instance)"!][!//
  [!VAR "soad_cnt_TimeoutListIdent" = "num:i($soad_cnt_Instance)"!][!//
  [!VAR "soad_cnt_BestMatchSoConIdxList" = "num:i($soad_best_match_total)"!][!//
  [!VAR "soad_cnt_SoConDyn" = "num:i($soad_cnt_SoCon)"!][!//
  [!VAR "soad_cnt_SocketDyn" = "num:i($soad_cnt_Socket)"!][!//
  [!VAR "soad_cnt_ModeChgQueue" = "num:i($soad_cnt_SoCon * $soad_mode_chg_q_sz)"!][!//
  [!// PduRoute, PduRouteDest, TxMgt, IfUdpPduRoute, TpTxSoCon, NPduUdpTx, TpTxBuffer
  [!VAR "soad_cnt_PduRoute" = "num:i(0)"!][!//
  [!VAR "soad_cnt_PduRouteDest" = "num:i(0)"!][!//
  [!VAR "soad_max_tx_pdu_id" = "num:i(-1)"!][!//
  [!VAR "soad_txmgt_socon_keys" = "'|'"!][!//
  [!VAR "soad_if_udp_pr_keys" = "'|'"!][!//
  [!VAR "soad_tp_tx_socon_keys" = "'|'"!][!//
  [!VAR "soad_npdu_socon_keys" = "'|'"!][!//
  [!VAR "soad_tp_txbuf_socon_keys" = "'|'"!][!//
  [!VAR "soad_cnt_tx_rg_ref" = "num:i(0)"!][!//
  [!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*, 'SoAdTxPduId')"!][!//
    [!VAR "pr_nm" = "node:name(.)"!][!//
    [!VAR "tx_id" = "num:i(SoAdTxPduId)"!][!//
    [!IF "$tx_id > $soad_max_tx_pdu_id"!][!VAR "soad_max_tx_pdu_id" = "num:i($tx_id)"!][!ENDIF!][!//
    [!VAR "pr_ul" = "string(SoAdTxUpperLayerType)"!][!//
    [!LOOP "SoAdPduRouteDest/*"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxSocketConnOrSocketConnBundleRef)"!][!//
      [!VAR "tgt_nm" = "$soad_last_seg"!][!//
      [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tgt_nm"!][!//
      [!IF "$soad_map_has = 'true'"!][!//
        [!VAR "soad_cnt_PduRouteDest" = "num:i($soad_cnt_PduRouteDest + 1)"!][!//
        [!IF "not(contains($soad_txmgt_socon_keys, concat('|', $tgt_nm, '|')))"!][!VAR "soad_txmgt_socon_keys" = "concat($soad_txmgt_socon_keys, $tgt_nm, '|')"!][!ENDIF!][!//
        [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_is_udp_map", "p_key" = "$tgt_nm"!][!//
        [!IF "$soad_map_val = 'true' and $pr_ul = 'IF'"!][!//
          [!IF "not(contains($soad_if_udp_pr_keys, concat('|', $pr_nm, '|')))"!][!VAR "soad_if_udp_pr_keys" = "concat($soad_if_udp_pr_keys, $pr_nm, '|')"!][!ENDIF!][!//
          [!IF "node:exists(SoAdTxUdpTriggerMode) and string(SoAdTxUdpTriggerMode) = 'TRIGGER_NEVER'"!][!//
            [!VAR "soad_has_npdu" = "'true'"!][!//
            [!IF "not(contains($soad_npdu_socon_keys, concat('|', $tgt_nm, '|')))"!][!VAR "soad_npdu_socon_keys" = "concat($soad_npdu_socon_keys, $tgt_nm, '|')"!][!ENDIF!][!//
          [!ENDIF!][!//
        [!ENDIF!][!//
        [!IF "$pr_ul = 'TP'"!][!//
          [!IF "not(contains($soad_tp_tx_socon_keys, concat('|', $tgt_nm, '|')))"!][!VAR "soad_tp_tx_socon_keys" = "concat($soad_tp_tx_socon_keys, $tgt_nm, '|')"!][!ENDIF!][!//
          [!IF "$soad_map_val = 'true'"!][!//
            [!IF "not(contains($soad_tp_txbuf_socon_keys, concat('|', $tgt_nm, '|')))"!][!VAR "soad_tp_txbuf_socon_keys" = "concat($soad_tp_txbuf_socon_keys, $tgt_nm, '|')"!][!ENDIF!][!//
          [!ENDIF!][!//
        [!ENDIF!][!//
        [!LOOP "SoAdTxRoutingGroupRef/*"!][!VAR "soad_cnt_tx_rg_ref" = "num:i($soad_cnt_tx_rg_ref + 1)"!][!ENDLOOP!][!//
      [!ELSE!][!//
        [!// Bundle ref to SoConGroup -> expand per SoCon
        [!VAR "grp_ref" = "$tgt_nm"!][!//
        [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
          [!IF "node:name(.) = $grp_ref"!][!//
            [!LOOP "SoAdSocketConnection/*"!][!//
              [!VAR "sc_nm2" = "node:name(.)"!][!//
              [!VAR "soad_cnt_PduRouteDest" = "num:i($soad_cnt_PduRouteDest + 1)"!][!//
              [!IF "not(contains($soad_txmgt_socon_keys, concat('|', $sc_nm2, '|')))"!][!VAR "soad_txmgt_socon_keys" = "concat($soad_txmgt_socon_keys, $sc_nm2, '|')"!][!ENDIF!][!//
              [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_is_udp_map", "p_key" = "$sc_nm2"!][!//
              [!IF "$soad_map_val = 'true' and $pr_ul = 'IF'"!][!//
                [!IF "not(contains($soad_if_udp_pr_keys, concat('|', $pr_nm, '|')))"!][!VAR "soad_if_udp_pr_keys" = "concat($soad_if_udp_pr_keys, $pr_nm, '|')"!][!ENDIF!][!//
              [!ENDIF!][!//
              [!IF "$pr_ul = 'TP'"!][!//
                [!IF "not(contains($soad_tp_tx_socon_keys, concat('|', $sc_nm2, '|')))"!][!VAR "soad_tp_tx_socon_keys" = "concat($soad_tp_tx_socon_keys, $sc_nm2, '|')"!][!ENDIF!][!//
                [!IF "$soad_map_val = 'true'"!][!//
                  [!IF "not(contains($soad_tp_txbuf_socon_keys, concat('|', $sc_nm2, '|')))"!][!VAR "soad_tp_txbuf_socon_keys" = "concat($soad_tp_txbuf_socon_keys, $sc_nm2, '|')"!][!ENDIF!][!//
                [!ENDIF!][!//
              [!ENDIF!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
        [!LOOP "SoAdTxUdpTriggerMode"!][!//
          [!IF "string(.) = 'TRIGGER_NEVER'"!][!//
            [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
              [!IF "node:name(.) = $grp_ref"!][!//
                [!LOOP "SoAdSocketConnection/*"!][!//
                  [!VAR "sc_nm3" = "node:name(.)"!][!//
                  [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_is_udp_map", "p_key" = "$sc_nm3"!][!//
                  [!IF "$soad_map_val = 'true' and $pr_ul = 'IF'"!][!//
                    [!VAR "soad_has_npdu" = "'true'"!][!//
                    [!IF "not(contains($soad_npdu_socon_keys, concat('|', $sc_nm3, '|')))"!][!VAR "soad_npdu_socon_keys" = "concat($soad_npdu_socon_keys, $sc_nm3, '|')"!][!ENDIF!][!//
                  [!ENDIF!][!//
                [!ENDLOOP!][!//
              [!ENDIF!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
        [!LOOP "SoAdTxRoutingGroupRef/*"!][!//
          [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
            [!IF "node:name(.) = $grp_ref"!][!//
              [!LOOP "SoAdSocketConnection/*"!][!VAR "soad_cnt_tx_rg_ref" = "num:i($soad_cnt_tx_rg_ref + 1)"!][!ENDLOOP!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!VAR "soad_cnt_PduRoute" = "num:i($soad_cnt_PduRoute + 1)"!][!//
  [!ENDLOOP!][!//
  [!VAR "soad_cnt_PduRouteDyn" = "num:i($soad_cnt_PduRoute)"!][!//
  [!VAR "soad_cnt_PduRouteDestBySoConInd" = "num:i($soad_cnt_PduRouteDest)"!][!//
  [!VAR "soad_cnt_TxPduIdMap" = "num:i($soad_max_tx_pdu_id + 1)"!][!//
  [!VAR "soad_cnt_TxMgt" = "num:i(0)"!][!//
  [!LOOP "text:split($soad_txmgt_socon_keys, '|')"!][!IF "string(.) != ''"!][!VAR "soad_cnt_TxMgt" = "num:i($soad_cnt_TxMgt + 1)"!][!ENDIF!][!ENDLOOP!][!//
  [!VAR "soad_cnt_EventQueueIfUdpPduRoute" = "num:i(0)"!][!//
  [!LOOP "text:split($soad_if_udp_pr_keys, '|')"!][!IF "string(.) != ''"!][!VAR "soad_cnt_EventQueueIfUdpPduRoute" = "num:i($soad_cnt_EventQueueIfUdpPduRoute + 1)"!][!ENDIF!][!ENDLOOP!][!//
  [!IF "$soad_cnt_EventQueueIfUdpPduRoute > 0"!][!VAR "soad_cnt_EventQueueIfUdpPduRouteConfig" = "num:i(1)"!][!ELSE!][!VAR "soad_cnt_EventQueueIfUdpPduRouteConfig" = "num:i(0)"!][!ENDIF!][!//
  [!VAR "soad_cnt_EventQueueTpTxSoCon" = "num:i(0)"!][!//
  [!LOOP "text:split($soad_tp_tx_socon_keys, '|')"!][!IF "string(.) != ''"!][!VAR "soad_cnt_EventQueueTpTxSoCon" = "num:i($soad_cnt_EventQueueTpTxSoCon + 1)"!][!ENDIF!][!ENDLOOP!][!//
  [!IF "$soad_cnt_EventQueueTpTxSoCon > 0"!][!VAR "soad_cnt_EventQueueTpTxSoConConfig" = "num:i(1)"!][!ELSE!][!VAR "soad_cnt_EventQueueTpTxSoConConfig" = "num:i(0)"!][!ENDIF!][!//
  [!// SocketRoute, SocketRouteDest, RxMgt, TpRxSoCon, RxBufferConfig, RxBufStructMgt/Seg
  [!VAR "soad_cnt_SocketRoute" = "num:i(0)"!][!//
  [!VAR "soad_cnt_SocketRouteDest" = "num:i(0)"!][!//
  [!VAR "soad_max_rx_pdu_id" = "num:i(-1)"!][!//
  [!VAR "soad_rxmgt_socon_keys" = "'|'"!][!//
  [!VAR "soad_tp_rx_socon_keys" = "'|'"!][!//
  [!VAR "soad_rxbuf_socon_keys" = "'|'"!][!//
  [!VAR "soad_tcp_rx_socon_keys" = "'|'"!][!//
  [!VAR "soad_cnt_rx_rg_ref" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*"!][!//
    [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxSocketConnOrSocketConnBundleRef)"!][!//
    [!VAR "rtgt_nm" = "$soad_last_seg"!][!//
    [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$rtgt_nm"!][!//
    [!VAR "sr_ul" = "'IF'"!][!//
    [!LOOP "SoAdSocketRouteDest/*"!][!//
      [!VAR "sr_ul" = "string(SoAdRxUpperLayerType)"!][!//
      [!VAR "rx_id" = "num:i(SoAdRxPduId)"!][!//
      [!IF "$rx_id > $soad_max_rx_pdu_id"!][!VAR "soad_max_rx_pdu_id" = "num:i($rx_id)"!][!ENDIF!][!//
    [!ENDLOOP!][!//
    [!IF "$soad_map_has = 'true'"!][!//
      [!VAR "soad_cnt_SocketRoute" = "num:i($soad_cnt_SocketRoute + 1)"!][!//
      [!IF "not(contains($soad_rxmgt_socon_keys, concat('|', $rtgt_nm, '|')))"!][!VAR "soad_rxmgt_socon_keys" = "concat($soad_rxmgt_socon_keys, $rtgt_nm, '|')"!][!ENDIF!][!//
      [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_is_tcp_map", "p_key" = "$rtgt_nm"!][!//
      [!VAR "r_is_tcp" = "$soad_map_val"!][!//
      [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_has_hdr_map", "p_key" = "$rtgt_nm"!][!//
      [!VAR "r_has_hdr" = "$soad_map_val"!][!//
      [!IF "$r_is_tcp = 'true'"!][!//
        [!IF "not(contains($soad_tcp_rx_socon_keys, concat('|', $rtgt_nm, '|')))"!][!VAR "soad_tcp_rx_socon_keys" = "concat($soad_tcp_rx_socon_keys, $rtgt_nm, '|')"!][!ENDIF!][!//
        [!IF "$sr_ul = 'IF' or $r_has_hdr = 'true'"!][!//
          [!IF "not(contains($soad_rxbuf_socon_keys, concat('|', $rtgt_nm, '|')))"!][!VAR "soad_rxbuf_socon_keys" = "concat($soad_rxbuf_socon_keys, $rtgt_nm, '|')"!][!ENDIF!][!//
        [!ENDIF!][!//
      [!ELSEIF "$sr_ul = 'TP'"!][!//
        [!IF "not(contains($soad_rxbuf_socon_keys, concat('|', $rtgt_nm, '|')))"!][!VAR "soad_rxbuf_socon_keys" = "concat($soad_rxbuf_socon_keys, $rtgt_nm, '|')"!][!ENDIF!][!//
      [!ENDIF!][!//
      [!IF "$sr_ul = 'TP'"!][!//
        [!IF "not(contains($soad_tp_rx_socon_keys, concat('|', $rtgt_nm, '|')))"!][!VAR "soad_tp_rx_socon_keys" = "concat($soad_tp_rx_socon_keys, $rtgt_nm, '|')"!][!ENDIF!][!//
      [!ENDIF!][!//
      [!LOOP "SoAdSocketRouteDest/*"!][!//
        [!VAR "soad_cnt_SocketRouteDest" = "num:i($soad_cnt_SocketRouteDest + 1)"!][!//
        [!LOOP "SoAdRxRoutingGroupRef/*"!][!VAR "soad_cnt_rx_rg_ref" = "num:i($soad_cnt_rx_rg_ref + 1)"!][!ENDLOOP!][!//
      [!ENDLOOP!][!//
    [!ELSE!][!//
      [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
        [!IF "node:name(.) = $rtgt_nm"!][!//
          [!LOOP "SoAdSocketConnection/*"!][!//
            [!VAR "sc_nm4" = "node:name(.)"!][!//
            [!VAR "soad_cnt_SocketRoute" = "num:i($soad_cnt_SocketRoute + 1)"!][!//
            [!IF "not(contains($soad_rxmgt_socon_keys, concat('|', $sc_nm4, '|')))"!][!VAR "soad_rxmgt_socon_keys" = "concat($soad_rxmgt_socon_keys, $sc_nm4, '|')"!][!ENDIF!][!//
            [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_is_tcp_map", "p_key" = "$sc_nm4"!][!//
            [!VAR "r_is_tcp" = "$soad_map_val"!][!//
            [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_has_hdr_map", "p_key" = "$sc_nm4"!][!//
            [!VAR "r_has_hdr" = "$soad_map_val"!][!//
            [!IF "$r_is_tcp = 'true'"!][!//
              [!IF "not(contains($soad_tcp_rx_socon_keys, concat('|', $sc_nm4, '|')))"!][!VAR "soad_tcp_rx_socon_keys" = "concat($soad_tcp_rx_socon_keys, $sc_nm4, '|')"!][!ENDIF!][!//
              [!IF "$sr_ul = 'IF' or $r_has_hdr = 'true'"!][!//
                [!IF "not(contains($soad_rxbuf_socon_keys, concat('|', $sc_nm4, '|')))"!][!VAR "soad_rxbuf_socon_keys" = "concat($soad_rxbuf_socon_keys, $sc_nm4, '|')"!][!ENDIF!][!//
              [!ENDIF!][!//
            [!ELSEIF "$sr_ul = 'TP'"!][!//
              [!IF "not(contains($soad_rxbuf_socon_keys, concat('|', $sc_nm4, '|')))"!][!VAR "soad_rxbuf_socon_keys" = "concat($soad_rxbuf_socon_keys, $sc_nm4, '|')"!][!ENDIF!][!//
            [!ENDIF!][!//
            [!IF "$sr_ul = 'TP'"!][!//
              [!IF "not(contains($soad_tp_rx_socon_keys, concat('|', $sc_nm4, '|')))"!][!VAR "soad_tp_rx_socon_keys" = "concat($soad_tp_rx_socon_keys, $sc_nm4, '|')"!][!ENDIF!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDIF!][!//
      [!ENDLOOP!][!//
      [!LOOP "SoAdSocketRouteDest/*"!][!//
        [!VAR "d_cnt_rg" = "num:i(0)"!][!LOOP "SoAdRxRoutingGroupRef/*"!][!VAR "d_cnt_rg" = "num:i($d_cnt_rg + 1)"!][!ENDLOOP!][!//
        [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
          [!IF "node:name(.) = $rtgt_nm"!][!//
            [!LOOP "SoAdSocketConnection/*"!][!//
              [!VAR "soad_cnt_SocketRouteDest" = "num:i($soad_cnt_SocketRouteDest + 1)"!][!//
              [!VAR "soad_cnt_rx_rg_ref" = "num:i($soad_cnt_rx_rg_ref + $d_cnt_rg)"!][!//
            [!ENDLOOP!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDLOOP!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "soad_cnt_RxMgt" = "num:i(0)"!][!//
  [!LOOP "text:split($soad_rxmgt_socon_keys, '|')"!][!IF "string(.) != ''"!][!VAR "soad_cnt_RxMgt" = "num:i($soad_cnt_RxMgt + 1)"!][!ENDIF!][!ENDLOOP!][!//
  [!VAR "soad_cnt_RxPduIdIdMap" = "num:i($soad_max_rx_pdu_id + 1)"!][!//
  [!VAR "soad_cnt_EventQueueTpRxSoCon" = "num:i(0)"!][!//
  [!LOOP "text:split($soad_tp_rx_socon_keys, '|')"!][!IF "string(.) != ''"!][!VAR "soad_cnt_EventQueueTpRxSoCon" = "num:i($soad_cnt_EventQueueTpRxSoCon + 1)"!][!ENDIF!][!ENDLOOP!][!//
  [!IF "$soad_cnt_EventQueueTpRxSoCon > 0"!][!VAR "soad_cnt_EventQueueTpRxSoConConfig" = "num:i(1)"!][!ELSE!][!VAR "soad_cnt_EventQueueTpRxSoConConfig" = "num:i(0)"!][!ENDIF!][!//
  [!VAR "soad_cnt_RxBufStructMgt" = "num:i(0)"!][!//
  [!LOOP "text:split($soad_tcp_rx_socon_keys, '|')"!][!IF "string(.) != ''"!][!VAR "soad_cnt_RxBufStructMgt" = "num:i($soad_cnt_RxBufStructMgt + 1)"!][!ENDIF!][!ENDLOOP!][!//
  [!VAR "soad_cnt_RxBufStructSeg" = "num:i($soad_cnt_RxBufStructMgt * $soad_rx_tcp_seg_max)"!][!//
  [!// NPduUdpTx sizing
  [!VAR "soad_cnt_NPduUdpTx" = "num:i(0)"!][!//
  [!VAR "soad_cnt_NPduUdpTxBuffer" = "num:i(0)"!][!//
  [!VAR "soad_cnt_NPduUdpTxQueue" = "num:i(0)"!][!//
  [!VAR "soad_cnt_NPduUdpTxDyn" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
    [!VAR "g_np_buf" = "num:i(0)"!][!VAR "g_np_q" = "num:i(0)"!][!//
    [!LOOP "SoAdSocketProtocol/*"!][!//
      [!IF "node:exists(SoAdSocketnPduUdpTxBufferMin)"!][!VAR "g_np_buf" = "num:i(SoAdSocketnPduUdpTxBufferMin)"!][!ENDIF!][!//
      [!IF "node:exists(SoAdSocketnPduUdpTxQueueSize)"!][!VAR "g_np_q" = "num:i(SoAdSocketnPduUdpTxQueueSize)"!][!ENDIF!][!//
    [!ENDLOOP!][!//
    [!LOOP "SoAdSocketConnection/*"!][!//
      [!VAR "np_k" = "node:name(.)"!][!//
      [!IF "contains($soad_npdu_socon_keys, concat('|', $np_k, '|'))"!][!//
        [!VAR "soad_cnt_NPduUdpTx" = "num:i($soad_cnt_NPduUdpTx + 1)"!][!//
        [!VAR "soad_cnt_NPduUdpTxDyn" = "num:i($soad_cnt_NPduUdpTxDyn + 1)"!][!//
        [!IF "$g_np_buf = 0"!][!VAR "g_np_buf" = "num:i(64)"!][!ENDIF!][!//
        [!IF "$g_np_q = 0"!][!VAR "g_np_q" = "num:i(2)"!][!ENDIF!][!//
        [!VAR "soad_cnt_NPduUdpTxBuffer" = "num:i($soad_cnt_NPduUdpTxBuffer + $g_np_buf)"!][!//
        [!VAR "soad_cnt_NPduUdpTxQueue" = "num:i($soad_cnt_NPduUdpTxQueue + $g_np_q)"!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDLOOP!][!//
  [!IF "$soad_cnt_NPduUdpTx > 0"!][!VAR "soad_cnt_TimeoutListNPduUdpTxConfig" = "num:i(1)"!][!VAR "soad_cnt_TimeoutListNPduUdpTx" = "num:i($soad_cnt_NPduUdpTx)"!][!VAR "soad_cnt_TimeoutListNPduUdpTxMap" = "num:i($soad_cnt_NPduUdpTx)"!][!ELSE!][!VAR "soad_cnt_TimeoutListNPduUdpTxConfig" = "num:i(0)"!][!VAR "soad_cnt_TimeoutListNPduUdpTx" = "num:i(0)"!][!VAR "soad_cnt_TimeoutListNPduUdpTxMap" = "num:i(0)"!][!ENDIF!][!//
  [!// RxBufferConfig / IfRxBuffer / TpRxBuffer sizing
  [!VAR "soad_cnt_RxBufferConfig" = "num:i(0)"!][!//
  [!VAR "soad_cnt_RxBufferConfigDyn" = "num:i(0)"!][!//
  [!VAR "soad_cnt_IfRxBuffer" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TpRxBuffer" = "num:i(0)"!][!//
  [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
    [!VAR "g_tprx" = "num:i(512)"!][!//
    [!IF "node:exists(SoAdSocketTpRxBufferMin)"!][!VAR "g_tprx" = "num:i(SoAdSocketTpRxBufferMin)"!][!ENDIF!][!//
    [!VAR "g_hdr_sz" = "num:i(0)"!][!IF "node:exists(SoAdPduHeaderEnable) and SoAdPduHeaderEnable = 'true'"!][!VAR "g_hdr_sz" = "num:i(8)"!][!ENDIF!][!//
    [!LOOP "SoAdSocketConnection/*"!][!//
      [!VAR "rb_k" = "node:name(.)"!][!//
      [!IF "contains($soad_rxbuf_socon_keys, concat('|', $rb_k, '|'))"!][!//
        [!VAR "soad_cnt_RxBufferConfig" = "num:i($soad_cnt_RxBufferConfig + 1)"!][!//
        [!VAR "soad_cnt_RxBufferConfigDyn" = "num:i($soad_cnt_RxBufferConfigDyn + 1)"!][!//
        [!IF "contains($soad_tp_rx_socon_keys, concat('|', $rb_k, '|'))"!][!//
          [!CALL "SoAd_MapGet", "p_map" = "$soad_socon_is_tcp_map", "p_key" = "$rb_k"!][!//
          [!IF "$soad_map_val = 'true'"!][!//
            [!VAR "soad_cnt_TpRxBuffer" = "num:i($soad_cnt_TpRxBuffer + $g_hdr_sz)"!][!//
          [!ELSE!][!//
            [!VAR "soad_cnt_TpRxBuffer" = "num:i($soad_cnt_TpRxBuffer + $g_tprx)"!][!//
          [!ENDIF!][!//
        [!ELSE!][!//
          [!VAR "soad_cnt_IfRxBuffer" = "num:i($soad_cnt_IfRxBuffer + 64 + $g_hdr_sz)"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDLOOP!][!//
  [!// TpTxBufferConfig / TpTxBuffer sizing
  [!VAR "soad_cnt_TpTxBufferConfig" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TpTxBufferConfigDyn" = "num:i(0)"!][!//
  [!VAR "soad_cnt_TpTxBuffer" = "num:i(0)"!][!//
  [!LOOP "text:split($soad_tp_txbuf_socon_keys, '|')"!][!//
    [!IF "string(.) != ''"!][!//
      [!VAR "soad_cnt_TpTxBufferConfig" = "num:i($soad_cnt_TpTxBufferConfig + 1)"!][!//
      [!VAR "soad_cnt_TpTxBufferConfigDyn" = "num:i($soad_cnt_TpTxBufferConfigDyn + 1)"!][!//
      [!VAR "soad_cnt_TpTxBuffer" = "num:i($soad_cnt_TpTxBuffer + 64)"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!// RoutingGroup sizing
  [!VAR "soad_cnt_RouteGrp" = "num:i(0)"!][!//
  [!VAR "soad_max_rg_id" = "num:i(-1)"!][!//
  [!VAR "soad_cnt_RouteGrpSoCon" = "num:i(0)"!][!//
  [!VAR "soad_cnt_EventQueueIfTxRouteGrp" = "num:i(0)"!][!//
  [!LOOP "node:order(as:modconf('SoAd')/SoAdConfig/SoAdRoutingGroup/*, 'SoAdRoutingGroupId')"!][!//
    [!VAR "rg_nm" = "node:name(.)"!][!//
    [!VAR "rg_id" = "num:i(SoAdRoutingGroupId)"!][!//
    [!IF "$rg_id > $soad_max_rg_id"!][!VAR "soad_max_rg_id" = "num:i($rg_id)"!][!ENDIF!][!//
    [!VAR "soad_cnt_RouteGrp" = "num:i($soad_cnt_RouteGrp + 1)"!][!//
    [!IF "node:exists(SoAdRoutingGroupTxTriggerable) and SoAdRoutingGroupTxTriggerable = 'true'"!][!//
      [!VAR "soad_cnt_EventQueueIfTxRouteGrp" = "num:i($soad_cnt_EventQueueIfTxRouteGrp + 1)"!][!//
    [!ENDIF!][!//
    [!VAR "rg_sc_keys" = "'|'"!][!//
    [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdPduRoute/*/SoAdPduRouteDest/*"!][!//
      [!VAR "rg_hit" = "'false'"!][!//
      [!LOOP "SoAdTxRoutingGroupRef/*"!][!//
        [!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!//
        [!IF "$soad_last_seg = $rg_nm"!][!VAR "rg_hit" = "'true'"!][!ENDIF!][!//
      [!ENDLOOP!][!//
      [!IF "$rg_hit = 'true'"!][!//
        [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdTxSocketConnOrSocketConnBundleRef)"!][!//
        [!VAR "tk" = "$soad_last_seg"!][!//
        [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$tk"!][!//
        [!IF "$soad_map_has = 'true'"!][!//
          [!IF "not(contains($rg_sc_keys, concat('|', $tk, '|')))"!][!VAR "rg_sc_keys" = "concat($rg_sc_keys, $tk, '|')"!][!VAR "soad_cnt_RouteGrpSoCon" = "num:i($soad_cnt_RouteGrpSoCon + 1)"!][!ENDIF!][!//
        [!ELSE!][!//
          [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
            [!IF "node:name(.) = $tk"!][!//
              [!LOOP "SoAdSocketConnection/*"!][!//
                [!VAR "sn" = "node:name(.)"!][!//
                [!IF "not(contains($rg_sc_keys, concat('|', $sn, '|')))"!][!VAR "rg_sc_keys" = "concat($rg_sc_keys, $sn, '|')"!][!VAR "soad_cnt_RouteGrpSoCon" = "num:i($soad_cnt_RouteGrpSoCon + 1)"!][!ENDIF!][!//
              [!ENDLOOP!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
    [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketRoute/*"!][!//
      [!CALL "SoAd_LastSegment", "p_path" = "string(SoAdRxSocketConnOrSocketConnBundleRef)"!][!//
      [!VAR "rk" = "$soad_last_seg"!][!//
      [!VAR "rg_hit" = "'false'"!][!//
      [!LOOP "SoAdSocketRouteDest/*/SoAdRxRoutingGroupRef/*"!][!//
        [!CALL "SoAd_LastSegment", "p_path" = "string(.)"!][!//
        [!IF "$soad_last_seg = $rg_nm"!][!VAR "rg_hit" = "'true'"!][!ENDIF!][!//
      [!ENDLOOP!][!//
      [!IF "$rg_hit = 'true'"!][!//
        [!CALL "SoAd_MapContainsKey", "p_map" = "$soad_socon_name_to_idx", "p_key" = "$rk"!][!//
        [!IF "$soad_map_has = 'true'"!][!//
          [!IF "not(contains($rg_sc_keys, concat('|', $rk, '|')))"!][!VAR "rg_sc_keys" = "concat($rg_sc_keys, $rk, '|')"!][!VAR "soad_cnt_RouteGrpSoCon" = "num:i($soad_cnt_RouteGrpSoCon + 1)"!][!ENDIF!][!//
        [!ELSE!][!//
          [!LOOP "as:modconf('SoAd')/SoAdConfig/SoAdSocketConnectionGroup/*"!][!//
            [!IF "node:name(.) = $rk"!][!//
              [!LOOP "SoAdSocketConnection/*"!][!//
                [!VAR "sn" = "node:name(.)"!][!//
                [!IF "not(contains($rg_sc_keys, concat('|', $sn, '|')))"!][!VAR "rg_sc_keys" = "concat($rg_sc_keys, $sn, '|')"!][!VAR "soad_cnt_RouteGrpSoCon" = "num:i($soad_cnt_RouteGrpSoCon + 1)"!][!ENDIF!][!//
              [!ENDLOOP!][!//
            [!ENDIF!][!//
          [!ENDLOOP!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDLOOP!][!//
  [!VAR "soad_cnt_RouteGrpIdMap" = "num:i($soad_max_rg_id + 1)"!][!//
  [!VAR "soad_cnt_RouteGrpSoConDyn" = "num:i($soad_cnt_RouteGrpSoCon)"!][!//
  [!VAR "soad_cnt_PduRouteDestInd" = "num:i($soad_cnt_tx_rg_ref)"!][!//
  [!VAR "soad_cnt_SocketRouteInd" = "num:i($soad_cnt_rx_rg_ref)"!][!//
  [!VAR "soad_cnt_RouteGrpSoConByPduRouteDestInd" = "num:i($soad_cnt_tx_rg_ref)"!][!//
  [!VAR "soad_cnt_RouteGrpSoConBySocketRouteDestInd" = "num:i($soad_cnt_rx_rg_ref)"!][!//
  [!IF "$soad_cnt_EventQueueIfTxRouteGrp > 0"!][!VAR "soad_cnt_EventQueueIfTxRouteGrpConfig" = "num:i(1)"!][!ELSE!][!VAR "soad_cnt_EventQueueIfTxRouteGrpConfig" = "num:i(0)"!][!ENDIF!][!//
  [!// EventQueueMgmt & EventQueueFlag counts
  [!VAR "soad_cnt_EventQueueStateSoConConfig" = "num:i(0)"!][!VAR "soad_cnt_EventQueueStateSoCon" = "num:i(0)"!][!//
  [!IF "$soad_cnt_SoCon > 0"!][!VAR "soad_cnt_EventQueueStateSoConConfig" = "num:i($soad_cnt_Instance)"!][!VAR "soad_cnt_EventQueueStateSoCon" = "num:i($soad_cnt_SoCon)"!][!ENDIF!][!//
  [!VAR "soad_cnt_EventQueueSoConModeChgConfig" = "num:i(0)"!][!VAR "soad_cnt_EventQueueSoConModeChg" = "num:i(0)"!][!//
  [!IF "$soad_cnt_SoCon > 0 and $soad_mode_chg_q_sz > 0"!][!VAR "soad_cnt_EventQueueSoConModeChgConfig" = "num:i($soad_cnt_Instance)"!][!VAR "soad_cnt_EventQueueSoConModeChg" = "num:i($soad_cnt_SoCon)"!][!ENDIF!][!//
  [!VAR "soad_cnt_EventQueueMgmt" = "num:i($soad_cnt_EventQueueTpRxSoConConfig + $soad_cnt_EventQueueStateSoConConfig + $soad_cnt_EventQueueSoConModeChgConfig + $soad_cnt_EventQueueTpTxSoConConfig + $soad_cnt_EventQueueIfUdpPduRouteConfig + $soad_cnt_EventQueueIfTxRouteGrpConfig)"!][!//
  [!VAR "soad_cnt_EventQueueFlag" = "num:i($soad_cnt_SoCon)"!][!//
  [!IF "$soad_cnt_EventQueueIfUdpPduRoute > $soad_cnt_EventQueueFlag"!][!VAR "soad_cnt_EventQueueFlag" = "num:i($soad_cnt_EventQueueIfUdpPduRoute)"!][!ENDIF!][!//
  [!IF "$soad_cnt_EventQueueIfTxRouteGrp > $soad_cnt_EventQueueFlag"!][!VAR "soad_cnt_EventQueueFlag" = "num:i($soad_cnt_EventQueueIfTxRouteGrp)"!][!ENDIF!][!//
  [!// TimeoutList counts
  [!IF "$soad_cnt_udp_alive_socon > 0"!][!VAR "soad_cnt_TimeoutListUdpAlive" = "num:i($soad_cnt_udp_alive_socon)"!][!ELSE!][!VAR "soad_cnt_TimeoutListUdpAlive" = "num:i(0)"!][!ENDIF!][!//
  [!IF "$soad_cnt_tcp_autoconn_socon > 0"!][!VAR "soad_cnt_TimeoutListTcpAutoConnect" = "num:i($soad_cnt_tcp_autoconn_socon)"!][!ELSE!][!VAR "soad_cnt_TimeoutListTcpAutoConnect" = "num:i(0)"!][!ENDIF!][!//
  [!VAR "soad_cnt_TimeoutListUdpAliveMap" = "num:i($soad_cnt_SoCon)"!][!//
  [!VAR "soad_cnt_TimeoutListTcpAutoConnectMap" = "num:i($soad_cnt_SoCon)"!][!//
  [!VAR "soad_cnt_TimeoutListMgmt" = "num:i($soad_cnt_TimeoutListNPduUdpTxConfig + $soad_cnt_TimeoutListTcpAutoConnectConfig + $soad_cnt_TimeoutListUdpAliveConfig)"!][!//
  [!// Callback table counts
  [!VAR "soad_cnt_DhcpEventCbk" = "num:i($soad_dhcp_cbk_cnt)"!][!//
  [!VAR "soad_cnt_ShutdownFinishedCbk" = "num:i($soad_shutdown_cbk_cnt)"!][!//
  [!VAR "soad_cnt_SoConModeChgCbk" = "num:i($soad_socon_mode_cbk_cnt)"!][!//
  [!VAR "soad_cnt_SoConModeChgCbkInd" = "num:i(0)"!][!//
  [!VAR "soad_cnt_LocalIpAddrAssignmentChgCbk" = "num:i($soad_ip_chg_cbk_cnt)"!][!//
  [!VAR "soad_cnt_LocalIpAddrAssignmentChgCbkInd" = "num:i(0)"!][!//
  [!// Unused optional tables (always 0 in this pure-EB scope)
  [!VAR "soad_cnt_IpFragBuf" = "num:i(0)"!][!//
  [!VAR "soad_cnt_IpFragBufConfig" = "num:i(0)"!][!//
  [!VAR "soad_cnt_IpFragBufConfigDyn" = "num:i(0)"!][!//
  [!VAR "soad_cnt_IpFragMgt" = "num:i(0)"!][!//
  [!VAR "soad_cnt_MetaDataRxBuffer" = "num:i(0)"!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//