[!NOCODE!][!/* Shared helper macros for TcpIp (Tp_AsrTpTcpIp 17.08.01.0) pure-EB templates */!][!//
[!MACRO "TcpIp_LastSegment", "p_path"!][!//
  [!VAR "tcpip_last_seg" = "''"!][!//
  [!LOOP "text:split($p_path, '/')"!][!//
    [!VAR "tcpip_last_seg" = "."!][!//
  [!ENDLOOP!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "TcpIp_Hex2", "p_val"!][!//
  [!VAR "tcpip_h2" = "substring-after(num:inttohex(num:i($p_val)), '0x')"!][!//
  [!IF "string-length($tcpip_h2) = 0"!][!VAR "tcpip_h2" = "string(num:inttohex(num:i($p_val)))"!][!ENDIF!][!//
  [!VAR "tcpip_h2" = "translate($tcpip_h2, 'abcdef', 'ABCDEF')"!][!//
  [!IF "string-length($tcpip_h2) = 1"!][!VAR "tcpip_h2" = "concat('0', $tcpip_h2)"!][!ENDIF!][!//
  [!IF "string-length($tcpip_h2) > 2"!][!VAR "tcpip_h2" = "substring($tcpip_h2, string-length($tcpip_h2) - 1, 2)"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "TcpIp_EncodeIpv4", "p_ip", "p_endian"!][!//
  [!VAR "o1" = "0"!][!VAR "o2" = "0"!][!VAR "o3" = "0"!][!VAR "o4" = "0"!][!//
  [!VAR "oi" = "0"!][!//
  [!LOOP "text:split($p_ip, '.')"!][!//
    [!VAR "oi" = "num:i($oi + 1)"!][!//
    [!IF "$oi = 1"!][!VAR "o1" = "num:i(.)"!][!//
    [!ELSEIF "$oi = 2"!][!VAR "o2" = "num:i(.)"!][!//
    [!ELSEIF "$oi = 3"!][!VAR "o3" = "num:i(.)"!][!//
    [!ELSEIF "$oi = 4"!][!VAR "o4" = "num:i(.)"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!CALL "TcpIp_Hex2", "p_val" = "$o1"!][!VAR "h1" = "$tcpip_h2"!][!//
  [!CALL "TcpIp_Hex2", "p_val" = "$o2"!][!VAR "h2" = "$tcpip_h2"!][!//
  [!CALL "TcpIp_Hex2", "p_val" = "$o3"!][!VAR "h3" = "$tcpip_h2"!][!//
  [!CALL "TcpIp_Hex2", "p_val" = "$o4"!][!VAR "h4" = "$tcpip_h2"!][!//
  [!IF "$p_endian = 'BIG_ENDIAN'"!][!//
    [!VAR "tcpip_ipv4_hex" = "concat('0x', $h1, $h2, $h3, $h4, 'u')"!][!//
  [!ELSE!][!//
    [!VAR "tcpip_ipv4_hex" = "concat('0x', $h4, $h3, $h2, $h1, 'u')"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "TcpIp_EncodeNetmask", "p_prefix", "p_endian"!][!//
  [!VAR "pfx" = "num:i($p_prefix)"!][!//
  [!VAR "hm1" = "'00'"!][!VAR "hm2" = "'00'"!][!VAR "hm3" = "'00'"!][!VAR "hm4" = "'00'"!][!//
  [!IF "$pfx >= 8"!][!VAR "hm1" = "'FF'"!][!//
  [!ELSEIF "$pfx = 7"!][!VAR "hm1" = "'FE'"!][!//
  [!ELSEIF "$pfx = 6"!][!VAR "hm1" = "'FC'"!][!//
  [!ELSEIF "$pfx = 5"!][!VAR "hm1" = "'F8'"!][!//
  [!ELSEIF "$pfx = 4"!][!VAR "hm1" = "'F0'"!][!//
  [!ELSEIF "$pfx = 3"!][!VAR "hm1" = "'E0'"!][!//
  [!ELSEIF "$pfx = 2"!][!VAR "hm1" = "'C0'"!][!//
  [!ELSEIF "$pfx = 1"!][!VAR "hm1" = "'80'"!][!ENDIF!][!//
  [!IF "$pfx >= 16"!][!VAR "hm2" = "'FF'"!][!//
  [!ELSEIF "$pfx = 15"!][!VAR "hm2" = "'FE'"!][!//
  [!ELSEIF "$pfx = 14"!][!VAR "hm2" = "'FC'"!][!//
  [!ELSEIF "$pfx = 13"!][!VAR "hm2" = "'F8'"!][!//
  [!ELSEIF "$pfx = 12"!][!VAR "hm2" = "'F0'"!][!//
  [!ELSEIF "$pfx = 11"!][!VAR "hm2" = "'E0'"!][!//
  [!ELSEIF "$pfx = 10"!][!VAR "hm2" = "'C0'"!][!//
  [!ELSEIF "$pfx = 9"!][!VAR "hm2" = "'80'"!][!ENDIF!][!//
  [!IF "$pfx >= 24"!][!VAR "hm3" = "'FF'"!][!//
  [!ELSEIF "$pfx = 23"!][!VAR "hm3" = "'FE'"!][!//
  [!ELSEIF "$pfx = 22"!][!VAR "hm3" = "'FC'"!][!//
  [!ELSEIF "$pfx = 21"!][!VAR "hm3" = "'F8'"!][!//
  [!ELSEIF "$pfx = 20"!][!VAR "hm3" = "'F0'"!][!//
  [!ELSEIF "$pfx = 19"!][!VAR "hm3" = "'E0'"!][!//
  [!ELSEIF "$pfx = 18"!][!VAR "hm3" = "'C0'"!][!//
  [!ELSEIF "$pfx = 17"!][!VAR "hm3" = "'80'"!][!ENDIF!][!//
  [!IF "$pfx >= 32"!][!VAR "hm4" = "'FF'"!][!//
  [!ELSEIF "$pfx = 31"!][!VAR "hm4" = "'FE'"!][!//
  [!ELSEIF "$pfx = 30"!][!VAR "hm4" = "'FC'"!][!//
  [!ELSEIF "$pfx = 29"!][!VAR "hm4" = "'F8'"!][!//
  [!ELSEIF "$pfx = 28"!][!VAR "hm4" = "'F0'"!][!//
  [!ELSEIF "$pfx = 27"!][!VAR "hm4" = "'E0'"!][!//
  [!ELSEIF "$pfx = 26"!][!VAR "hm4" = "'C0'"!][!//
  [!ELSEIF "$pfx = 25"!][!VAR "hm4" = "'80'"!][!ENDIF!][!//
  [!IF "$p_endian = 'BIG_ENDIAN'"!][!//
    [!VAR "tcpip_mask_hex" = "concat('0x', $hm1, $hm2, $hm3, $hm4, 'u')"!][!//
  [!ELSE!][!//
    [!VAR "tcpip_mask_hex" = "concat('0x', $hm4, $hm3, $hm2, $hm1, 'u')"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "TcpIp_SecToCycles", "p_sec", "p_period_ms"!][!//
  [!VAR "raw_c" = "number($p_sec) * 1000.0 div number($p_period_ms)"!][!//
  [!VAR "int_c" = "num:i($raw_c)"!][!//
  [!IF "$raw_c > $int_c"!][!//
    [!VAR "tcpip_cycles" = "num:i($int_c + 1)"!][!//
  [!ELSE!][!//
    [!VAR "tcpip_cycles" = "num:i($int_c)"!][!//
  [!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "TcpIp_CollectModel"!][!//
  [!// Byte order from EcuC
  [!VAR "tcpip_byte_order" = "'LITTLE_ENDIAN'"!][!//
  [!IF "node:exists(as:modconf('EcuC')/EcucGeneral/ByteOrder)"!][!//
    [!VAR "tcpip_byte_order" = "string(as:modconf('EcuC')/EcucGeneral/ByteOrder)"!][!//
  [!ENDIF!][!//
  [!// General switches
  [!VAR "tcpip_ver_info" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpVersionInfoApi) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpVersionInfoApi = 'true'"!][!VAR "tcpip_ver_info" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "tcpip_dev_err_rpt" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpDevErrorDetect) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpDevErrorDetect = 'false'"!][!VAR "tcpip_dev_err_rpt" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "tcpip_safe_bsw" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpSafeBswChecks) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpSafeBswChecks = 'true'"!][!VAR "tcpip_safe_bsw" = "'STD_ON'"!][!ENDIF!][!//
  [!IF "$tcpip_dev_err_rpt = 'STD_ON' or $tcpip_safe_bsw = 'STD_ON'"!][!VAR "tcpip_dev_err_det" = "'STD_ON'"!][!ELSE!][!VAR "tcpip_dev_err_det" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "tcpip_tcp_en" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpTcpEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpTcpEnabled = 'true'"!][!VAR "tcpip_tcp_en" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "tcpip_udp_en" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpUdpEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpUdpEnabled = 'true'"!][!VAR "tcpip_udp_en" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "tcpip_ipv4_en" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpIpV4Enabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpIpV4Enabled = 'false'"!][!VAR "tcpip_ipv4_en" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "tcpip_ipv6_en" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV6General/TcpIpIpV6Enabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV6General/TcpIpIpV6Enabled = 'true'"!][!VAR "tcpip_ipv6_en" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "tcpip_icmpv4_en" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpIcmpEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpIcmpEnabled = 'true'"!][!VAR "tcpip_icmpv4_en" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "tcpip_arp_en" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpArpEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpArpEnabled = 'true'"!][!VAR "tcpip_arp_en" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "tcpip_autoip_en" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpAutoIpEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpAutoIpEnabled = 'true'"!][!VAR "tcpip_autoip_en" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "tcpip_dhcpv4_en" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpDhcpClientEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpDhcpClientEnabled = 'true'"!][!VAR "tcpip_dhcpv4_en" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "tcpip_dhcpv4srv_en" = "'STD_OFF'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpDhcpServerEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpDhcpServerEnabled = 'true'"!][!VAR "tcpip_dhcpv4srv_en" = "'STD_ON'"!][!ENDIF!][!//
  [!VAR "tcpip_soad_en" = "'STD_OFF'"!][!//
  [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpSocketOwnerConfig/TcpIpSocketOwner/*"!][!//
    [!IF "node:exists(TcpIpSocketOwnerUpperLayerType) and string(TcpIpSocketOwnerUpperLayerType) = 'SOAD'"!][!VAR "tcpip_soad_en" = "'STD_ON'"!][!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "tcpip_single_main" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpMainFunctionSplitEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpMainFunctionSplitEnabled = 'true'"!][!VAR "tcpip_single_main" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "tcpip_dem_present" = "'false'"!][!//
  [!IF "node:exists(as:modconf('Dem'))"!][!VAR "tcpip_dem_present" = "'true'"!][!ENDIF!][!//
  [!VAR "tcpip_ethif_addr_filter" = "'STD_ON'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpIpV4EthIfUpdatePhysAddrFilterApiEnabled) and as:modconf('TcpIp')/TcpIpGeneral/TcpIpIpV4General/TcpIpIpV4EthIfUpdatePhysAddrFilterApiEnabled = 'false'"!][!VAR "tcpip_ethif_addr_filter" = "'STD_OFF'"!][!ENDIF!][!//
  [!VAR "tcpip_lower_layer" = "'EthIf'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpLowerLayerName) and string(as:modconf('TcpIp')/TcpIpGeneral/TcpIpLowerLayerName) != ''"!][!VAR "tcpip_lower_layer" = "string(as:modconf('TcpIp')/TcpIpGeneral/TcpIpLowerLayerName)"!][!ENDIF!][!//
  [!VAR "tcpip_csm_pfx" = "'Csm'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpCsmAccessIndirectionPrefix) and string(as:modconf('TcpIp')/TcpIpGeneral/TcpIpCsmAccessIndirectionPrefix) != ''"!][!VAR "tcpip_csm_pfx" = "string(as:modconf('TcpIp')/TcpIpGeneral/TcpIpCsmAccessIndirectionPrefix)"!][!ENDIF!][!//
  [!// TCP options
  [!VAR "tcpip_tcp_keepalive" = "'STD_OFF'"!][!//
  [!VAR "tcpip_tcp_nagle" = "'STD_OFF'"!][!//
  [!VAR "tcpip_tcp_ooo" = "'STD_OFF'"!][!//
  [!VAR "tcpip_tcp_user_to" = "'STD_OFF'"!][!//
  [!VAR "tcpip_tcp_ts" = "'STD_OFF'"!][!//
  [!VAR "tcpip_tcp_sack" = "'STD_OFF'"!][!//
  [!VAR "tcpip_tcp_cc" = "'STD_OFF'"!][!//
  [!IF "$tcpip_tcp_en = 'STD_ON' and node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig)"!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpKeepAliveEnabled) and as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpKeepAliveEnabled = 'true'"!][!VAR "tcpip_tcp_keepalive" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpNagleEnabled) and as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpNagleEnabled = 'true'"!][!VAR "tcpip_tcp_nagle" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpOutOfOrderRxSupport) and as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpOutOfOrderRxSupport = 'true'"!][!VAR "tcpip_tcp_ooo" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpUserTimeoutOptionSupport) and as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpUserTimeoutOptionSupport = 'true'"!][!VAR "tcpip_tcp_user_to" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpTimeStampOptionSupport) and as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpTimeStampOptionSupport = 'true'"!][!VAR "tcpip_tcp_ts" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpSackOptionSupport) and as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpSackOptionSupport = 'true'"!][!VAR "tcpip_tcp_sack" = "'STD_ON'"!][!ENDIF!][!//
    [!IF "(node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpCongestionAvoidanceEnabled) and as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpCongestionAvoidanceEnabled = 'true') or (node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpSlowStartEnabled) and as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpSlowStartEnabled = 'true')"!][!VAR "tcpip_tcp_cc" = "'STD_ON'"!][!ENDIF!][!//
  [!ENDIF!][!//
  [!// Period ms
  [!VAR "tcpip_period_sec" = "0.005"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpMainFunctionPeriod)"!][!//
    [!VAR "tcpip_period_sec" = "number(as:modconf('TcpIp')/TcpIpGeneral/TcpIpMainFunctionPeriod)"!][!//
  [!ENDIF!][!//
  [!VAR "tcpip_period_ms" = "num:i($tcpip_period_sec * 1000.0 + 0.5)"!][!//
  [!// Socket counts & dynamic SocketIdType
  [!VAR "tcpip_udp_sock_max" = "0"!][!//
  [!IF "$tcpip_udp_en = 'STD_ON' and node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpUdpSocketMax)"!][!//
    [!VAR "tcpip_udp_sock_max" = "num:i(as:modconf('TcpIp')/TcpIpGeneral/TcpIpUdpSocketMax)"!][!//
  [!ENDIF!][!//
  [!VAR "tcpip_tcp_sock_max" = "0"!][!//
  [!IF "$tcpip_tcp_en = 'STD_ON' and node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpTcpSocketMax)"!][!//
    [!VAR "tcpip_tcp_sock_max" = "num:i(as:modconf('TcpIp')/TcpIpGeneral/TcpIpTcpSocketMax)"!][!//
  [!ENDIF!][!//
  [!VAR "tcpip_user_sock_cnt" = "num:i($tcpip_udp_sock_max + $tcpip_tcp_sock_max)"!][!//
  [!IF "$tcpip_user_sock_cnt > 250"!][!//
    [!VAR "tcpip_sock_id_type" = "'uint16'"!][!//
    [!VAR "tcpip_sock_id_inv" = "'0xFFFFU'"!][!//
  [!ELSE!][!//
    [!VAR "tcpip_sock_id_type" = "'uint8'"!][!//
    [!VAR "tcpip_sock_id_inv" = "'0xFFU'"!][!//
  [!ENDIF!][!//
  [!// Internal IPv4 sockets: [user UDP/TCP] + [TCP-RST if TCP] + [ICMPv4 if ICMP] + [DHCP if DHCPv4]
  [!VAR "tcpip_rst_sock_cnt" = "0"!][!IF "$tcpip_tcp_en = 'STD_ON'"!][!VAR "tcpip_rst_sock_cnt" = "1"!][!ENDIF!][!//
  [!VAR "tcpip_icmp_sock_cnt" = "0"!][!IF "$tcpip_icmpv4_en = 'STD_ON'"!][!VAR "tcpip_icmp_sock_cnt" = "1"!][!ENDIF!][!//
  [!VAR "tcpip_dhcp_sock_cnt" = "0"!][!IF "$tcpip_dhcpv4_en = 'STD_ON'"!][!VAR "tcpip_dhcp_sock_cnt" = "1"!][!ENDIF!][!//
  [!VAR "tcpip_ipv4_sock_total" = "num:i($tcpip_user_sock_cnt + $tcpip_rst_sock_cnt + $tcpip_icmp_sock_cnt + $tcpip_dhcp_sock_cnt)"!][!//
  [!// Random number callback
  [!VAR "tcpip_rand_fn" = "'NULL_PTR'"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpRandNoFct) and string(as:modconf('TcpIp')/TcpIpGeneral/TcpIpRandNoFct) != ''"!][!//
    [!VAR "tcpip_rand_fn" = "string(as:modconf('TcpIp')/TcpIpGeneral/TcpIpRandNoFct)"!][!//
  [!ENDIF!][!//
  [!VAR "tcpip_rand_hdr" = "''"!][!//
  [!IF "node:exists(as:modconf('TcpIp')/TcpIpGeneral/TcpIpRandNoFctIncludeFile) and string(as:modconf('TcpIp')/TcpIpGeneral/TcpIpRandNoFctIncludeFile) != ''"!][!//
    [!VAR "tcpip_rand_hdr" = "string(as:modconf('TcpIp')/TcpIpGeneral/TcpIpRandNoFctIncludeFile)"!][!//
  [!ENDIF!][!//
  [!// Counts of controllers, local addresses, owners, ARP, etc.
  [!VAR "tcpip_ctrl_cnt" = "0"!][!//
  [!VAR "tcpip_min_mtu" = "1500"!][!//
  [!VAR "tcpip_min_buf_payload" = "1500"!][!//
  [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpCtrl/*"!][!//
    [!VAR "tcpip_ctrl_cnt" = "num:i($tcpip_ctrl_cnt + 1)"!][!//
    [!IF "node:exists(TcpIpEthIfCtrlRef)"!][!//
      [!CALL "TcpIp_LastSegment", "p_path" = "string(TcpIpEthIfCtrlRef)"!][!//
      [!VAR "eic_name" = "$tcpip_last_seg"!][!//
      [!IF "node:exists(as:modconf('EthIf'))"!][!//
        [!LOOP "as:modconf('EthIf')/EthIfConfigSet/EthIfController/*"!][!//
          [!IF "node:name(.) = $eic_name"!][!//
            [!IF "node:exists(EthIfCtrlMtu) and num:i(EthIfCtrlMtu) < $tcpip_min_mtu"!][!//
              [!VAR "tcpip_min_mtu" = "num:i(EthIfCtrlMtu)"!][!//
            [!ENDIF!][!//
            [!VAR "vlan_overhead" = "0"!][!//
            [!IF "node:exists(EthIfEnableVLAN) and EthIfEnableVLAN = 'true'"!][!VAR "vlan_overhead" = "4"!][!ENDIF!][!//
            [!IF "node:exists(as:modconf('Eth_Wrapper'))"!][!//
              [!LOOP "as:modconf('Eth_Wrapper')/EthConfigSet/EthCtrlConfig/*"!][!//
                [!IF "node:exists(EthCtrlTxBufLenByte)"!][!//
                  [!VAR "pl" = "num:i(num:i(EthCtrlTxBufLenByte) - 18 - $vlan_overhead)"!][!//
                  [!IF "$pl < $tcpip_min_buf_payload"!][!VAR "tcpip_min_buf_payload" = "$pl"!][!ENDIF!][!//
                [!ENDIF!][!//
              [!ENDLOOP!][!//
            [!ENDIF!][!//
          [!ENDIF!][!//
        [!ENDLOOP!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "tcpip_mss_base" = "$tcpip_min_mtu"!][!//
  [!IF "$tcpip_min_buf_payload < $tcpip_mss_base"!][!VAR "tcpip_mss_base" = "$tcpip_min_buf_payload"!][!ENDIF!][!//
  [!VAR "tcpip_tcp_mss" = "num:i($tcpip_mss_base - 40)"!][!//
  [!// EthTxBufTotal sum for Buf2TxReqMap
  [!VAR "tcpip_tx_buf_total" = "0"!][!//
  [!IF "node:exists(as:modconf('Eth_Wrapper'))"!][!//
    [!LOOP "as:modconf('Eth_Wrapper')/EthConfigSet/EthCtrlConfig/*"!][!//
      [!IF "node:exists(EthTxBufTotal)"!][!VAR "tcpip_tx_buf_total" = "num:i($tcpip_tx_buf_total + num:i(EthTxBufTotal))"!][!ENDIF!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!IF "$tcpip_tx_buf_total = 0"!][!VAR "tcpip_tx_buf_total" = "num:i($tcpip_ctrl_cnt * 2)"!][!ENDIF!][!//
  [!// Counts for LocalAddr, UnicastAddr, MulticastAddr, SocketOwner
  [!VAR "tcpip_local_addr_cnt" = "0"!][!//
  [!VAR "tcpip_unicast_cnt" = "0"!][!//
  [!VAR "tcpip_def_unicast_cnt" = "0"!][!//
  [!VAR "tcpip_mcast_cnt" = "0"!][!//
  [!VAR "tcpip_def_mcast_cnt" = "0"!][!//
  [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpLocalAddr/*"!][!//
    [!VAR "tcpip_local_addr_cnt" = "num:i($tcpip_local_addr_cnt + 1)"!][!//
    [!IF "string(TcpIpAddressType) = 'TCPIP_UNICAST'"!][!//
      [!VAR "tcpip_unicast_cnt" = "num:i($tcpip_unicast_cnt + 1)"!][!//
      [!IF "node:exists(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) and string(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) != ''"!][!//
        [!VAR "tcpip_def_unicast_cnt" = "num:i($tcpip_def_unicast_cnt + 1)"!][!//
      [!ENDIF!][!//
    [!ELSEIF "string(TcpIpAddressType) = 'TCPIP_MULTICAST'"!][!//
      [!VAR "tcpip_mcast_cnt" = "num:i($tcpip_mcast_cnt + 1)"!][!//
      [!IF "node:exists(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) and string(TcpIpStaticIpAddressConfig/TcpIpStaticIpAddress) != ''"!][!//
        [!VAR "tcpip_def_mcast_cnt" = "num:i($tcpip_def_mcast_cnt + 1)"!][!//
      [!ENDIF!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "tcpip_owner_cnt" = "0"!][!//
  [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpSocketOwnerConfig/TcpIpSocketOwner/*"!][!//
    [!VAR "tcpip_owner_cnt" = "num:i($tcpip_owner_cnt + 1)"!][!//
  [!ENDLOOP!][!//
  [!// ARP / StaticArp / GratArp
  [!VAR "tcpip_arp_cfg_cnt" = "0"!][!//
  [!VAR "tcpip_arp_tbl_total" = "0"!][!//
  [!VAR "tcpip_grat_arp_cnt" = "0"!][!//
  [!VAR "tcpip_static_arp_tbl_cnt" = "0"!][!//
  [!VAR "tcpip_static_arp_entry_cnt" = "0"!][!//
  [!IF "$tcpip_arp_en = 'STD_ON' and node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig)"!][!//
    [!VAR "tcpip_arp_cfg_cnt" = "1"!][!//
    [!VAR "arp_sz" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpTableSizeMax)"!][!//
    [!VAR "tcpip_arp_tbl_total" = "num:i($arp_sz * $tcpip_ctrl_cnt)"!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpNumGratuitousARPonStartup) and num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpArpConfig/TcpIpArpNumGratuitousARPonStartup) > 0"!][!//
      [!VAR "tcpip_grat_arp_cnt" = "$tcpip_ctrl_cnt"!][!//
    [!ENDIF!][!//
    [!LOOP "as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpStaticArpTable/*"!][!//
      [!VAR "tcpip_static_arp_tbl_cnt" = "num:i($tcpip_static_arp_tbl_cnt + 1)"!][!//
      [!LOOP "TcpIpStaticArpEntry/*"!][!//
        [!VAR "tcpip_static_arp_entry_cnt" = "num:i($tcpip_static_arp_entry_cnt + 1)"!][!//
      [!ENDLOOP!][!//
    [!ENDLOOP!][!//
  [!ENDIF!][!//
  [!// ICMP echo reply buffer
  [!VAR "tcpip_icmp_echo_len" = "0"!][!//
  [!VAR "tcpip_icmp_ttl" = "64"!][!//
  [!IF "$tcpip_icmpv4_en = 'STD_ON' and node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpIcmpConfig)"!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpIcmpConfig/TcpIpIcmpEchoReplyMaxLen)"!][!//
      [!VAR "tcpip_icmp_echo_len" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpIcmpConfig/TcpIpIcmpEchoReplyMaxLen)"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpIcmpConfig/TcpIpIcmpTtl)"!][!//
      [!VAR "tcpip_icmp_ttl" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpIpConfig/TcpIpIpV4Config/TcpIpIcmpConfig/TcpIpIcmpTtl)"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!VAR "tcpip_icmp_data_total" = "num:i($tcpip_icmp_echo_len * $tcpip_ctrl_cnt)"!][!//
  [!// TCP buffers, RST queue, OOO queue, Retry queue
  [!VAR "tcpip_tcp_rx_buf_sz" = "0"!][!//
  [!VAR "tcpip_tcp_tx_buf_sz" = "0"!][!//
  [!VAR "tcpip_tcp_rst_q_sz" = "0"!][!//
  [!VAR "tcpip_tcp_retry_q_sz" = "0"!][!//
  [!VAR "tcpip_tcp_ooo_avg" = "0"!][!//
  [!VAR "tcpip_tcp_ooo_max" = "0"!][!//
  [!VAR "tcpip_tcp_ooo_total" = "0"!][!//
  [!VAR "tcpip_tcp_retry_total" = "0"!][!//
  [!IF "$tcpip_tcp_en = 'STD_ON' and node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig)"!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpSocketBuffer/TcpIpTcpSocketRxBufferSize)"!][!//
      [!VAR "tcpip_tcp_rx_buf_sz" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpSocketBuffer/TcpIpTcpSocketRxBufferSize)"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpSocketBuffer/TcpIpTcpSocketTxBufferSize)"!][!//
      [!VAR "tcpip_tcp_tx_buf_sz" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpSocketBuffer/TcpIpTcpSocketTxBufferSize)"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpTxResetQueueSize)"!][!//
      [!VAR "tcpip_tcp_rst_q_sz" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpTxResetQueueSize)"!][!//
    [!ENDIF!][!//
    [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpTxRetryQueueSize)"!][!//
      [!VAR "tcpip_tcp_retry_q_sz" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpTxRetryQueueSize)"!][!//
    [!ENDIF!][!//
    [!VAR "tcpip_tcp_retry_total" = "num:i($tcpip_tcp_retry_q_sz * $tcpip_tcp_sock_max)"!][!//
    [!IF "$tcpip_tcp_ooo = 'STD_ON'"!][!//
      [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpAvgNumOooSegsPerSocket)"!][!//
        [!VAR "tcpip_tcp_ooo_avg" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpAvgNumOooSegsPerSocket)"!][!//
      [!ENDIF!][!//
      [!IF "node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpMaxNumOooSegsPerSocket)"!][!//
        [!VAR "tcpip_tcp_ooo_max" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpTcpConfig/TcpIpTcpMaxNumOooSegsPerSocket)"!][!//
      [!ENDIF!][!//
      [!VAR "tcpip_tcp_ooo_total" = "num:i($tcpip_tcp_ooo_avg * $tcpip_tcp_sock_max)"!][!//
    [!ENDIF!][!//
  [!ENDIF!][!//
  [!// UDP retry queue
  [!VAR "tcpip_udp_retry_q_sz" = "0"!][!//
  [!IF "$tcpip_udp_en = 'STD_ON' and node:exists(as:modconf('TcpIp')/TcpIpConfig/TcpIpUdpConfig/TcpIpUdpTxRetryQueueSize)"!][!//
    [!VAR "tcpip_udp_retry_q_sz" = "num:i(as:modconf('TcpIp')/TcpIpConfig/TcpIpUdpConfig/TcpIpUdpTxRetryQueueSize)"!][!//
  [!ENDIF!][!//
  [!// AutoIp count
  [!VAR "tcpip_autoip_cfg_cnt" = "0"!][!//
  [!IF "$tcpip_autoip_en = 'STD_ON'"!][!VAR "tcpip_autoip_cfg_cnt" = "1"!][!ENDIF!][!//
  [!// DhcpV4 count
  [!VAR "tcpip_dhcp_cfg_cnt" = "0"!][!//
  [!IF "$tcpip_dhcpv4_en = 'STD_ON'"!][!VAR "tcpip_dhcp_cfg_cnt" = "1"!][!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
