[!MACRO "EthIf_EmitGenTypesBody"!][!//
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA TYPES AND STRUCTURES (NOT COMSTACKLIB GENERATED)
**********************************************************************************************************************/
/**
  \defgroup  EthIfPCNonComStackLibTypes  EthIf Non ComStackLib Types (PRE_COMPILE)
  \brief  These type definitions are provided by the EthIf itself.
  \{
*/
/**   \brief  enumeration type definition for initialization states of EthIf controller */
typedef enum EthIf_EthIfCtrlInitStateEnum
{
  ETHIF_ETHIFCTRL_INIT_STATE_UNINIT = 0, /**< EthIf controller is in uninitialized state */
  ETHIF_ETHIFCTRL_INIT_STATE_INIT   = 1  /**< EthIf controller is in initialized state */
} EthIf_EthIfCtrlInitStateType;

/**   \brief  enumeration type definition for link state of EthIf controller */
typedef enum EthIf_EthIfCtrlLinkStateEnum
{
  ETHIF_ETHIFCTRL_LINK_STATE_NO_LINK          = 0, /**< EthIf controller has no link */
  ETHIF_ETHIFCTRL_LINK_STATE_LINK_CHANGE_DOWN = 1, /**< EthIf controller has a link change from up to down */
  ETHIF_ETHIFCTRL_LINK_STATE_LINK_CHANGE_UP   = 2, /**< EthIf controller has a link change from down to up */
  ETHIF_ETHIFCTRL_LINK_STATE_LINK             = 3  /**< EthIf controller has link */
} EthIf_EthIfCtrlLinkStateType;

/**   \brief  enumeration type definition for link state of EthIf port group */
typedef enum EthIf_PortGroupLinkStateEnum
{
  ETHIF_PORTGROUP_LINK_STATE_NO_LINK          = 0, /**< EthIf port group has no link */
  ETHIF_PORTGROUP_LINK_STATE_LINK_CHANGE_DOWN = 1, /**< EthIf port group has a link change from up to down */
  ETHIF_PORTGROUP_LINK_STATE_LINK_CHANGE_UP   = 2, /**< EthIf port group has a link change from down to up */
  ETHIF_PORTGROUP_LINK_STATE_LINK             = 3  /**< EthIf port group has link */
} EthIf_PortGroupLinkStateType;

/**   \brief  enumeration type definition for link state of EthIf physical elements */
typedef enum EthIf_PhyElemLinkStateEnum
{
  ETHIF_PHYELEM_LINK_STATE_DOWN       = 0, /**< Physical element is down */
  ETHIF_PHYELEM_LINK_STATE_PHY_ACTIVE = 1, /**< Physical element is up and link change is reported to mka */
  ETHIF_PHYELEM_LINK_STATE_ACTIVE     = 2  /**< Physical element is up */
} EthIf_PhyElemLinkStateType;

/**   \brief  the invalid VLAN ID */
# define ETHIF_INV_VLAN_ID  (4095u)

/**   \brief  flags for usage of EthIf_SwtTsPRocFlagsType */
# define ETHIF_SWT_TIMESTAMP_PROC_FLAG_INGRESS_TS_PENDING  (0x01U)
# define ETHIF_SWT_TIMESTAMP_PROC_FLAG_EGRESS_TS_PENDING   (0x02U)

/**   \brief  pointer type definition for internal usage of Eth buffers */
typedef P2VAR(uint8, TYPEDEF, ETHIF_APPL_VAR) EthIf_FrameBufferPtrType;

/**   \brief  bit-field type definition for Ethernet switch timestamp handling */
typedef uint8 EthIf_SwtTsProcFlagsType;

/**   \brief  Ethernet header information on VLAN level */
typedef struct
{
  P2CONST(uint8, TYPEDEF, ETHIF_APPL_DATA) DstMacAddrPtr;  /**< Destination MAC address contained in Ethernet header */
  P2CONST(uint8, TYPEDEF, ETHIF_APPL_DATA) SrcMacAddrPtr;  /**< Source MAC address contained in Ethernet header */
          Eth_FrameType                     EtherType;     /**< EtherType contained in Ethernet header */
          uint16                            VlanId;        /**< VLAN ID contained in VLAN tag of Ethernet header - if not VLAN tagged it holds ETHIF_INV_VLAN_ID */
          uint8                             Priority;      /**< VLAN PCP contained in VLAN tag of Ethernet header - only valid if VlanId is not equal ETHIF_INV_VLAN_ID */
} EthIf_FrameHdrType;

 /* Signal Quality Signal Type */
 typedef struct sEthIf_SignalQualityResultType
{
  uint32 HighestSignalQuality;  /**< The highest signal quality of a link since last clear */
  uint32 LowestSignalQuality;  /**< The lowest link signal quality of a link since last clear */
  uint32 ActualSignalQuality;  /**< The actual signal quality */
}EthIf_SignalQualityResultType;

/* Function pointer type definitions for Ethernet Controller */
/**   \brief  function pointer type definition for Eth_ControllerInit() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthCtrlInitFctPtrType)(uint8, uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_SetControllerMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSetCtrlModeFctPtrType)(uint8, Eth_ModeType); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetControllerMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetCtrlModeFctPtrType)(uint8, P2VAR(Eth_ModeType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_SetPhysAddr() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_EthSetPhysAddrFctPtrType)(uint8, P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetPhysAddr() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_EthGetPhysAddrFctPtrType)(uint8, P2VAR(uint8, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_UpdatePhysAddrFilter() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthUpdatePhysAddrFilterFctPtrType)(uint8, P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA), Eth_FilterActionType); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_ProvideTxBuffer() */
typedef P2FUNC(BufReq_ReturnType, ETHIF_APPL_CODE, EthIf_EthProvideTxBufferFctPtrType)(uint8, P2VAR(uint8, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(P2VAR(Eth_DataType, AUTOMATIC, ETHIF_APPL_DATA), AUTOMATIC, ETHIF_APPL_DATA), P2VAR(uint16, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_ProvideExtTxBuffer() */
typedef P2FUNC(BufReq_ReturnType, ETHIF_APPL_CODE, EthIf_EthProvideExtTxBufferFctPtrType)(uint8, P2VAR(uint8, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(P2VAR(Eth_DataType, AUTOMATIC, ETHIF_APPL_DATA), AUTOMATIC, ETHIF_APPL_DATA), P2VAR(uint16, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for pre-migration Eth_ReleaseRxBuffer() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthReleaseRxBufferFctPtrType)(uint8, P2VAR(Eth_DataType, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetTxHeaderPtr() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetTxHeaderPtrFctPtrType)(uint8, uint8, P2VAR(P2VAR(Eth_DataType, AUTOMATIC, ETHIF_APPL_DATA), AUTOMATIC, ETHIF_APPL_DATA), P2VAR(uint16, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetRxHeaderPtr() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetRxHeaderPtrFctPtrType)(uint8, P2VAR(P2VAR(Eth_DataType, AUTOMATIC, ETHIF_APPL_DATA), AUTOMATIC, ETHIF_APPL_DATA), P2VAR(uint16, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_Transmit() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTransmitFctPtrType)(uint8, uint8, Eth_FrameType, boolean, uint16, P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_VTransmit() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthVTransmitFctPtrType)(uint8, uint8, Eth_FrameType, boolean, uint16, P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA), P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_Receive() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_EthReceiveFctPtrType)(uint8, P2VAR(Eth_RxStatusType, AUTOMATIC, ETHIF_VAR_NO_INIT)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_TxConfirmation() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_EthTxConfFctPtrType)(uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetCurrentTime() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetCurrentTimeFctPtrType)(uint8, P2VAR(Eth_TimeStampType, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(Eth_TimestampQualityType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_EnableEgressTimeStamp() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthEnableEgressTimeStampFctPtrType)(uint8, uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetEgressTimeStamp() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetEgressTimeStampFctPtrType)(uint8, uint8, P2VAR(Eth_TimeStampType, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(Eth_TimestampQualityType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetIngressTimeStamp() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetIngressTimeStampFctPtrType)(uint8, P2VAR(Eth_DataType, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(Eth_TimeStampType, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(Eth_TimestampQualityType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_SetBandwidthLimit() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSetBandwidthLimitFctPtrType)(uint8, uint8, uint32); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetBandwidthLimit() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetBandwidthLimitFctPtrType)(uint8, uint8, P2VAR(uint32, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetTxStats() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetTxStatsFctPtrType)(uint8, P2VAR(Eth_TxStatsType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for Eth_GetRxStats() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetRxStatsFctPtrType)(uint8, P2VAR(Eth_RxStatsType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */


/**   \brief  function pointer type definition for Eth_GetSpiStatus() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthGetSpiStatusFctPtrType)(uint8, P2VAR(Eth_SpiStatusType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */


/* Function pointer type definitions for Ethernet Transceivers */
/**   \brief  function pointer type definition for EthTrcv_TransceiverInit() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvTrcvInitFctPtrType)(uint8, uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_SetTransceiverMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvSetTrcvModeFctPtrType)(uint8, EthTrcv_ModeType); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_GetTransceiverMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvGetTrcvModeFctPtrType)(uint8, P2VAR(EthTrcv_ModeType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_StartAutoNegotiation() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvStartAutoNegFctPtrType)(uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_GetLinkState() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvGetLinkStateFctPtrType)(uint8, P2VAR(EthTrcv_LinkStateType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_GetBaudRate() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvGetBaudRateFctPtrType)(uint8, P2VAR(EthTrcv_BaudRateType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_GetDuplexMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvGetDuplexModeFctPtrType)(uint8, P2VAR(EthTrcv_DuplexModeType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_SetTransceiverWakeupMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvSetTrcvWakeupModeFctPtrType)(uint8, EthTrcv_WakeupModeType); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_GetTransceiverWakeupMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvGetTrcvWakeupModeFctPtrType)(uint8, P2VAR(EthTrcv_WakeupModeType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */



/* Function pointer type definitions for Ethernet Switches */
/**   \brief  function pointer type definition for EthTrcv_CheckWakeup() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvCheckWakeupFctPtrType)(uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_SetPhyTxMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvSetPhyTxModeFctPtrType)(uint8, uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_GetPhySignalQuality() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvGetPhySignalQualityFctPtrType)(uint8, P2VAR(uint8, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_GetCableDiagnosticsResult() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvGetCableDiagnosticsResultFctPtrType)(uint8, P2VAR(EthTrcv_CableDiagResultType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_SetPhyTestMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvSetPhyTestModeFctPtrType)(uint8, uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_SetPhyLoopbackMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvSetPhyLoopbackModeFctPtrType)(uint8, uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthTrcv_RunCableDiagnostic() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthTrcvRunCableDiagnosticFctPtrType)(uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_SwitchInit() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtSwtInitFctPtrType)(uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_SetSwitchPortMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtSetSwtPortModeFctPtrType)(uint8, uint8, EthTrcv_ModeType); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetSwitchPortMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetSwtPortModeFctPtrType)(uint8, uint8, P2VAR(EthTrcv_ModeType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_StartSwitchPortAutoNegotiation() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtStartSwtPortAutoNegFctPtrType)(uint8, uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetLinkState() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetLinkStateFctPtrType)(uint8, uint8, P2VAR(EthTrcv_LinkStateType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetBaudRate() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetBaudRateFctPtrType)(uint8, uint8, P2VAR(EthTrcv_BaudRateType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetDuplexMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetDuplexModeFctPtrType)(uint8, uint8, P2VAR(EthTrcv_DuplexModeType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetPortMacAddr() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetPortMacAddrFctPtrType)(P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA), P2VAR(uint8, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(uint8, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetPortSignalQuality() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetPortSignalQualityFctPtrType)(uint8, uint8, P2VAR(uint32, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_RunPortCableDiagnostic() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtRunPortCableDiagnosticFctPtrType)(uint8, uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetPortCableDiagnosticsResult() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetPortCableDiagnosticsResultFctPtrType)(uint8, uint8, P2VAR(EthTrcv_CableDiagResultType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetArlTable() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetArlTableFctPtrType)(uint8, P2VAR(uint32, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(EthSwt_MacVlanType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetBufferLevel() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetBufferLevelFctPtrType)(uint8, P2VAR(uint32, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetDropCount() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetDropCountFctPtrType)(uint8, P2VAR(uint16, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(uint32, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_EnableVlan() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtEnableVlanFctPtrType)(uint8, uint8, uint16, boolean); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_StoreConfiguration() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtStoreConfigFctPtrType)(uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_ResetConfiguration() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtResetConfigFctPtrType)(uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_SetMacLearningMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtSetMacLearningModeFctPtrType)(uint8, uint8, EthSwt_MacLearningType); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetMacLearningMode() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetMacLearningModeFctPtrType)(uint8, uint8, P2VAR(EthSwt_MacLearningType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_SetMgmtInfo() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtSetSwtMgmtInfoFctPtrType)(uint8, Eth_BufIdxType, P2CONST(EthSwt_MgmtInfoType, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetRxMgmtObject() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetRxMgmtObjectFctPtrType)(uint8, P2VAR(Eth_DataType, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(P2VAR(EthSwt_MgmtObjectType, AUTOMATIC, ETHIF_APPL_VAR), AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_GetTxMgmtObject() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtGetTxMgmtObjectFctPtrType)(uint8, Eth_BufIdxType, P2VAR(P2VAR(EthSwt_MgmtObjectType, AUTOMATIC, ETHIF_APPL_VAR), AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_PortEnableTimeStamp() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtPortEnableTimeStampFctPtrType)(uint8, Eth_BufIdxType, P2VAR(EthSwt_MgmtInfoType, AUTOMATIC, ETHIF_APPL_VAR)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_UpdateMCastPortAssignment() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtUpdateMCastPortAssignmentFctPtrType)(uint8, uint8, P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA), EthSwt_MCastPortAssignActionType); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_SetCorrectionTime() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtSetCorrectionTimeFctPtrType)(uint8, P2CONST(Eth_TimeIntDiffType, AUTOMATIC, ETHIF_APPL_DATA), P2CONST(float64, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_StartQbvSchedule() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtStartQbvScheduleFctPtrType)(uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for EthSwt_StopQbvSchedule() */
typedef P2FUNC(Std_ReturnType,    ETHIF_APPL_CODE, EthIf_EthSwtStopQbvScheduleFctPtrType)(uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for <User>_RxIndication() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_RxIndFctPtrType)(uint8, uint16, boolean, P2VAR(uint8, AUTOMATIC, ETHIF_APPL_VAR), P2VAR(uint8, AUTOMATIC, ETHIF_APPL_VAR), uint16); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for <User>_TxConfirmation() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_TxConfFctPtrType)(uint8, uint8); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for <User>_TrcvLinkStateChg() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_LinkStateChgIndFctPtrType)(uint8, EthTrcv_LinkStateType); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for <User>_MgmtInfoIndication() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_MgmtInfoIndFctPtrType)(uint8, P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA), P2CONST(EthSwt_MgmtInfoType, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for <User>_IngressTimeStampIndication() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_IngressTsIndFctPtrType)(uint8, P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA), P2CONST(EthSwt_MgmtInfoType, AUTOMATIC, ETHIF_APPL_DATA), P2CONST(Eth_TimeStampType, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */

/**   \brief  function pointer type definition for <User>_EgressTimeStampIndication() */
typedef P2FUNC(void,              ETHIF_APPL_CODE, EthIf_EgressTsIndFctPtrType)(uint8, P2CONST(uint8, AUTOMATIC, ETHIF_APPL_DATA), P2CONST(EthSwt_MgmtInfoType, AUTOMATIC, ETHIF_APPL_DATA), P2CONST(Eth_TimeStampType, AUTOMATIC, ETHIF_APPL_DATA)); /* PRQA S 1336 */ /* MD_EthIf_1336 */


/**
  \}
*/

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  EthIfPCDataSwitches  EthIf Data Switches  (PRE_COMPILE)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
#define ETHIF_ETHCTRL                                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHDRVAPIIDXOFETHCTRL                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SNVOFETHCTRL                                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONTEXTENDIDXOFETHCTRL                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONTEXTSTARTIDXOFETHCTRL                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLINITCNT                                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLMODECNT                                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLRXFRAMECNT                                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLSTATE                                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHDRVAPI                                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_CTRLINITOFETHDRVAPI                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ENABLEEGRESSTIMESTAMPOFETHDRVAPI                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETBANDWIDTHLIMITOFETHDRVAPI                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETCTRLMODEOFETHDRVAPI                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETCURRENTTIMEOFETHDRVAPI                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETCURRENTTIMETUPLEOFETHDRVAPI                                                        STD_OFF  /**< Deactivateable: 'EthIf_EthDrvApi.GetCurrentTimeTuple' Reason: 'EthIf PHC support is disabled' */
#define ETHIF_GETEGRESSTIMESTAMPOFETHDRVAPI                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETINGRESSTIMESTAMPOFETHDRVAPI                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETPHCTIMEOFETHDRVAPI                                                                 STD_OFF  /**< Deactivateable: 'EthIf_EthDrvApi.GetPhcTime' Reason: 'EthIf PHC support is disabled' */
#define ETHIF_GETPHYSADDROFETHDRVAPI                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETRXHEADERPTROFETHDRVAPI                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETRXSTATSOFETHDRVAPI                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETSPISTATUSOFETHDRVAPI                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETTXHEADERPTROFETHDRVAPI                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETTXSTATSOFETHDRVAPI                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PROVIDEEXTTXBUFFEROFETHDRVAPI                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PROVIDETXBUFFEROFETHDRVAPI                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RECEIVEOFETHDRVAPI                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RELEASERXBUFFEROFETHDRVAPI                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETBANDWIDTHLIMITOFETHDRVAPI                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETCTRLMODEOFETHDRVAPI                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETPHCCORRECTIONOFETHDRVAPI                                                           STD_OFF  /**< Deactivateable: 'EthIf_EthDrvApi.SetPhcCorrection' Reason: 'EthIf PHC support is disabled' */
#define ETHIF_SETPHCTIMEOFETHDRVAPI                                                                 STD_OFF  /**< Deactivateable: 'EthIf_EthDrvApi.SetPhcTime' Reason: 'EthIf PHC support is disabled' */
#define ETHIF_SETPHYSADDROFETHDRVAPI                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETPPSSIGNALMODEOFETHDRVAPI                                                           STD_OFF  /**< Deactivateable: 'EthIf_EthDrvApi.SetPpsSignalMode' Reason: 'EthIf PHC support is disabled' */
#define ETHIF_TRANSMITOFETHDRVAPI                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONFOFETHDRVAPI                                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_UPDATEPHYSADDRFILTEROFETHDRVAPI                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_VTRANSMITOFETHDRVAPI                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCLKUNIT                                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCLKUNITIDXOFETHIFCLKUNIT                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCLKUNITIDXOFETHIFCLKUNIT                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRL                                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLIDXOFETHIFCTRL                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFPHYSCTRLCFGIDXOFETHIFCTRL                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTDRVAPIIDXOFETHIFCTRL                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTDRVAPIUSEDOFETHIFCTRL                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GATEWAYDESTETHIFCTRLIDXIDXOFETHIFCTRL                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GATEWAYDESTETHIFCTRLIDXOFETHIFCTRL                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GATEWAYDESTETHIFCTRLIDXUSEDOFETHIFCTRL                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_LINKAGGRTHRESHOLDOFETHIFCTRL                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MACSECTYPEOFETHIFCTRL                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORRXDESTIDXIDXOFETHIFCTRL                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORRXDESTIDXOFETHIFCTRL                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORRXDESTIDXUSEDOFETHIFCTRL                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORTXDESTIDXIDXOFETHIFCTRL                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORTXDESTIDXOFETHIFCTRL                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORTXDESTIDXUSEDOFETHIFCTRL                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MTUOFETHIFCTRL                                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PHYSLAYERINITELEMSIDXOFETHIFCTRL                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PHYSLAYERMODEELEMSIDXOFETHIFCTRL                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SNVOFETHIFCTRL                                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TYPEOFETHIFCTRL                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_VLANIDOFETHIFCTRL                                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLINITSTATE                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLLINKCOUNT                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLLINKSTATE                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLMODE                                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFETHTRCVIND                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFPORTGROUPIND                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLRXSTATS                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_NUMRXBYTESOFETHIFCTRLRXSTATS                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_NUMRXPKTSOFETHIFCTRLRXSTATS                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLTXSTATS                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_NUMTXBYTESOFETHIFCTRLTXSTATS                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_NUMTXPKTSOFETHIFCTRLTXSTATS                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPDU                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPDUIDOFETHIFFRAMERXPDU                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_KEEPLOCALBUFFEROFETHIFFRAMERXPDU                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ULPDUIDOFETHIFFRAMERXPDU                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPDUSTATE                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_LINKEDRXPDUIDXOFETHIFFRAMERXPDUSTATE                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_STATEOFETHIFFRAMERXPDUSTATE                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPOOL                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLIDXOFETHIFFRAMERXPOOL                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLUSEDOFETHIFFRAMERXPOOL                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPDUENDIDXOFETHIFFRAMERXPOOL                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPDUSTARTIDXOFETHIFFRAMERXPOOL                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPDUUSEDOFETHIFFRAMERXPOOL                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPOOLIND                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPDU                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPDUIDOFETHIFFRAMETXPDU                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_KEEPLOCALBUFFEROFETHIFFRAMETXPDU                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ULPDUIDOFETHIFFRAMETXPDU                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPDUSTATE                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_LINKEDTXPDUIDXOFETHIFFRAMETXPDUSTATE                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_STATEOFETHIFFRAMETXPDUSTATE                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPOOLS                                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLIDXOFETHIFFRAMETXPOOLS                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLUSEDOFETHIFFRAMETXPOOLS                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPDUENDIDXOFETHIFFRAMETXPOOLS                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPDUSTARTIDXOFETHIFFRAMETXPOOLS                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPDUUSEDOFETHIFFRAMETXPOOLS                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_FRAMETXPRIORITYOFETHIFFRAMETXPOOLS                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPOOLSIND                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFMEASUREMENTDATA                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_DROPCTRLIDXOFETHIFMEASUREMENTDATA                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_UNKNOWNETHERTYPEOFETHIFMEASUREMENTDATA                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_VLANDOUBLETAGGEDOFETHIFMEASUREMENTDATA                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFPHYSCTRLCFG                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLIDXOFETHIFPHYSCTRLCFG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHDRVAPIIDXOFETHIFPHYSCTRLCFG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCLKUNITENDIDXOFETHIFPHYSCTRLCFG                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCLKUNITSTARTIDXOFETHIFPHYSCTRLCFG                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCLKUNITUSEDOFETHIFPHYSCTRLCFG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFPHYSCONTROLLERIDXOFETHIFPHYSCTRLCFG                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHPHCSUPPORTAVAILABLEOFETHIFPHYSCTRLCFG                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFSWTPORTGROUPSTATE                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWT                                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTDRVAPIIDXOFETHSWT                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTINETHSWTCONTEXTENDIDXOFETHSWT                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTINETHSWTCONTEXTSTARTIDXOFETHSWT                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTINETHSWTCONTEXTUSEDOFETHSWT                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SNVOFETHSWT                                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTDRV                                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTENDIDXOFETHSWTDRV                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTSTARTIDXOFETHSWTDRV                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTDRVAPI                                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ENABLEVLANOFETHSWTDRVAPI                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETARLTABLEOFETHSWTDRVAPI                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETBAUDRATEOFETHSWTDRVAPI                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETBUFFERLEVELOFETHSWTDRVAPI                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETCURRENTTIMETUPLEOFETHSWTDRVAPI                                                     STD_OFF  /**< Deactivateable: 'EthIf_EthSwtDrvApi.GetCurrentTimeTuple' Reason: 'EthIf PHC support is disabled' */
#define ETHIF_GETDROPCOUNTOFETHSWTDRVAPI                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETDUPLEXMODEOFETHSWTDRVAPI                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETLINKSTATEOFETHSWTDRVAPI                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETMACLEARNINGMODEOFETHSWTDRVAPI                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETPORTCABLEDIAGNOSTICSRESULTOFETHSWTDRVAPI                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETPORTMACADDROFETHSWTDRVAPI                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETPORTSIGNALQUALITYOFETHSWTDRVAPI                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETRXMGMTOBJECTOFETHSWTDRVAPI                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETSWTPORTMODEOFETHSWTDRVAPI                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETTXMGMTOBJECTOFETHSWTDRVAPI                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTENABLETIMESTAMPOFETHSWTDRVAPI                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RESETCONFIGOFETHSWTDRVAPI                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RUNPORTCABLEDIAGNOSTICOFETHSWTDRVAPI                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETCORRECTIONTIMEOFETHSWTDRVAPI                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETMACLEARNINGMODEOFETHSWTDRVAPI                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETSWTMGMTINFOOFETHSWTDRVAPI                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETSWTPORTMODEOFETHSWTDRVAPI                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_STARTQBVSCHEDULEOFETHSWTDRVAPI                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_STARTSWTPORTAUTONEGOFETHSWTDRVAPI                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_STOPQBVSCHEDULEOFETHSWTDRVAPI                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_STORECONFIGOFETHSWTDRVAPI                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SWTINITOFETHSWTDRVAPI                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_UPDATEMCASTPORTASSIGNMENTOFETHSWTDRVAPI                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTIND                                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTINITCNT                                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORT                                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTIDXOFETHSWTPORT                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTHOSTORUPLINKPORTIDXOFETHSWTPORT                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MACSECSECUREDOFETHSWTPORT                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MKAPAEIDXOFETHSWTPORT                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPINDENDIDXOFETHSWTPORT                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPINDSTARTIDXOFETHSWTPORT                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTROLEOFETHSWTPORT                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SNVOFETHSWTPORT                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTINETHSWTCONTEXT                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTIDXOFETHSWTPORTINETHSWTCONTEXT                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTUSEDOFETHSWTPORTINETHSWTCONTEXT                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTIND                                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTLINKSTATE                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTMODECNT                                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCV                                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFETHTRCVINDENDIDXOFETHTRCV                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFETHTRCVINDSTARTIDXOFETHTRCV                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFETHTRCVINDUSEDOFETHTRCV                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVDRVAPIIDXOFETHTRCV                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MACSECSECUREDOFETHTRCV                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MKAPAEIDXOFETHTRCV                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SNVOFETHTRCV                                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVDRVAPI                                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_CHECKWAKEUPOFETHTRCVDRVAPI                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETBAUDRATEOFETHTRCVDRVAPI                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETCABLEDIAGNOSTICSRESULTOFETHTRCVDRVAPI                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETDUPLEXMODEOFETHTRCVDRVAPI                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETLINKSTATEOFETHTRCVDRVAPI                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETPHYSIGNALQUALITYOFETHTRCVDRVAPI                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETTRCVMODEOFETHTRCVDRVAPI                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_GETTRCVWAKEUPMODEOFETHTRCVDRVAPI                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RUNCABLEDIAGNOSTICOFETHTRCVDRVAPI                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETPHYLOOPBACKMODEOFETHTRCVDRVAPI                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETPHYTESTMODEOFETHTRCVDRVAPI                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETPHYTXMODEOFETHTRCVDRVAPI                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETTRCVMODEOFETHTRCVDRVAPI                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SETTRCVWAKEUPMODEOFETHTRCVDRVAPI                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_STARTAUTONEGOFETHTRCVDRVAPI                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TRCVINITOFETHTRCVDRVAPI                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVINITCNT                                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVLINKSTATE                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVMODECNT                                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVSTATE                                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_EXPLICITBUFRELEASEFILTER                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLIDXOFEXPLICITBUFRELEASEFILTER                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_USERIDXOFEXPLICITBUFRELEASEFILTER                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_USERUSEDOFEXPLICITBUFRELEASEFILTER                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_FINALMAGICNUMBER                                                                      STD_OFF  /**< Deactivateable: 'EthIf_FinalMagicNumber' Reason: 'the module configuration does not support flashing of data.' */
#define ETHIF_GATEWAYSRCMACBLACKLIST                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MACADDROFGATEWAYSRCMACBLACKLIST                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_INITDATAHASHCODE                                                                      STD_OFF  /**< Deactivateable: 'EthIf_InitDataHashCode' Reason: 'the module configuration does not support flashing of data.' */
#define ETHIF_INITLOCKED                                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_LINKSTATECHGINDICATIONS                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_LINKSTATECHGMAINRELOAD                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MAINFUNCSTATEDECOUPLEFREQCNT                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MAXFRAMERXPERETHCTRL                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MAXTXBUFPERETHCTRL                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORDEST                                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLIDXOFMIRRORDEST                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_KEEPSRCMACENABLEDOFMIRRORDEST                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORTXINFO                                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_DESTETHTXBUFFERIDXOFMIRRORTXINFO                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_DESTPAYLOADPTROFMIRRORTXINFO                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLIDXOFMIRRORTXINFO                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_INFOVALIDOFMIRRORTXINFO                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SRCETHTXBUFFERIDXOFMIRRORTXINFO                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SRCPAYLOADPTROFMIRRORTXINFO                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_USEDOFMIRRORTXINFO                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MODECHANGELOCKED                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PDUUSER                                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPOOLINDENDIDXOFPDUUSER                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPOOLINDSTARTIDXOFPDUUSER                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPOOLINDUSEDOFPDUUSER                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPOOLSINDENDIDXOFPDUUSER                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPOOLSINDSTARTIDXOFPDUUSER                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPOOLSINDUSEDOFPDUUSER                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHERTYPEOFPDUUSER                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PHYSLAYERINITELEMS                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTINDENDIDXOFPHYSLAYERINITELEMS                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTINDSTARTIDXOFPHYSLAYERINITELEMS                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTINDUSEDOFPHYSLAYERINITELEMS                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVIDXOFPHYSLAYERINITELEMS                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVUSEDOFPHYSLAYERINITELEMS                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PHYSLAYERMODEELEMS                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVIDXOFPHYSLAYERMODEELEMS                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVUSEDOFPHYSLAYERMODEELEMS                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPIDXOFPHYSLAYERMODEELEMS                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPUSEDOFPHYSLAYERMODEELEMS                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUP                                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFPORTGROUPINDENDIDXOFPORTGROUP                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFPORTGROUPINDSTARTIDXOFPORTGROUP                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFPORTGROUPINDUSEDOFPORTGROUP                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTINDENDIDXOFPORTGROUP                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTINDSTARTIDXOFPORTGROUP                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_HOSTANDUPLINKPORTTHRESHOLDOFPORTGROUP                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_LAXLINKAGGREGATIONENABLEDOFPORTGROUP                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_LINKAGGRTHRESHOLDOFPORTGROUP                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_NOROLEPORTTHRESHOLDOFPORTGROUP                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SEMANTICOFPORTGROUP                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SNVOFPORTGROUP                                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPHOSTORUPLINKPORTROLELINKCOUNT                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPIND                                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPLAXLINKAGGREGATIONCOUNT                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPLINKSTATE                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPMODE                                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPNOROLELINKCOUNT                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTSIGNALQUALITYRESULT                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTSTARTUPACTIVETIMECOUNTER                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTSTARTUPACTIVETIMEFREQ                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTSTARTUPACTIVETIMERACTIVE                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RXINDICATIONS                                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RXINDICATIONSIND                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!]
#define ETHIF_SETCONTROLLERMODETIMEOUT                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
[!ENDIF!]
#define ETHIF_SIGNALQUALITYCHGMAINRELOAD                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIGNALQUALITYDECOUPLEFREQCNT                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIGNALQUALITYRESULT                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRL                                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRLINITCNT                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRLMODECNT                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRLRXFRAMECNT                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRLSTATE                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHDRVAPI                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCLKUNIT                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRL                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLINITSTATE                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLLINKCOUNT                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLLINKSTATE                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLMODE                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLOFETHTRCVIND                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLOFPORTGROUPIND                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLRXSTATS                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLTXSTATS                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMERXPDU                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMERXPDUSTATE                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMERXPOOL                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMERXPOOLIND                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMETXPDU                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMETXPDUSTATE                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMETXPOOLS                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMETXPOOLSIND                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFMEASUREMENTDATA                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFPHYSCTRLCFG                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFSWTPORTGROUPSTATE                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWT                                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTDRV                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTDRVAPI                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTIND                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTINITCNT                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORT                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORTINETHSWTCONTEXT                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORTIND                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORTLINKSTATE                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORTMODECNT                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCV                                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVDRVAPI                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVINITCNT                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVLINKSTATE                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVMODECNT                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVSTATE                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFEXPLICITBUFRELEASEFILTER                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFGATEWAYSRCMACBLACKLIST                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFLINKSTATECHGINDICATIONS                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFMIRRORDEST                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFMIRRORTXINFO                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPDUUSER                                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPHYSLAYERINITELEMS                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPHYSLAYERMODEELEMS                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUP                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPHOSTORUPLINKPORTROLELINKCOUNT                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPIND                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPLAXLINKAGGREGATIONCOUNT                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPLINKSTATE                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPMODE                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPNOROLELINKCOUNT                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTSIGNALQUALITYRESULT                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFRXINDICATIONS                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFRXINDICATIONSIND                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFSIGNALQUALITYRESULT                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFSRCMACADDRBUFFER                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFTXCONFIRMATIONS                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFTXCONFIRMATIONSIND                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFTXCONTEXT                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFUSER                                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFWAKEUPMAP                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SRCMACADDRBUFFER                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SRCMACOFSRCMACADDRBUFFER                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_VALIDOFSRCMACADDRBUFFER                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONFIRMATIONS                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONFIRMATIONSIND                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONTEXT                                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLIDXOFTXCONTEXT                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_FRAMEHDROFTXCONTEXT                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PAYLOADLENOFTXCONTEXT                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PAYLOADPTROFTXCONTEXT                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXPENDINGOFTXCONTEXT                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_USERIDXOFTXCONTEXT                                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_VALIDOFTXCONTEXT                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_USER                                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHERTYPEOFUSER                                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RXINDICATIONSINDENDIDXOFUSER                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RXINDICATIONSINDSTARTIDXOFUSER                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RXINDICATIONSINDUSEDOFUSER                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONFIRMATIONSINDENDIDXOFUSER                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONFIRMATIONSINDSTARTIDXOFUSER                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONFIRMATIONSINDUSEDOFUSER                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_WAKEUPMAP                                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVIDXOFWAKEUPMAP                                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_WAKEUPSOURCEOFWAKEUPMAP                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PCCONFIG                                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLINITCNTOFPCCONFIG                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLMODECNTOFPCCONFIG                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLOFPCCONFIG                                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLRXFRAMECNTOFPCCONFIG                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHCTRLSTATEOFPCCONFIG                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHDRVAPIOFPCCONFIG                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCLKUNITOFPCCONFIG                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLINITSTATEOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLLINKCOUNTOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLLINKSTATEOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLMODEOFPCCONFIG                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFETHTRCVINDOFPCCONFIG                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFPCCONFIG                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLOFPORTGROUPINDOFPCCONFIG                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLRXSTATSOFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFCTRLTXSTATSOFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPDUOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPDUSTATEOFPCCONFIG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPOOLINDOFPCCONFIG                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMERXPOOLOFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPDUOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPDUSTATEOFPCCONFIG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPOOLSINDOFPCCONFIG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFFRAMETXPOOLSOFPCCONFIG                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFMEASUREMENTDATAOFPCCONFIG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFPHYSCTRLCFGOFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHIFSWTPORTGROUPSTATEOFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTDRVAPIOFPCCONFIG                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTDRVOFPCCONFIG                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTINDOFPCCONFIG                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTINITCNTOFPCCONFIG                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTOFPCCONFIG                                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTINETHSWTCONTEXTOFPCCONFIG                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTINDOFPCCONFIG                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTLINKSTATEOFPCCONFIG                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTMODECNTOFPCCONFIG                                                           STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHSWTPORTOFPCCONFIG                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVDRVAPIOFPCCONFIG                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVINITCNTOFPCCONFIG                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVLINKSTATEOFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVMODECNTOFPCCONFIG                                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVOFPCCONFIG                                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_ETHTRCVSTATEOFPCCONFIG                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_EXPLICITBUFRELEASEFILTEROFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_FINALMAGICNUMBEROFPCCONFIG                                                            STD_OFF  /**< Deactivateable: 'EthIf_PCConfig.FinalMagicNumber' Reason: 'the module configuration does not support flashing of data.' */
#define ETHIF_GATEWAYSRCMACBLACKLISTOFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_INITDATAHASHCODEOFPCCONFIG                                                            STD_OFF  /**< Deactivateable: 'EthIf_PCConfig.InitDataHashCode' Reason: 'the module configuration does not support flashing of data.' */
#define ETHIF_INITLOCKEDOFPCCONFIG                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_LINKSTATECHGINDICATIONSOFPCCONFIG                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_LINKSTATECHGMAINRELOADOFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MAINFUNCSTATEDECOUPLEFREQCNTOFPCCONFIG                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MAXFRAMERXPERETHCTRLOFPCCONFIG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MAXTXBUFPERETHCTRLOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORDESTOFPCCONFIG                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MIRRORTXINFOOFPCCONFIG                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_MODECHANGELOCKEDOFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PDUUSEROFPCCONFIG                                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PHYSLAYERINITELEMSOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PHYSLAYERMODEELEMSOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPHOSTORUPLINKPORTROLELINKCOUNTOFPCCONFIG                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPINDOFPCCONFIG                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPLAXLINKAGGREGATIONCOUNTOFPCCONFIG                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPLINKSTATEOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPMODEOFPCCONFIG                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPNOROLELINKCOUNTOFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTGROUPOFPCCONFIG                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTSIGNALQUALITYRESULTOFPCCONFIG                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTSTARTUPACTIVETIMECOUNTEROFPCCONFIG                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTSTARTUPACTIVETIMEFREQOFPCCONFIG                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_PORTSTARTUPACTIVETIMERACTIVEOFPCCONFIG                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RXINDICATIONSINDOFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_RXINDICATIONSOFPCCONFIG                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!]
#define ETHIF_SETCONTROLLERMODETIMEOUTOFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
[!ENDIF!]
#define ETHIF_SIGNALQUALITYCHGMAINRELOADOFPCCONFIG                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIGNALQUALITYDECOUPLEFREQCNTOFPCCONFIG                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIGNALQUALITYRESULTOFPCCONFIG                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRLINITCNTOFPCCONFIG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRLMODECNTOFPCCONFIG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRLOFPCCONFIG                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRLRXFRAMECNTOFPCCONFIG                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHCTRLSTATEOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHDRVAPIOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCLKUNITOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLINITSTATEOFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLLINKCOUNTOFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLLINKSTATEOFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLMODEOFPCCONFIG                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLOFETHTRCVINDOFPCCONFIG                                                 STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLOFPORTGROUPINDOFPCCONFIG                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLRXSTATSOFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFCTRLTXSTATSOFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMERXPDUOFPCCONFIG                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMERXPDUSTATEOFPCCONFIG                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMERXPOOLINDOFPCCONFIG                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMERXPOOLOFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMETXPDUOFPCCONFIG                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMETXPDUSTATEOFPCCONFIG                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMETXPOOLSINDOFPCCONFIG                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFFRAMETXPOOLSOFPCCONFIG                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFMEASUREMENTDATAOFPCCONFIG                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFPHYSCTRLCFGOFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHIFSWTPORTGROUPSTATEOFPCCONFIG                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTDRVAPIOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTDRVOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTINDOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTINITCNTOFPCCONFIG                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTOFPCCONFIG                                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORTINETHSWTCONTEXTOFPCCONFIG                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORTINDOFPCCONFIG                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORTLINKSTATEOFPCCONFIG                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORTMODECNTOFPCCONFIG                                                     STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHSWTPORTOFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVDRVAPIOFPCCONFIG                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVINITCNTOFPCCONFIG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVLINKSTATEOFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVMODECNTOFPCCONFIG                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVOFPCCONFIG                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFETHTRCVSTATEOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFEXPLICITBUFRELEASEFILTEROFPCCONFIG                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFGATEWAYSRCMACBLACKLISTOFPCCONFIG                                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFLINKSTATECHGINDICATIONSOFPCCONFIG                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFMIRRORDESTOFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFMIRRORTXINFOOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPDUUSEROFPCCONFIG                                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPHYSLAYERINITELEMSOFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPHYSLAYERMODEELEMSOFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPHOSTORUPLINKPORTROLELINKCOUNTOFPCCONFIG                                STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPINDOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPLAXLINKAGGREGATIONCOUNTOFPCCONFIG                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPLINKSTATEOFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPMODEOFPCCONFIG                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPNOROLELINKCOUNTOFPCCONFIG                                              STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTGROUPOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFPORTSIGNALQUALITYRESULTOFPCCONFIG                                               STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFRXINDICATIONSINDOFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFRXINDICATIONSOFPCCONFIG                                                         STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFSIGNALQUALITYRESULTOFPCCONFIG                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFSRCMACADDRBUFFEROFPCCONFIG                                                      STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFTXCONFIRMATIONSINDOFPCCONFIG                                                    STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFTXCONFIRMATIONSOFPCCONFIG                                                       STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFTXCONTEXTOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFUSEROFPCCONFIG                                                                  STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SIZEOFWAKEUPMAPOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_SRCMACADDRBUFFEROFPCCONFIG                                                            STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONFIRMATIONSINDOFPCCONFIG                                                          STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONFIRMATIONSOFPCCONFIG                                                             STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_TXCONTEXTOFPCCONFIG                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_USEROFPCCONFIG                                                                        STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
#define ETHIF_WAKEUPMAPOFPCCONFIG                                                                   STD_ON  /**< This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available. */
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCMinNumericValueDefines  EthIf Min Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the minimum value in numerical based data.
  \{
*/ 
#define ETHIF_MIN_ETHCTRLINITCNT                                                                    0u
#define ETHIF_MIN_ETHCTRLMODECNT                                                                    0u
#define ETHIF_MIN_ETHCTRLRXFRAMECNT                                                                 0u
#define ETHIF_MIN_ETHIFCTRLLINKCOUNT                                                                0u
#define ETHIF_MIN_NUMRXBYTESOFETHIFCTRLRXSTATS                                                      0u
#define ETHIF_MIN_NUMRXPKTSOFETHIFCTRLRXSTATS                                                       0u
#define ETHIF_MIN_NUMTXBYTESOFETHIFCTRLTXSTATS                                                      0u
#define ETHIF_MIN_NUMTXPKTSOFETHIFCTRLTXSTATS                                                       0u
#define ETHIF_MIN_LINKEDRXPDUIDXOFETHIFFRAMERXPDUSTATE                                              0u
#define ETHIF_MIN_LINKEDTXPDUIDXOFETHIFFRAMETXPDUSTATE                                              0u
#define ETHIF_MIN_DROPCTRLIDXOFETHIFMEASUREMENTDATA                                                 0u
#define ETHIF_MIN_UNKNOWNETHERTYPEOFETHIFMEASUREMENTDATA                                            0u
#define ETHIF_MIN_VLANDOUBLETAGGEDOFETHIFMEASUREMENTDATA                                            0u
#define ETHIF_MIN_ETHSWTINITCNT                                                                     0u
#define ETHIF_MIN_ETHSWTPORTMODECNT                                                                 0u
#define ETHIF_MIN_ETHTRCVINITCNT                                                                    0u
#define ETHIF_MIN_ETHTRCVMODECNT                                                                    0u
#define ETHIF_MIN_MAINFUNCSTATEDECOUPLEFREQCNT                                                      0u
#define ETHIF_MIN_DESTETHTXBUFFERIDXOFMIRRORTXINFO                                                  0u
#define ETHIF_MIN_ETHIFCTRLIDXOFMIRRORTXINFO                                                        0u
#define ETHIF_MIN_SRCETHTXBUFFERIDXOFMIRRORTXINFO                                                   0u
#define ETHIF_MIN_PORTGROUPHOSTORUPLINKPORTROLELINKCOUNT                                            0u
#define ETHIF_MIN_PORTGROUPLAXLINKAGGREGATIONCOUNT                                                  0u
#define ETHIF_MIN_PORTGROUPNOROLELINKCOUNT                                                          0u
#define ETHIF_MIN_PORTSTARTUPACTIVETIMECOUNTER                                                      0u
#define ETHIF_MIN_SIGNALQUALITYDECOUPLEFREQCNT                                                      0u
#define ETHIF_MIN_ETHIFCTRLIDXOFTXCONTEXT                                                           0u
#define ETHIF_MIN_PAYLOADLENOFTXCONTEXT                                                             0u
#define ETHIF_MIN_USERIDXOFTXCONTEXT                                                                0u
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCMaxNumericValueDefines  EthIf Max Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the maximum value in numerical based data.
  \{
*/ 
#define ETHIF_MAX_ETHCTRLINITCNT                                                                    255u
#define ETHIF_MAX_ETHCTRLMODECNT                                                                    255u
#define ETHIF_MAX_ETHCTRLRXFRAMECNT                                                                 255u
#define ETHIF_MAX_ETHIFCTRLLINKCOUNT                                                                255u
#define ETHIF_MAX_NUMRXBYTESOFETHIFCTRLRXSTATS                                                      4294967295u
#define ETHIF_MAX_NUMRXPKTSOFETHIFCTRLRXSTATS                                                       4294967295u
#define ETHIF_MAX_NUMTXBYTESOFETHIFCTRLTXSTATS                                                      4294967295u
#define ETHIF_MAX_NUMTXPKTSOFETHIFCTRLTXSTATS                                                       4294967295u
#define ETHIF_MAX_LINKEDRXPDUIDXOFETHIFFRAMERXPDUSTATE                                              255u
#define ETHIF_MAX_LINKEDTXPDUIDXOFETHIFFRAMETXPDUSTATE                                              255u
#define ETHIF_MAX_DROPCTRLIDXOFETHIFMEASUREMENTDATA                                                 4294967295u
#define ETHIF_MAX_UNKNOWNETHERTYPEOFETHIFMEASUREMENTDATA                                            4294967295u
#define ETHIF_MAX_VLANDOUBLETAGGEDOFETHIFMEASUREMENTDATA                                            4294967295u
#define ETHIF_MAX_ETHSWTINITCNT                                                                     255u
#define ETHIF_MAX_ETHSWTPORTMODECNT                                                                 255u
#define ETHIF_MAX_ETHTRCVINITCNT                                                                    255u
#define ETHIF_MAX_ETHTRCVMODECNT                                                                    255u
#define ETHIF_MAX_MAINFUNCSTATEDECOUPLEFREQCNT                                                      65535u
#define ETHIF_MAX_DESTETHTXBUFFERIDXOFMIRRORTXINFO                                                  255u
#define ETHIF_MAX_ETHIFCTRLIDXOFMIRRORTXINFO                                                        255u
#define ETHIF_MAX_SRCETHTXBUFFERIDXOFMIRRORTXINFO                                                   255u
#define ETHIF_MAX_PORTGROUPHOSTORUPLINKPORTROLELINKCOUNT                                            255u
#define ETHIF_MAX_PORTGROUPLAXLINKAGGREGATIONCOUNT                                                  255u
#define ETHIF_MAX_PORTGROUPNOROLELINKCOUNT                                                          255u
#define ETHIF_MAX_PORTSTARTUPACTIVETIMECOUNTER                                                      65535u
#define ETHIF_MAX_SIGNALQUALITYDECOUPLEFREQCNT                                                      65535u
#define ETHIF_MAX_ETHIFCTRLIDXOFTXCONTEXT                                                           255u
#define ETHIF_MAX_PAYLOADLENOFTXCONTEXT                                                             65535u
#define ETHIF_MAX_USERIDXOFTXCONTEXT                                                                255u
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCNoReferenceDefines  EthIf No Reference Defines (PRE_COMPILE)
  \brief  These defines are used to indicate unused indexes in data relations.
  \{
*/ 
#define ETHIF_NO_ETHSWTDRVAPIIDXOFETHIFCTRL                                                         255u
#define ETHIF_NO_GATEWAYDESTETHIFCTRLIDXIDXOFETHIFCTRL                                              255u
#define ETHIF_NO_LINKAGGRTHRESHOLDOFETHIFCTRL                                                       255u
#define ETHIF_NO_MIRRORRXDESTIDXIDXOFETHIFCTRL                                                      255u
#define ETHIF_NO_MIRRORTXDESTIDXIDXOFETHIFCTRL                                                      255u
#define ETHIF_NO_MTUOFETHIFCTRL                                                                     65535u
#define ETHIF_NO_VLANIDOFETHIFCTRL                                                                  65535u
#define ETHIF_NO_ULPDUIDOFETHIFFRAMERXPDU                                                           255u
#define ETHIF_NO_LINKEDRXPDUIDXOFETHIFFRAMERXPDUSTATE                                               255u
#define ETHIF_NO_ETHIFCTRLIDXOFETHIFFRAMERXPOOL                                                     255u
#define ETHIF_NO_ETHIFFRAMERXPDUENDIDXOFETHIFFRAMERXPOOL                                            255u
#define ETHIF_NO_ETHIFFRAMERXPDUSTARTIDXOFETHIFFRAMERXPOOL                                          255u
#define ETHIF_NO_ULPDUIDOFETHIFFRAMETXPDU                                                           255u
#define ETHIF_NO_LINKEDTXPDUIDXOFETHIFFRAMETXPDUSTATE                                               255u
#define ETHIF_NO_ETHIFCTRLIDXOFETHIFFRAMETXPOOLS                                                    255u
#define ETHIF_NO_ETHIFFRAMETXPDUENDIDXOFETHIFFRAMETXPOOLS                                           255u
#define ETHIF_NO_ETHIFFRAMETXPDUSTARTIDXOFETHIFFRAMETXPOOLS                                         255u
#define ETHIF_NO_FRAMETXPRIORITYOFETHIFFRAMETXPOOLS                                                 255u
#define ETHIF_NO_ETHIFCLKUNITENDIDXOFETHIFPHYSCTRLCFG                                               255u
#define ETHIF_NO_ETHIFCLKUNITSTARTIDXOFETHIFPHYSCTRLCFG                                             255u
#define ETHIF_NO_ETHSWTPORTINETHSWTCONTEXTENDIDXOFETHSWT                                            255u
#define ETHIF_NO_ETHSWTPORTINETHSWTCONTEXTSTARTIDXOFETHSWT                                          255u
#define ETHIF_NO_MKAPAEIDXOFETHSWTPORT                                                              255u
#define ETHIF_NO_ETHSWTPORTIDXOFETHSWTPORTINETHSWTCONTEXT                                           255u
#define ETHIF_NO_ETHIFCTRLOFETHTRCVINDENDIDXOFETHTRCV                                               255u
#define ETHIF_NO_ETHIFCTRLOFETHTRCVINDSTARTIDXOFETHTRCV                                             255u
#define ETHIF_NO_MKAPAEIDXOFETHTRCV                                                                 255u
#define ETHIF_NO_USERIDXOFEXPLICITBUFRELEASEFILTER                                                  255u
#define ETHIF_NO_ETHIFFRAMERXPOOLINDENDIDXOFPDUUSER                                                 255u
#define ETHIF_NO_ETHIFFRAMERXPOOLINDSTARTIDXOFPDUUSER                                               255u
#define ETHIF_NO_ETHIFFRAMETXPOOLSINDENDIDXOFPDUUSER                                                255u
#define ETHIF_NO_ETHIFFRAMETXPOOLSINDSTARTIDXOFPDUUSER                                              255u
#define ETHIF_NO_ETHERTYPEOFPDUUSER                                                                 255u
#define ETHIF_NO_ETHSWTINDENDIDXOFPHYSLAYERINITELEMS                                                255u
#define ETHIF_NO_ETHSWTINDSTARTIDXOFPHYSLAYERINITELEMS                                              255u
#define ETHIF_NO_ETHTRCVIDXOFPHYSLAYERINITELEMS                                                     255u
#define ETHIF_NO_ETHTRCVIDXOFPHYSLAYERMODEELEMS                                                     255u
#define ETHIF_NO_PORTGROUPIDXOFPHYSLAYERMODEELEMS                                                   255u
#define ETHIF_NO_ETHIFCTRLOFPORTGROUPINDENDIDXOFPORTGROUP                                           255u
#define ETHIF_NO_ETHIFCTRLOFPORTGROUPINDSTARTIDXOFPORTGROUP                                         255u
#define ETHIF_NO_HOSTANDUPLINKPORTTHRESHOLDOFPORTGROUP                                              255u
#define ETHIF_NO_LINKAGGRTHRESHOLDOFPORTGROUP                                                       255u
#define ETHIF_NO_NOROLEPORTTHRESHOLDOFPORTGROUP                                                     255u
#define ETHIF_NO_ETHERTYPEOFUSER                                                                    65535u
#define ETHIF_NO_RXINDICATIONSINDENDIDXOFUSER                                                       255u
#define ETHIF_NO_RXINDICATIONSINDSTARTIDXOFUSER                                                     255u
#define ETHIF_NO_TXCONFIRMATIONSINDENDIDXOFUSER                                                     255u
#define ETHIF_NO_TXCONFIRMATIONSINDSTARTIDXOFUSER                                                   255u
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCEnumExistsDefines  EthIf Enum Exists Defines (PRE_COMPILE)
  \brief  These defines can be used to deactivate enumeration based code sequences if the enumeration value does not exist in the configuration data.
  \{
*/ 
#define ETHIF_EXISTS_ETHIFCTRL_GATEWAYDESTETHIFCTRLIDXOFETHIFCTRL                                   STD_ON
#define ETHIF_EXISTS_NO_GATEWAYDESTETHIFCTRLIDXOFETHIFCTRL                                          STD_ON
#define ETHIF_EXISTS_HW_MACSEC_MACSECTYPEOFETHIFCTRL                                                STD_ON
#define ETHIF_EXISTS_NO_MACSEC_MACSECTYPEOFETHIFCTRL                                                STD_ON
#define ETHIF_EXISTS_MIRRORDEST_MIRRORRXDESTIDXOFETHIFCTRL                                          STD_ON
#define ETHIF_EXISTS_NO_MIRRORRXDESTIDXOFETHIFCTRL                                                  STD_ON
#define ETHIF_EXISTS_MIRRORDEST_MIRRORTXDESTIDXOFETHIFCTRL                                          STD_ON
#define ETHIF_EXISTS_NO_MIRRORTXDESTIDXOFETHIFCTRL                                                  STD_ON
#define ETHIF_EXISTS_ETHIFCTRL_TYPE_PHYSICAL_TYPEOFETHIFCTRL                                        STD_ON
#define ETHIF_EXISTS_ETHIFCTRL_TYPE_Q_TAGGED_VLAN_TYPEOFETHIFCTRL                                   STD_ON
#define ETHIF_EXISTS_ETHIFCTRL_TYPE_Q_TAGGED_PRIO_TYPEOFETHIFCTRL                                   STD_ON
#define ETHIF_EXISTS_PORT_ROLE_HOST_PORT_PORTROLEOFETHSWTPORT                                       STD_ON
#define ETHIF_EXISTS_PORT_ROLE_UP_LINK_PORT_PORTROLEOFETHSWTPORT                                    STD_ON
#define ETHIF_EXISTS_PORT_ROLE_NO_ROLE_PORTROLEOFETHSWTPORT                                         STD_ON
#define ETHIF_EXISTS_PORTGROUP_SEMANTIC_CONTROL_SEMANTICOFPORTGROUP                                 STD_ON
#define ETHIF_EXISTS_PORTGROUP_SEMANTIC_LINK_INFO_SEMANTICOFPORTGROUP                               STD_ON
#define ETHIF_EXISTS_PORTGROUP_SEMANTIC_INDEPENDENT_SEMANTICOFPORTGROUP                             STD_ON
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCEnumDefines  EthIf Enum Defines (PRE_COMPILE)
  \brief  These defines are the enumeration values of enumeration based CONST and VAR data.
  \{
*/ 
#define ETHIF_ETHIFCTRL_GATEWAYDESTETHIFCTRLIDXOFETHIFCTRL                                          0x00u
#define ETHIF_NO_GATEWAYDESTETHIFCTRLIDXOFETHIFCTRL                                                 0xFFu
#define ETHIF_HW_MACSEC_MACSECTYPEOFETHIFCTRL                                                       0x00u
#define ETHIF_NO_MACSEC_MACSECTYPEOFETHIFCTRL                                                       0x01u
#define ETHIF_MIRRORDEST_MIRRORRXDESTIDXOFETHIFCTRL                                                 0x00u
#define ETHIF_NO_MIRRORRXDESTIDXOFETHIFCTRL                                                         0xFFu
#define ETHIF_MIRRORDEST_MIRRORTXDESTIDXOFETHIFCTRL                                                 0x00u
#define ETHIF_NO_MIRRORTXDESTIDXOFETHIFCTRL                                                         0xFFu
#define ETHIF_ETHIFCTRL_TYPE_PHYSICAL_TYPEOFETHIFCTRL                                               0x00u
#define ETHIF_ETHIFCTRL_TYPE_Q_TAGGED_VLAN_TYPEOFETHIFCTRL                                          0x01u
#define ETHIF_ETHIFCTRL_TYPE_Q_TAGGED_PRIO_TYPEOFETHIFCTRL                                          0x02u
#define ETHIF_ETHIF_PDU_AVAILABLE_STATEOFETHIFFRAMERXPDUSTATE                                       0x00u
#define ETHIF_ETHIF_IN_USE_STATEOFETHIFFRAMERXPDUSTATE                                              0x01u
#define ETHIF_ETHIF_PDU_AVAILABLE_STATEOFETHIFFRAMETXPDUSTATE                                       0x00u
#define ETHIF_ETHIF_IN_USE_STATEOFETHIFFRAMETXPDUSTATE                                              0x01u
#define ETHIF_PORT_ROLE_HOST_PORT_PORTROLEOFETHSWTPORT                                              0x00u
#define ETHIF_PORT_ROLE_UP_LINK_PORT_PORTROLEOFETHSWTPORT                                           0x01u
#define ETHIF_PORT_ROLE_NO_ROLE_PORTROLEOFETHSWTPORT                                                0x02u
#define ETHIF_PORTGROUP_SEMANTIC_CONTROL_SEMANTICOFPORTGROUP                                        0x00u
#define ETHIF_PORTGROUP_SEMANTIC_LINK_INFO_SEMANTICOFPORTGROUP                                      0x01u
#define ETHIF_PORTGROUP_SEMANTIC_INDEPENDENT_SEMANTICOFPORTGROUP                                    0x02u
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCIsReducedToDefineDefines  EthIf Is Reduced To Define Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/ 
#define ETHIF_ISDEF_ETHDRVAPIIDXOFETHCTRL                                                           STD_OFF
#define ETHIF_ISDEF_SNVOFETHCTRL                                                                    STD_OFF
#define ETHIF_ISDEF_TXCONTEXTENDIDXOFETHCTRL                                                        STD_OFF
#define ETHIF_ISDEF_TXCONTEXTSTARTIDXOFETHCTRL                                                      STD_OFF
#define ETHIF_ISDEF_CTRLINITOFETHDRVAPI                                                             STD_OFF
#define ETHIF_ISDEF_ENABLEEGRESSTIMESTAMPOFETHDRVAPI                                                STD_OFF
#define ETHIF_ISDEF_GETBANDWIDTHLIMITOFETHDRVAPI                                                    STD_OFF
#define ETHIF_ISDEF_GETCTRLMODEOFETHDRVAPI                                                          STD_OFF
#define ETHIF_ISDEF_GETCURRENTTIMEOFETHDRVAPI                                                       STD_OFF
#define ETHIF_ISDEF_GETEGRESSTIMESTAMPOFETHDRVAPI                                                   STD_OFF
#define ETHIF_ISDEF_GETINGRESSTIMESTAMPOFETHDRVAPI                                                  STD_OFF
#define ETHIF_ISDEF_GETPHYSADDROFETHDRVAPI                                                          STD_OFF
#define ETHIF_ISDEF_GETRXHEADERPTROFETHDRVAPI                                                       STD_OFF
#define ETHIF_ISDEF_GETRXSTATSOFETHDRVAPI                                                           STD_OFF
#define ETHIF_ISDEF_GETSPISTATUSOFETHDRVAPI                                                         STD_OFF
#define ETHIF_ISDEF_GETTXHEADERPTROFETHDRVAPI                                                       STD_OFF
#define ETHIF_ISDEF_GETTXSTATSOFETHDRVAPI                                                           STD_OFF
#define ETHIF_ISDEF_PROVIDEEXTTXBUFFEROFETHDRVAPI                                                   STD_OFF
#define ETHIF_ISDEF_PROVIDETXBUFFEROFETHDRVAPI                                                      STD_OFF
#define ETHIF_ISDEF_RECEIVEOFETHDRVAPI                                                              STD_OFF
#define ETHIF_ISDEF_RELEASERXBUFFEROFETHDRVAPI                                                      STD_OFF
#define ETHIF_ISDEF_SETBANDWIDTHLIMITOFETHDRVAPI                                                    STD_OFF
#define ETHIF_ISDEF_SETCTRLMODEOFETHDRVAPI                                                          STD_OFF
#define ETHIF_ISDEF_SETPHYSADDROFETHDRVAPI                                                          STD_OFF
#define ETHIF_ISDEF_TRANSMITOFETHDRVAPI                                                             STD_OFF
#define ETHIF_ISDEF_TXCONFOFETHDRVAPI                                                               STD_OFF
#define ETHIF_ISDEF_UPDATEPHYSADDRFILTEROFETHDRVAPI                                                 STD_OFF
#define ETHIF_ISDEF_VTRANSMITOFETHDRVAPI                                                            STD_OFF
#define ETHIF_ISDEF_ETHCLKUNITIDXOFETHIFCLKUNIT                                                     STD_OFF
#define ETHIF_ISDEF_ETHIFCLKUNITIDXOFETHIFCLKUNIT                                                   STD_OFF
#define ETHIF_ISDEF_ETHCTRLIDXOFETHIFCTRL                                                           STD_OFF
#define ETHIF_ISDEF_ETHIFPHYSCTRLCFGIDXOFETHIFCTRL                                                  STD_OFF
#define ETHIF_ISDEF_ETHSWTDRVAPIIDXOFETHIFCTRL                                                      STD_OFF
#define ETHIF_ISDEF_ETHSWTDRVAPIUSEDOFETHIFCTRL                                                     STD_OFF
#define ETHIF_ISDEF_GATEWAYDESTETHIFCTRLIDXIDXOFETHIFCTRL                                           STD_OFF
#define ETHIF_ISDEF_GATEWAYDESTETHIFCTRLIDXOFETHIFCTRL                                              STD_OFF
#define ETHIF_ISDEF_GATEWAYDESTETHIFCTRLIDXUSEDOFETHIFCTRL                                          STD_OFF
#define ETHIF_ISDEF_LINKAGGRTHRESHOLDOFETHIFCTRL                                                    STD_OFF
#define ETHIF_ISDEF_MACSECTYPEOFETHIFCTRL                                                           STD_OFF
#define ETHIF_ISDEF_MIRRORRXDESTIDXIDXOFETHIFCTRL                                                   STD_OFF
#define ETHIF_ISDEF_MIRRORRXDESTIDXOFETHIFCTRL                                                      STD_OFF
#define ETHIF_ISDEF_MIRRORRXDESTIDXUSEDOFETHIFCTRL                                                  STD_OFF
#define ETHIF_ISDEF_MIRRORTXDESTIDXIDXOFETHIFCTRL                                                   STD_OFF
#define ETHIF_ISDEF_MIRRORTXDESTIDXOFETHIFCTRL                                                      STD_OFF
#define ETHIF_ISDEF_MIRRORTXDESTIDXUSEDOFETHIFCTRL                                                  STD_OFF
#define ETHIF_ISDEF_MTUOFETHIFCTRL                                                                  STD_OFF
#define ETHIF_ISDEF_PHYSLAYERINITELEMSIDXOFETHIFCTRL                                                STD_OFF
#define ETHIF_ISDEF_PHYSLAYERMODEELEMSIDXOFETHIFCTRL                                                STD_OFF
#define ETHIF_ISDEF_SNVOFETHIFCTRL                                                                  STD_OFF
#define ETHIF_ISDEF_TYPEOFETHIFCTRL                                                                 STD_OFF
#define ETHIF_ISDEF_VLANIDOFETHIFCTRL                                                               STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFETHTRCVIND                                                           STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFPORTGROUPIND                                                         STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPDUIDOFETHIFFRAMERXPDU                                              STD_OFF
#define ETHIF_ISDEF_KEEPLOCALBUFFEROFETHIFFRAMERXPDU                                                STD_OFF
#define ETHIF_ISDEF_ULPDUIDOFETHIFFRAMERXPDU                                                        STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLIDXOFETHIFFRAMERXPOOL                                                  STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLUSEDOFETHIFFRAMERXPOOL                                                 STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPDUENDIDXOFETHIFFRAMERXPOOL                                         STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPDUSTARTIDXOFETHIFFRAMERXPOOL                                       STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPDUUSEDOFETHIFFRAMERXPOOL                                           STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPOOLIND                                                             STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPDUIDOFETHIFFRAMETXPDU                                              STD_OFF
#define ETHIF_ISDEF_KEEPLOCALBUFFEROFETHIFFRAMETXPDU                                                STD_OFF
#define ETHIF_ISDEF_ULPDUIDOFETHIFFRAMETXPDU                                                        STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLIDXOFETHIFFRAMETXPOOLS                                                 STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLUSEDOFETHIFFRAMETXPOOLS                                                STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPDUENDIDXOFETHIFFRAMETXPOOLS                                        STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPDUSTARTIDXOFETHIFFRAMETXPOOLS                                      STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPDUUSEDOFETHIFFRAMETXPOOLS                                          STD_OFF
#define ETHIF_ISDEF_FRAMETXPRIORITYOFETHIFFRAMETXPOOLS                                              STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPOOLSIND                                                            STD_OFF
#define ETHIF_ISDEF_ETHCTRLIDXOFETHIFPHYSCTRLCFG                                                    STD_OFF
#define ETHIF_ISDEF_ETHDRVAPIIDXOFETHIFPHYSCTRLCFG                                                  STD_OFF
#define ETHIF_ISDEF_ETHIFCLKUNITENDIDXOFETHIFPHYSCTRLCFG                                            STD_OFF
#define ETHIF_ISDEF_ETHIFCLKUNITSTARTIDXOFETHIFPHYSCTRLCFG                                          STD_OFF
#define ETHIF_ISDEF_ETHIFCLKUNITUSEDOFETHIFPHYSCTRLCFG                                              STD_OFF
#define ETHIF_ISDEF_ETHIFPHYSCONTROLLERIDXOFETHIFPHYSCTRLCFG                                        STD_OFF
#define ETHIF_ISDEF_ETHPHCSUPPORTAVAILABLEOFETHIFPHYSCTRLCFG                                        STD_OFF
#define ETHIF_ISDEF_ETHSWTDRVAPIIDXOFETHSWT                                                         STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTINETHSWTCONTEXTENDIDXOFETHSWT                                         STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTINETHSWTCONTEXTSTARTIDXOFETHSWT                                       STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTINETHSWTCONTEXTUSEDOFETHSWT                                           STD_OFF
#define ETHIF_ISDEF_SNVOFETHSWT                                                                     STD_OFF
#define ETHIF_ISDEF_ETHSWTENDIDXOFETHSWTDRV                                                         STD_OFF
#define ETHIF_ISDEF_ETHSWTSTARTIDXOFETHSWTDRV                                                       STD_OFF
#define ETHIF_ISDEF_ENABLEVLANOFETHSWTDRVAPI                                                        STD_OFF
#define ETHIF_ISDEF_GETARLTABLEOFETHSWTDRVAPI                                                       STD_OFF
#define ETHIF_ISDEF_GETBAUDRATEOFETHSWTDRVAPI                                                       STD_OFF
#define ETHIF_ISDEF_GETBUFFERLEVELOFETHSWTDRVAPI                                                    STD_OFF
#define ETHIF_ISDEF_GETDROPCOUNTOFETHSWTDRVAPI                                                      STD_OFF
#define ETHIF_ISDEF_GETDUPLEXMODEOFETHSWTDRVAPI                                                     STD_OFF
#define ETHIF_ISDEF_GETLINKSTATEOFETHSWTDRVAPI                                                      STD_OFF
#define ETHIF_ISDEF_GETMACLEARNINGMODEOFETHSWTDRVAPI                                                STD_OFF
#define ETHIF_ISDEF_GETPORTCABLEDIAGNOSTICSRESULTOFETHSWTDRVAPI                                     STD_OFF
#define ETHIF_ISDEF_GETPORTMACADDROFETHSWTDRVAPI                                                    STD_OFF
#define ETHIF_ISDEF_GETPORTSIGNALQUALITYOFETHSWTDRVAPI                                              STD_OFF
#define ETHIF_ISDEF_GETRXMGMTOBJECTOFETHSWTDRVAPI                                                   STD_OFF
#define ETHIF_ISDEF_GETSWTPORTMODEOFETHSWTDRVAPI                                                    STD_OFF
#define ETHIF_ISDEF_GETTXMGMTOBJECTOFETHSWTDRVAPI                                                   STD_OFF
#define ETHIF_ISDEF_PORTENABLETIMESTAMPOFETHSWTDRVAPI                                               STD_OFF
#define ETHIF_ISDEF_RESETCONFIGOFETHSWTDRVAPI                                                       STD_OFF
#define ETHIF_ISDEF_RUNPORTCABLEDIAGNOSTICOFETHSWTDRVAPI                                            STD_OFF
#define ETHIF_ISDEF_SETCORRECTIONTIMEOFETHSWTDRVAPI                                                 STD_OFF
#define ETHIF_ISDEF_SETMACLEARNINGMODEOFETHSWTDRVAPI                                                STD_OFF
#define ETHIF_ISDEF_SETSWTMGMTINFOOFETHSWTDRVAPI                                                    STD_OFF
#define ETHIF_ISDEF_SETSWTPORTMODEOFETHSWTDRVAPI                                                    STD_OFF
#define ETHIF_ISDEF_STARTQBVSCHEDULEOFETHSWTDRVAPI                                                  STD_OFF
#define ETHIF_ISDEF_STARTSWTPORTAUTONEGOFETHSWTDRVAPI                                               STD_OFF
#define ETHIF_ISDEF_STOPQBVSCHEDULEOFETHSWTDRVAPI                                                   STD_OFF
#define ETHIF_ISDEF_STORECONFIGOFETHSWTDRVAPI                                                       STD_OFF
#define ETHIF_ISDEF_SWTINITOFETHSWTDRVAPI                                                           STD_OFF
#define ETHIF_ISDEF_UPDATEMCASTPORTASSIGNMENTOFETHSWTDRVAPI                                         STD_OFF
#define ETHIF_ISDEF_ETHSWTIND                                                                       STD_OFF
#define ETHIF_ISDEF_ETHSWTIDXOFETHSWTPORT                                                           STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTHOSTORUPLINKPORTIDXOFETHSWTPORT                                       STD_OFF
#define ETHIF_ISDEF_MACSECSECUREDOFETHSWTPORT                                                       STD_OFF
#define ETHIF_ISDEF_MKAPAEIDXOFETHSWTPORT                                                           STD_OFF
#define ETHIF_ISDEF_PORTGROUPINDENDIDXOFETHSWTPORT                                                  STD_OFF
#define ETHIF_ISDEF_PORTGROUPINDSTARTIDXOFETHSWTPORT                                                STD_OFF
#define ETHIF_ISDEF_PORTROLEOFETHSWTPORT                                                            STD_OFF
#define ETHIF_ISDEF_SNVOFETHSWTPORT                                                                 STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTIDXOFETHSWTPORTINETHSWTCONTEXT                                        STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTUSEDOFETHSWTPORTINETHSWTCONTEXT                                       STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTIND                                                                   STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFETHTRCVINDENDIDXOFETHTRCV                                            STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFETHTRCVINDSTARTIDXOFETHTRCV                                          STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFETHTRCVINDUSEDOFETHTRCV                                              STD_OFF
#define ETHIF_ISDEF_ETHTRCVDRVAPIIDXOFETHTRCV                                                       STD_OFF
#define ETHIF_ISDEF_MACSECSECUREDOFETHTRCV                                                          STD_OFF
#define ETHIF_ISDEF_MKAPAEIDXOFETHTRCV                                                              STD_OFF
#define ETHIF_ISDEF_SNVOFETHTRCV                                                                    STD_OFF
#define ETHIF_ISDEF_CHECKWAKEUPOFETHTRCVDRVAPI                                                      STD_OFF
#define ETHIF_ISDEF_GETBAUDRATEOFETHTRCVDRVAPI                                                      STD_OFF
#define ETHIF_ISDEF_GETCABLEDIAGNOSTICSRESULTOFETHTRCVDRVAPI                                        STD_OFF
#define ETHIF_ISDEF_GETDUPLEXMODEOFETHTRCVDRVAPI                                                    STD_OFF
#define ETHIF_ISDEF_GETLINKSTATEOFETHTRCVDRVAPI                                                     STD_OFF
#define ETHIF_ISDEF_GETPHYSIGNALQUALITYOFETHTRCVDRVAPI                                              STD_OFF
#define ETHIF_ISDEF_GETTRCVMODEOFETHTRCVDRVAPI                                                      STD_OFF
#define ETHIF_ISDEF_GETTRCVWAKEUPMODEOFETHTRCVDRVAPI                                                STD_OFF
#define ETHIF_ISDEF_RUNCABLEDIAGNOSTICOFETHTRCVDRVAPI                                               STD_OFF
#define ETHIF_ISDEF_SETPHYLOOPBACKMODEOFETHTRCVDRVAPI                                               STD_OFF
#define ETHIF_ISDEF_SETPHYTESTMODEOFETHTRCVDRVAPI                                                   STD_OFF
#define ETHIF_ISDEF_SETPHYTXMODEOFETHTRCVDRVAPI                                                     STD_OFF
#define ETHIF_ISDEF_SETTRCVMODEOFETHTRCVDRVAPI                                                      STD_OFF
#define ETHIF_ISDEF_SETTRCVWAKEUPMODEOFETHTRCVDRVAPI                                                STD_OFF
#define ETHIF_ISDEF_STARTAUTONEGOFETHTRCVDRVAPI                                                     STD_OFF
#define ETHIF_ISDEF_TRCVINITOFETHTRCVDRVAPI                                                         STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLIDXOFEXPLICITBUFRELEASEFILTER                                          STD_OFF
#define ETHIF_ISDEF_USERIDXOFEXPLICITBUFRELEASEFILTER                                               STD_OFF
#define ETHIF_ISDEF_USERUSEDOFEXPLICITBUFRELEASEFILTER                                              STD_OFF
#define ETHIF_ISDEF_MACADDROFGATEWAYSRCMACBLACKLIST                                                 STD_OFF
#define ETHIF_ISDEF_LINKSTATECHGINDICATIONS                                                         STD_OFF
#define ETHIF_ISDEF_ETHCTRLIDXOFMIRRORDEST                                                          STD_OFF
#define ETHIF_ISDEF_KEEPSRCMACENABLEDOFMIRRORDEST                                                   STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPOOLINDENDIDXOFPDUUSER                                              STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPOOLINDSTARTIDXOFPDUUSER                                            STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPOOLINDUSEDOFPDUUSER                                                STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPOOLSINDENDIDXOFPDUUSER                                             STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPOOLSINDSTARTIDXOFPDUUSER                                           STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPOOLSINDUSEDOFPDUUSER                                               STD_OFF
#define ETHIF_ISDEF_ETHERTYPEOFPDUUSER                                                              STD_OFF
#define ETHIF_ISDEF_ETHSWTINDENDIDXOFPHYSLAYERINITELEMS                                             STD_OFF
#define ETHIF_ISDEF_ETHSWTINDSTARTIDXOFPHYSLAYERINITELEMS                                           STD_OFF
#define ETHIF_ISDEF_ETHSWTINDUSEDOFPHYSLAYERINITELEMS                                               STD_OFF
#define ETHIF_ISDEF_ETHTRCVIDXOFPHYSLAYERINITELEMS                                                  STD_OFF
#define ETHIF_ISDEF_ETHTRCVUSEDOFPHYSLAYERINITELEMS                                                 STD_OFF
#define ETHIF_ISDEF_ETHTRCVIDXOFPHYSLAYERMODEELEMS                                                  STD_OFF
#define ETHIF_ISDEF_ETHTRCVUSEDOFPHYSLAYERMODEELEMS                                                 STD_OFF
#define ETHIF_ISDEF_PORTGROUPIDXOFPHYSLAYERMODEELEMS                                                STD_OFF
#define ETHIF_ISDEF_PORTGROUPUSEDOFPHYSLAYERMODEELEMS                                               STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFPORTGROUPINDENDIDXOFPORTGROUP                                        STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFPORTGROUPINDSTARTIDXOFPORTGROUP                                      STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFPORTGROUPINDUSEDOFPORTGROUP                                          STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTINDENDIDXOFPORTGROUP                                                  STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTINDSTARTIDXOFPORTGROUP                                                STD_OFF
#define ETHIF_ISDEF_HOSTANDUPLINKPORTTHRESHOLDOFPORTGROUP                                           STD_OFF
#define ETHIF_ISDEF_LAXLINKAGGREGATIONENABLEDOFPORTGROUP                                            STD_OFF
#define ETHIF_ISDEF_LINKAGGRTHRESHOLDOFPORTGROUP                                                    STD_OFF
#define ETHIF_ISDEF_NOROLEPORTTHRESHOLDOFPORTGROUP                                                  STD_OFF
#define ETHIF_ISDEF_SEMANTICOFPORTGROUP                                                             STD_OFF
#define ETHIF_ISDEF_SNVOFPORTGROUP                                                                  STD_OFF
#define ETHIF_ISDEF_PORTGROUPIND                                                                    STD_OFF
#define ETHIF_ISDEF_RXINDICATIONS                                                                   STD_OFF
#define ETHIF_ISDEF_RXINDICATIONSIND                                                                STD_OFF
#define ETHIF_ISDEF_TXCONFIRMATIONS                                                                 STD_OFF
#define ETHIF_ISDEF_TXCONFIRMATIONSIND                                                              STD_OFF
#define ETHIF_ISDEF_ETHERTYPEOFUSER                                                                 STD_OFF
#define ETHIF_ISDEF_RXINDICATIONSINDENDIDXOFUSER                                                    STD_OFF
#define ETHIF_ISDEF_RXINDICATIONSINDSTARTIDXOFUSER                                                  STD_OFF
#define ETHIF_ISDEF_RXINDICATIONSINDUSEDOFUSER                                                      STD_OFF
#define ETHIF_ISDEF_TXCONFIRMATIONSINDENDIDXOFUSER                                                  STD_OFF
#define ETHIF_ISDEF_TXCONFIRMATIONSINDSTARTIDXOFUSER                                                STD_OFF
#define ETHIF_ISDEF_TXCONFIRMATIONSINDUSEDOFUSER                                                    STD_OFF
#define ETHIF_ISDEF_ETHTRCVIDXOFWAKEUPMAP                                                           STD_OFF
#define ETHIF_ISDEF_WAKEUPSOURCEOFWAKEUPMAP                                                         STD_OFF
#define ETHIF_ISDEF_ETHCTRLINITCNTOFPCCONFIG                                                        STD_OFF
#define ETHIF_ISDEF_ETHCTRLMODECNTOFPCCONFIG                                                        STD_OFF
#define ETHIF_ISDEF_ETHCTRLOFPCCONFIG                                                               STD_OFF
#define ETHIF_ISDEF_ETHCTRLRXFRAMECNTOFPCCONFIG                                                     STD_OFF
#define ETHIF_ISDEF_ETHCTRLSTATEOFPCCONFIG                                                          STD_OFF
#define ETHIF_ISDEF_ETHDRVAPIOFPCCONFIG                                                             STD_OFF
#define ETHIF_ISDEF_ETHIFCLKUNITOFPCCONFIG                                                          STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLINITSTATEOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLLINKCOUNTOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLLINKSTATEOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLMODEOFPCCONFIG                                                         STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFETHTRCVINDOFPCCONFIG                                                 STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFPCCONFIG                                                             STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLOFPORTGROUPINDOFPCCONFIG                                               STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLRXSTATSOFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_ETHIFCTRLTXSTATSOFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPDUOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPDUSTATEOFPCCONFIG                                                  STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPOOLINDOFPCCONFIG                                                   STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMERXPOOLOFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPDUOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPDUSTATEOFPCCONFIG                                                  STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPOOLSINDOFPCCONFIG                                                  STD_OFF
#define ETHIF_ISDEF_ETHIFFRAMETXPOOLSOFPCCONFIG                                                     STD_OFF
#define ETHIF_ISDEF_ETHIFMEASUREMENTDATAOFPCCONFIG                                                  STD_OFF
#define ETHIF_ISDEF_ETHIFPHYSCTRLCFGOFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_ETHIFSWTPORTGROUPSTATEOFPCCONFIG                                                STD_OFF
#define ETHIF_ISDEF_ETHSWTDRVAPIOFPCCONFIG                                                          STD_OFF
#define ETHIF_ISDEF_ETHSWTDRVOFPCCONFIG                                                             STD_OFF
#define ETHIF_ISDEF_ETHSWTINDOFPCCONFIG                                                             STD_OFF
#define ETHIF_ISDEF_ETHSWTINITCNTOFPCCONFIG                                                         STD_OFF
#define ETHIF_ISDEF_ETHSWTOFPCCONFIG                                                                STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTINETHSWTCONTEXTOFPCCONFIG                                             STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTINDOFPCCONFIG                                                         STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTLINKSTATEOFPCCONFIG                                                   STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTMODECNTOFPCCONFIG                                                     STD_OFF
#define ETHIF_ISDEF_ETHSWTPORTOFPCCONFIG                                                            STD_OFF
#define ETHIF_ISDEF_ETHTRCVDRVAPIOFPCCONFIG                                                         STD_OFF
#define ETHIF_ISDEF_ETHTRCVINITCNTOFPCCONFIG                                                        STD_OFF
#define ETHIF_ISDEF_ETHTRCVLINKSTATEOFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_ETHTRCVMODECNTOFPCCONFIG                                                        STD_OFF
#define ETHIF_ISDEF_ETHTRCVOFPCCONFIG                                                               STD_OFF
#define ETHIF_ISDEF_ETHTRCVSTATEOFPCCONFIG                                                          STD_OFF
#define ETHIF_ISDEF_EXPLICITBUFRELEASEFILTEROFPCCONFIG                                              STD_OFF
#define ETHIF_ISDEF_GATEWAYSRCMACBLACKLISTOFPCCONFIG                                                STD_OFF
#define ETHIF_ISDEF_INITLOCKEDOFPCCONFIG                                                            STD_OFF
#define ETHIF_ISDEF_LINKSTATECHGINDICATIONSOFPCCONFIG                                               STD_OFF
#define ETHIF_ISDEF_LINKSTATECHGMAINRELOADOFPCCONFIG                                                STD_OFF
#define ETHIF_ISDEF_MAINFUNCSTATEDECOUPLEFREQCNTOFPCCONFIG                                          STD_OFF
#define ETHIF_ISDEF_MAXFRAMERXPERETHCTRLOFPCCONFIG                                                  STD_OFF
#define ETHIF_ISDEF_MAXTXBUFPERETHCTRLOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_MIRRORDESTOFPCCONFIG                                                            STD_OFF
#define ETHIF_ISDEF_MIRRORTXINFOOFPCCONFIG                                                          STD_OFF
#define ETHIF_ISDEF_MODECHANGELOCKEDOFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_PDUUSEROFPCCONFIG                                                               STD_OFF
#define ETHIF_ISDEF_PHYSLAYERINITELEMSOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_PHYSLAYERMODEELEMSOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_PORTGROUPHOSTORUPLINKPORTROLELINKCOUNTOFPCCONFIG                                STD_OFF
#define ETHIF_ISDEF_PORTGROUPINDOFPCCONFIG                                                          STD_OFF
#define ETHIF_ISDEF_PORTGROUPLAXLINKAGGREGATIONCOUNTOFPCCONFIG                                      STD_OFF
#define ETHIF_ISDEF_PORTGROUPLINKSTATEOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_PORTGROUPMODEOFPCCONFIG                                                         STD_OFF
#define ETHIF_ISDEF_PORTGROUPNOROLELINKCOUNTOFPCCONFIG                                              STD_OFF
#define ETHIF_ISDEF_PORTGROUPOFPCCONFIG                                                             STD_OFF
#define ETHIF_ISDEF_PORTSIGNALQUALITYRESULTOFPCCONFIG                                               STD_OFF
#define ETHIF_ISDEF_PORTSTARTUPACTIVETIMECOUNTEROFPCCONFIG                                          STD_OFF
#define ETHIF_ISDEF_PORTSTARTUPACTIVETIMEFREQOFPCCONFIG                                             STD_OFF
#define ETHIF_ISDEF_PORTSTARTUPACTIVETIMERACTIVEOFPCCONFIG                                          STD_OFF
#define ETHIF_ISDEF_RXINDICATIONSINDOFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_RXINDICATIONSOFPCCONFIG                                                         STD_OFF
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!]
#define ETHIF_ISDEF_SETCONTROLLERMODETIMEOUTOFPCCONFIG                                              STD_OFF
[!ENDIF!]
#define ETHIF_ISDEF_SIGNALQUALITYCHGMAINRELOADOFPCCONFIG                                            STD_OFF
#define ETHIF_ISDEF_SIGNALQUALITYDECOUPLEFREQCNTOFPCCONFIG                                          STD_OFF
#define ETHIF_ISDEF_SIGNALQUALITYRESULTOFPCCONFIG                                                   STD_OFF
#define ETHIF_ISDEF_SIZEOFETHCTRLOFPCCONFIG                                                         STD_OFF
#define ETHIF_ISDEF_SIZEOFETHCTRLRXFRAMECNTOFPCCONFIG                                               STD_OFF
#define ETHIF_ISDEF_SIZEOFETHDRVAPIOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFCLKUNITOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFCTRLOFETHTRCVINDOFPCCONFIG                                           STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFCTRLOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFCTRLOFPORTGROUPINDOFPCCONFIG                                         STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFFRAMERXPDUOFPCCONFIG                                                 STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFFRAMERXPOOLINDOFPCCONFIG                                             STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFFRAMERXPOOLOFPCCONFIG                                                STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFFRAMETXPDUOFPCCONFIG                                                 STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFFRAMETXPOOLSINDOFPCCONFIG                                            STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFFRAMETXPOOLSOFPCCONFIG                                               STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFMEASUREMENTDATAOFPCCONFIG                                            STD_OFF
#define ETHIF_ISDEF_SIZEOFETHIFPHYSCTRLCFGOFPCCONFIG                                                STD_OFF
#define ETHIF_ISDEF_SIZEOFETHSWTDRVAPIOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_SIZEOFETHSWTDRVOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_SIZEOFETHSWTINDOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_SIZEOFETHSWTOFPCCONFIG                                                          STD_OFF
#define ETHIF_ISDEF_SIZEOFETHSWTPORTINETHSWTCONTEXTOFPCCONFIG                                       STD_OFF
#define ETHIF_ISDEF_SIZEOFETHSWTPORTINDOFPCCONFIG                                                   STD_OFF
#define ETHIF_ISDEF_SIZEOFETHSWTPORTOFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_SIZEOFETHTRCVDRVAPIOFPCCONFIG                                                   STD_OFF
#define ETHIF_ISDEF_SIZEOFETHTRCVOFPCCONFIG                                                         STD_OFF
#define ETHIF_ISDEF_SIZEOFEXPLICITBUFRELEASEFILTEROFPCCONFIG                                        STD_OFF
#define ETHIF_ISDEF_SIZEOFGATEWAYSRCMACBLACKLISTOFPCCONFIG                                          STD_OFF
#define ETHIF_ISDEF_SIZEOFLINKSTATECHGINDICATIONSOFPCCONFIG                                         STD_OFF
#define ETHIF_ISDEF_SIZEOFMIRRORDESTOFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_SIZEOFMIRRORTXINFOOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_SIZEOFPDUUSEROFPCCONFIG                                                         STD_OFF
#define ETHIF_ISDEF_SIZEOFPHYSLAYERINITELEMSOFPCCONFIG                                              STD_OFF
#define ETHIF_ISDEF_SIZEOFPHYSLAYERMODEELEMSOFPCCONFIG                                              STD_OFF
#define ETHIF_ISDEF_SIZEOFPORTGROUPINDOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_SIZEOFPORTGROUPOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_SIZEOFRXINDICATIONSINDOFPCCONFIG                                                STD_OFF
#define ETHIF_ISDEF_SIZEOFRXINDICATIONSOFPCCONFIG                                                   STD_OFF
#define ETHIF_ISDEF_SIZEOFTXCONFIRMATIONSINDOFPCCONFIG                                              STD_OFF
#define ETHIF_ISDEF_SIZEOFTXCONFIRMATIONSOFPCCONFIG                                                 STD_OFF
#define ETHIF_ISDEF_SIZEOFTXCONTEXTOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_SIZEOFUSEROFPCCONFIG                                                            STD_OFF
#define ETHIF_ISDEF_SIZEOFWAKEUPMAPOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_SRCMACADDRBUFFEROFPCCONFIG                                                      STD_OFF
#define ETHIF_ISDEF_TXCONFIRMATIONSINDOFPCCONFIG                                                    STD_OFF
#define ETHIF_ISDEF_TXCONFIRMATIONSOFPCCONFIG                                                       STD_OFF
#define ETHIF_ISDEF_TXCONTEXTOFPCCONFIG                                                             STD_OFF
#define ETHIF_ISDEF_USEROFPCCONFIG                                                                  STD_OFF
#define ETHIF_ISDEF_WAKEUPMAPOFPCCONFIG                                                             STD_OFF
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCEqualsAlwaysToDefines  EthIf Equals Always To Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define contains the always equals value.
  \{
*/ 
#define ETHIF_EQ2_ETHDRVAPIIDXOFETHCTRL                                                             
#define ETHIF_EQ2_SNVOFETHCTRL                                                                      
#define ETHIF_EQ2_TXCONTEXTENDIDXOFETHCTRL                                                          
#define ETHIF_EQ2_TXCONTEXTSTARTIDXOFETHCTRL                                                        
#define ETHIF_EQ2_CTRLINITOFETHDRVAPI                                                               
#define ETHIF_EQ2_ENABLEEGRESSTIMESTAMPOFETHDRVAPI                                                  
#define ETHIF_EQ2_GETBANDWIDTHLIMITOFETHDRVAPI                                                      
#define ETHIF_EQ2_GETCTRLMODEOFETHDRVAPI                                                            
#define ETHIF_EQ2_GETCURRENTTIMEOFETHDRVAPI                                                         
#define ETHIF_EQ2_GETEGRESSTIMESTAMPOFETHDRVAPI                                                     
#define ETHIF_EQ2_GETINGRESSTIMESTAMPOFETHDRVAPI                                                    
#define ETHIF_EQ2_GETPHYSADDROFETHDRVAPI                                                            
#define ETHIF_EQ2_GETRXHEADERPTROFETHDRVAPI                                                         
#define ETHIF_EQ2_GETRXSTATSOFETHDRVAPI                                                             
#define ETHIF_EQ2_GETSPISTATUSOFETHDRVAPI                                                           
#define ETHIF_EQ2_GETTXHEADERPTROFETHDRVAPI                                                         
#define ETHIF_EQ2_GETTXSTATSOFETHDRVAPI                                                             
#define ETHIF_EQ2_PROVIDEEXTTXBUFFEROFETHDRVAPI                                                     
#define ETHIF_EQ2_PROVIDETXBUFFEROFETHDRVAPI                                                        
#define ETHIF_EQ2_RECEIVEOFETHDRVAPI                                                                
#define ETHIF_EQ2_RELEASERXBUFFEROFETHDRVAPI                                                        
#define ETHIF_EQ2_SETBANDWIDTHLIMITOFETHDRVAPI                                                      
#define ETHIF_EQ2_SETCTRLMODEOFETHDRVAPI                                                            
#define ETHIF_EQ2_SETPHYSADDROFETHDRVAPI                                                            
#define ETHIF_EQ2_TRANSMITOFETHDRVAPI                                                               
#define ETHIF_EQ2_TXCONFOFETHDRVAPI                                                                 
#define ETHIF_EQ2_UPDATEPHYSADDRFILTEROFETHDRVAPI                                                   
#define ETHIF_EQ2_VTRANSMITOFETHDRVAPI                                                              
#define ETHIF_EQ2_ETHCLKUNITIDXOFETHIFCLKUNIT                                                       
#define ETHIF_EQ2_ETHIFCLKUNITIDXOFETHIFCLKUNIT                                                     
#define ETHIF_EQ2_ETHCTRLIDXOFETHIFCTRL                                                             
#define ETHIF_EQ2_ETHIFPHYSCTRLCFGIDXOFETHIFCTRL                                                    
#define ETHIF_EQ2_ETHSWTDRVAPIIDXOFETHIFCTRL                                                        
#define ETHIF_EQ2_ETHSWTDRVAPIUSEDOFETHIFCTRL                                                       
#define ETHIF_EQ2_GATEWAYDESTETHIFCTRLIDXIDXOFETHIFCTRL                                             
#define ETHIF_EQ2_GATEWAYDESTETHIFCTRLIDXOFETHIFCTRL                                                
#define ETHIF_EQ2_GATEWAYDESTETHIFCTRLIDXUSEDOFETHIFCTRL                                            
#define ETHIF_EQ2_LINKAGGRTHRESHOLDOFETHIFCTRL                                                      
#define ETHIF_EQ2_MACSECTYPEOFETHIFCTRL                                                             
#define ETHIF_EQ2_MIRRORRXDESTIDXIDXOFETHIFCTRL                                                     
#define ETHIF_EQ2_MIRRORRXDESTIDXOFETHIFCTRL                                                        
#define ETHIF_EQ2_MIRRORRXDESTIDXUSEDOFETHIFCTRL                                                    
#define ETHIF_EQ2_MIRRORTXDESTIDXIDXOFETHIFCTRL                                                     
#define ETHIF_EQ2_MIRRORTXDESTIDXOFETHIFCTRL                                                        
#define ETHIF_EQ2_MIRRORTXDESTIDXUSEDOFETHIFCTRL                                                    
#define ETHIF_EQ2_MTUOFETHIFCTRL                                                                    
#define ETHIF_EQ2_PHYSLAYERINITELEMSIDXOFETHIFCTRL                                                  
#define ETHIF_EQ2_PHYSLAYERMODEELEMSIDXOFETHIFCTRL                                                  
#define ETHIF_EQ2_SNVOFETHIFCTRL                                                                    
#define ETHIF_EQ2_TYPEOFETHIFCTRL                                                                   
#define ETHIF_EQ2_VLANIDOFETHIFCTRL                                                                 
#define ETHIF_EQ2_ETHIFCTRLOFETHTRCVIND                                                             
#define ETHIF_EQ2_ETHIFCTRLOFPORTGROUPIND                                                           
#define ETHIF_EQ2_ETHIFFRAMERXPDUIDOFETHIFFRAMERXPDU                                                
#define ETHIF_EQ2_KEEPLOCALBUFFEROFETHIFFRAMERXPDU                                                  
#define ETHIF_EQ2_ULPDUIDOFETHIFFRAMERXPDU                                                          
#define ETHIF_EQ2_ETHIFCTRLIDXOFETHIFFRAMERXPOOL                                                    
#define ETHIF_EQ2_ETHIFCTRLUSEDOFETHIFFRAMERXPOOL                                                   
#define ETHIF_EQ2_ETHIFFRAMERXPDUENDIDXOFETHIFFRAMERXPOOL                                           
#define ETHIF_EQ2_ETHIFFRAMERXPDUSTARTIDXOFETHIFFRAMERXPOOL                                         
#define ETHIF_EQ2_ETHIFFRAMERXPDUUSEDOFETHIFFRAMERXPOOL                                             
#define ETHIF_EQ2_ETHIFFRAMERXPOOLIND                                                               
#define ETHIF_EQ2_ETHIFFRAMETXPDUIDOFETHIFFRAMETXPDU                                                
#define ETHIF_EQ2_KEEPLOCALBUFFEROFETHIFFRAMETXPDU                                                  
#define ETHIF_EQ2_ULPDUIDOFETHIFFRAMETXPDU                                                          
#define ETHIF_EQ2_ETHIFCTRLIDXOFETHIFFRAMETXPOOLS                                                   
#define ETHIF_EQ2_ETHIFCTRLUSEDOFETHIFFRAMETXPOOLS                                                  
#define ETHIF_EQ2_ETHIFFRAMETXPDUENDIDXOFETHIFFRAMETXPOOLS                                          
#define ETHIF_EQ2_ETHIFFRAMETXPDUSTARTIDXOFETHIFFRAMETXPOOLS                                        
#define ETHIF_EQ2_ETHIFFRAMETXPDUUSEDOFETHIFFRAMETXPOOLS                                            
#define ETHIF_EQ2_FRAMETXPRIORITYOFETHIFFRAMETXPOOLS                                                
#define ETHIF_EQ2_ETHIFFRAMETXPOOLSIND                                                              
#define ETHIF_EQ2_ETHCTRLIDXOFETHIFPHYSCTRLCFG                                                      
#define ETHIF_EQ2_ETHDRVAPIIDXOFETHIFPHYSCTRLCFG                                                    
#define ETHIF_EQ2_ETHIFCLKUNITENDIDXOFETHIFPHYSCTRLCFG                                              
#define ETHIF_EQ2_ETHIFCLKUNITSTARTIDXOFETHIFPHYSCTRLCFG                                            
#define ETHIF_EQ2_ETHIFCLKUNITUSEDOFETHIFPHYSCTRLCFG                                                
#define ETHIF_EQ2_ETHIFPHYSCONTROLLERIDXOFETHIFPHYSCTRLCFG                                          
#define ETHIF_EQ2_ETHPHCSUPPORTAVAILABLEOFETHIFPHYSCTRLCFG                                          
#define ETHIF_EQ2_ETHSWTDRVAPIIDXOFETHSWT                                                           
#define ETHIF_EQ2_ETHSWTPORTINETHSWTCONTEXTENDIDXOFETHSWT                                           
#define ETHIF_EQ2_ETHSWTPORTINETHSWTCONTEXTSTARTIDXOFETHSWT                                         
#define ETHIF_EQ2_ETHSWTPORTINETHSWTCONTEXTUSEDOFETHSWT                                             
#define ETHIF_EQ2_SNVOFETHSWT                                                                       
#define ETHIF_EQ2_ETHSWTENDIDXOFETHSWTDRV                                                           
#define ETHIF_EQ2_ETHSWTSTARTIDXOFETHSWTDRV                                                         
#define ETHIF_EQ2_ENABLEVLANOFETHSWTDRVAPI                                                          
#define ETHIF_EQ2_GETARLTABLEOFETHSWTDRVAPI                                                         
#define ETHIF_EQ2_GETBAUDRATEOFETHSWTDRVAPI                                                         
#define ETHIF_EQ2_GETBUFFERLEVELOFETHSWTDRVAPI                                                      
#define ETHIF_EQ2_GETDROPCOUNTOFETHSWTDRVAPI                                                        
#define ETHIF_EQ2_GETDUPLEXMODEOFETHSWTDRVAPI                                                       
#define ETHIF_EQ2_GETLINKSTATEOFETHSWTDRVAPI                                                        
#define ETHIF_EQ2_GETMACLEARNINGMODEOFETHSWTDRVAPI                                                  
#define ETHIF_EQ2_GETPORTCABLEDIAGNOSTICSRESULTOFETHSWTDRVAPI                                       
#define ETHIF_EQ2_GETPORTMACADDROFETHSWTDRVAPI                                                      
#define ETHIF_EQ2_GETPORTSIGNALQUALITYOFETHSWTDRVAPI                                                
#define ETHIF_EQ2_GETRXMGMTOBJECTOFETHSWTDRVAPI                                                     
#define ETHIF_EQ2_GETSWTPORTMODEOFETHSWTDRVAPI                                                      
#define ETHIF_EQ2_GETTXMGMTOBJECTOFETHSWTDRVAPI                                                     
#define ETHIF_EQ2_PORTENABLETIMESTAMPOFETHSWTDRVAPI                                                 
#define ETHIF_EQ2_RESETCONFIGOFETHSWTDRVAPI                                                         
#define ETHIF_EQ2_RUNPORTCABLEDIAGNOSTICOFETHSWTDRVAPI                                              
#define ETHIF_EQ2_SETCORRECTIONTIMEOFETHSWTDRVAPI                                                   
#define ETHIF_EQ2_SETMACLEARNINGMODEOFETHSWTDRVAPI                                                  
#define ETHIF_EQ2_SETSWTMGMTINFOOFETHSWTDRVAPI                                                      
#define ETHIF_EQ2_SETSWTPORTMODEOFETHSWTDRVAPI                                                      
#define ETHIF_EQ2_STARTQBVSCHEDULEOFETHSWTDRVAPI                                                    
#define ETHIF_EQ2_STARTSWTPORTAUTONEGOFETHSWTDRVAPI                                                 
#define ETHIF_EQ2_STOPQBVSCHEDULEOFETHSWTDRVAPI                                                     
#define ETHIF_EQ2_STORECONFIGOFETHSWTDRVAPI                                                         
#define ETHIF_EQ2_SWTINITOFETHSWTDRVAPI                                                             
#define ETHIF_EQ2_UPDATEMCASTPORTASSIGNMENTOFETHSWTDRVAPI                                           
#define ETHIF_EQ2_ETHSWTIND                                                                         
#define ETHIF_EQ2_ETHSWTIDXOFETHSWTPORT                                                             
#define ETHIF_EQ2_ETHSWTPORTHOSTORUPLINKPORTIDXOFETHSWTPORT                                         
#define ETHIF_EQ2_MACSECSECUREDOFETHSWTPORT                                                         
#define ETHIF_EQ2_MKAPAEIDXOFETHSWTPORT                                                             
#define ETHIF_EQ2_PORTGROUPINDENDIDXOFETHSWTPORT                                                    
#define ETHIF_EQ2_PORTGROUPINDSTARTIDXOFETHSWTPORT                                                  
#define ETHIF_EQ2_PORTROLEOFETHSWTPORT                                                              
#define ETHIF_EQ2_SNVOFETHSWTPORT                                                                   
#define ETHIF_EQ2_ETHSWTPORTIDXOFETHSWTPORTINETHSWTCONTEXT                                          
#define ETHIF_EQ2_ETHSWTPORTUSEDOFETHSWTPORTINETHSWTCONTEXT                                         
#define ETHIF_EQ2_ETHSWTPORTIND                                                                     
#define ETHIF_EQ2_ETHIFCTRLOFETHTRCVINDENDIDXOFETHTRCV                                              
#define ETHIF_EQ2_ETHIFCTRLOFETHTRCVINDSTARTIDXOFETHTRCV                                            
#define ETHIF_EQ2_ETHIFCTRLOFETHTRCVINDUSEDOFETHTRCV                                                
#define ETHIF_EQ2_ETHTRCVDRVAPIIDXOFETHTRCV                                                         
#define ETHIF_EQ2_MACSECSECUREDOFETHTRCV                                                            
#define ETHIF_EQ2_MKAPAEIDXOFETHTRCV                                                                
#define ETHIF_EQ2_SNVOFETHTRCV                                                                      
#define ETHIF_EQ2_CHECKWAKEUPOFETHTRCVDRVAPI                                                        
#define ETHIF_EQ2_GETBAUDRATEOFETHTRCVDRVAPI                                                        
#define ETHIF_EQ2_GETCABLEDIAGNOSTICSRESULTOFETHTRCVDRVAPI                                          
#define ETHIF_EQ2_GETDUPLEXMODEOFETHTRCVDRVAPI                                                      
#define ETHIF_EQ2_GETLINKSTATEOFETHTRCVDRVAPI                                                       
#define ETHIF_EQ2_GETPHYSIGNALQUALITYOFETHTRCVDRVAPI                                                
#define ETHIF_EQ2_GETTRCVMODEOFETHTRCVDRVAPI                                                        
#define ETHIF_EQ2_GETTRCVWAKEUPMODEOFETHTRCVDRVAPI                                                  
#define ETHIF_EQ2_RUNCABLEDIAGNOSTICOFETHTRCVDRVAPI                                                 
#define ETHIF_EQ2_SETPHYLOOPBACKMODEOFETHTRCVDRVAPI                                                 
#define ETHIF_EQ2_SETPHYTESTMODEOFETHTRCVDRVAPI                                                     
#define ETHIF_EQ2_SETPHYTXMODEOFETHTRCVDRVAPI                                                       
#define ETHIF_EQ2_SETTRCVMODEOFETHTRCVDRVAPI                                                        
#define ETHIF_EQ2_SETTRCVWAKEUPMODEOFETHTRCVDRVAPI                                                  
#define ETHIF_EQ2_STARTAUTONEGOFETHTRCVDRVAPI                                                       
#define ETHIF_EQ2_TRCVINITOFETHTRCVDRVAPI                                                           
#define ETHIF_EQ2_ETHIFCTRLIDXOFEXPLICITBUFRELEASEFILTER                                            
#define ETHIF_EQ2_USERIDXOFEXPLICITBUFRELEASEFILTER                                                 
#define ETHIF_EQ2_USERUSEDOFEXPLICITBUFRELEASEFILTER                                                
#define ETHIF_EQ2_MACADDROFGATEWAYSRCMACBLACKLIST                                                   
#define ETHIF_EQ2_LINKSTATECHGINDICATIONS                                                           
#define ETHIF_EQ2_ETHCTRLIDXOFMIRRORDEST                                                            
#define ETHIF_EQ2_KEEPSRCMACENABLEDOFMIRRORDEST                                                     
#define ETHIF_EQ2_ETHIFFRAMERXPOOLINDENDIDXOFPDUUSER                                                
#define ETHIF_EQ2_ETHIFFRAMERXPOOLINDSTARTIDXOFPDUUSER                                              
#define ETHIF_EQ2_ETHIFFRAMERXPOOLINDUSEDOFPDUUSER                                                  
#define ETHIF_EQ2_ETHIFFRAMETXPOOLSINDENDIDXOFPDUUSER                                               
#define ETHIF_EQ2_ETHIFFRAMETXPOOLSINDSTARTIDXOFPDUUSER                                             
#define ETHIF_EQ2_ETHIFFRAMETXPOOLSINDUSEDOFPDUUSER                                                 
#define ETHIF_EQ2_ETHERTYPEOFPDUUSER                                                                
#define ETHIF_EQ2_ETHSWTINDENDIDXOFPHYSLAYERINITELEMS                                               
#define ETHIF_EQ2_ETHSWTINDSTARTIDXOFPHYSLAYERINITELEMS                                             
#define ETHIF_EQ2_ETHSWTINDUSEDOFPHYSLAYERINITELEMS                                                 
#define ETHIF_EQ2_ETHTRCVIDXOFPHYSLAYERINITELEMS                                                    
#define ETHIF_EQ2_ETHTRCVUSEDOFPHYSLAYERINITELEMS                                                   
#define ETHIF_EQ2_ETHTRCVIDXOFPHYSLAYERMODEELEMS                                                    
#define ETHIF_EQ2_ETHTRCVUSEDOFPHYSLAYERMODEELEMS                                                   
#define ETHIF_EQ2_PORTGROUPIDXOFPHYSLAYERMODEELEMS                                                  
#define ETHIF_EQ2_PORTGROUPUSEDOFPHYSLAYERMODEELEMS                                                 
#define ETHIF_EQ2_ETHIFCTRLOFPORTGROUPINDENDIDXOFPORTGROUP                                          
#define ETHIF_EQ2_ETHIFCTRLOFPORTGROUPINDSTARTIDXOFPORTGROUP                                        
#define ETHIF_EQ2_ETHIFCTRLOFPORTGROUPINDUSEDOFPORTGROUP                                            
#define ETHIF_EQ2_ETHSWTPORTINDENDIDXOFPORTGROUP                                                    
#define ETHIF_EQ2_ETHSWTPORTINDSTARTIDXOFPORTGROUP                                                  
#define ETHIF_EQ2_HOSTANDUPLINKPORTTHRESHOLDOFPORTGROUP                                             
#define ETHIF_EQ2_LAXLINKAGGREGATIONENABLEDOFPORTGROUP                                              
#define ETHIF_EQ2_LINKAGGRTHRESHOLDOFPORTGROUP                                                      
#define ETHIF_EQ2_NOROLEPORTTHRESHOLDOFPORTGROUP                                                    
#define ETHIF_EQ2_SEMANTICOFPORTGROUP                                                               
#define ETHIF_EQ2_SNVOFPORTGROUP                                                                    
#define ETHIF_EQ2_PORTGROUPIND                                                                      
#define ETHIF_EQ2_RXINDICATIONS                                                                     
#define ETHIF_EQ2_RXINDICATIONSIND                                                                  
#define ETHIF_EQ2_TXCONFIRMATIONS                                                                   
#define ETHIF_EQ2_TXCONFIRMATIONSIND                                                                
#define ETHIF_EQ2_ETHERTYPEOFUSER                                                                   
#define ETHIF_EQ2_RXINDICATIONSINDENDIDXOFUSER                                                      
#define ETHIF_EQ2_RXINDICATIONSINDSTARTIDXOFUSER                                                    
#define ETHIF_EQ2_RXINDICATIONSINDUSEDOFUSER                                                        
#define ETHIF_EQ2_TXCONFIRMATIONSINDENDIDXOFUSER                                                    
#define ETHIF_EQ2_TXCONFIRMATIONSINDSTARTIDXOFUSER                                                  
#define ETHIF_EQ2_TXCONFIRMATIONSINDUSEDOFUSER                                                      
#define ETHIF_EQ2_ETHTRCVIDXOFWAKEUPMAP                                                             
#define ETHIF_EQ2_WAKEUPSOURCEOFWAKEUPMAP                                                           
#define ETHIF_EQ2_ETHCTRLINITCNTOFPCCONFIG                                                          
#define ETHIF_EQ2_ETHCTRLMODECNTOFPCCONFIG                                                          
#define ETHIF_EQ2_ETHCTRLOFPCCONFIG                                                                 
#define ETHIF_EQ2_ETHCTRLRXFRAMECNTOFPCCONFIG                                                       
#define ETHIF_EQ2_ETHCTRLSTATEOFPCCONFIG                                                            
#define ETHIF_EQ2_ETHDRVAPIOFPCCONFIG                                                               
#define ETHIF_EQ2_ETHIFCLKUNITOFPCCONFIG                                                            
#define ETHIF_EQ2_ETHIFCTRLINITSTATEOFPCCONFIG                                                      
#define ETHIF_EQ2_ETHIFCTRLLINKCOUNTOFPCCONFIG                                                      
#define ETHIF_EQ2_ETHIFCTRLLINKSTATEOFPCCONFIG                                                      
#define ETHIF_EQ2_ETHIFCTRLMODEOFPCCONFIG                                                           
#define ETHIF_EQ2_ETHIFCTRLOFETHTRCVINDOFPCCONFIG                                                   
#define ETHIF_EQ2_ETHIFCTRLOFPCCONFIG                                                               
#define ETHIF_EQ2_ETHIFCTRLOFPORTGROUPINDOFPCCONFIG                                                 
#define ETHIF_EQ2_ETHIFCTRLRXSTATSOFPCCONFIG                                                        
#define ETHIF_EQ2_ETHIFCTRLTXSTATSOFPCCONFIG                                                        
#define ETHIF_EQ2_ETHIFFRAMERXPDUOFPCCONFIG                                                         
#define ETHIF_EQ2_ETHIFFRAMERXPDUSTATEOFPCCONFIG                                                    
#define ETHIF_EQ2_ETHIFFRAMERXPOOLINDOFPCCONFIG                                                     
#define ETHIF_EQ2_ETHIFFRAMERXPOOLOFPCCONFIG                                                        
#define ETHIF_EQ2_ETHIFFRAMETXPDUOFPCCONFIG                                                         
#define ETHIF_EQ2_ETHIFFRAMETXPDUSTATEOFPCCONFIG                                                    
#define ETHIF_EQ2_ETHIFFRAMETXPOOLSINDOFPCCONFIG                                                    
#define ETHIF_EQ2_ETHIFFRAMETXPOOLSOFPCCONFIG                                                       
#define ETHIF_EQ2_ETHIFMEASUREMENTDATAOFPCCONFIG                                                    
#define ETHIF_EQ2_ETHIFPHYSCTRLCFGOFPCCONFIG                                                        
#define ETHIF_EQ2_ETHIFSWTPORTGROUPSTATEOFPCCONFIG                                                  
#define ETHIF_EQ2_ETHSWTDRVAPIOFPCCONFIG                                                            
#define ETHIF_EQ2_ETHSWTDRVOFPCCONFIG                                                               
#define ETHIF_EQ2_ETHSWTINDOFPCCONFIG                                                               
#define ETHIF_EQ2_ETHSWTINITCNTOFPCCONFIG                                                           
#define ETHIF_EQ2_ETHSWTOFPCCONFIG                                                                  
#define ETHIF_EQ2_ETHSWTPORTINETHSWTCONTEXTOFPCCONFIG                                               
#define ETHIF_EQ2_ETHSWTPORTINDOFPCCONFIG                                                           
#define ETHIF_EQ2_ETHSWTPORTLINKSTATEOFPCCONFIG                                                     
#define ETHIF_EQ2_ETHSWTPORTMODECNTOFPCCONFIG                                                       
#define ETHIF_EQ2_ETHSWTPORTOFPCCONFIG                                                              
#define ETHIF_EQ2_ETHTRCVDRVAPIOFPCCONFIG                                                           
#define ETHIF_EQ2_ETHTRCVINITCNTOFPCCONFIG                                                          
#define ETHIF_EQ2_ETHTRCVLINKSTATEOFPCCONFIG                                                        
#define ETHIF_EQ2_ETHTRCVMODECNTOFPCCONFIG                                                          
#define ETHIF_EQ2_ETHTRCVOFPCCONFIG                                                                 
#define ETHIF_EQ2_ETHTRCVSTATEOFPCCONFIG                                                            
#define ETHIF_EQ2_EXPLICITBUFRELEASEFILTEROFPCCONFIG                                                
#define ETHIF_EQ2_GATEWAYSRCMACBLACKLISTOFPCCONFIG                                                  
#define ETHIF_EQ2_INITLOCKEDOFPCCONFIG                                                              
#define ETHIF_EQ2_LINKSTATECHGINDICATIONSOFPCCONFIG                                                 
#define ETHIF_EQ2_LINKSTATECHGMAINRELOADOFPCCONFIG                                                  
#define ETHIF_EQ2_MAINFUNCSTATEDECOUPLEFREQCNTOFPCCONFIG                                            
#define ETHIF_EQ2_MAXFRAMERXPERETHCTRLOFPCCONFIG                                                    
#define ETHIF_EQ2_MAXTXBUFPERETHCTRLOFPCCONFIG                                                      
#define ETHIF_EQ2_MIRRORDESTOFPCCONFIG                                                              
#define ETHIF_EQ2_MIRRORTXINFOOFPCCONFIG                                                            
#define ETHIF_EQ2_MODECHANGELOCKEDOFPCCONFIG                                                        
#define ETHIF_EQ2_PDUUSEROFPCCONFIG                                                                 
#define ETHIF_EQ2_PHYSLAYERINITELEMSOFPCCONFIG                                                      
#define ETHIF_EQ2_PHYSLAYERMODEELEMSOFPCCONFIG                                                      
#define ETHIF_EQ2_PORTGROUPHOSTORUPLINKPORTROLELINKCOUNTOFPCCONFIG                                  
#define ETHIF_EQ2_PORTGROUPINDOFPCCONFIG                                                            
#define ETHIF_EQ2_PORTGROUPLAXLINKAGGREGATIONCOUNTOFPCCONFIG                                        
#define ETHIF_EQ2_PORTGROUPLINKSTATEOFPCCONFIG                                                      
#define ETHIF_EQ2_PORTGROUPMODEOFPCCONFIG                                                           
#define ETHIF_EQ2_PORTGROUPNOROLELINKCOUNTOFPCCONFIG                                                
#define ETHIF_EQ2_PORTGROUPOFPCCONFIG                                                               
#define ETHIF_EQ2_PORTSIGNALQUALITYRESULTOFPCCONFIG                                                 
#define ETHIF_EQ2_PORTSTARTUPACTIVETIMECOUNTEROFPCCONFIG                                            
#define ETHIF_EQ2_PORTSTARTUPACTIVETIMEFREQOFPCCONFIG                                               
#define ETHIF_EQ2_PORTSTARTUPACTIVETIMERACTIVEOFPCCONFIG                                            
#define ETHIF_EQ2_RXINDICATIONSINDOFPCCONFIG                                                        
#define ETHIF_EQ2_RXINDICATIONSOFPCCONFIG                                                           
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!]
#define ETHIF_EQ2_SETCONTROLLERMODETIMEOUTOFPCCONFIG
[!ENDIF!]                                                
#define ETHIF_EQ2_SIGNALQUALITYCHGMAINRELOADOFPCCONFIG                                              
#define ETHIF_EQ2_SIGNALQUALITYDECOUPLEFREQCNTOFPCCONFIG                                            
#define ETHIF_EQ2_SIGNALQUALITYRESULTOFPCCONFIG                                                     
#define ETHIF_EQ2_SIZEOFETHCTRLOFPCCONFIG                                                           
#define ETHIF_EQ2_SIZEOFETHCTRLRXFRAMECNTOFPCCONFIG                                                 
#define ETHIF_EQ2_SIZEOFETHDRVAPIOFPCCONFIG                                                         
#define ETHIF_EQ2_SIZEOFETHIFCLKUNITOFPCCONFIG                                                      
#define ETHIF_EQ2_SIZEOFETHIFCTRLOFETHTRCVINDOFPCCONFIG                                             
#define ETHIF_EQ2_SIZEOFETHIFCTRLOFPCCONFIG                                                         
#define ETHIF_EQ2_SIZEOFETHIFCTRLOFPORTGROUPINDOFPCCONFIG                                           
#define ETHIF_EQ2_SIZEOFETHIFFRAMERXPDUOFPCCONFIG                                                   
#define ETHIF_EQ2_SIZEOFETHIFFRAMERXPOOLINDOFPCCONFIG                                               
#define ETHIF_EQ2_SIZEOFETHIFFRAMERXPOOLOFPCCONFIG                                                  
#define ETHIF_EQ2_SIZEOFETHIFFRAMETXPDUOFPCCONFIG                                                   
#define ETHIF_EQ2_SIZEOFETHIFFRAMETXPOOLSINDOFPCCONFIG                                              
#define ETHIF_EQ2_SIZEOFETHIFFRAMETXPOOLSOFPCCONFIG                                                 
#define ETHIF_EQ2_SIZEOFETHIFMEASUREMENTDATAOFPCCONFIG                                              
#define ETHIF_EQ2_SIZEOFETHIFPHYSCTRLCFGOFPCCONFIG                                                  
#define ETHIF_EQ2_SIZEOFETHSWTDRVAPIOFPCCONFIG                                                      
#define ETHIF_EQ2_SIZEOFETHSWTDRVOFPCCONFIG                                                         
#define ETHIF_EQ2_SIZEOFETHSWTINDOFPCCONFIG                                                         
#define ETHIF_EQ2_SIZEOFETHSWTOFPCCONFIG                                                            
#define ETHIF_EQ2_SIZEOFETHSWTPORTINETHSWTCONTEXTOFPCCONFIG                                         
#define ETHIF_EQ2_SIZEOFETHSWTPORTINDOFPCCONFIG                                                     
#define ETHIF_EQ2_SIZEOFETHSWTPORTOFPCCONFIG                                                        
#define ETHIF_EQ2_SIZEOFETHTRCVDRVAPIOFPCCONFIG                                                     
#define ETHIF_EQ2_SIZEOFETHTRCVOFPCCONFIG                                                           
#define ETHIF_EQ2_SIZEOFEXPLICITBUFRELEASEFILTEROFPCCONFIG                                          
#define ETHIF_EQ2_SIZEOFGATEWAYSRCMACBLACKLISTOFPCCONFIG                                            
#define ETHIF_EQ2_SIZEOFLINKSTATECHGINDICATIONSOFPCCONFIG                                           
#define ETHIF_EQ2_SIZEOFMIRRORDESTOFPCCONFIG                                                        
#define ETHIF_EQ2_SIZEOFMIRRORTXINFOOFPCCONFIG                                                      
#define ETHIF_EQ2_SIZEOFPDUUSEROFPCCONFIG                                                           
#define ETHIF_EQ2_SIZEOFPHYSLAYERINITELEMSOFPCCONFIG                                                
#define ETHIF_EQ2_SIZEOFPHYSLAYERMODEELEMSOFPCCONFIG                                                
#define ETHIF_EQ2_SIZEOFPORTGROUPINDOFPCCONFIG                                                      
#define ETHIF_EQ2_SIZEOFPORTGROUPOFPCCONFIG                                                         
#define ETHIF_EQ2_SIZEOFRXINDICATIONSINDOFPCCONFIG                                                  
#define ETHIF_EQ2_SIZEOFRXINDICATIONSOFPCCONFIG                                                     
#define ETHIF_EQ2_SIZEOFTXCONFIRMATIONSINDOFPCCONFIG                                                
#define ETHIF_EQ2_SIZEOFTXCONFIRMATIONSOFPCCONFIG                                                   
#define ETHIF_EQ2_SIZEOFTXCONTEXTOFPCCONFIG                                                         
#define ETHIF_EQ2_SIZEOFUSEROFPCCONFIG                                                              
#define ETHIF_EQ2_SIZEOFWAKEUPMAPOFPCCONFIG                                                         
#define ETHIF_EQ2_SRCMACADDRBUFFEROFPCCONFIG                                                        
#define ETHIF_EQ2_TXCONFIRMATIONSINDOFPCCONFIG                                                      
#define ETHIF_EQ2_TXCONFIRMATIONSOFPCCONFIG                                                         
#define ETHIF_EQ2_TXCONTEXTOFPCCONFIG                                                               
#define ETHIF_EQ2_USEROFPCCONFIG                                                                    
#define ETHIF_EQ2_WAKEUPMAPOFPCCONFIG                                                               
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCSymbolicInitializationPointers  EthIf Symbolic Initialization Pointers (PRE_COMPILE)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/ 
#define EthIf_Config_Ptr                                                                            &(EthIf_PCConfig.Config)  /**< symbolic identifier which shall be used to initialize 'EthIf' */
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCInitializationSymbols  EthIf Initialization Symbols (PRE_COMPILE)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/ 
#define EthIf_Config                                                                                EthIf_PCConfig.Config  /**< symbolic identifier which could be used to initialize 'EthIf */
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCGeneral  EthIf General (PRE_COMPILE)
  \brief  General constant defines not associated with a group of defines.
  \{
*/ 
#define ETHIF_CHECK_INIT_POINTER                                                                    STD_OFF  /**< STD_ON if the init pointer shall not be used as NULL_PTR and a check shall validate this. */
#define ETHIF_FINAL_MAGIC_NUMBER                                                                    0x891Eu  /**< the precompile constant to validate the size of the initialization structure at initialization time of EthIf */
#define ETHIF_INDIVIDUAL_POSTBUILD                                                                  STD_OFF  /**< the precompile constant to check, that the module is individual postbuildable. The module 'EthIf' is not configured to be postbuild capable. */
#define ETHIF_INIT_DATA                                                                             ETHIF_CONST  /**< CompilerMemClassDefine for the initialization data. */
#define ETHIF_INIT_DATA_HASH_CODE                                                                   -1222514382  /**< the precompile constant to validate the initialization structure at initialization time of EthIf with a hashcode. The seed value is '0x891Eu' */
#define ETHIF_USE_ECUM_BSW_ERROR_HOOK                                                               STD_OFF  /**< STD_ON if the EcuM_BswErrorHook shall be called in the ConfigPtr check. */
#define ETHIF_USE_INIT_POINTER                                                                      STD_ON  /**< STD_ON if the init pointer EthIf shall be used. */
/** 
  \}
*/ 


/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  EthIfPCIterableTypes  EthIf Iterable Types (PRE_COMPILE)
  \brief  These type definitions are used to iterate over an array with least processor cycles for variable access as possible.
  \{
*/ 
/**   \brief  type used to iterate EthIf_EthCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthCtrl() } \endspec */ 
typedef uint8_least EthIf_EthCtrlIterType;

/**   \brief  type used to iterate EthIf_EthCtrlRxFrameCnt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthCtrlRxFrameCnt() } \endspec */ 
typedef uint8_least EthIf_EthCtrlRxFrameCntIterType;

/**   \brief  type used to iterate EthIf_EthDrvApi */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthDrvApi() } \endspec */ 
typedef uint8_least EthIf_EthDrvApiIterType;

/**   \brief  type used to iterate EthIf_EthIfClkUnit */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfClkUnit() } \endspec */ 
typedef uint8_least EthIf_EthIfClkUnitIterType;

/**   \brief  type used to iterate EthIf_EthIfCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrl() } \endspec */ 
typedef uint8_least EthIf_EthIfCtrlIterType;

/**   \brief  type used to iterate EthIf_EthIfCtrlOfEthTrcvInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlOfEthTrcvInd() } \endspec */ 
typedef uint8_least EthIf_EthIfCtrlOfEthTrcvIndIterType;

/**   \brief  type used to iterate EthIf_EthIfCtrlOfPortGroupInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlOfPortGroupInd() } \endspec */ 
typedef uint8_least EthIf_EthIfCtrlOfPortGroupIndIterType;

/**   \brief  type used to iterate EthIf_EthIfFrameRxPdu */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameRxPdu() } \endspec */ 
typedef uint8_least EthIf_EthIfFrameRxPduIterType;

/**   \brief  type used to iterate EthIf_EthIfFrameRxPool */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameRxPool() } \endspec */ 
typedef uint8_least EthIf_EthIfFrameRxPoolIterType;

/**   \brief  type used to iterate EthIf_EthIfFrameRxPoolInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameRxPoolInd() } \endspec */ 
typedef uint8_least EthIf_EthIfFrameRxPoolIndIterType;

/**   \brief  type used to iterate EthIf_EthIfFrameTxPdu */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameTxPdu() } \endspec */ 
typedef uint8_least EthIf_EthIfFrameTxPduIterType;

/**   \brief  type used to iterate EthIf_EthIfFrameTxPools */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameTxPools() } \endspec */ 
typedef uint8_least EthIf_EthIfFrameTxPoolsIterType;

/**   \brief  type used to iterate EthIf_EthIfFrameTxPoolsInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameTxPoolsInd() } \endspec */ 
typedef uint8_least EthIf_EthIfFrameTxPoolsIndIterType;

/**   \brief  type used to iterate EthIf_EthIfMeasurementData */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfMeasurementData() } \endspec */ 
typedef uint8_least EthIf_EthIfMeasurementDataIterType;

/**   \brief  type used to iterate EthIf_EthIfPhysCtrlCfg */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfPhysCtrlCfg() } \endspec */ 
typedef uint8_least EthIf_EthIfPhysCtrlCfgIterType;

/**   \brief  type used to iterate EthIf_EthSwt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwt() } \endspec */ 
typedef uint8_least EthIf_EthSwtIterType;

/**   \brief  type used to iterate EthIf_EthSwtDrv */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtDrv() } \endspec */ 
typedef uint8_least EthIf_EthSwtDrvIterType;

/**   \brief  type used to iterate EthIf_EthSwtDrvApi */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtDrvApi() } \endspec */ 
typedef uint8_least EthIf_EthSwtDrvApiIterType;

/**   \brief  type used to iterate EthIf_EthSwtInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtInd() } \endspec */ 
typedef uint8_least EthIf_EthSwtIndIterType;

/**   \brief  type used to iterate EthIf_EthSwtPort */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPort() } \endspec */ 
typedef uint8_least EthIf_EthSwtPortIterType;

/**   \brief  type used to iterate EthIf_EthSwtPortInEthSwtContext */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPortInEthSwtContext() } \endspec */ 
typedef uint8_least EthIf_EthSwtPortInEthSwtContextIterType;

/**   \brief  type used to iterate EthIf_EthSwtPortInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPortInd() } \endspec */ 
typedef uint8_least EthIf_EthSwtPortIndIterType;

/**   \brief  type used to iterate EthIf_EthTrcv */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcv() } \endspec */ 
typedef uint8_least EthIf_EthTrcvIterType;

/**   \brief  type used to iterate EthIf_EthTrcvDrvApi */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcvDrvApi() } \endspec */ 
typedef uint8_least EthIf_EthTrcvDrvApiIterType;

/**   \brief  type used to iterate EthIf_ExplicitBufReleaseFilter */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfExplicitBufReleaseFilter() } \endspec */ 
typedef uint8_least EthIf_ExplicitBufReleaseFilterIterType;

/**   \brief  type used to iterate EthIf_GatewaySrcMacBlackList */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfGatewaySrcMacBlackList() } \endspec */ 
typedef uint8_least EthIf_GatewaySrcMacBlackListIterType;

/**   \brief  type used to iterate EthIf_LinkStateChgIndications */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfLinkStateChgIndications() } \endspec */ 
typedef uint8_least EthIf_LinkStateChgIndicationsIterType;

/**   \brief  type used to iterate EthIf_MirrorDest */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfMirrorDest() } \endspec */ 
typedef uint8_least EthIf_MirrorDestIterType;

/**   \brief  type used to iterate EthIf_MirrorTxInfo */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfMirrorTxInfo() } \endspec */ 
typedef uint8_least EthIf_MirrorTxInfoIterType;

/**   \brief  type used to iterate EthIf_PduUser */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPduUser() } \endspec */ 
typedef uint8_least EthIf_PduUserIterType;

/**   \brief  type used to iterate EthIf_PhysLayerInitElems */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPhysLayerInitElems() } \endspec */ 
typedef uint8_least EthIf_PhysLayerInitElemsIterType;

/**   \brief  type used to iterate EthIf_PhysLayerModeElems */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPhysLayerModeElems() } \endspec */ 
typedef uint8_least EthIf_PhysLayerModeElemsIterType;

/**   \brief  type used to iterate EthIf_PortGroup */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroup() } \endspec */ 
typedef uint8_least EthIf_PortGroupIterType;

/**   \brief  type used to iterate EthIf_PortGroupInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroupInd() } \endspec */ 
typedef uint8_least EthIf_PortGroupIndIterType;

/**   \brief  type used to iterate EthIf_RxIndications */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfRxIndications() } \endspec */ 
typedef uint8_least EthIf_RxIndicationsIterType;

/**   \brief  type used to iterate EthIf_RxIndicationsInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfRxIndicationsInd() } \endspec */ 
typedef uint8_least EthIf_RxIndicationsIndIterType;

/**   \brief  type used to iterate EthIf_TxConfirmations */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfTxConfirmations() } \endspec */ 
typedef uint8_least EthIf_TxConfirmationsIterType;

/**   \brief  type used to iterate EthIf_TxConfirmationsInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfTxConfirmationsInd() } \endspec */ 
typedef uint8_least EthIf_TxConfirmationsIndIterType;

/**   \brief  type used to iterate EthIf_TxContext */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfTxContext() } \endspec */ 
typedef uint8_least EthIf_TxContextIterType;

/**   \brief  type used to iterate EthIf_User */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfUser() } \endspec */ 
typedef uint8_least EthIf_UserIterType;

/**   \brief  type used to iterate EthIf_WakeupMap */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfWakeupMap() } \endspec */ 
typedef uint8_least EthIf_WakeupMapIterType;

/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCIterableTypesWithSizeRelations  EthIf Iterable Types With Size Relations (PRE_COMPILE)
  \brief  These type definitions are used to iterate over a VAR based array with the same iterator as the related CONST array.
  \{
*/ 
/**   \brief  type used to iterate EthIf_EthCtrlInitCnt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthCtrlInitCnt() } \endspec */ 
typedef EthIf_EthCtrlIterType EthIf_EthCtrlInitCntIterType;

/**   \brief  type used to iterate EthIf_EthCtrlModeCnt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthCtrlModeCnt() } \endspec */ 
typedef EthIf_EthCtrlIterType EthIf_EthCtrlModeCntIterType;

/**   \brief  type used to iterate EthIf_EthCtrlState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthCtrlState() } \endspec */ 
typedef EthIf_EthIfCtrlIterType EthIf_EthCtrlStateIterType;

/**   \brief  type used to iterate EthIf_EthIfCtrlInitState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlInitState() } \endspec */ 
typedef EthIf_EthIfCtrlIterType EthIf_EthIfCtrlInitStateIterType;

/**   \brief  type used to iterate EthIf_EthIfCtrlLinkCount */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlLinkCount() } \endspec */ 
typedef EthIf_EthIfCtrlIterType EthIf_EthIfCtrlLinkCountIterType;

/**   \brief  type used to iterate EthIf_EthIfCtrlLinkState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlLinkState() } \endspec */ 
typedef EthIf_EthIfCtrlIterType EthIf_EthIfCtrlLinkStateIterType;

/**   \brief  type used to iterate EthIf_EthIfCtrlMode */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlMode() } \endspec */ 
typedef EthIf_EthIfCtrlIterType EthIf_EthIfCtrlModeIterType;

/**   \brief  type used to iterate EthIf_EthIfCtrlRxStats */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlRxStats() } \endspec */ 
typedef EthIf_EthIfCtrlIterType EthIf_EthIfCtrlRxStatsIterType;

/**   \brief  type used to iterate EthIf_EthIfCtrlTxStats */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlTxStats() } \endspec */ 
typedef EthIf_EthIfCtrlIterType EthIf_EthIfCtrlTxStatsIterType;

/**   \brief  type used to iterate EthIf_EthIfFrameRxPduState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameRxPduState() } \endspec */ 
typedef EthIf_EthIfFrameRxPduIterType EthIf_EthIfFrameRxPduStateIterType;

/**   \brief  type used to iterate EthIf_EthIfFrameTxPduState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameTxPduState() } \endspec */ 
typedef EthIf_EthIfFrameTxPduIterType EthIf_EthIfFrameTxPduStateIterType;

/**   \brief  type used to iterate EthIf_EthIfSwtPortGroupState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfSwtPortGroupState() } \endspec */ 
typedef EthIf_EthIfCtrlIterType EthIf_EthIfSwtPortGroupStateIterType;

/**   \brief  type used to iterate EthIf_EthSwtInitCnt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtInitCnt() } \endspec */ 
typedef EthIf_EthSwtIterType EthIf_EthSwtInitCntIterType;

/**   \brief  type used to iterate EthIf_EthSwtPortLinkState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPortLinkState() } \endspec */ 
typedef EthIf_EthSwtPortIterType EthIf_EthSwtPortLinkStateIterType;

/**   \brief  type used to iterate EthIf_EthSwtPortModeCnt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPortModeCnt() } \endspec */ 
typedef EthIf_EthSwtPortIterType EthIf_EthSwtPortModeCntIterType;

/**   \brief  type used to iterate EthIf_EthTrcvInitCnt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcvInitCnt() } \endspec */ 
typedef EthIf_EthTrcvIterType EthIf_EthTrcvInitCntIterType;

/**   \brief  type used to iterate EthIf_EthTrcvLinkState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcvLinkState() } \endspec */ 
typedef EthIf_EthTrcvIterType EthIf_EthTrcvLinkStateIterType;

/**   \brief  type used to iterate EthIf_EthTrcvModeCnt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcvModeCnt() } \endspec */ 
typedef EthIf_EthTrcvIterType EthIf_EthTrcvModeCntIterType;

/**   \brief  type used to iterate EthIf_EthTrcvState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcvState() } \endspec */ 
typedef EthIf_EthIfCtrlIterType EthIf_EthTrcvStateIterType;

/**   \brief  type used to iterate EthIf_PortGroupHostOrUpLinkPortRoleLinkCount */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroupHostOrUpLinkPortRoleLinkCount() } \endspec */ 
typedef EthIf_PortGroupIterType EthIf_PortGroupHostOrUpLinkPortRoleLinkCountIterType;

/**   \brief  type used to iterate EthIf_PortGroupLaxLinkAggregationCount */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroupLaxLinkAggregationCount() } \endspec */ 
typedef EthIf_PortGroupIterType EthIf_PortGroupLaxLinkAggregationCountIterType;

/**   \brief  type used to iterate EthIf_PortGroupLinkState */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroupLinkState() } \endspec */ 
typedef EthIf_PortGroupIterType EthIf_PortGroupLinkStateIterType;

/**   \brief  type used to iterate EthIf_PortGroupMode */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroupMode() } \endspec */ 
typedef EthIf_PortGroupIterType EthIf_PortGroupModeIterType;

/**   \brief  type used to iterate EthIf_PortGroupNoRoleLinkCount */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroupNoRoleLinkCount() } \endspec */ 
typedef EthIf_PortGroupIterType EthIf_PortGroupNoRoleLinkCountIterType;

/**   \brief  type used to iterate EthIf_PortSignalQualityResult */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortSignalQualityResult() } \endspec */ 
typedef EthIf_EthSwtPortIterType EthIf_PortSignalQualityResultIterType;

/**   \brief  type used to iterate EthIf_SignalQualityResult */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfSignalQualityResult() } \endspec */ 
typedef EthIf_EthTrcvIterType EthIf_SignalQualityResultIterType;

/**   \brief  type used to iterate EthIf_SrcMacAddrBuffer */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfSrcMacAddrBuffer() } \endspec */ 
typedef EthIf_EthCtrlIterType EthIf_SrcMacAddrBufferIterType;

/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCValueTypes  EthIf Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
/**   \brief  value based type definition for EthIf_EthDrvApiIdxOfEthCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthDrvApi() } \endspec */ 
typedef uint8 EthIf_EthDrvApiIdxOfEthCtrlType;

/**   \brief  value based type definition for EthIf_SnvOfEthCtrl */
typedef uint32 EthIf_SnvOfEthCtrlType;

/**   \brief  value based type definition for EthIf_TxContextEndIdxOfEthCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfTxContext() } \endspec */ 
typedef uint8 EthIf_TxContextEndIdxOfEthCtrlType;

/**   \brief  value based type definition for EthIf_TxContextStartIdxOfEthCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfTxContext() } \endspec */ 
typedef uint8 EthIf_TxContextStartIdxOfEthCtrlType;

/**   \brief  value based type definition for EthIf_EthCtrlInitCnt */
typedef uint8 EthIf_EthCtrlInitCntType;

/**   \brief  value based type definition for EthIf_EthCtrlModeCnt */
typedef uint8 EthIf_EthCtrlModeCntType;

/**   \brief  value based type definition for EthIf_EthCtrlRxFrameCnt */
typedef uint8 EthIf_EthCtrlRxFrameCntType;

/**   \brief  value based type definition for EthIf_EthClkUnitIdxOfEthIfClkUnit */
typedef uint32 EthIf_EthClkUnitIdxOfEthIfClkUnitType;

/**   \brief  value based type definition for EthIf_EthIfClkUnitIdxOfEthIfClkUnit */
typedef uint32 EthIf_EthIfClkUnitIdxOfEthIfClkUnitType;

/**   \brief  value based type definition for EthIf_EthCtrlIdxOfEthIfCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthCtrl() } \endspec */ 
typedef uint8 EthIf_EthCtrlIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_EthIfPhysCtrlCfgIdxOfEthIfCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfPhysCtrlCfg() } \endspec */ 
typedef uint8 EthIf_EthIfPhysCtrlCfgIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_EthSwtDrvApiIdxOfEthIfCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtDrvApi() } \endspec */ 
typedef uint8 EthIf_EthSwtDrvApiIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_EthSwtDrvApiUsedOfEthIfCtrl */
typedef boolean EthIf_EthSwtDrvApiUsedOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_GatewayDestEthIfCtrlIdxIdxOfEthIfCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrl() } \endspec */ 
typedef uint8 EthIf_GatewayDestEthIfCtrlIdxIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_GatewayDestEthIfCtrlIdxOfEthIfCtrl */
typedef uint8 EthIf_GatewayDestEthIfCtrlIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_GatewayDestEthIfCtrlIdxUsedOfEthIfCtrl */
typedef boolean EthIf_GatewayDestEthIfCtrlIdxUsedOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_LinkAggrThresholdOfEthIfCtrl */
typedef uint8 EthIf_LinkAggrThresholdOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_MacSecTypeOfEthIfCtrl */
typedef uint8 EthIf_MacSecTypeOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_MirrorRxDestIdxIdxOfEthIfCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfMirrorDest() } \endspec */ 
typedef uint8 EthIf_MirrorRxDestIdxIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_MirrorRxDestIdxOfEthIfCtrl */
typedef uint8 EthIf_MirrorRxDestIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_MirrorRxDestIdxUsedOfEthIfCtrl */
typedef boolean EthIf_MirrorRxDestIdxUsedOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_MirrorTxDestIdxIdxOfEthIfCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfMirrorDest() } \endspec */ 
typedef uint8 EthIf_MirrorTxDestIdxIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_MirrorTxDestIdxOfEthIfCtrl */
typedef uint8 EthIf_MirrorTxDestIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_MirrorTxDestIdxUsedOfEthIfCtrl */
typedef boolean EthIf_MirrorTxDestIdxUsedOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_MtuOfEthIfCtrl */
typedef uint16 EthIf_MtuOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_PhysLayerInitElemsIdxOfEthIfCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPhysLayerInitElems() } \endspec */ 
typedef uint8 EthIf_PhysLayerInitElemsIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_PhysLayerModeElemsIdxOfEthIfCtrl */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPhysLayerModeElems() } \endspec */ 
typedef uint8 EthIf_PhysLayerModeElemsIdxOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_SnvOfEthIfCtrl */
typedef uint32 EthIf_SnvOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_TypeOfEthIfCtrl */
typedef uint8 EthIf_TypeOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_VlanIdOfEthIfCtrl */
typedef uint16 EthIf_VlanIdOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_EthIfCtrlLinkCount */
typedef uint8 EthIf_EthIfCtrlLinkCountType;

/**   \brief  value based type definition for EthIf_EthIfCtrlOfEthTrcvInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrl() } \endspec */ 
typedef uint8 EthIf_EthIfCtrlOfEthTrcvIndType;

/**   \brief  value based type definition for EthIf_EthIfCtrlOfPortGroupInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrl() } \endspec */ 
typedef uint8 EthIf_EthIfCtrlOfPortGroupIndType;

/**   \brief  value based type definition for EthIf_NumRxBytesOfEthIfCtrlRxStats */
typedef uint32 EthIf_NumRxBytesOfEthIfCtrlRxStatsType;

/**   \brief  value based type definition for EthIf_NumRxPktsOfEthIfCtrlRxStats */
typedef uint32 EthIf_NumRxPktsOfEthIfCtrlRxStatsType;

/**   \brief  value based type definition for EthIf_NumTxBytesOfEthIfCtrlTxStats */
typedef uint32 EthIf_NumTxBytesOfEthIfCtrlTxStatsType;

/**   \brief  value based type definition for EthIf_NumTxPktsOfEthIfCtrlTxStats */
typedef uint32 EthIf_NumTxPktsOfEthIfCtrlTxStatsType;

/**   \brief  value based type definition for EthIf_EthIfFrameRxPduIdOfEthIfFrameRxPdu */
typedef uint32 EthIf_EthIfFrameRxPduIdOfEthIfFrameRxPduType;

/**   \brief  value based type definition for EthIf_KeepLocalBufferOfEthIfFrameRxPdu */
typedef boolean EthIf_KeepLocalBufferOfEthIfFrameRxPduType;

/**   \brief  value based type definition for EthIf_UlPduIdOfEthIfFrameRxPdu */
typedef uint8 EthIf_UlPduIdOfEthIfFrameRxPduType;

/**   \brief  value based type definition for EthIf_LinkedRxPduIdxOfEthIfFrameRxPduState */
typedef uint8 EthIf_LinkedRxPduIdxOfEthIfFrameRxPduStateType;

/**   \brief  value based type definition for EthIf_StateOfEthIfFrameRxPduState */
typedef uint8 EthIf_StateOfEthIfFrameRxPduStateType;

/**   \brief  value based type definition for EthIf_EthIfCtrlIdxOfEthIfFrameRxPool */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrl() } \endspec */ 
typedef uint8 EthIf_EthIfCtrlIdxOfEthIfFrameRxPoolType;

/**   \brief  value based type definition for EthIf_EthIfCtrlUsedOfEthIfFrameRxPool */
typedef boolean EthIf_EthIfCtrlUsedOfEthIfFrameRxPoolType;

/**   \brief  value based type definition for EthIf_EthIfFrameRxPduEndIdxOfEthIfFrameRxPool */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameRxPdu() } \endspec */ 
typedef uint8 EthIf_EthIfFrameRxPduEndIdxOfEthIfFrameRxPoolType;

/**   \brief  value based type definition for EthIf_EthIfFrameRxPduStartIdxOfEthIfFrameRxPool */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameRxPdu() } \endspec */ 
typedef uint8 EthIf_EthIfFrameRxPduStartIdxOfEthIfFrameRxPoolType;

/**   \brief  value based type definition for EthIf_EthIfFrameRxPduUsedOfEthIfFrameRxPool */
typedef boolean EthIf_EthIfFrameRxPduUsedOfEthIfFrameRxPoolType;

/**   \brief  value based type definition for EthIf_EthIfFrameRxPoolInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameRxPool() } \endspec */ 
typedef uint8 EthIf_EthIfFrameRxPoolIndType;

/**   \brief  value based type definition for EthIf_EthIfFrameTxPduIdOfEthIfFrameTxPdu */
typedef uint32 EthIf_EthIfFrameTxPduIdOfEthIfFrameTxPduType;

/**   \brief  value based type definition for EthIf_KeepLocalBufferOfEthIfFrameTxPdu */
typedef boolean EthIf_KeepLocalBufferOfEthIfFrameTxPduType;

/**   \brief  value based type definition for EthIf_UlPduIdOfEthIfFrameTxPdu */
typedef uint8 EthIf_UlPduIdOfEthIfFrameTxPduType;

/**   \brief  value based type definition for EthIf_LinkedTxPduIdxOfEthIfFrameTxPduState */
typedef uint8 EthIf_LinkedTxPduIdxOfEthIfFrameTxPduStateType;

/**   \brief  value based type definition for EthIf_StateOfEthIfFrameTxPduState */
typedef uint8 EthIf_StateOfEthIfFrameTxPduStateType;

/**   \brief  value based type definition for EthIf_EthIfCtrlIdxOfEthIfFrameTxPools */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrl() } \endspec */ 
typedef uint8 EthIf_EthIfCtrlIdxOfEthIfFrameTxPoolsType;

/**   \brief  value based type definition for EthIf_EthIfCtrlUsedOfEthIfFrameTxPools */
typedef boolean EthIf_EthIfCtrlUsedOfEthIfFrameTxPoolsType;

/**   \brief  value based type definition for EthIf_EthIfFrameTxPduEndIdxOfEthIfFrameTxPools */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameTxPdu() } \endspec */ 
typedef uint8 EthIf_EthIfFrameTxPduEndIdxOfEthIfFrameTxPoolsType;

/**   \brief  value based type definition for EthIf_EthIfFrameTxPduStartIdxOfEthIfFrameTxPools */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameTxPdu() } \endspec */ 
typedef uint8 EthIf_EthIfFrameTxPduStartIdxOfEthIfFrameTxPoolsType;

/**   \brief  value based type definition for EthIf_EthIfFrameTxPduUsedOfEthIfFrameTxPools */
typedef boolean EthIf_EthIfFrameTxPduUsedOfEthIfFrameTxPoolsType;

/**   \brief  value based type definition for EthIf_FrameTxPriorityOfEthIfFrameTxPools */
typedef uint8 EthIf_FrameTxPriorityOfEthIfFrameTxPoolsType;

/**   \brief  value based type definition for EthIf_EthIfFrameTxPoolsInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameTxPools() } \endspec */ 
typedef uint8 EthIf_EthIfFrameTxPoolsIndType;

/**   \brief  value based type definition for EthIf_DropCtrlIdxOfEthIfMeasurementData */
typedef uint32 EthIf_DropCtrlIdxOfEthIfMeasurementDataType;

/**   \brief  value based type definition for EthIf_UnknownEtherTypeOfEthIfMeasurementData */
typedef uint32 EthIf_UnknownEtherTypeOfEthIfMeasurementDataType;

/**   \brief  value based type definition for EthIf_VlanDoubleTaggedOfEthIfMeasurementData */
typedef uint32 EthIf_VlanDoubleTaggedOfEthIfMeasurementDataType;

/**   \brief  value based type definition for EthIf_EthCtrlIdxOfEthIfPhysCtrlCfg */
typedef uint32 EthIf_EthCtrlIdxOfEthIfPhysCtrlCfgType;

/**   \brief  value based type definition for EthIf_EthDrvApiIdxOfEthIfPhysCtrlCfg */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthDrvApi() } \endspec */ 
typedef uint8 EthIf_EthDrvApiIdxOfEthIfPhysCtrlCfgType;

/**   \brief  value based type definition for EthIf_EthIfClkUnitEndIdxOfEthIfPhysCtrlCfg */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfClkUnit() } \endspec */ 
typedef uint8 EthIf_EthIfClkUnitEndIdxOfEthIfPhysCtrlCfgType;

/**   \brief  value based type definition for EthIf_EthIfClkUnitStartIdxOfEthIfPhysCtrlCfg */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfClkUnit() } \endspec */ 
typedef uint8 EthIf_EthIfClkUnitStartIdxOfEthIfPhysCtrlCfgType;

/**   \brief  value based type definition for EthIf_EthIfClkUnitUsedOfEthIfPhysCtrlCfg */
typedef boolean EthIf_EthIfClkUnitUsedOfEthIfPhysCtrlCfgType;

/**   \brief  value based type definition for EthIf_EthIfPhysControllerIdxOfEthIfPhysCtrlCfg */
typedef uint32 EthIf_EthIfPhysControllerIdxOfEthIfPhysCtrlCfgType;

/**   \brief  value based type definition for EthIf_EthPhcSupportAvailableOfEthIfPhysCtrlCfg */
typedef boolean EthIf_EthPhcSupportAvailableOfEthIfPhysCtrlCfgType;

/**   \brief  value based type definition for EthIf_EthSwtDrvApiIdxOfEthSwt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtDrvApi() } \endspec */ 
typedef uint8 EthIf_EthSwtDrvApiIdxOfEthSwtType;

/**   \brief  value based type definition for EthIf_EthSwtPortInEthSwtContextEndIdxOfEthSwt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPortInEthSwtContext() } \endspec */ 
typedef uint8 EthIf_EthSwtPortInEthSwtContextEndIdxOfEthSwtType;

/**   \brief  value based type definition for EthIf_EthSwtPortInEthSwtContextStartIdxOfEthSwt */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPortInEthSwtContext() } \endspec */ 
typedef uint8 EthIf_EthSwtPortInEthSwtContextStartIdxOfEthSwtType;

/**   \brief  value based type definition for EthIf_EthSwtPortInEthSwtContextUsedOfEthSwt */
typedef boolean EthIf_EthSwtPortInEthSwtContextUsedOfEthSwtType;

/**   \brief  value based type definition for EthIf_SnvOfEthSwt */
typedef uint32 EthIf_SnvOfEthSwtType;

/**   \brief  value based type definition for EthIf_EthSwtEndIdxOfEthSwtDrv */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwt() } \endspec */ 
typedef uint8 EthIf_EthSwtEndIdxOfEthSwtDrvType;

/**   \brief  value based type definition for EthIf_EthSwtStartIdxOfEthSwtDrv */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwt() } \endspec */ 
typedef uint8 EthIf_EthSwtStartIdxOfEthSwtDrvType;

/**   \brief  value based type definition for EthIf_EthSwtInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwt() } \endspec */ 
typedef uint8 EthIf_EthSwtIndType;

/**   \brief  value based type definition for EthIf_EthSwtInitCnt */
typedef uint8 EthIf_EthSwtInitCntType;

/**   \brief  value based type definition for EthIf_EthSwtIdxOfEthSwtPort */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwt() } \endspec */ 
typedef uint8 EthIf_EthSwtIdxOfEthSwtPortType;

/**   \brief  value based type definition for EthIf_EthSwtPortHostOrUpLinkPortIdxOfEthSwtPort */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPort() } \endspec */ 
typedef uint8 EthIf_EthSwtPortHostOrUpLinkPortIdxOfEthSwtPortType;

/**   \brief  value based type definition for EthIf_MacSecSecuredOfEthSwtPort */
typedef boolean EthIf_MacSecSecuredOfEthSwtPortType;

/**   \brief  value based type definition for EthIf_MkaPaeIdxOfEthSwtPort */
typedef uint8 EthIf_MkaPaeIdxOfEthSwtPortType;

/**   \brief  value based type definition for EthIf_PortGroupIndEndIdxOfEthSwtPort */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroupInd() } \endspec */ 
typedef uint8 EthIf_PortGroupIndEndIdxOfEthSwtPortType;

/**   \brief  value based type definition for EthIf_PortGroupIndStartIdxOfEthSwtPort */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroupInd() } \endspec */ 
typedef uint8 EthIf_PortGroupIndStartIdxOfEthSwtPortType;

/**   \brief  value based type definition for EthIf_PortRoleOfEthSwtPort */
typedef uint8 EthIf_PortRoleOfEthSwtPortType;

/**   \brief  value based type definition for EthIf_SnvOfEthSwtPort */
typedef uint32 EthIf_SnvOfEthSwtPortType;

/**   \brief  value based type definition for EthIf_EthSwtPortIdxOfEthSwtPortInEthSwtContext */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPort() } \endspec */ 
typedef uint8 EthIf_EthSwtPortIdxOfEthSwtPortInEthSwtContextType;

/**   \brief  value based type definition for EthIf_EthSwtPortUsedOfEthSwtPortInEthSwtContext */
typedef boolean EthIf_EthSwtPortUsedOfEthSwtPortInEthSwtContextType;

/**   \brief  value based type definition for EthIf_EthSwtPortInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPort() } \endspec */ 
typedef uint8 EthIf_EthSwtPortIndType;

/**   \brief  value based type definition for EthIf_EthSwtPortModeCnt */
typedef uint8 EthIf_EthSwtPortModeCntType;

/**   \brief  value based type definition for EthIf_EthIfCtrlOfEthTrcvIndEndIdxOfEthTrcv */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlOfEthTrcvInd() } \endspec */ 
typedef uint8 EthIf_EthIfCtrlOfEthTrcvIndEndIdxOfEthTrcvType;

/**   \brief  value based type definition for EthIf_EthIfCtrlOfEthTrcvIndStartIdxOfEthTrcv */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlOfEthTrcvInd() } \endspec */ 
typedef uint8 EthIf_EthIfCtrlOfEthTrcvIndStartIdxOfEthTrcvType;

/**   \brief  value based type definition for EthIf_EthIfCtrlOfEthTrcvIndUsedOfEthTrcv */
typedef boolean EthIf_EthIfCtrlOfEthTrcvIndUsedOfEthTrcvType;

/**   \brief  value based type definition for EthIf_EthTrcvDrvApiIdxOfEthTrcv */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcvDrvApi() } \endspec */ 
typedef uint8 EthIf_EthTrcvDrvApiIdxOfEthTrcvType;

/**   \brief  value based type definition for EthIf_MacSecSecuredOfEthTrcv */
typedef boolean EthIf_MacSecSecuredOfEthTrcvType;

/**   \brief  value based type definition for EthIf_MkaPaeIdxOfEthTrcv */
typedef uint8 EthIf_MkaPaeIdxOfEthTrcvType;

/**   \brief  value based type definition for EthIf_SnvOfEthTrcv */
typedef uint32 EthIf_SnvOfEthTrcvType;

/**   \brief  value based type definition for EthIf_EthTrcvInitCnt */
typedef uint8 EthIf_EthTrcvInitCntType;

/**   \brief  value based type definition for EthIf_EthTrcvModeCnt */
typedef uint8 EthIf_EthTrcvModeCntType;

/**   \brief  value based type definition for EthIf_EthIfCtrlIdxOfExplicitBufReleaseFilter */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrl() } \endspec */ 
typedef uint8 EthIf_EthIfCtrlIdxOfExplicitBufReleaseFilterType;

/**   \brief  value based type definition for EthIf_UserIdxOfExplicitBufReleaseFilter */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfUser() } \endspec */ 
typedef uint8 EthIf_UserIdxOfExplicitBufReleaseFilterType;

/**   \brief  value based type definition for EthIf_UserUsedOfExplicitBufReleaseFilter */
typedef boolean EthIf_UserUsedOfExplicitBufReleaseFilterType;

/**   \brief  value based type definition for EthIf_InitLocked */
typedef boolean EthIf_InitLockedType;

/**   \brief  value based type definition for EthIf_LinkStateChgMainReload */
typedef uint8 EthIf_LinkStateChgMainReloadType;

/**   \brief  value based type definition for EthIf_MainFuncStateDecoupleFreqCnt */
typedef uint16 EthIf_MainFuncStateDecoupleFreqCntType;

/**   \brief  value based type definition for EthIf_MaxFrameRxPerEthCtrl */
typedef uint8 EthIf_MaxFrameRxPerEthCtrlType;

/**   \brief  value based type definition for EthIf_MaxTxBufPerEthCtrl */
typedef uint8 EthIf_MaxTxBufPerEthCtrlType;

/**   \brief  value based type definition for EthIf_EthCtrlIdxOfMirrorDest */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthCtrl() } \endspec */ 
typedef uint8 EthIf_EthCtrlIdxOfMirrorDestType;

/**   \brief  value based type definition for EthIf_KeepSrcMacEnabledOfMirrorDest */
typedef boolean EthIf_KeepSrcMacEnabledOfMirrorDestType;

/**   \brief  value based type definition for EthIf_DestEthTxBufferIdxOfMirrorTxInfo */
typedef uint8 EthIf_DestEthTxBufferIdxOfMirrorTxInfoType;

/**   \brief  value based type definition for EthIf_EthIfCtrlIdxOfMirrorTxInfo */
typedef uint8 EthIf_EthIfCtrlIdxOfMirrorTxInfoType;

/**   \brief  value based type definition for EthIf_InfoValidOfMirrorTxInfo */
typedef boolean EthIf_InfoValidOfMirrorTxInfoType;

/**   \brief  value based type definition for EthIf_SrcEthTxBufferIdxOfMirrorTxInfo */
typedef uint8 EthIf_SrcEthTxBufferIdxOfMirrorTxInfoType;

/**   \brief  value based type definition for EthIf_UsedOfMirrorTxInfo */
typedef boolean EthIf_UsedOfMirrorTxInfoType;

/**   \brief  value based type definition for EthIf_ModeChangeLocked */
typedef boolean EthIf_ModeChangeLockedType;

/**   \brief  value based type definition for EthIf_EthIfFrameRxPoolIndEndIdxOfPduUser */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameRxPoolInd() } \endspec */ 
typedef uint8 EthIf_EthIfFrameRxPoolIndEndIdxOfPduUserType;

/**   \brief  value based type definition for EthIf_EthIfFrameRxPoolIndStartIdxOfPduUser */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameRxPoolInd() } \endspec */ 
typedef uint8 EthIf_EthIfFrameRxPoolIndStartIdxOfPduUserType;

/**   \brief  value based type definition for EthIf_EthIfFrameRxPoolIndUsedOfPduUser */
typedef boolean EthIf_EthIfFrameRxPoolIndUsedOfPduUserType;

/**   \brief  value based type definition for EthIf_EthIfFrameTxPoolsIndEndIdxOfPduUser */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameTxPoolsInd() } \endspec */ 
typedef uint8 EthIf_EthIfFrameTxPoolsIndEndIdxOfPduUserType;

/**   \brief  value based type definition for EthIf_EthIfFrameTxPoolsIndStartIdxOfPduUser */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfFrameTxPoolsInd() } \endspec */ 
typedef uint8 EthIf_EthIfFrameTxPoolsIndStartIdxOfPduUserType;

/**   \brief  value based type definition for EthIf_EthIfFrameTxPoolsIndUsedOfPduUser */
typedef boolean EthIf_EthIfFrameTxPoolsIndUsedOfPduUserType;

/**   \brief  value based type definition for EthIf_EtherTypeOfPduUser */
typedef uint8 EthIf_EtherTypeOfPduUserType;

/**   \brief  value based type definition for EthIf_EthSwtIndEndIdxOfPhysLayerInitElems */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtInd() } \endspec */ 
typedef uint8 EthIf_EthSwtIndEndIdxOfPhysLayerInitElemsType;

/**   \brief  value based type definition for EthIf_EthSwtIndStartIdxOfPhysLayerInitElems */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtInd() } \endspec */ 
typedef uint8 EthIf_EthSwtIndStartIdxOfPhysLayerInitElemsType;

/**   \brief  value based type definition for EthIf_EthSwtIndUsedOfPhysLayerInitElems */
typedef boolean EthIf_EthSwtIndUsedOfPhysLayerInitElemsType;

/**   \brief  value based type definition for EthIf_EthTrcvIdxOfPhysLayerInitElems */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcv() } \endspec */ 
typedef uint8 EthIf_EthTrcvIdxOfPhysLayerInitElemsType;

/**   \brief  value based type definition for EthIf_EthTrcvUsedOfPhysLayerInitElems */
typedef boolean EthIf_EthTrcvUsedOfPhysLayerInitElemsType;

/**   \brief  value based type definition for EthIf_EthTrcvIdxOfPhysLayerModeElems */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcv() } \endspec */ 
typedef uint8 EthIf_EthTrcvIdxOfPhysLayerModeElemsType;

/**   \brief  value based type definition for EthIf_EthTrcvUsedOfPhysLayerModeElems */
typedef boolean EthIf_EthTrcvUsedOfPhysLayerModeElemsType;

/**   \brief  value based type definition for EthIf_PortGroupIdxOfPhysLayerModeElems */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroup() } \endspec */ 
typedef uint8 EthIf_PortGroupIdxOfPhysLayerModeElemsType;

/**   \brief  value based type definition for EthIf_PortGroupUsedOfPhysLayerModeElems */
typedef boolean EthIf_PortGroupUsedOfPhysLayerModeElemsType;

/**   \brief  value based type definition for EthIf_EthIfCtrlOfPortGroupIndEndIdxOfPortGroup */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlOfPortGroupInd() } \endspec */ 
typedef uint8 EthIf_EthIfCtrlOfPortGroupIndEndIdxOfPortGroupType;

/**   \brief  value based type definition for EthIf_EthIfCtrlOfPortGroupIndStartIdxOfPortGroup */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthIfCtrlOfPortGroupInd() } \endspec */ 
typedef uint8 EthIf_EthIfCtrlOfPortGroupIndStartIdxOfPortGroupType;

/**   \brief  value based type definition for EthIf_EthIfCtrlOfPortGroupIndUsedOfPortGroup */
typedef boolean EthIf_EthIfCtrlOfPortGroupIndUsedOfPortGroupType;

/**   \brief  value based type definition for EthIf_EthSwtPortIndEndIdxOfPortGroup */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPortInd() } \endspec */ 
typedef uint8 EthIf_EthSwtPortIndEndIdxOfPortGroupType;

/**   \brief  value based type definition for EthIf_EthSwtPortIndStartIdxOfPortGroup */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthSwtPortInd() } \endspec */ 
typedef uint8 EthIf_EthSwtPortIndStartIdxOfPortGroupType;

/**   \brief  value based type definition for EthIf_HostAndUpLinkPortThresholdOfPortGroup */
typedef uint8 EthIf_HostAndUpLinkPortThresholdOfPortGroupType;

/**   \brief  value based type definition for EthIf_LaxLinkAggregationEnabledOfPortGroup */
typedef boolean EthIf_LaxLinkAggregationEnabledOfPortGroupType;

/**   \brief  value based type definition for EthIf_LinkAggrThresholdOfPortGroup */
typedef uint8 EthIf_LinkAggrThresholdOfPortGroupType;

/**   \brief  value based type definition for EthIf_NoRolePortThresholdOfPortGroup */
typedef uint8 EthIf_NoRolePortThresholdOfPortGroupType;

/**   \brief  value based type definition for EthIf_SemanticOfPortGroup */
typedef uint8 EthIf_SemanticOfPortGroupType;

/**   \brief  value based type definition for EthIf_SnvOfPortGroup */
typedef uint32 EthIf_SnvOfPortGroupType;

/**   \brief  value based type definition for EthIf_PortGroupHostOrUpLinkPortRoleLinkCount */
typedef uint8 EthIf_PortGroupHostOrUpLinkPortRoleLinkCountType;

/**   \brief  value based type definition for EthIf_PortGroupInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfPortGroup() } \endspec */ 
typedef uint8 EthIf_PortGroupIndType;

/**   \brief  value based type definition for EthIf_PortGroupLaxLinkAggregationCount */
typedef uint8 EthIf_PortGroupLaxLinkAggregationCountType;

/**   \brief  value based type definition for EthIf_PortGroupNoRoleLinkCount */
typedef uint8 EthIf_PortGroupNoRoleLinkCountType;

/**   \brief  value based type definition for EthIf_PortStartupActiveTimeCounter */
typedef uint16 EthIf_PortStartupActiveTimeCounterType;

/**   \brief  value based type definition for EthIf_PortStartupActiveTimeFreq */
typedef uint8 EthIf_PortStartupActiveTimeFreqType;

/**   \brief  value based type definition for EthIf_PortStartupActiveTimerActive */
typedef boolean EthIf_PortStartupActiveTimerActiveType;

/**   \brief  value based type definition for EthIf_RxIndicationsInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfRxIndications() } \endspec */ 
typedef uint8 EthIf_RxIndicationsIndType;

[!IF "$ethif_ar_ver != 'AR_4_1_1'"!]
/**   \brief  value based type definition for EthIf_SetControllerModeTimeout */
typedef uint16 EthIf_SetControllerModeTimeoutType;
[!ENDIF!]

/**   \brief  value based type definition for EthIf_SignalQualityChgMainReload */
typedef uint8 EthIf_SignalQualityChgMainReloadType;

/**   \brief  value based type definition for EthIf_SignalQualityDecoupleFreqCnt */
typedef uint16 EthIf_SignalQualityDecoupleFreqCntType;

/**   \brief  value based type definition for EthIf_SizeOfEthCtrl */
typedef uint8 EthIf_SizeOfEthCtrlType;

/**   \brief  value based type definition for EthIf_SizeOfEthCtrlInitCnt */
typedef uint8 EthIf_SizeOfEthCtrlInitCntType;

/**   \brief  value based type definition for EthIf_SizeOfEthCtrlModeCnt */
typedef uint8 EthIf_SizeOfEthCtrlModeCntType;

/**   \brief  value based type definition for EthIf_SizeOfEthCtrlRxFrameCnt */
typedef uint8 EthIf_SizeOfEthCtrlRxFrameCntType;

/**   \brief  value based type definition for EthIf_SizeOfEthCtrlState */
typedef uint8 EthIf_SizeOfEthCtrlStateType;

/**   \brief  value based type definition for EthIf_SizeOfEthDrvApi */
typedef uint8 EthIf_SizeOfEthDrvApiType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfClkUnit */
typedef uint8 EthIf_SizeOfEthIfClkUnitType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfCtrl */
typedef uint8 EthIf_SizeOfEthIfCtrlType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfCtrlInitState */
typedef uint8 EthIf_SizeOfEthIfCtrlInitStateType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfCtrlLinkCount */
typedef uint8 EthIf_SizeOfEthIfCtrlLinkCountType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfCtrlLinkState */
typedef uint8 EthIf_SizeOfEthIfCtrlLinkStateType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfCtrlMode */
typedef uint8 EthIf_SizeOfEthIfCtrlModeType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfCtrlOfEthTrcvInd */
typedef uint8 EthIf_SizeOfEthIfCtrlOfEthTrcvIndType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfCtrlOfPortGroupInd */
typedef uint8 EthIf_SizeOfEthIfCtrlOfPortGroupIndType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfCtrlRxStats */
typedef uint8 EthIf_SizeOfEthIfCtrlRxStatsType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfCtrlTxStats */
typedef uint8 EthIf_SizeOfEthIfCtrlTxStatsType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfFrameRxPdu */
typedef uint8 EthIf_SizeOfEthIfFrameRxPduType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfFrameRxPduState */
typedef uint8 EthIf_SizeOfEthIfFrameRxPduStateType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfFrameRxPool */
typedef uint8 EthIf_SizeOfEthIfFrameRxPoolType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfFrameRxPoolInd */
typedef uint8 EthIf_SizeOfEthIfFrameRxPoolIndType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfFrameTxPdu */
typedef uint8 EthIf_SizeOfEthIfFrameTxPduType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfFrameTxPduState */
typedef uint8 EthIf_SizeOfEthIfFrameTxPduStateType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfFrameTxPools */
typedef uint8 EthIf_SizeOfEthIfFrameTxPoolsType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfFrameTxPoolsInd */
typedef uint8 EthIf_SizeOfEthIfFrameTxPoolsIndType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfMeasurementData */
typedef uint8 EthIf_SizeOfEthIfMeasurementDataType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfPhysCtrlCfg */
typedef uint8 EthIf_SizeOfEthIfPhysCtrlCfgType;

/**   \brief  value based type definition for EthIf_SizeOfEthIfSwtPortGroupState */
typedef uint8 EthIf_SizeOfEthIfSwtPortGroupStateType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwt */
typedef uint8 EthIf_SizeOfEthSwtType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwtDrv */
typedef uint8 EthIf_SizeOfEthSwtDrvType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwtDrvApi */
typedef uint8 EthIf_SizeOfEthSwtDrvApiType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwtInd */
typedef uint8 EthIf_SizeOfEthSwtIndType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwtInitCnt */
typedef uint8 EthIf_SizeOfEthSwtInitCntType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwtPort */
typedef uint8 EthIf_SizeOfEthSwtPortType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwtPortInEthSwtContext */
typedef uint8 EthIf_SizeOfEthSwtPortInEthSwtContextType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwtPortInd */
typedef uint8 EthIf_SizeOfEthSwtPortIndType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwtPortLinkState */
typedef uint8 EthIf_SizeOfEthSwtPortLinkStateType;

/**   \brief  value based type definition for EthIf_SizeOfEthSwtPortModeCnt */
typedef uint8 EthIf_SizeOfEthSwtPortModeCntType;

/**   \brief  value based type definition for EthIf_SizeOfEthTrcv */
typedef uint8 EthIf_SizeOfEthTrcvType;

/**   \brief  value based type definition for EthIf_SizeOfEthTrcvDrvApi */
typedef uint8 EthIf_SizeOfEthTrcvDrvApiType;

/**   \brief  value based type definition for EthIf_SizeOfEthTrcvInitCnt */
typedef uint8 EthIf_SizeOfEthTrcvInitCntType;

/**   \brief  value based type definition for EthIf_SizeOfEthTrcvLinkState */
typedef uint8 EthIf_SizeOfEthTrcvLinkStateType;

/**   \brief  value based type definition for EthIf_SizeOfEthTrcvModeCnt */
typedef uint8 EthIf_SizeOfEthTrcvModeCntType;

/**   \brief  value based type definition for EthIf_SizeOfEthTrcvState */
typedef uint8 EthIf_SizeOfEthTrcvStateType;

/**   \brief  value based type definition for EthIf_SizeOfExplicitBufReleaseFilter */
typedef uint8 EthIf_SizeOfExplicitBufReleaseFilterType;

/**   \brief  value based type definition for EthIf_SizeOfGatewaySrcMacBlackList */
typedef uint8 EthIf_SizeOfGatewaySrcMacBlackListType;

/**   \brief  value based type definition for EthIf_SizeOfLinkStateChgIndications */
typedef uint8 EthIf_SizeOfLinkStateChgIndicationsType;

/**   \brief  value based type definition for EthIf_SizeOfMirrorDest */
typedef uint8 EthIf_SizeOfMirrorDestType;

/**   \brief  value based type definition for EthIf_SizeOfMirrorTxInfo */
typedef uint8 EthIf_SizeOfMirrorTxInfoType;

/**   \brief  value based type definition for EthIf_SizeOfPduUser */
typedef uint8 EthIf_SizeOfPduUserType;

/**   \brief  value based type definition for EthIf_SizeOfPhysLayerInitElems */
typedef uint8 EthIf_SizeOfPhysLayerInitElemsType;

/**   \brief  value based type definition for EthIf_SizeOfPhysLayerModeElems */
typedef uint8 EthIf_SizeOfPhysLayerModeElemsType;

/**   \brief  value based type definition for EthIf_SizeOfPortGroup */
typedef uint8 EthIf_SizeOfPortGroupType;

/**   \brief  value based type definition for EthIf_SizeOfPortGroupHostOrUpLinkPortRoleLinkCount */
typedef uint8 EthIf_SizeOfPortGroupHostOrUpLinkPortRoleLinkCountType;

/**   \brief  value based type definition for EthIf_SizeOfPortGroupInd */
typedef uint8 EthIf_SizeOfPortGroupIndType;

/**   \brief  value based type definition for EthIf_SizeOfPortGroupLaxLinkAggregationCount */
typedef uint8 EthIf_SizeOfPortGroupLaxLinkAggregationCountType;

/**   \brief  value based type definition for EthIf_SizeOfPortGroupLinkState */
typedef uint8 EthIf_SizeOfPortGroupLinkStateType;

/**   \brief  value based type definition for EthIf_SizeOfPortGroupMode */
typedef uint8 EthIf_SizeOfPortGroupModeType;

/**   \brief  value based type definition for EthIf_SizeOfPortGroupNoRoleLinkCount */
typedef uint8 EthIf_SizeOfPortGroupNoRoleLinkCountType;

/**   \brief  value based type definition for EthIf_SizeOfPortSignalQualityResult */
typedef uint8 EthIf_SizeOfPortSignalQualityResultType;

/**   \brief  value based type definition for EthIf_SizeOfRxIndications */
typedef uint8 EthIf_SizeOfRxIndicationsType;

/**   \brief  value based type definition for EthIf_SizeOfRxIndicationsInd */
typedef uint8 EthIf_SizeOfRxIndicationsIndType;

/**   \brief  value based type definition for EthIf_SizeOfSignalQualityResult */
typedef uint8 EthIf_SizeOfSignalQualityResultType;

/**   \brief  value based type definition for EthIf_SizeOfSrcMacAddrBuffer */
typedef uint8 EthIf_SizeOfSrcMacAddrBufferType;

/**   \brief  value based type definition for EthIf_SizeOfTxConfirmations */
typedef uint8 EthIf_SizeOfTxConfirmationsType;

/**   \brief  value based type definition for EthIf_SizeOfTxConfirmationsInd */
typedef uint8 EthIf_SizeOfTxConfirmationsIndType;

/**   \brief  value based type definition for EthIf_SizeOfTxContext */
typedef uint8 EthIf_SizeOfTxContextType;

/**   \brief  value based type definition for EthIf_SizeOfUser */
typedef uint8 EthIf_SizeOfUserType;

/**   \brief  value based type definition for EthIf_SizeOfWakeupMap */
typedef uint8 EthIf_SizeOfWakeupMapType;

/**   \brief  value based type definition for EthIf_ValidOfSrcMacAddrBuffer */
typedef boolean EthIf_ValidOfSrcMacAddrBufferType;

/**   \brief  value based type definition for EthIf_TxConfirmationsInd */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfTxConfirmations() } \endspec */ 
typedef uint8 EthIf_TxConfirmationsIndType;

/**   \brief  value based type definition for EthIf_EthIfCtrlIdxOfTxContext */
typedef uint8 EthIf_EthIfCtrlIdxOfTxContextType;

/**   \brief  value based type definition for EthIf_PayloadLenOfTxContext */
typedef uint16 EthIf_PayloadLenOfTxContextType;

/**   \brief  value based type definition for EthIf_TxPendingOfTxContext */
typedef boolean EthIf_TxPendingOfTxContextType;

/**   \brief  value based type definition for EthIf_UserIdxOfTxContext */
typedef uint8 EthIf_UserIdxOfTxContextType;

/**   \brief  value based type definition for EthIf_ValidOfTxContext */
typedef boolean EthIf_ValidOfTxContextType;

/**   \brief  value based type definition for EthIf_EtherTypeOfUser */
typedef uint16 EthIf_EtherTypeOfUserType;

/**   \brief  value based type definition for EthIf_RxIndicationsIndEndIdxOfUser */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfRxIndicationsInd() } \endspec */ 
typedef uint8 EthIf_RxIndicationsIndEndIdxOfUserType;

/**   \brief  value based type definition for EthIf_RxIndicationsIndStartIdxOfUser */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfRxIndicationsInd() } \endspec */ 
typedef uint8 EthIf_RxIndicationsIndStartIdxOfUserType;

/**   \brief  value based type definition for EthIf_RxIndicationsIndUsedOfUser */
typedef boolean EthIf_RxIndicationsIndUsedOfUserType;

/**   \brief  value based type definition for EthIf_TxConfirmationsIndEndIdxOfUser */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfTxConfirmationsInd() } \endspec */ 
typedef uint8 EthIf_TxConfirmationsIndEndIdxOfUserType;

/**   \brief  value based type definition for EthIf_TxConfirmationsIndStartIdxOfUser */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfTxConfirmationsInd() } \endspec */ 
typedef uint8 EthIf_TxConfirmationsIndStartIdxOfUserType;

/**   \brief  value based type definition for EthIf_TxConfirmationsIndUsedOfUser */
typedef boolean EthIf_TxConfirmationsIndUsedOfUserType;

/**   \brief  value based type definition for EthIf_EthTrcvIdxOfWakeupMap */
/*! \spec strong type invariant () { self < EthIf_GetSizeOfEthTrcv() } \endspec */ 
typedef uint8 EthIf_EthTrcvIdxOfWakeupMapType;

/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  EthIfPCStructTypes  EthIf Struct Types (PRE_COMPILE)
  \brief  These type definitions are used for structured data representations.
  \{
*/ 
/**   \brief  type used in EthIf_EthCtrl */
/*! 
 * \spec strong type invariant () { 
 *   (self.EthDrvApiIdxOfEthCtrl < EthIf_GetSizeOfEthDrvApi()) &&
 *   (self.TxContextEndIdxOfEthCtrl < EthIf_GetSizeOfTxContext()) &&
 *   (self.TxContextStartIdxOfEthCtrl < EthIf_GetSizeOfTxContext())
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthCtrlType
{
  EthIf_SnvOfEthCtrlType SnvOfEthCtrl;  /**< SNV of the Eth controller */
  EthIf_EthDrvApiIdxOfEthCtrlType EthDrvApiIdxOfEthCtrl;  /**< the index of the 1:1 relation pointing to EthIf_EthDrvApi */
  EthIf_TxContextEndIdxOfEthCtrlType TxContextEndIdxOfEthCtrl;  /**< the end index of the 1:n relation pointing to EthIf_TxContext */
  EthIf_TxContextStartIdxOfEthCtrlType TxContextStartIdxOfEthCtrl;  /**< the start index of the 1:n relation pointing to EthIf_TxContext */
} EthIf_EthCtrlType;

/**   \brief  type used in EthIf_EthDrvApi */
typedef struct sEthIf_EthDrvApiType
{
  EthIf_EthCtrlInitFctPtrType CtrlInitOfEthDrvApi;  /**< Eth_ControllerInit() of Eth driver */
  EthIf_EthEnableEgressTimeStampFctPtrType EnableEgressTimeStampOfEthDrvApi;  /**< Eth_EnableEgressTimeStamp() of Eth driver. */
  EthIf_EthGetBandwidthLimitFctPtrType GetBandwidthLimitOfEthDrvApi;  /**< Eth_GetBandwidthLimit() of Eth driver. */
  EthIf_EthGetCtrlModeFctPtrType GetCtrlModeOfEthDrvApi;  /**< Eth_GetControllerMode() of Eth driver */
  EthIf_EthGetCurrentTimeFctPtrType GetCurrentTimeOfEthDrvApi;  /**< Eth_GetCurrentTime() of Eth driver. */
  EthIf_EthGetEgressTimeStampFctPtrType GetEgressTimeStampOfEthDrvApi;  /**< Eth_GetEgressTimeStamp() of Eth driver. */
  EthIf_EthGetIngressTimeStampFctPtrType GetIngressTimeStampOfEthDrvApi;  /**< Eth_GetIngressTimeStamp() of Eth driver. */
  EthIf_EthGetPhysAddrFctPtrType GetPhysAddrOfEthDrvApi;  /**< Eth_GetPhysAddr() of Eth driver */
  EthIf_EthGetRxHeaderPtrFctPtrType GetRxHeaderPtrOfEthDrvApi;  /**< Eth_GetRxHeaderPtr() of Eth driver. */
  EthIf_EthGetRxStatsFctPtrType GetRxStatsOfEthDrvApi;  /**< Eth_GetRxStats() of Eth driver */
  EthIf_EthGetSpiStatusFctPtrType GetSpiStatusOfEthDrvApi;  /**< Eth_GetSpiStatus() of Eth driver */
  EthIf_EthGetTxHeaderPtrFctPtrType GetTxHeaderPtrOfEthDrvApi;  /**< Eth_GetTxHeaderPtr() of Eth driver. */
  EthIf_EthGetTxStatsFctPtrType GetTxStatsOfEthDrvApi;  /**< Eth_GetTxStats() of Eth driver */
  EthIf_EthProvideExtTxBufferFctPtrType ProvideExtTxBufferOfEthDrvApi;  /**< Eth_ProvideExtTxBuffer() of Eth driver. */
  EthIf_EthProvideTxBufferFctPtrType ProvideTxBufferOfEthDrvApi;  /**< Eth_ProvideTxBuffer() of Eth driver */
  EthIf_EthReceiveFctPtrType ReceiveOfEthDrvApi;  /**< Eth_Receive() of Eth driver */
  EthIf_EthReleaseRxBufferFctPtrType ReleaseRxBufferOfEthDrvApi;  /**< Eth_ReleaseRxBuffer() of Eth driver. */
  EthIf_EthSetBandwidthLimitFctPtrType SetBandwidthLimitOfEthDrvApi;  /**< Eth_SetBandwidthLimit() of Eth driver. */
  EthIf_EthSetCtrlModeFctPtrType SetCtrlModeOfEthDrvApi;  /**< Eth_SetControllerMode() of Eth driver */
  EthIf_EthSetPhysAddrFctPtrType SetPhysAddrOfEthDrvApi;  /**< Eth_SetPhysAddr() of Eth driver */
  EthIf_EthTransmitFctPtrType TransmitOfEthDrvApi;  /**< Eth_Transmit() of Eth driver */
  EthIf_EthTxConfFctPtrType TxConfOfEthDrvApi;  /**< Eth_TxConfirmation() of Eth driver */
  EthIf_EthUpdatePhysAddrFilterFctPtrType UpdatePhysAddrFilterOfEthDrvApi;  /**< Eth_UpdatePhysAddrFilter() of Eth driver */
  EthIf_EthVTransmitFctPtrType VTransmitOfEthDrvApi;  /**< Eth_VTransmit() of Eth driver */
} EthIf_EthDrvApiType;

/**   \brief  type used in EthIf_EthIfClkUnit */
typedef struct sEthIf_EthIfClkUnitType
{
  EthIf_EthClkUnitIdxOfEthIfClkUnitType EthClkUnitIdxOfEthIfClkUnit;  /**< Zero-based consecutive index of the HW clock units in the Ethernet Controller in Eth context. */
  EthIf_EthIfClkUnitIdxOfEthIfClkUnitType EthIfClkUnitIdxOfEthIfClkUnit;  /**< Zero-based consecutive index of the HW clock units in the Ethernet Controller in EthIf context. */
} EthIf_EthIfClkUnitType;

/**   \brief  type used in EthIf_EthIfCtrl */
/*! 
 * \spec strong type invariant () { 
 *   (self.EthCtrlIdxOfEthIfCtrl < EthIf_GetSizeOfEthCtrl()) &&
 *   (self.EthIfPhysCtrlCfgIdxOfEthIfCtrl < EthIf_GetSizeOfEthIfPhysCtrlCfg()) &&
 *   (!(self.EthSwtDrvApiIdxOfEthIfCtrl != ETHIF_NO_ETHSWTDRVAPIIDXOFETHIFCTRL) || (self.EthSwtDrvApiIdxOfEthIfCtrl < EthIf_GetSizeOfEthSwtDrvApi())) &&
 *   (!(self.GatewayDestEthIfCtrlIdxIdxOfEthIfCtrl != ETHIF_NO_GATEWAYDESTETHIFCTRLIDXIDXOFETHIFCTRL) || (self.GatewayDestEthIfCtrlIdxIdxOfEthIfCtrl < EthIf_GetSizeOfEthIfCtrl())) &&
 *   (!(self.MirrorRxDestIdxIdxOfEthIfCtrl != ETHIF_NO_MIRRORRXDESTIDXIDXOFETHIFCTRL) || (self.MirrorRxDestIdxIdxOfEthIfCtrl < EthIf_GetSizeOfMirrorDest())) &&
 *   (!(self.MirrorTxDestIdxIdxOfEthIfCtrl != ETHIF_NO_MIRRORTXDESTIDXIDXOFETHIFCTRL) || (self.MirrorTxDestIdxIdxOfEthIfCtrl < EthIf_GetSizeOfMirrorDest())) &&
 *   (self.PhysLayerInitElemsIdxOfEthIfCtrl < EthIf_GetSizeOfPhysLayerInitElems()) &&
 *   (self.PhysLayerModeElemsIdxOfEthIfCtrl < EthIf_GetSizeOfPhysLayerModeElems())
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthIfCtrlType
{
  EthIf_SnvOfEthIfCtrlType SnvOfEthIfCtrl;  /**< SNV of the EthIf Controller */
  EthIf_MtuOfEthIfCtrlType MtuOfEthIfCtrl;  /**< Maximum transfer unit of the EthIf Controller */
  EthIf_VlanIdOfEthIfCtrlType VlanIdOfEthIfCtrl;  /**< VLAN ID associated with the EthIf Controller */
  EthIf_EthCtrlIdxOfEthIfCtrlType EthCtrlIdxOfEthIfCtrl;  /**< the index of the 1:1 relation pointing to EthIf_EthCtrl */
  EthIf_EthIfPhysCtrlCfgIdxOfEthIfCtrlType EthIfPhysCtrlCfgIdxOfEthIfCtrl;  /**< the index of the 1:1 relation pointing to EthIf_EthIfPhysCtrlCfg */
  EthIf_EthSwtDrvApiIdxOfEthIfCtrlType EthSwtDrvApiIdxOfEthIfCtrl;  /**< the index of the 0:1 relation pointing to EthIf_EthSwtDrvApi */
  EthIf_GatewayDestEthIfCtrlIdxOfEthIfCtrlType GatewayDestEthIfCtrlIdxOfEthIfCtrl;  /**< the enum value of the according target of the 0:1 relation pointing to EthIf_EthIfCtrl */
  EthIf_GatewayDestEthIfCtrlIdxIdxOfEthIfCtrlType GatewayDestEthIfCtrlIdxIdxOfEthIfCtrl;  /**< the index of the 0:1 relation pointing to EthIf_EthIfCtrl */
  EthIf_LinkAggrThresholdOfEthIfCtrlType LinkAggrThresholdOfEthIfCtrl;  /**< Threshold when a link is issued on EthIf controller level. */
  EthIf_MacSecTypeOfEthIfCtrlType MacSecTypeOfEthIfCtrl;  /**< MACsec Type of the EthIf Controller */
  EthIf_MirrorRxDestIdxOfEthIfCtrlType MirrorRxDestIdxOfEthIfCtrl;  /**< the enum value of the according target of the 0:1 relation pointing to EthIf_MirrorDest */
  EthIf_MirrorRxDestIdxIdxOfEthIfCtrlType MirrorRxDestIdxIdxOfEthIfCtrl;  /**< the index of the 0:1 relation pointing to EthIf_MirrorDest */
  EthIf_MirrorTxDestIdxOfEthIfCtrlType MirrorTxDestIdxOfEthIfCtrl;  /**< the enum value of the according target of the 0:1 relation pointing to EthIf_MirrorDest */
  EthIf_MirrorTxDestIdxIdxOfEthIfCtrlType MirrorTxDestIdxIdxOfEthIfCtrl;  /**< the index of the 0:1 relation pointing to EthIf_MirrorDest */
  EthIf_PhysLayerInitElemsIdxOfEthIfCtrlType PhysLayerInitElemsIdxOfEthIfCtrl;  /**< the index of the 1:1 relation pointing to EthIf_PhysLayerInitElems */
  EthIf_PhysLayerModeElemsIdxOfEthIfCtrlType PhysLayerModeElemsIdxOfEthIfCtrl;  /**< the index of the 1:1 relation pointing to EthIf_PhysLayerModeElems */
  EthIf_TypeOfEthIfCtrlType TypeOfEthIfCtrl;  /**< Type of the EthIf Controller */
} EthIf_EthIfCtrlType;

/**   \brief  type used in EthIf_EthIfCtrlRxStats */
typedef struct sEthIf_EthIfCtrlRxStatsType
{
  EthIf_NumRxBytesOfEthIfCtrlRxStatsType NumRxBytesOfEthIfCtrlRxStats;  /**< Number of bytes received on EthIf controller */
  EthIf_NumRxPktsOfEthIfCtrlRxStatsType NumRxPktsOfEthIfCtrlRxStats;  /**< Number of packets received on EthIf controller */
} EthIf_EthIfCtrlRxStatsType;

/**   \brief  type used in EthIf_EthIfCtrlTxStats */
typedef struct sEthIf_EthIfCtrlTxStatsType
{
  EthIf_NumTxBytesOfEthIfCtrlTxStatsType NumTxBytesOfEthIfCtrlTxStats;  /**< Number of bytes transmitted on EthIf controller */
  EthIf_NumTxPktsOfEthIfCtrlTxStatsType NumTxPktsOfEthIfCtrlTxStats;  /**< Number of packets transmitted on EthIf controller */
} EthIf_EthIfCtrlTxStatsType;

/**   \brief  type used in EthIf_EthIfFrameRxPdu */
typedef struct sEthIf_EthIfFrameRxPduType
{
  EthIf_EthIfFrameRxPduIdOfEthIfFrameRxPduType EthIfFrameRxPduIdOfEthIfFrameRxPdu;  /**< Zero-based consecutive index of the EthIf Frame Rx PDU. */
  EthIf_KeepLocalBufferOfEthIfFrameRxPduType KeepLocalBufferOfEthIfFrameRxPdu;  /**< Indicates if the frame shall be explicitly released by the Upper layer. */
  EthIf_UlPduIdOfEthIfFrameRxPduType UlPduIdOfEthIfFrameRxPdu;  /**< Upper layer PDU ID. */
} EthIf_EthIfFrameRxPduType;

/**   \brief  type used in EthIf_EthIfFrameRxPduState */
typedef struct sEthIf_EthIfFrameRxPduStateType
{
  EthIf_LinkedRxPduIdxOfEthIfFrameRxPduStateType LinkedRxPduIdxOfEthIfFrameRxPduState;  /**< the index of the 0:1 relation pointing to EthIf_EthIfFrameRxPdu */
  EthIf_StateOfEthIfFrameRxPduStateType StateOfEthIfFrameRxPduState;  /**< Rx Pdu State enumeration */
} EthIf_EthIfFrameRxPduStateType;

/**   \brief  type used in EthIf_EthIfFrameRxPool */
/*! 
 * \spec strong type invariant () { 
 *   (!(self.EthIfCtrlIdxOfEthIfFrameRxPool != ETHIF_NO_ETHIFCTRLIDXOFETHIFFRAMERXPOOL) || (self.EthIfCtrlIdxOfEthIfFrameRxPool < EthIf_GetSizeOfEthIfCtrl())) &&
 *   (!(self.EthIfFrameRxPduStartIdxOfEthIfFrameRxPool != ETHIF_NO_ETHIFFRAMERXPDUSTARTIDXOFETHIFFRAMERXPOOL) || (self.EthIfFrameRxPduEndIdxOfEthIfFrameRxPool < EthIf_GetSizeOfEthIfFrameRxPdu())) &&
 *   (!(self.EthIfFrameRxPduStartIdxOfEthIfFrameRxPool != ETHIF_NO_ETHIFFRAMERXPDUSTARTIDXOFETHIFFRAMERXPOOL) || (self.EthIfFrameRxPduStartIdxOfEthIfFrameRxPool < EthIf_GetSizeOfEthIfFrameRxPdu()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthIfFrameRxPoolType
{
  EthIf_EthIfCtrlIdxOfEthIfFrameRxPoolType EthIfCtrlIdxOfEthIfFrameRxPool;  /**< the index of the 0:1 relation pointing to EthIf_EthIfCtrl */
  EthIf_EthIfFrameRxPduEndIdxOfEthIfFrameRxPoolType EthIfFrameRxPduEndIdxOfEthIfFrameRxPool;  /**< the end index of the 0:n relation pointing to EthIf_EthIfFrameRxPdu */
  EthIf_EthIfFrameRxPduStartIdxOfEthIfFrameRxPoolType EthIfFrameRxPduStartIdxOfEthIfFrameRxPool;  /**< the start index of the 0:n relation pointing to EthIf_EthIfFrameRxPdu */
} EthIf_EthIfFrameRxPoolType;

/**   \brief  type used in EthIf_EthIfFrameTxPdu */
typedef struct sEthIf_EthIfFrameTxPduType
{
  EthIf_EthIfFrameTxPduIdOfEthIfFrameTxPduType EthIfFrameTxPduIdOfEthIfFrameTxPdu;  /**< Zero-based consecutive index of the EthIf Frame Tx PDU. */
  EthIf_KeepLocalBufferOfEthIfFrameTxPduType KeepLocalBufferOfEthIfFrameTxPdu;  /**< Indicates if the frame shall be explicitly released by the Upper layer. */
  EthIf_UlPduIdOfEthIfFrameTxPduType UlPduIdOfEthIfFrameTxPdu;  /**< Upper layer PDU ID. */
} EthIf_EthIfFrameTxPduType;

/**   \brief  type used in EthIf_EthIfFrameTxPduState */
typedef struct sEthIf_EthIfFrameTxPduStateType
{
  EthIf_LinkedTxPduIdxOfEthIfFrameTxPduStateType LinkedTxPduIdxOfEthIfFrameTxPduState;  /**< the index of the 0:1 relation pointing to EthIf_EthIfFrameTxPdu */
  EthIf_StateOfEthIfFrameTxPduStateType StateOfEthIfFrameTxPduState;  /**< Tx Pdu State enumeration */
} EthIf_EthIfFrameTxPduStateType;

/**   \brief  type used in EthIf_EthIfFrameTxPools */
/*! 
 * \spec strong type invariant () { 
 *   (!(self.EthIfCtrlIdxOfEthIfFrameTxPools != ETHIF_NO_ETHIFCTRLIDXOFETHIFFRAMETXPOOLS) || (self.EthIfCtrlIdxOfEthIfFrameTxPools < EthIf_GetSizeOfEthIfCtrl())) &&
 *   (!(self.EthIfFrameTxPduStartIdxOfEthIfFrameTxPools != ETHIF_NO_ETHIFFRAMETXPDUSTARTIDXOFETHIFFRAMETXPOOLS) || (self.EthIfFrameTxPduEndIdxOfEthIfFrameTxPools < EthIf_GetSizeOfEthIfFrameTxPdu())) &&
 *   (!(self.EthIfFrameTxPduStartIdxOfEthIfFrameTxPools != ETHIF_NO_ETHIFFRAMETXPDUSTARTIDXOFETHIFFRAMETXPOOLS) || (self.EthIfFrameTxPduStartIdxOfEthIfFrameTxPools < EthIf_GetSizeOfEthIfFrameTxPdu()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthIfFrameTxPoolsType
{
  EthIf_EthIfCtrlIdxOfEthIfFrameTxPoolsType EthIfCtrlIdxOfEthIfFrameTxPools;  /**< the index of the 0:1 relation pointing to EthIf_EthIfCtrl */
  EthIf_EthIfFrameTxPduEndIdxOfEthIfFrameTxPoolsType EthIfFrameTxPduEndIdxOfEthIfFrameTxPools;  /**< the end index of the 0:n relation pointing to EthIf_EthIfFrameTxPdu */
  EthIf_EthIfFrameTxPduStartIdxOfEthIfFrameTxPoolsType EthIfFrameTxPduStartIdxOfEthIfFrameTxPools;  /**< the start index of the 0:n relation pointing to EthIf_EthIfFrameTxPdu */
  EthIf_FrameTxPriorityOfEthIfFrameTxPoolsType FrameTxPriorityOfEthIfFrameTxPools;  /**< VLAN priority of the PDU Tx pool. */
} EthIf_EthIfFrameTxPoolsType;

/**   \brief  type used in EthIf_EthIfMeasurementData */
typedef struct sEthIf_EthIfMeasurementDataType
{
  EthIf_DropCtrlIdxOfEthIfMeasurementDataType DropCtrlIdxOfEthIfMeasurementData;  /**< Number of dropped datagrams caused by invalid CtrlIdx/VLAN */
  EthIf_UnknownEtherTypeOfEthIfMeasurementDataType UnknownEtherTypeOfEthIfMeasurementData;  /**< Number of dropped datagrams caused by unknown EtherType */
  EthIf_VlanDoubleTaggedOfEthIfMeasurementDataType VlanDoubleTaggedOfEthIfMeasurementData;  /**< Number of received datagrams with detected double VLAN tag */
} EthIf_EthIfMeasurementDataType;

/**   \brief  type used in EthIf_EthIfPhysCtrlCfg */
/*! 
 * \spec strong type invariant () { 
 *   (self.EthDrvApiIdxOfEthIfPhysCtrlCfg < EthIf_GetSizeOfEthDrvApi()) &&
 *   (!(self.EthIfClkUnitStartIdxOfEthIfPhysCtrlCfg != ETHIF_NO_ETHIFCLKUNITSTARTIDXOFETHIFPHYSCTRLCFG) || (self.EthIfClkUnitEndIdxOfEthIfPhysCtrlCfg < EthIf_GetSizeOfEthIfClkUnit())) &&
 *   (!(self.EthIfClkUnitStartIdxOfEthIfPhysCtrlCfg != ETHIF_NO_ETHIFCLKUNITSTARTIDXOFETHIFPHYSCTRLCFG) || (self.EthIfClkUnitStartIdxOfEthIfPhysCtrlCfg < EthIf_GetSizeOfEthIfClkUnit()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthIfPhysCtrlCfgType
{
  EthIf_EthCtrlIdxOfEthIfPhysCtrlCfgType EthCtrlIdxOfEthIfPhysCtrlCfg;  /**< SNV of the Eth controller */
  EthIf_EthIfPhysControllerIdxOfEthIfPhysCtrlCfgType EthIfPhysControllerIdxOfEthIfPhysCtrlCfg;  /**< Zero-based consecutive index of the physical Ethernet Controllers in EthIf context. */
  EthIf_EthPhcSupportAvailableOfEthIfPhysCtrlCfgType EthPhcSupportAvailableOfEthIfPhysCtrlCfg;  /**< Indicates if the PhcSupport APIs (AR&gt;=23-11) are supported by the controller. */
  EthIf_EthDrvApiIdxOfEthIfPhysCtrlCfgType EthDrvApiIdxOfEthIfPhysCtrlCfg;  /**< the index of the 1:1 relation pointing to EthIf_EthDrvApi */
  EthIf_EthIfClkUnitEndIdxOfEthIfPhysCtrlCfgType EthIfClkUnitEndIdxOfEthIfPhysCtrlCfg;  /**< the end index of the 0:n relation pointing to EthIf_EthIfClkUnit */
  EthIf_EthIfClkUnitStartIdxOfEthIfPhysCtrlCfgType EthIfClkUnitStartIdxOfEthIfPhysCtrlCfg;  /**< the start index of the 0:n relation pointing to EthIf_EthIfClkUnit */
} EthIf_EthIfPhysCtrlCfgType;

/**   \brief  type used in EthIf_EthSwt */
/*! 
 * \spec strong type invariant () { 
 *   (self.EthSwtDrvApiIdxOfEthSwt < EthIf_GetSizeOfEthSwtDrvApi()) &&
 *   (!(self.EthSwtPortInEthSwtContextStartIdxOfEthSwt != ETHIF_NO_ETHSWTPORTINETHSWTCONTEXTSTARTIDXOFETHSWT) || (self.EthSwtPortInEthSwtContextEndIdxOfEthSwt < EthIf_GetSizeOfEthSwtPortInEthSwtContext())) &&
 *   (!(self.EthSwtPortInEthSwtContextStartIdxOfEthSwt != ETHIF_NO_ETHSWTPORTINETHSWTCONTEXTSTARTIDXOFETHSWT) || (self.EthSwtPortInEthSwtContextStartIdxOfEthSwt < EthIf_GetSizeOfEthSwtPortInEthSwtContext()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthSwtType
{
  EthIf_SnvOfEthSwtType SnvOfEthSwt;  /**< SNV of the Eth switch */
  EthIf_EthSwtDrvApiIdxOfEthSwtType EthSwtDrvApiIdxOfEthSwt;  /**< the index of the 1:1 relation pointing to EthIf_EthSwtDrvApi */
  EthIf_EthSwtPortInEthSwtContextEndIdxOfEthSwtType EthSwtPortInEthSwtContextEndIdxOfEthSwt;  /**< the end index of the 0:n relation pointing to EthIf_EthSwtPortInEthSwtContext */
  EthIf_EthSwtPortInEthSwtContextStartIdxOfEthSwtType EthSwtPortInEthSwtContextStartIdxOfEthSwt;  /**< the start index of the 0:n relation pointing to EthIf_EthSwtPortInEthSwtContext */
} EthIf_EthSwtType;

/**   \brief  type used in EthIf_EthSwtDrv */
/*! 
 * \spec strong type invariant () { 
 *   (self.EthSwtEndIdxOfEthSwtDrv < EthIf_GetSizeOfEthSwt()) &&
 *   (self.EthSwtStartIdxOfEthSwtDrv < EthIf_GetSizeOfEthSwt())
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthSwtDrvType
{
  EthIf_EthSwtEndIdxOfEthSwtDrvType EthSwtEndIdxOfEthSwtDrv;  /**< the end index of the 1:n relation pointing to EthIf_EthSwt */
  EthIf_EthSwtStartIdxOfEthSwtDrvType EthSwtStartIdxOfEthSwtDrv;  /**< the start index of the 1:n relation pointing to EthIf_EthSwt */
} EthIf_EthSwtDrvType;

/**   \brief  type used in EthIf_EthSwtDrvApi */
typedef struct sEthIf_EthSwtDrvApiType
{
  EthIf_EthSwtEnableVlanFctPtrType EnableVlanOfEthSwtDrvApi;  /**< EthSwt_EnableVlan() of the EthSwt driver */
  EthIf_EthSwtGetArlTableFctPtrType GetArlTableOfEthSwtDrvApi;  /**< EthSwt_GetArlTable() of the EthSwt driver */
  EthIf_EthSwtGetBaudRateFctPtrType GetBaudRateOfEthSwtDrvApi;  /**< EthSwt_GetBaudRate() of the EthSwt driver */
  EthIf_EthSwtGetBufferLevelFctPtrType GetBufferLevelOfEthSwtDrvApi;  /**< EthSwt_GetBufferLevel() of the EthSwt driver */
  EthIf_EthSwtGetDropCountFctPtrType GetDropCountOfEthSwtDrvApi;  /**< EthSwt_GetDropCount() of the EthSwt driver */
  EthIf_EthSwtGetDuplexModeFctPtrType GetDuplexModeOfEthSwtDrvApi;  /**< EthSwt_GetDuplexMode() of the EthSwt driver */
  EthIf_EthSwtGetLinkStateFctPtrType GetLinkStateOfEthSwtDrvApi;  /**< EthSwt_GetLinkState() of the EthSwt driver */
  EthIf_EthSwtGetMacLearningModeFctPtrType GetMacLearningModeOfEthSwtDrvApi;  /**< EthSwt_GetMacLearningMode() of the EthSwt driver */
  EthIf_EthSwtGetPortCableDiagnosticsResultFctPtrType GetPortCableDiagnosticsResultOfEthSwtDrvApi;  /**< EthSwt_GetPortCableDiagnosticsResult() of the EthSwt driver */
  EthIf_EthSwtGetPortMacAddrFctPtrType GetPortMacAddrOfEthSwtDrvApi;  /**< EthSwt_GetPortMacAddr() of the EthSwt driver */
  EthIf_EthSwtGetPortSignalQualityFctPtrType GetPortSignalQualityOfEthSwtDrvApi;  /**< EthSwt_GetPortSignalQuality() of the EthSwt driver */
  EthIf_EthSwtGetRxMgmtObjectFctPtrType GetRxMgmtObjectOfEthSwtDrvApi;  /**< EthSwt_GetRxMgmtObject() of the EthSwt driver */
  EthIf_EthSwtGetSwtPortModeFctPtrType GetSwtPortModeOfEthSwtDrvApi;  /**< EthSwt_GetSwitchPortMode() of the EthSwt driver */
  EthIf_EthSwtGetTxMgmtObjectFctPtrType GetTxMgmtObjectOfEthSwtDrvApi;  /**< EthSwt_GetTxMgmtObject() of the EthSwt driver */
  EthIf_EthSwtPortEnableTimeStampFctPtrType PortEnableTimeStampOfEthSwtDrvApi;  /**< EthSwt_PortEnableTimeStamp() of the EthSwt driver */
  EthIf_EthSwtResetConfigFctPtrType ResetConfigOfEthSwtDrvApi;  /**< EthSwt_ResetConfig() of the EthSwt driver */
  EthIf_EthSwtRunPortCableDiagnosticFctPtrType RunPortCableDiagnosticOfEthSwtDrvApi;  /**< EthSwt_RunPortCableDiagnostic() of the EthSwt driver */
  EthIf_EthSwtSetCorrectionTimeFctPtrType SetCorrectionTimeOfEthSwtDrvApi;  /**< EthSwt_SetCorrectionTime() of the EthSwt driver */
  EthIf_EthSwtSetMacLearningModeFctPtrType SetMacLearningModeOfEthSwtDrvApi;  /**< EthSwt_SetMacLearningMode() of the EthSwt driver */
  EthIf_EthSwtSetSwtMgmtInfoFctPtrType SetSwtMgmtInfoOfEthSwtDrvApi;  /**< EthSwt_SetSwtMgmtInfo() of the EthSwt driver */
  EthIf_EthSwtSetSwtPortModeFctPtrType SetSwtPortModeOfEthSwtDrvApi;  /**< EthSwt_SetSwitchPortMode() of the EthSwt driver */
  EthIf_EthSwtStartQbvScheduleFctPtrType StartQbvScheduleOfEthSwtDrvApi;  /**< EthSwt_StartQbvSchedule() of the EthSwt driver */
  EthIf_EthSwtStartSwtPortAutoNegFctPtrType StartSwtPortAutoNegOfEthSwtDrvApi;  /**< EthSwt_StartSwitchPortAutoNegotiation() of the EthSwt driver */
  EthIf_EthSwtStopQbvScheduleFctPtrType StopQbvScheduleOfEthSwtDrvApi;  /**< EthSwt_StopQbvSchedule() of the EthSwt driver */
  EthIf_EthSwtStoreConfigFctPtrType StoreConfigOfEthSwtDrvApi;  /**< EthSwt_StoreConfig() of the EthSwt driver */
  EthIf_EthSwtSwtInitFctPtrType SwtInitOfEthSwtDrvApi;  /**< EthSwt_SwitchInit() of the EthSwt driver */
  EthIf_EthSwtUpdateMCastPortAssignmentFctPtrType UpdateMCastPortAssignmentOfEthSwtDrvApi;  /**< EthSwt_UpdateMCastPortAssignment() of the EthSwt driver */
} EthIf_EthSwtDrvApiType;

/**   \brief  type used in EthIf_EthSwtPort */
/*! 
 * \spec strong type invariant () { 
 *   (self.EthSwtIdxOfEthSwtPort < EthIf_GetSizeOfEthSwt()) &&
 *   (self.EthSwtPortHostOrUpLinkPortIdxOfEthSwtPort < EthIf_GetSizeOfEthSwtPort()) &&
 *   (self.PortGroupIndEndIdxOfEthSwtPort < EthIf_GetSizeOfPortGroupInd()) &&
 *   (self.PortGroupIndStartIdxOfEthSwtPort < EthIf_GetSizeOfPortGroupInd())
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthSwtPortType
{
  EthIf_SnvOfEthSwtPortType SnvOfEthSwtPort;  /**< SNV of the EthSwt port */
  EthIf_MacSecSecuredOfEthSwtPortType MacSecSecuredOfEthSwtPort;  /**< Indicates if switch port is MACsec secured */
  EthIf_EthSwtIdxOfEthSwtPortType EthSwtIdxOfEthSwtPort;  /**< the index of the 1:1 relation pointing to EthIf_EthSwt */
  EthIf_EthSwtPortHostOrUpLinkPortIdxOfEthSwtPortType EthSwtPortHostOrUpLinkPortIdxOfEthSwtPort;  /**< the index of the 1:1 relation pointing to EthIf_EthSwtPort */
  EthIf_MkaPaeIdxOfEthSwtPortType MkaPaeIdxOfEthSwtPort;  /**< PaeIdx of switch port */
  EthIf_PortGroupIndEndIdxOfEthSwtPortType PortGroupIndEndIdxOfEthSwtPort;  /**< the end index of the 1:n relation pointing to EthIf_PortGroupInd */
  EthIf_PortGroupIndStartIdxOfEthSwtPortType PortGroupIndStartIdxOfEthSwtPort;  /**< the start index of the 1:n relation pointing to EthIf_PortGroupInd */
  EthIf_PortRoleOfEthSwtPortType PortRoleOfEthSwtPort;  /**< Port Role of switch port */
} EthIf_EthSwtPortType;

/**   \brief  type used in EthIf_EthSwtPortInEthSwtContext */
/*! 
 * \spec strong type invariant () { 
 *   (!(self.EthSwtPortIdxOfEthSwtPortInEthSwtContext != ETHIF_NO_ETHSWTPORTIDXOFETHSWTPORTINETHSWTCONTEXT) || (self.EthSwtPortIdxOfEthSwtPortInEthSwtContext < EthIf_GetSizeOfEthSwtPort()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthSwtPortInEthSwtContextType
{
  EthIf_EthSwtPortIdxOfEthSwtPortInEthSwtContextType EthSwtPortIdxOfEthSwtPortInEthSwtContext;  /**< the index of the 0:1 relation pointing to EthIf_EthSwtPort */
} EthIf_EthSwtPortInEthSwtContextType;

/**   \brief  type used in EthIf_EthTrcv */
/*! 
 * \spec strong type invariant () { 
 *   (!(self.EthIfCtrlOfEthTrcvIndStartIdxOfEthTrcv != ETHIF_NO_ETHIFCTRLOFETHTRCVINDSTARTIDXOFETHTRCV) || (self.EthIfCtrlOfEthTrcvIndEndIdxOfEthTrcv < EthIf_GetSizeOfEthIfCtrlOfEthTrcvInd())) &&
 *   (!(self.EthIfCtrlOfEthTrcvIndStartIdxOfEthTrcv != ETHIF_NO_ETHIFCTRLOFETHTRCVINDSTARTIDXOFETHTRCV) || (self.EthIfCtrlOfEthTrcvIndStartIdxOfEthTrcv < EthIf_GetSizeOfEthIfCtrlOfEthTrcvInd())) &&
 *   (self.EthTrcvDrvApiIdxOfEthTrcv < EthIf_GetSizeOfEthTrcvDrvApi())
 * }
 * \endspec 
 */ 
typedef struct sEthIf_EthTrcvType
{
  EthIf_SnvOfEthTrcvType SnvOfEthTrcv;  /**< SNV of the EthTrcv */
  EthIf_MacSecSecuredOfEthTrcvType MacSecSecuredOfEthTrcv;  /**< Indicates if transceiver is MACsec secured */
  EthIf_EthIfCtrlOfEthTrcvIndEndIdxOfEthTrcvType EthIfCtrlOfEthTrcvIndEndIdxOfEthTrcv;  /**< the end index of the 0:n relation pointing to EthIf_EthIfCtrlOfEthTrcvInd */
  EthIf_EthIfCtrlOfEthTrcvIndStartIdxOfEthTrcvType EthIfCtrlOfEthTrcvIndStartIdxOfEthTrcv;  /**< the start index of the 0:n relation pointing to EthIf_EthIfCtrlOfEthTrcvInd */
  EthIf_EthTrcvDrvApiIdxOfEthTrcvType EthTrcvDrvApiIdxOfEthTrcv;  /**< the index of the 1:1 relation pointing to EthIf_EthTrcvDrvApi */
  EthIf_MkaPaeIdxOfEthTrcvType MkaPaeIdxOfEthTrcv;  /**< PaeIdx of transceiver */
} EthIf_EthTrcvType;

/**   \brief  type used in EthIf_EthTrcvDrvApi */
typedef struct sEthIf_EthTrcvDrvApiType
{
  EthIf_EthTrcvCheckWakeupFctPtrType CheckWakeupOfEthTrcvDrvApi;  /**< EthTrcv_CheckWakeupe() of the EthTrcv driver */
  EthIf_EthTrcvGetBaudRateFctPtrType GetBaudRateOfEthTrcvDrvApi;  /**< EthTrcv_GetBaudRate() of the EthTrcv driver */
  EthIf_EthTrcvGetCableDiagnosticsResultFctPtrType GetCableDiagnosticsResultOfEthTrcvDrvApi;  /**< EthTrcv_GetCableDiagnosticsResult() of the EthTrcv driver */
  EthIf_EthTrcvGetDuplexModeFctPtrType GetDuplexModeOfEthTrcvDrvApi;  /**< EthTrcv_GetDuplexMode() of the EthTrcv driver */
  EthIf_EthTrcvGetLinkStateFctPtrType GetLinkStateOfEthTrcvDrvApi;  /**< EthTrcv_GetLinkState() of the EthTrcv driver */
  EthIf_EthTrcvGetPhySignalQualityFctPtrType GetPhySignalQualityOfEthTrcvDrvApi;  /**< EthTrcv_GetPhySignalQuality() of the EthTrcv driver */
  EthIf_EthTrcvGetTrcvModeFctPtrType GetTrcvModeOfEthTrcvDrvApi;  /**< EthTrcv_GetTransceiverMode() of the EthTrcv driver */
  EthIf_EthTrcvGetTrcvWakeupModeFctPtrType GetTrcvWakeupModeOfEthTrcvDrvApi;  /**< EthTrcv_GetTransceiverWakeupMode() of the EthTrcv driver */
  EthIf_EthTrcvRunCableDiagnosticFctPtrType RunCableDiagnosticOfEthTrcvDrvApi;  /**< RunCableDiagnostic() of the EthTrcv driver */
  EthIf_EthTrcvSetPhyLoopbackModeFctPtrType SetPhyLoopbackModeOfEthTrcvDrvApi;  /**< SetPhyLoopbackMode() of the EthTrcv driver */
  EthIf_EthTrcvSetPhyTestModeFctPtrType SetPhyTestModeOfEthTrcvDrvApi;  /**< EthTrcv_SetPhyTestMode() of the EthTrcv driver */
  EthIf_EthTrcvSetPhyTxModeFctPtrType SetPhyTxModeOfEthTrcvDrvApi;  /**< EthTrcv_SetPhyTxMode() of the EthTrcv driver */
  EthIf_EthTrcvSetTrcvModeFctPtrType SetTrcvModeOfEthTrcvDrvApi;  /**< EthTrcv_SetTransceiverMode() of the EthTrcv driver */
  EthIf_EthTrcvSetTrcvWakeupModeFctPtrType SetTrcvWakeupModeOfEthTrcvDrvApi;  /**< EthTrcv_SetTransceiverWakeupMode() of the EthTrcv driver */
  EthIf_EthTrcvStartAutoNegFctPtrType StartAutoNegOfEthTrcvDrvApi;  /**< EthTrcv_StartAutoNegotiation() of the EthTrcv driver */
  EthIf_EthTrcvTrcvInitFctPtrType TrcvInitOfEthTrcvDrvApi;  /**< EthTrcv_TransceiverInit() of the EthTrcv driver */
} EthIf_EthTrcvDrvApiType;

/**   \brief  type used in EthIf_ExplicitBufReleaseFilter */
/*! 
 * \spec strong type invariant () { 
 *   (self.EthIfCtrlIdxOfExplicitBufReleaseFilter < EthIf_GetSizeOfEthIfCtrl()) &&
 *   (!(self.UserIdxOfExplicitBufReleaseFilter != ETHIF_NO_USERIDXOFEXPLICITBUFRELEASEFILTER) || (self.UserIdxOfExplicitBufReleaseFilter < EthIf_GetSizeOfUser()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_ExplicitBufReleaseFilterType
{
  EthIf_EthIfCtrlIdxOfExplicitBufReleaseFilterType EthIfCtrlIdxOfExplicitBufReleaseFilter;  /**< the index of the 1:1 relation pointing to EthIf_EthIfCtrl */
  EthIf_UserIdxOfExplicitBufReleaseFilterType UserIdxOfExplicitBufReleaseFilter;  /**< the index of the 0:1 relation pointing to EthIf_User */
} EthIf_ExplicitBufReleaseFilterType;

/**   \brief  type used in EthIf_GatewaySrcMacBlackList */
typedef struct sEthIf_GatewaySrcMacBlackListType
{
  Eth_PhysAddrType MacAddrOfGatewaySrcMacBlackList;  /**< Source MAC address */
} EthIf_GatewaySrcMacBlackListType;

/**   \brief  type used in EthIf_MirrorDest */
/*! 
 * \spec strong type invariant () { 
 *   (self.EthCtrlIdxOfMirrorDest < EthIf_GetSizeOfEthCtrl())
 * }
 * \endspec 
 */ 
typedef struct sEthIf_MirrorDestType
{
  EthIf_KeepSrcMacEnabledOfMirrorDestType KeepSrcMacEnabledOfMirrorDest;  /**< Shall source MAC address be forwarded unchanged */
  EthIf_EthCtrlIdxOfMirrorDestType EthCtrlIdxOfMirrorDest;  /**< the index of the 1:1 relation pointing to EthIf_EthCtrl */
} EthIf_MirrorDestType;

/**   \brief  type used in EthIf_MirrorTxInfo */
typedef struct sEthIf_MirrorTxInfoType
{
  EthIf_DestEthTxBufferIdxOfMirrorTxInfoType DestEthTxBufferIdxOfMirrorTxInfo;  /**< Tx buffer index occupied for mirror frame */
  EthIf_EthIfCtrlIdxOfMirrorTxInfoType EthIfCtrlIdxOfMirrorTxInfo;  /**< EthIf controller related to mirroring */
  EthIf_InfoValidOfMirrorTxInfoType InfoValidOfMirrorTxInfo;  /**< Flag indicating if Tx traffic information is valid */
  EthIf_SrcEthTxBufferIdxOfMirrorTxInfoType SrcEthTxBufferIdxOfMirrorTxInfo;  /**< Tx buffer index used for transmission of regular frame */
  EthIf_UsedOfMirrorTxInfoType UsedOfMirrorTxInfo;  /**< Flag indicating if Tx traffic information is alread in use */
  EthIf_FrameBufferPtrType DestPayloadPtrOfMirrorTxInfo;  /**< Pointer to the payload section (after EtherType) of mirror frame */
  EthIf_FrameBufferPtrType SrcPayloadPtrOfMirrorTxInfo;  /**< Pointer to the payload section (after EtherType) of frame to be mirrored */
} EthIf_MirrorTxInfoType;

/**   \brief  type used in EthIf_PduUser */
/*! 
 * \spec strong type invariant () { 
 *   (!(self.EthIfFrameRxPoolIndStartIdxOfPduUser != ETHIF_NO_ETHIFFRAMERXPOOLINDSTARTIDXOFPDUUSER) || (self.EthIfFrameRxPoolIndEndIdxOfPduUser < EthIf_GetSizeOfEthIfFrameRxPoolInd())) &&
 *   (!(self.EthIfFrameRxPoolIndStartIdxOfPduUser != ETHIF_NO_ETHIFFRAMERXPOOLINDSTARTIDXOFPDUUSER) || (self.EthIfFrameRxPoolIndStartIdxOfPduUser < EthIf_GetSizeOfEthIfFrameRxPoolInd())) &&
 *   (!(self.EthIfFrameTxPoolsIndStartIdxOfPduUser != ETHIF_NO_ETHIFFRAMETXPOOLSINDSTARTIDXOFPDUUSER) || (self.EthIfFrameTxPoolsIndEndIdxOfPduUser < EthIf_GetSizeOfEthIfFrameTxPoolsInd())) &&
 *   (!(self.EthIfFrameTxPoolsIndStartIdxOfPduUser != ETHIF_NO_ETHIFFRAMETXPOOLSINDSTARTIDXOFPDUUSER) || (self.EthIfFrameTxPoolsIndStartIdxOfPduUser < EthIf_GetSizeOfEthIfFrameTxPoolsInd()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_PduUserType
{
  EthIf_EthIfFrameRxPoolIndEndIdxOfPduUserType EthIfFrameRxPoolIndEndIdxOfPduUser;  /**< the end index of the 0:n relation pointing to EthIf_EthIfFrameRxPoolInd */
  EthIf_EthIfFrameRxPoolIndStartIdxOfPduUserType EthIfFrameRxPoolIndStartIdxOfPduUser;  /**< the start index of the 0:n relation pointing to EthIf_EthIfFrameRxPoolInd */
  EthIf_EthIfFrameTxPoolsIndEndIdxOfPduUserType EthIfFrameTxPoolsIndEndIdxOfPduUser;  /**< the end index of the 0:n relation pointing to EthIf_EthIfFrameTxPoolsInd */
  EthIf_EthIfFrameTxPoolsIndStartIdxOfPduUserType EthIfFrameTxPoolsIndStartIdxOfPduUser;  /**< the start index of the 0:n relation pointing to EthIf_EthIfFrameTxPoolsInd */
  EthIf_EtherTypeOfPduUserType EtherTypeOfPduUser;  /**< EtherType of the frameOwner */
} EthIf_PduUserType;

/**   \brief  type used in EthIf_PhysLayerInitElems */
/*! 
 * \spec strong type invariant () { 
 *   (!(self.EthSwtIndStartIdxOfPhysLayerInitElems != ETHIF_NO_ETHSWTINDSTARTIDXOFPHYSLAYERINITELEMS) || (self.EthSwtIndEndIdxOfPhysLayerInitElems < EthIf_GetSizeOfEthSwtInd())) &&
 *   (!(self.EthSwtIndStartIdxOfPhysLayerInitElems != ETHIF_NO_ETHSWTINDSTARTIDXOFPHYSLAYERINITELEMS) || (self.EthSwtIndStartIdxOfPhysLayerInitElems < EthIf_GetSizeOfEthSwtInd())) &&
 *   (!(self.EthTrcvIdxOfPhysLayerInitElems != ETHIF_NO_ETHTRCVIDXOFPHYSLAYERINITELEMS) || (self.EthTrcvIdxOfPhysLayerInitElems < EthIf_GetSizeOfEthTrcv()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_PhysLayerInitElemsType
{
  EthIf_EthSwtIndEndIdxOfPhysLayerInitElemsType EthSwtIndEndIdxOfPhysLayerInitElems;  /**< the end index of the 0:n relation pointing to EthIf_EthSwtInd */
  EthIf_EthSwtIndStartIdxOfPhysLayerInitElemsType EthSwtIndStartIdxOfPhysLayerInitElems;  /**< the start index of the 0:n relation pointing to EthIf_EthSwtInd */
  EthIf_EthTrcvIdxOfPhysLayerInitElemsType EthTrcvIdxOfPhysLayerInitElems;  /**< the index of the 0:1 relation pointing to EthIf_EthTrcv */
} EthIf_PhysLayerInitElemsType;

/**   \brief  type used in EthIf_PhysLayerModeElems */
/*! 
 * \spec strong type invariant () { 
 *   (!(self.EthTrcvIdxOfPhysLayerModeElems != ETHIF_NO_ETHTRCVIDXOFPHYSLAYERMODEELEMS) || (self.EthTrcvIdxOfPhysLayerModeElems < EthIf_GetSizeOfEthTrcv())) &&
 *   (!(self.PortGroupIdxOfPhysLayerModeElems != ETHIF_NO_PORTGROUPIDXOFPHYSLAYERMODEELEMS) || (self.PortGroupIdxOfPhysLayerModeElems < EthIf_GetSizeOfPortGroup()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_PhysLayerModeElemsType
{
  EthIf_EthTrcvIdxOfPhysLayerModeElemsType EthTrcvIdxOfPhysLayerModeElems;  /**< the index of the 0:1 relation pointing to EthIf_EthTrcv */
  EthIf_PortGroupIdxOfPhysLayerModeElemsType PortGroupIdxOfPhysLayerModeElems;  /**< the index of the 0:1 relation pointing to EthIf_PortGroup */
} EthIf_PhysLayerModeElemsType;

/**   \brief  type used in EthIf_PortGroup */
/*! 
 * \spec strong type invariant () { 
 *   (!(self.EthIfCtrlOfPortGroupIndStartIdxOfPortGroup != ETHIF_NO_ETHIFCTRLOFPORTGROUPINDSTARTIDXOFPORTGROUP) || (self.EthIfCtrlOfPortGroupIndEndIdxOfPortGroup < EthIf_GetSizeOfEthIfCtrlOfPortGroupInd())) &&
 *   (!(self.EthIfCtrlOfPortGroupIndStartIdxOfPortGroup != ETHIF_NO_ETHIFCTRLOFPORTGROUPINDSTARTIDXOFPORTGROUP) || (self.EthIfCtrlOfPortGroupIndStartIdxOfPortGroup < EthIf_GetSizeOfEthIfCtrlOfPortGroupInd())) &&
 *   (self.EthSwtPortIndEndIdxOfPortGroup < EthIf_GetSizeOfEthSwtPortInd()) &&
 *   (self.EthSwtPortIndStartIdxOfPortGroup < EthIf_GetSizeOfEthSwtPortInd())
 * }
 * \endspec 
 */ 
typedef struct sEthIf_PortGroupType
{
  EthIf_SnvOfPortGroupType SnvOfPortGroup;  /**< SNV of the EthIf port group */
  EthIf_LaxLinkAggregationEnabledOfPortGroupType LaxLinkAggregationEnabledOfPortGroup;  /**< Indicates if LaxLinkAggregation is applied for switch port group handling */
  EthIf_EthIfCtrlOfPortGroupIndEndIdxOfPortGroupType EthIfCtrlOfPortGroupIndEndIdxOfPortGroup;  /**< the end index of the 0:n relation pointing to EthIf_EthIfCtrlOfPortGroupInd */
  EthIf_EthIfCtrlOfPortGroupIndStartIdxOfPortGroupType EthIfCtrlOfPortGroupIndStartIdxOfPortGroup;  /**< the start index of the 0:n relation pointing to EthIf_EthIfCtrlOfPortGroupInd */
  EthIf_EthSwtPortIndEndIdxOfPortGroupType EthSwtPortIndEndIdxOfPortGroup;  /**< the end index of the 1:n relation pointing to EthIf_EthSwtPortInd */
  EthIf_EthSwtPortIndStartIdxOfPortGroupType EthSwtPortIndStartIdxOfPortGroup;  /**< the start index of the 1:n relation pointing to EthIf_EthSwtPortInd */
  EthIf_HostAndUpLinkPortThresholdOfPortGroupType HostAndUpLinkPortThresholdOfPortGroup;  /**< Threshold that indicates how many Host and Uplink ports need to be up to issue a link on the Port group */
  EthIf_LinkAggrThresholdOfPortGroupType LinkAggrThresholdOfPortGroup;  /**< Threshold that indicates how many Ports in general need to be up to issue a link on the Port group if LaxLinkAggregation is enabled */
  EthIf_NoRolePortThresholdOfPortGroupType NoRolePortThresholdOfPortGroup;  /**< Threshold that indicates how many No Role ports need to be up to issue a link on the Port group */
  EthIf_SemanticOfPortGroupType SemanticOfPortGroup;  /**< Semantic of the EthIf port group */
} EthIf_PortGroupType;

/**   \brief  type used in EthIf_SrcMacAddrBuffer */
typedef struct sEthIf_SrcMacAddrBufferType
{
  EthIf_ValidOfSrcMacAddrBufferType ValidOfSrcMacAddrBuffer;  /**< Flag defining if buffer holds a vaild MAC address */
  Eth_PhysAddrType SrcMacOfSrcMacAddrBuffer;  /**< MAC address */
} EthIf_SrcMacAddrBufferType;

/**   \brief  type used in EthIf_TxContext */
typedef struct sEthIf_TxContextType
{
  EthIf_PayloadLenOfTxContextType PayloadLenOfTxContext;  /**< Length of the frames payload */
  EthIf_EthIfCtrlIdxOfTxContextType EthIfCtrlIdxOfTxContext;  /**< Index of the EthIf controller the frame shall be send on */
  EthIf_TxPendingOfTxContextType TxPendingOfTxContext;  /**< Flag indicating if transmission is pending */
  EthIf_UserIdxOfTxContextType UserIdxOfTxContext;  /**< Index of the EthIf user the frame is owned by */
  EthIf_ValidOfTxContextType ValidOfTxContext;  /**< Flag indicating if the context information is valid (buffer is in use) */
  EthIf_FrameHdrType FrameHdrOfTxContext;  /**< Ethernet frame header information */
  EthIf_FrameBufferPtrType PayloadPtrOfTxContext;  /**< Pointer to the frames payload */
} EthIf_TxContextType;

/**   \brief  type used in EthIf_User */
/*! 
 * \spec strong type invariant () { 
 *   (!(self.RxIndicationsIndStartIdxOfUser != ETHIF_NO_RXINDICATIONSINDSTARTIDXOFUSER) || (self.RxIndicationsIndEndIdxOfUser < EthIf_GetSizeOfRxIndicationsInd())) &&
 *   (!(self.RxIndicationsIndStartIdxOfUser != ETHIF_NO_RXINDICATIONSINDSTARTIDXOFUSER) || (self.RxIndicationsIndStartIdxOfUser < EthIf_GetSizeOfRxIndicationsInd())) &&
 *   (!(self.TxConfirmationsIndStartIdxOfUser != ETHIF_NO_TXCONFIRMATIONSINDSTARTIDXOFUSER) || (self.TxConfirmationsIndEndIdxOfUser < EthIf_GetSizeOfTxConfirmationsInd())) &&
 *   (!(self.TxConfirmationsIndStartIdxOfUser != ETHIF_NO_TXCONFIRMATIONSINDSTARTIDXOFUSER) || (self.TxConfirmationsIndStartIdxOfUser < EthIf_GetSizeOfTxConfirmationsInd()))
 * }
 * \endspec 
 */ 
typedef struct sEthIf_UserType
{
  EthIf_EtherTypeOfUserType EtherTypeOfUser;  /**< EtherType of the user */
  EthIf_RxIndicationsIndEndIdxOfUserType RxIndicationsIndEndIdxOfUser;  /**< the end index of the 0:n relation pointing to EthIf_RxIndicationsInd */
  EthIf_RxIndicationsIndStartIdxOfUserType RxIndicationsIndStartIdxOfUser;  /**< the start index of the 0:n relation pointing to EthIf_RxIndicationsInd */
  EthIf_TxConfirmationsIndEndIdxOfUserType TxConfirmationsIndEndIdxOfUser;  /**< the end index of the 0:n relation pointing to EthIf_TxConfirmationsInd */
  EthIf_TxConfirmationsIndStartIdxOfUserType TxConfirmationsIndStartIdxOfUser;  /**< the start index of the 0:n relation pointing to EthIf_TxConfirmationsInd */
} EthIf_UserType;

/**   \brief  type used in EthIf_WakeupMap */
/*! 
 * \spec strong type invariant () { 
 *   (self.EthTrcvIdxOfWakeupMap < EthIf_GetSizeOfEthTrcv())
 * }
 * \endspec 
 */ 
typedef struct sEthIf_WakeupMapType
{
  EthIf_EthTrcvIdxOfWakeupMapType EthTrcvIdxOfWakeupMap;  /**< the index of the 1:1 relation pointing to EthIf_EthTrcv */
  EcuM_WakeupSourceType WakeupSourceOfWakeupMap;  /**< EcuM wakeup source related to the EthTrcv */
} EthIf_WakeupMapType;

/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCSymbolicStructTypes  EthIf Symbolic Struct Types (PRE_COMPILE)
  \brief  These structs are used in unions to have a symbol based data representation style.
  \{
*/ 
/**   \brief  type to be used as symbolic data element access to EthIf_TxContext */
typedef struct EthIf_TxContextStructSTag
{
[!LOOP "text:split($ethif_eth_ctrl_struct_fields, ';')"!][!//
[!IF "contains(., ':')"!][!//
  EthIf_TxContextType [!"substring-before(., ':')"!][[!"substring-after(., ':')"!]];
[!ENDIF!][!//
[!ENDLOOP!][!//
} EthIf_TxContextStructSType;

/**
  \}
*/

/**
  \defgroup  EthIfPCUnionIndexAndSymbolTypes  EthIf Union Index And Symbol Types (PRE_COMPILE)
  \brief  These unions are used to access arrays in an index and symbol based style.
  \{
*/
/**   \brief  type to access EthIf_TxContext in an index and symbol based style. */
typedef union EthIf_TxContextUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthIf_TxContextType raw[[!"$ethif_tx_ctx_total"!]];
  EthIf_TxContextStructSType str;
} EthIf_TxContextUType;

/**
  \}
*/


/** 
  \defgroup  EthIfPCRootPointerTypes  EthIf Root Pointer Types (PRE_COMPILE)
  \brief  These type definitions are used to point from the config root to symbol instances.
  \{
*/ 
/**   \brief  type used to point to EthIf_EthCtrl */
typedef P2CONST(EthIf_EthCtrlType, TYPEDEF, ETHIF_CONST) EthIf_EthCtrlPtrType;

/**   \brief  type used to point to EthIf_EthCtrlInitCnt */
typedef P2VAR(EthIf_EthCtrlInitCntType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthCtrlInitCntPtrType;

/**   \brief  type used to point to EthIf_EthCtrlModeCnt */
typedef P2VAR(EthIf_EthCtrlModeCntType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthCtrlModeCntPtrType;

/**   \brief  type used to point to EthIf_EthCtrlRxFrameCnt */
typedef P2VAR(EthIf_EthCtrlRxFrameCntType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthCtrlRxFrameCntPtrType;

/**   \brief  type used to point to EthIf_EthCtrlState */
typedef P2VAR(Eth_ModeType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthCtrlStatePtrType;

/**   \brief  type used to point to EthIf_EthDrvApi */
typedef P2CONST(EthIf_EthDrvApiType, TYPEDEF, ETHIF_CONST) EthIf_EthDrvApiPtrType;

/**   \brief  type used to point to EthIf_EthIfClkUnit */
typedef P2CONST(EthIf_EthIfClkUnitType, TYPEDEF, ETHIF_CONST) EthIf_EthIfClkUnitPtrType;

/**   \brief  type used to point to EthIf_EthIfCtrl */
typedef P2CONST(EthIf_EthIfCtrlType, TYPEDEF, ETHIF_CONST) EthIf_EthIfCtrlPtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlInitState */
typedef P2VAR(EthIf_EthIfCtrlInitStateType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlInitStatePtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlLinkCount */
typedef P2VAR(EthIf_EthIfCtrlLinkCountType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlLinkCountPtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlLinkState */
typedef P2VAR(EthIf_EthIfCtrlLinkStateType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlLinkStatePtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlMode */
typedef P2VAR(Eth_ModeType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlModePtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlOfEthTrcvInd */
typedef P2CONST(EthIf_EthIfCtrlOfEthTrcvIndType, TYPEDEF, ETHIF_CONST) EthIf_EthIfCtrlOfEthTrcvIndPtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlOfPortGroupInd */
typedef P2CONST(EthIf_EthIfCtrlOfPortGroupIndType, TYPEDEF, ETHIF_CONST) EthIf_EthIfCtrlOfPortGroupIndPtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlRxStats */
typedef P2VAR(EthIf_EthIfCtrlRxStatsType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlRxStatsPtrType;

/**   \brief  type used to point to EthIf_NumRxBytesOfEthIfCtrlRxStats */
typedef P2VAR(EthIf_NumRxBytesOfEthIfCtrlRxStatsType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_NumRxBytesOfEthIfCtrlRxStatsPtrType;

/**   \brief  type used to point to EthIf_NumRxPktsOfEthIfCtrlRxStats */
typedef P2VAR(EthIf_NumRxPktsOfEthIfCtrlRxStatsType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_NumRxPktsOfEthIfCtrlRxStatsPtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlTxStats */
typedef P2VAR(EthIf_EthIfCtrlTxStatsType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlTxStatsPtrType;

/**   \brief  type used to point to EthIf_NumTxBytesOfEthIfCtrlTxStats */
typedef P2VAR(EthIf_NumTxBytesOfEthIfCtrlTxStatsType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_NumTxBytesOfEthIfCtrlTxStatsPtrType;

/**   \brief  type used to point to EthIf_NumTxPktsOfEthIfCtrlTxStats */
typedef P2VAR(EthIf_NumTxPktsOfEthIfCtrlTxStatsType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_NumTxPktsOfEthIfCtrlTxStatsPtrType;

/**   \brief  type used to point to EthIf_EthIfFrameRxPdu */
typedef P2CONST(EthIf_EthIfFrameRxPduType, TYPEDEF, ETHIF_CONST) EthIf_EthIfFrameRxPduPtrType;

/**   \brief  type used to point to EthIf_EthIfFrameRxPduState */
typedef P2VAR(EthIf_EthIfFrameRxPduStateType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfFrameRxPduStatePtrType;

/**   \brief  type used to point to EthIf_StateOfEthIfFrameRxPduState */
typedef P2VAR(EthIf_StateOfEthIfFrameRxPduStateType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_StateOfEthIfFrameRxPduStatePtrType;

/**   \brief  type used to point to EthIf_EthIfFrameRxPool */
typedef P2CONST(EthIf_EthIfFrameRxPoolType, TYPEDEF, ETHIF_CONST) EthIf_EthIfFrameRxPoolPtrType;

/**   \brief  type used to point to EthIf_EthIfFrameRxPoolInd */
typedef P2CONST(EthIf_EthIfFrameRxPoolIndType, TYPEDEF, ETHIF_CONST) EthIf_EthIfFrameRxPoolIndPtrType;

/**   \brief  type used to point to EthIf_EthIfFrameTxPdu */
typedef P2CONST(EthIf_EthIfFrameTxPduType, TYPEDEF, ETHIF_CONST) EthIf_EthIfFrameTxPduPtrType;

/**   \brief  type used to point to EthIf_EthIfFrameTxPduState */
typedef P2VAR(EthIf_EthIfFrameTxPduStateType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfFrameTxPduStatePtrType;

/**   \brief  type used to point to EthIf_StateOfEthIfFrameTxPduState */
typedef P2VAR(EthIf_StateOfEthIfFrameTxPduStateType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_StateOfEthIfFrameTxPduStatePtrType;

/**   \brief  type used to point to EthIf_EthIfFrameTxPools */
typedef P2CONST(EthIf_EthIfFrameTxPoolsType, TYPEDEF, ETHIF_CONST) EthIf_EthIfFrameTxPoolsPtrType;

/**   \brief  type used to point to EthIf_EthIfFrameTxPoolsInd */
typedef P2CONST(EthIf_EthIfFrameTxPoolsIndType, TYPEDEF, ETHIF_CONST) EthIf_EthIfFrameTxPoolsIndPtrType;

/**   \brief  type used to point to EthIf_EthIfMeasurementData */
typedef P2VAR(EthIf_EthIfMeasurementDataType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfMeasurementDataPtrType;

/**   \brief  type used to point to EthIf_DropCtrlIdxOfEthIfMeasurementData */
typedef P2VAR(EthIf_DropCtrlIdxOfEthIfMeasurementDataType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_DropCtrlIdxOfEthIfMeasurementDataPtrType;

/**   \brief  type used to point to EthIf_UnknownEtherTypeOfEthIfMeasurementData */
typedef P2VAR(EthIf_UnknownEtherTypeOfEthIfMeasurementDataType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_UnknownEtherTypeOfEthIfMeasurementDataPtrType;

/**   \brief  type used to point to EthIf_VlanDoubleTaggedOfEthIfMeasurementData */
typedef P2VAR(EthIf_VlanDoubleTaggedOfEthIfMeasurementDataType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_VlanDoubleTaggedOfEthIfMeasurementDataPtrType;

/**   \brief  type used to point to EthIf_EthIfPhysCtrlCfg */
typedef P2CONST(EthIf_EthIfPhysCtrlCfgType, TYPEDEF, ETHIF_CONST) EthIf_EthIfPhysCtrlCfgPtrType;

/**   \brief  type used to point to EthIf_EthIfSwtPortGroupState */
typedef P2VAR(Eth_ModeType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfSwtPortGroupStatePtrType;

/**   \brief  type used to point to EthIf_EthSwt */
typedef P2CONST(EthIf_EthSwtType, TYPEDEF, ETHIF_CONST) EthIf_EthSwtPtrType;

/**   \brief  type used to point to EthIf_EthSwtDrv */
typedef P2CONST(EthIf_EthSwtDrvType, TYPEDEF, ETHIF_CONST) EthIf_EthSwtDrvPtrType;

/**   \brief  type used to point to EthIf_EthSwtDrvApi */
typedef P2CONST(EthIf_EthSwtDrvApiType, TYPEDEF, ETHIF_CONST) EthIf_EthSwtDrvApiPtrType;

/**   \brief  type used to point to EthIf_EthSwtInd */
typedef P2CONST(EthIf_EthSwtIndType, TYPEDEF, ETHIF_CONST) EthIf_EthSwtIndPtrType;

/**   \brief  type used to point to EthIf_EthSwtInitCnt */
typedef P2VAR(EthIf_EthSwtInitCntType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthSwtInitCntPtrType;

/**   \brief  type used to point to EthIf_EthSwtPort */
typedef P2CONST(EthIf_EthSwtPortType, TYPEDEF, ETHIF_CONST) EthIf_EthSwtPortPtrType;

/**   \brief  type used to point to EthIf_EthSwtPortInEthSwtContext */
typedef P2CONST(EthIf_EthSwtPortInEthSwtContextType, TYPEDEF, ETHIF_CONST) EthIf_EthSwtPortInEthSwtContextPtrType;

/**   \brief  type used to point to EthIf_EthSwtPortInd */
typedef P2CONST(EthIf_EthSwtPortIndType, TYPEDEF, ETHIF_CONST) EthIf_EthSwtPortIndPtrType;

/**   \brief  type used to point to EthIf_EthSwtPortLinkState */
typedef P2VAR(EthIf_PhyElemLinkStateType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthSwtPortLinkStatePtrType;

/**   \brief  type used to point to EthIf_EthSwtPortModeCnt */
typedef P2VAR(EthIf_EthSwtPortModeCntType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthSwtPortModeCntPtrType;

/**   \brief  type used to point to EthIf_EthTrcv */
typedef P2CONST(EthIf_EthTrcvType, TYPEDEF, ETHIF_CONST) EthIf_EthTrcvPtrType;

/**   \brief  type used to point to EthIf_EthTrcvDrvApi */
typedef P2CONST(EthIf_EthTrcvDrvApiType, TYPEDEF, ETHIF_CONST) EthIf_EthTrcvDrvApiPtrType;

/**   \brief  type used to point to EthIf_EthTrcvInitCnt */
typedef P2VAR(EthIf_EthTrcvInitCntType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthTrcvInitCntPtrType;

/**   \brief  type used to point to EthIf_EthTrcvLinkState */
typedef P2VAR(EthIf_PhyElemLinkStateType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthTrcvLinkStatePtrType;

/**   \brief  type used to point to EthIf_EthTrcvModeCnt */
typedef P2VAR(EthIf_EthTrcvModeCntType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthTrcvModeCntPtrType;

/**   \brief  type used to point to EthIf_EthTrcvState */
typedef P2VAR(Eth_ModeType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthTrcvStatePtrType;

/**   \brief  type used to point to EthIf_ExplicitBufReleaseFilter */
typedef P2CONST(EthIf_ExplicitBufReleaseFilterType, TYPEDEF, ETHIF_CONST) EthIf_ExplicitBufReleaseFilterPtrType;

/**   \brief  type used to point to EthIf_GatewaySrcMacBlackList */
typedef P2CONST(EthIf_GatewaySrcMacBlackListType, TYPEDEF, ETHIF_CONST) EthIf_GatewaySrcMacBlackListPtrType;

/**   \brief  type used to point to EthIf_InitLocked */
typedef P2VAR(EthIf_InitLockedType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_InitLockedPtrType;

/**   \brief  type used to point to EthIf_LinkStateChgIndications */
typedef P2CONST(EthIf_LinkStateChgIndFctPtrType, TYPEDEF, ETHIF_CONST) EthIf_LinkStateChgIndicationsPtrType;

/**   \brief  type used to point to EthIf_MainFuncStateDecoupleFreqCnt */
typedef P2VAR(EthIf_MainFuncStateDecoupleFreqCntType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_MainFuncStateDecoupleFreqCntPtrType;

/**   \brief  type used to point to EthIf_MirrorDest */
typedef P2CONST(EthIf_MirrorDestType, TYPEDEF, ETHIF_CONST) EthIf_MirrorDestPtrType;

/**   \brief  type used to point to EthIf_MirrorTxInfo */
typedef P2VAR(EthIf_MirrorTxInfoType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_MirrorTxInfoPtrType;

/**   \brief  type used to point to EthIf_DestEthTxBufferIdxOfMirrorTxInfo */
typedef P2VAR(EthIf_DestEthTxBufferIdxOfMirrorTxInfoType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_DestEthTxBufferIdxOfMirrorTxInfoPtrType;

/**   \brief  type used to point to EthIf_DestPayloadPtrOfMirrorTxInfo */
typedef P2VAR(EthIf_FrameBufferPtrType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_DestPayloadPtrOfMirrorTxInfoPtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlIdxOfMirrorTxInfo */
typedef P2VAR(EthIf_EthIfCtrlIdxOfMirrorTxInfoType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlIdxOfMirrorTxInfoPtrType;

/**   \brief  type used to point to EthIf_InfoValidOfMirrorTxInfo */
typedef P2VAR(EthIf_InfoValidOfMirrorTxInfoType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_InfoValidOfMirrorTxInfoPtrType;

/**   \brief  type used to point to EthIf_SrcEthTxBufferIdxOfMirrorTxInfo */
typedef P2VAR(EthIf_SrcEthTxBufferIdxOfMirrorTxInfoType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_SrcEthTxBufferIdxOfMirrorTxInfoPtrType;

/**   \brief  type used to point to EthIf_SrcPayloadPtrOfMirrorTxInfo */
typedef P2VAR(EthIf_FrameBufferPtrType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_SrcPayloadPtrOfMirrorTxInfoPtrType;

/**   \brief  type used to point to EthIf_UsedOfMirrorTxInfo */
typedef P2VAR(EthIf_UsedOfMirrorTxInfoType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_UsedOfMirrorTxInfoPtrType;

/**   \brief  type used to point to EthIf_ModeChangeLocked */
typedef P2VAR(EthIf_ModeChangeLockedType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_ModeChangeLockedPtrType;

/**   \brief  type used to point to EthIf_PduUser */
typedef P2CONST(EthIf_PduUserType, TYPEDEF, ETHIF_CONST) EthIf_PduUserPtrType;

/**   \brief  type used to point to EthIf_PhysLayerInitElems */
typedef P2CONST(EthIf_PhysLayerInitElemsType, TYPEDEF, ETHIF_CONST) EthIf_PhysLayerInitElemsPtrType;

/**   \brief  type used to point to EthIf_PhysLayerModeElems */
typedef P2CONST(EthIf_PhysLayerModeElemsType, TYPEDEF, ETHIF_CONST) EthIf_PhysLayerModeElemsPtrType;

/**   \brief  type used to point to EthIf_PortGroup */
typedef P2CONST(EthIf_PortGroupType, TYPEDEF, ETHIF_CONST) EthIf_PortGroupPtrType;

/**   \brief  type used to point to EthIf_PortGroupHostOrUpLinkPortRoleLinkCount */
typedef P2VAR(EthIf_PortGroupHostOrUpLinkPortRoleLinkCountType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PortGroupHostOrUpLinkPortRoleLinkCountPtrType;

/**   \brief  type used to point to EthIf_PortGroupInd */
typedef P2CONST(EthIf_PortGroupIndType, TYPEDEF, ETHIF_CONST) EthIf_PortGroupIndPtrType;

/**   \brief  type used to point to EthIf_PortGroupLaxLinkAggregationCount */
typedef P2VAR(EthIf_PortGroupLaxLinkAggregationCountType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PortGroupLaxLinkAggregationCountPtrType;

/**   \brief  type used to point to EthIf_PortGroupLinkState */
typedef P2VAR(EthIf_PortGroupLinkStateType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PortGroupLinkStatePtrType;

/**   \brief  type used to point to EthIf_PortGroupMode */
typedef P2VAR(Eth_ModeType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PortGroupModePtrType;

/**   \brief  type used to point to EthIf_PortGroupNoRoleLinkCount */
typedef P2VAR(EthIf_PortGroupNoRoleLinkCountType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PortGroupNoRoleLinkCountPtrType;

/**   \brief  type used to point to EthIf_PortSignalQualityResult */
typedef P2VAR(EthIf_SignalQualityResultType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PortSignalQualityResultPtrType;

/**   \brief  type used to point to EthIf_PortStartupActiveTimeCounter */
typedef P2VAR(EthIf_PortStartupActiveTimeCounterType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PortStartupActiveTimeCounterPtrType;

/**   \brief  type used to point to EthIf_PortStartupActiveTimerActive */
typedef P2VAR(EthIf_PortStartupActiveTimerActiveType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PortStartupActiveTimerActivePtrType;

/**   \brief  type used to point to EthIf_RxIndications */
typedef P2CONST(EthIf_RxIndFctPtrType, TYPEDEF, ETHIF_CONST) EthIf_RxIndicationsPtrType;

/**   \brief  type used to point to EthIf_RxIndicationsInd */
typedef P2CONST(EthIf_RxIndicationsIndType, TYPEDEF, ETHIF_CONST) EthIf_RxIndicationsIndPtrType;

/**   \brief  type used to point to EthIf_SignalQualityDecoupleFreqCnt */
typedef P2VAR(EthIf_SignalQualityDecoupleFreqCntType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_SignalQualityDecoupleFreqCntPtrType;

/**   \brief  type used to point to EthIf_SignalQualityResult */
typedef P2VAR(EthIf_SignalQualityResultType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_SignalQualityResultPtrType;

/**   \brief  type used to point to EthIf_SrcMacAddrBuffer */
typedef P2VAR(EthIf_SrcMacAddrBufferType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_SrcMacAddrBufferPtrType;

/**   \brief  type used to point to EthIf_SrcMacOfSrcMacAddrBuffer */
typedef P2VAR(Eth_PhysAddrType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_SrcMacOfSrcMacAddrBufferPtrType;

/**   \brief  type used to point to EthIf_ValidOfSrcMacAddrBuffer */
typedef P2VAR(EthIf_ValidOfSrcMacAddrBufferType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_ValidOfSrcMacAddrBufferPtrType;

/**   \brief  type used to point to EthIf_TxConfirmations */
typedef P2CONST(EthIf_TxConfFctPtrType, TYPEDEF, ETHIF_CONST) EthIf_TxConfirmationsPtrType;

/**   \brief  type used to point to EthIf_TxConfirmationsInd */
typedef P2CONST(EthIf_TxConfirmationsIndType, TYPEDEF, ETHIF_CONST) EthIf_TxConfirmationsIndPtrType;

/**   \brief  type used to point to EthIf_TxContext */
typedef P2VAR(EthIf_TxContextType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_TxContextPtrType;

/**   \brief  type used to point to EthIf_EthIfCtrlIdxOfTxContext */
typedef P2VAR(EthIf_EthIfCtrlIdxOfTxContextType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_EthIfCtrlIdxOfTxContextPtrType;

/**   \brief  type used to point to EthIf_FrameHdrOfTxContext */
typedef P2VAR(EthIf_FrameHdrType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_FrameHdrOfTxContextPtrType;

/**   \brief  type used to point to EthIf_PayloadLenOfTxContext */
typedef P2VAR(EthIf_PayloadLenOfTxContextType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PayloadLenOfTxContextPtrType;

/**   \brief  type used to point to EthIf_PayloadPtrOfTxContext */
typedef P2VAR(EthIf_FrameBufferPtrType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_PayloadPtrOfTxContextPtrType;

/**   \brief  type used to point to EthIf_TxPendingOfTxContext */
typedef P2VAR(EthIf_TxPendingOfTxContextType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_TxPendingOfTxContextPtrType;

/**   \brief  type used to point to EthIf_UserIdxOfTxContext */
typedef P2VAR(EthIf_UserIdxOfTxContextType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_UserIdxOfTxContextPtrType;

/**   \brief  type used to point to EthIf_ValidOfTxContext */
typedef P2VAR(EthIf_ValidOfTxContextType, TYPEDEF, ETHIF_VAR_NO_INIT) EthIf_ValidOfTxContextPtrType;

/**   \brief  type used to point to EthIf_User */
typedef P2CONST(EthIf_UserType, TYPEDEF, ETHIF_CONST) EthIf_UserPtrType;

/**   \brief  type used to point to EthIf_WakeupMap */
typedef P2CONST(EthIf_WakeupMapType, TYPEDEF, ETHIF_CONST) EthIf_WakeupMapPtrType;

/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCRootValueTypes  EthIf Root Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value representations in root arrays.
  \{
*/ 
/**   \brief  type used in EthIf_PCConfig */
typedef struct sEthIf_PCConfigType
{
  EthIf_EthCtrlPtrType EthCtrlOfPCConfig;  /**< the pointer to EthIf_EthCtrl */
  EthIf_EthCtrlInitCntPtrType EthCtrlInitCntOfPCConfig;  /**< the pointer to EthIf_EthCtrlInitCnt */
  EthIf_EthCtrlModeCntPtrType EthCtrlModeCntOfPCConfig;  /**< the pointer to EthIf_EthCtrlModeCnt */
  EthIf_EthCtrlRxFrameCntPtrType EthCtrlRxFrameCntOfPCConfig;  /**< the pointer to EthIf_EthCtrlRxFrameCnt */
  EthIf_EthCtrlStatePtrType EthCtrlStateOfPCConfig;  /**< the pointer to EthIf_EthCtrlState */
  EthIf_EthDrvApiPtrType EthDrvApiOfPCConfig;  /**< the pointer to EthIf_EthDrvApi */
  EthIf_EthIfClkUnitPtrType EthIfClkUnitOfPCConfig;  /**< the pointer to EthIf_EthIfClkUnit */
  EthIf_EthIfCtrlPtrType EthIfCtrlOfPCConfig;  /**< the pointer to EthIf_EthIfCtrl */
  EthIf_EthIfCtrlInitStatePtrType EthIfCtrlInitStateOfPCConfig;  /**< the pointer to EthIf_EthIfCtrlInitState */
  EthIf_EthIfCtrlLinkCountPtrType EthIfCtrlLinkCountOfPCConfig;  /**< the pointer to EthIf_EthIfCtrlLinkCount */
  EthIf_EthIfCtrlLinkStatePtrType EthIfCtrlLinkStateOfPCConfig;  /**< the pointer to EthIf_EthIfCtrlLinkState */
  EthIf_EthIfCtrlModePtrType EthIfCtrlModeOfPCConfig;  /**< the pointer to EthIf_EthIfCtrlMode */
  EthIf_EthIfCtrlOfEthTrcvIndPtrType EthIfCtrlOfEthTrcvIndOfPCConfig;  /**< the pointer to EthIf_EthIfCtrlOfEthTrcvInd */
  EthIf_EthIfCtrlOfPortGroupIndPtrType EthIfCtrlOfPortGroupIndOfPCConfig;  /**< the pointer to EthIf_EthIfCtrlOfPortGroupInd */
  EthIf_EthIfCtrlRxStatsPtrType EthIfCtrlRxStatsOfPCConfig;  /**< the pointer to EthIf_EthIfCtrlRxStats */
  EthIf_EthIfCtrlTxStatsPtrType EthIfCtrlTxStatsOfPCConfig;  /**< the pointer to EthIf_EthIfCtrlTxStats */
  EthIf_EthIfFrameRxPduPtrType EthIfFrameRxPduOfPCConfig;  /**< the pointer to EthIf_EthIfFrameRxPdu */
  EthIf_EthIfFrameRxPduStatePtrType EthIfFrameRxPduStateOfPCConfig;  /**< the pointer to EthIf_EthIfFrameRxPduState */
  EthIf_EthIfFrameRxPoolPtrType EthIfFrameRxPoolOfPCConfig;  /**< the pointer to EthIf_EthIfFrameRxPool */
  EthIf_EthIfFrameRxPoolIndPtrType EthIfFrameRxPoolIndOfPCConfig;  /**< the pointer to EthIf_EthIfFrameRxPoolInd */
  EthIf_EthIfFrameTxPduPtrType EthIfFrameTxPduOfPCConfig;  /**< the pointer to EthIf_EthIfFrameTxPdu */
  EthIf_EthIfFrameTxPduStatePtrType EthIfFrameTxPduStateOfPCConfig;  /**< the pointer to EthIf_EthIfFrameTxPduState */
  EthIf_EthIfFrameTxPoolsPtrType EthIfFrameTxPoolsOfPCConfig;  /**< the pointer to EthIf_EthIfFrameTxPools */
  EthIf_EthIfFrameTxPoolsIndPtrType EthIfFrameTxPoolsIndOfPCConfig;  /**< the pointer to EthIf_EthIfFrameTxPoolsInd */
  EthIf_EthIfMeasurementDataPtrType EthIfMeasurementDataOfPCConfig;  /**< the pointer to EthIf_EthIfMeasurementData */
  EthIf_EthIfPhysCtrlCfgPtrType EthIfPhysCtrlCfgOfPCConfig;  /**< the pointer to EthIf_EthIfPhysCtrlCfg */
  EthIf_EthIfSwtPortGroupStatePtrType EthIfSwtPortGroupStateOfPCConfig;  /**< the pointer to EthIf_EthIfSwtPortGroupState */
  EthIf_EthSwtPtrType EthSwtOfPCConfig;  /**< the pointer to EthIf_EthSwt */
  EthIf_EthSwtDrvPtrType EthSwtDrvOfPCConfig;  /**< the pointer to EthIf_EthSwtDrv */
  EthIf_EthSwtDrvApiPtrType EthSwtDrvApiOfPCConfig;  /**< the pointer to EthIf_EthSwtDrvApi */
  EthIf_EthSwtIndPtrType EthSwtIndOfPCConfig;  /**< the pointer to EthIf_EthSwtInd */
  EthIf_EthSwtInitCntPtrType EthSwtInitCntOfPCConfig;  /**< the pointer to EthIf_EthSwtInitCnt */
  EthIf_EthSwtPortPtrType EthSwtPortOfPCConfig;  /**< the pointer to EthIf_EthSwtPort */
  EthIf_EthSwtPortInEthSwtContextPtrType EthSwtPortInEthSwtContextOfPCConfig;  /**< the pointer to EthIf_EthSwtPortInEthSwtContext */
  EthIf_EthSwtPortIndPtrType EthSwtPortIndOfPCConfig;  /**< the pointer to EthIf_EthSwtPortInd */
  EthIf_EthSwtPortLinkStatePtrType EthSwtPortLinkStateOfPCConfig;  /**< the pointer to EthIf_EthSwtPortLinkState */
  EthIf_EthSwtPortModeCntPtrType EthSwtPortModeCntOfPCConfig;  /**< the pointer to EthIf_EthSwtPortModeCnt */
  EthIf_EthTrcvPtrType EthTrcvOfPCConfig;  /**< the pointer to EthIf_EthTrcv */
  EthIf_EthTrcvDrvApiPtrType EthTrcvDrvApiOfPCConfig;  /**< the pointer to EthIf_EthTrcvDrvApi */
  EthIf_EthTrcvInitCntPtrType EthTrcvInitCntOfPCConfig;  /**< the pointer to EthIf_EthTrcvInitCnt */
  EthIf_EthTrcvLinkStatePtrType EthTrcvLinkStateOfPCConfig;  /**< the pointer to EthIf_EthTrcvLinkState */
  EthIf_EthTrcvModeCntPtrType EthTrcvModeCntOfPCConfig;  /**< the pointer to EthIf_EthTrcvModeCnt */
  EthIf_EthTrcvStatePtrType EthTrcvStateOfPCConfig;  /**< the pointer to EthIf_EthTrcvState */
  EthIf_ExplicitBufReleaseFilterPtrType ExplicitBufReleaseFilterOfPCConfig;  /**< the pointer to EthIf_ExplicitBufReleaseFilter */
  EthIf_GatewaySrcMacBlackListPtrType GatewaySrcMacBlackListOfPCConfig;  /**< the pointer to EthIf_GatewaySrcMacBlackList */
  EthIf_InitLockedPtrType InitLockedOfPCConfig;  /**< the pointer to EthIf_InitLocked */
  EthIf_LinkStateChgIndicationsPtrType LinkStateChgIndicationsOfPCConfig;  /**< the pointer to EthIf_LinkStateChgIndications */
  EthIf_MainFuncStateDecoupleFreqCntPtrType MainFuncStateDecoupleFreqCntOfPCConfig;  /**< the pointer to EthIf_MainFuncStateDecoupleFreqCnt */
  EthIf_MirrorDestPtrType MirrorDestOfPCConfig;  /**< the pointer to EthIf_MirrorDest */
  EthIf_MirrorTxInfoPtrType MirrorTxInfoOfPCConfig;  /**< the pointer to EthIf_MirrorTxInfo */
  EthIf_ModeChangeLockedPtrType ModeChangeLockedOfPCConfig;  /**< the pointer to EthIf_ModeChangeLocked */
  EthIf_PduUserPtrType PduUserOfPCConfig;  /**< the pointer to EthIf_PduUser */
  EthIf_PhysLayerInitElemsPtrType PhysLayerInitElemsOfPCConfig;  /**< the pointer to EthIf_PhysLayerInitElems */
  EthIf_PhysLayerModeElemsPtrType PhysLayerModeElemsOfPCConfig;  /**< the pointer to EthIf_PhysLayerModeElems */
  EthIf_PortGroupPtrType PortGroupOfPCConfig;  /**< the pointer to EthIf_PortGroup */
  EthIf_PortGroupHostOrUpLinkPortRoleLinkCountPtrType PortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig;  /**< the pointer to EthIf_PortGroupHostOrUpLinkPortRoleLinkCount */
  EthIf_PortGroupIndPtrType PortGroupIndOfPCConfig;  /**< the pointer to EthIf_PortGroupInd */
  EthIf_PortGroupLaxLinkAggregationCountPtrType PortGroupLaxLinkAggregationCountOfPCConfig;  /**< the pointer to EthIf_PortGroupLaxLinkAggregationCount */
  EthIf_PortGroupLinkStatePtrType PortGroupLinkStateOfPCConfig;  /**< the pointer to EthIf_PortGroupLinkState */
  EthIf_PortGroupModePtrType PortGroupModeOfPCConfig;  /**< the pointer to EthIf_PortGroupMode */
  EthIf_PortGroupNoRoleLinkCountPtrType PortGroupNoRoleLinkCountOfPCConfig;  /**< the pointer to EthIf_PortGroupNoRoleLinkCount */
  EthIf_PortSignalQualityResultPtrType PortSignalQualityResultOfPCConfig;  /**< the pointer to EthIf_PortSignalQualityResult */
  EthIf_PortStartupActiveTimeCounterPtrType PortStartupActiveTimeCounterOfPCConfig;  /**< the pointer to EthIf_PortStartupActiveTimeCounter */
  EthIf_PortStartupActiveTimerActivePtrType PortStartupActiveTimerActiveOfPCConfig;  /**< the pointer to EthIf_PortStartupActiveTimerActive */
  EthIf_RxIndicationsPtrType RxIndicationsOfPCConfig;  /**< the pointer to EthIf_RxIndications */
  EthIf_RxIndicationsIndPtrType RxIndicationsIndOfPCConfig;  /**< the pointer to EthIf_RxIndicationsInd */
  EthIf_SignalQualityDecoupleFreqCntPtrType SignalQualityDecoupleFreqCntOfPCConfig;  /**< the pointer to EthIf_SignalQualityDecoupleFreqCnt */
  EthIf_SignalQualityResultPtrType SignalQualityResultOfPCConfig;  /**< the pointer to EthIf_SignalQualityResult */
  EthIf_SrcMacAddrBufferPtrType SrcMacAddrBufferOfPCConfig;  /**< the pointer to EthIf_SrcMacAddrBuffer */
  EthIf_TxConfirmationsPtrType TxConfirmationsOfPCConfig;  /**< the pointer to EthIf_TxConfirmations */
  EthIf_TxConfirmationsIndPtrType TxConfirmationsIndOfPCConfig;  /**< the pointer to EthIf_TxConfirmationsInd */
  EthIf_TxContextPtrType TxContextOfPCConfig;  /**< the pointer to EthIf_TxContext */
  EthIf_UserPtrType UserOfPCConfig;  /**< the pointer to EthIf_User */
  EthIf_WakeupMapPtrType WakeupMapOfPCConfig;  /**< the pointer to EthIf_WakeupMap */
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!][!//
  EthIf_SetControllerModeTimeoutType SetControllerModeTimeoutOfPCConfig;  /**< Maximum number of clock cycles to wait for the Eth driver to set its controller mode to ACTIVE */
[!ENDIF!][!//
  EthIf_LinkStateChgMainReloadType LinkStateChgMainReloadOfPCConfig;  /**< Amount of calls link state observation isn't triggerd if observation is done within EthIf_MainFunctionTx() instead of using an explicit EthIf_MainFunctionState(). */
  EthIf_MaxFrameRxPerEthCtrlType MaxFrameRxPerEthCtrlOfPCConfig;  /**< Maximum amount of frames that can be received during one call of EthIf_MainFunctionRx() in polling mode on one Ethernet controller */
  EthIf_MaxTxBufPerEthCtrlType MaxTxBufPerEthCtrlOfPCConfig;  /**< Maximum amount of Tx buffers configured for an Ethernet controller */
  EthIf_PortStartupActiveTimeFreqType PortStartupActiveTimeFreqOfPCConfig;  /**< Port startup activation timer in terms of main function periodicity */
  EthIf_SignalQualityChgMainReloadType SignalQualityChgMainReloadOfPCConfig;  /**< Amount of calls signal quality observation in EthIf_MainFunctionState(). */
  EthIf_SizeOfEthCtrlType SizeOfEthCtrlOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthCtrl */
  EthIf_SizeOfEthCtrlRxFrameCntType SizeOfEthCtrlRxFrameCntOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthCtrlRxFrameCnt */
  EthIf_SizeOfEthDrvApiType SizeOfEthDrvApiOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthDrvApi */
  EthIf_SizeOfEthIfClkUnitType SizeOfEthIfClkUnitOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfClkUnit */
  EthIf_SizeOfEthIfCtrlType SizeOfEthIfCtrlOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfCtrl */
  EthIf_SizeOfEthIfCtrlOfEthTrcvIndType SizeOfEthIfCtrlOfEthTrcvIndOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfCtrlOfEthTrcvInd */
  EthIf_SizeOfEthIfCtrlOfPortGroupIndType SizeOfEthIfCtrlOfPortGroupIndOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfCtrlOfPortGroupInd */
  EthIf_SizeOfEthIfFrameRxPduType SizeOfEthIfFrameRxPduOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfFrameRxPdu */
  EthIf_SizeOfEthIfFrameRxPoolType SizeOfEthIfFrameRxPoolOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfFrameRxPool */
  EthIf_SizeOfEthIfFrameRxPoolIndType SizeOfEthIfFrameRxPoolIndOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfFrameRxPoolInd */
  EthIf_SizeOfEthIfFrameTxPduType SizeOfEthIfFrameTxPduOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfFrameTxPdu */
  EthIf_SizeOfEthIfFrameTxPoolsType SizeOfEthIfFrameTxPoolsOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfFrameTxPools */
  EthIf_SizeOfEthIfFrameTxPoolsIndType SizeOfEthIfFrameTxPoolsIndOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfFrameTxPoolsInd */
  EthIf_SizeOfEthIfMeasurementDataType SizeOfEthIfMeasurementDataOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfMeasurementData */
  EthIf_SizeOfEthIfPhysCtrlCfgType SizeOfEthIfPhysCtrlCfgOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthIfPhysCtrlCfg */
  EthIf_SizeOfEthSwtType SizeOfEthSwtOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthSwt */
  EthIf_SizeOfEthSwtDrvType SizeOfEthSwtDrvOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthSwtDrv */
  EthIf_SizeOfEthSwtDrvApiType SizeOfEthSwtDrvApiOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthSwtDrvApi */
  EthIf_SizeOfEthSwtIndType SizeOfEthSwtIndOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthSwtInd */
  EthIf_SizeOfEthSwtPortType SizeOfEthSwtPortOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthSwtPort */
  EthIf_SizeOfEthSwtPortInEthSwtContextType SizeOfEthSwtPortInEthSwtContextOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthSwtPortInEthSwtContext */
  EthIf_SizeOfEthSwtPortIndType SizeOfEthSwtPortIndOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthSwtPortInd */
  EthIf_SizeOfEthTrcvType SizeOfEthTrcvOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthTrcv */
  EthIf_SizeOfEthTrcvDrvApiType SizeOfEthTrcvDrvApiOfPCConfig;  /**< the number of accomplishable value elements in EthIf_EthTrcvDrvApi */
  EthIf_SizeOfExplicitBufReleaseFilterType SizeOfExplicitBufReleaseFilterOfPCConfig;  /**< the number of accomplishable value elements in EthIf_ExplicitBufReleaseFilter */
  EthIf_SizeOfGatewaySrcMacBlackListType SizeOfGatewaySrcMacBlackListOfPCConfig;  /**< the number of accomplishable value elements in EthIf_GatewaySrcMacBlackList */
  EthIf_SizeOfLinkStateChgIndicationsType SizeOfLinkStateChgIndicationsOfPCConfig;  /**< the number of accomplishable value elements in EthIf_LinkStateChgIndications */
  EthIf_SizeOfMirrorDestType SizeOfMirrorDestOfPCConfig;  /**< the number of accomplishable value elements in EthIf_MirrorDest */
  EthIf_SizeOfMirrorTxInfoType SizeOfMirrorTxInfoOfPCConfig;  /**< the number of accomplishable value elements in EthIf_MirrorTxInfo */
  EthIf_SizeOfPduUserType SizeOfPduUserOfPCConfig;  /**< the number of accomplishable value elements in EthIf_PduUser */
  EthIf_SizeOfPhysLayerInitElemsType SizeOfPhysLayerInitElemsOfPCConfig;  /**< the number of accomplishable value elements in EthIf_PhysLayerInitElems */
  EthIf_SizeOfPhysLayerModeElemsType SizeOfPhysLayerModeElemsOfPCConfig;  /**< the number of accomplishable value elements in EthIf_PhysLayerModeElems */
  EthIf_SizeOfPortGroupType SizeOfPortGroupOfPCConfig;  /**< the number of accomplishable value elements in EthIf_PortGroup */
  EthIf_SizeOfPortGroupIndType SizeOfPortGroupIndOfPCConfig;  /**< the number of accomplishable value elements in EthIf_PortGroupInd */
  EthIf_SizeOfRxIndicationsType SizeOfRxIndicationsOfPCConfig;  /**< the number of accomplishable value elements in EthIf_RxIndications */
  EthIf_SizeOfRxIndicationsIndType SizeOfRxIndicationsIndOfPCConfig;  /**< the number of accomplishable value elements in EthIf_RxIndicationsInd */
  EthIf_SizeOfTxConfirmationsType SizeOfTxConfirmationsOfPCConfig;  /**< the number of accomplishable value elements in EthIf_TxConfirmations */
  EthIf_SizeOfTxConfirmationsIndType SizeOfTxConfirmationsIndOfPCConfig;  /**< the number of accomplishable value elements in EthIf_TxConfirmationsInd */
  EthIf_SizeOfTxContextType SizeOfTxContextOfPCConfig;  /**< the number of accomplishable value elements in EthIf_TxContext */
  EthIf_SizeOfUserType SizeOfUserOfPCConfig;  /**< the number of accomplishable value elements in EthIf_User */
  EthIf_SizeOfWakeupMapType SizeOfWakeupMapOfPCConfig;  /**< the number of accomplishable value elements in EthIf_WakeupMap */
} EthIf_PCConfigType;

typedef EthIf_PCConfigType EthIf_ConfigType;  /**< A structure type is present for data in each configuration class. This typedef redefines the probably different name to the specified one. */

/**   \brief  type to access EthIf_PCConfig in a symbol based style. */
typedef struct sEthIf_PCConfigsType
{
  EthIf_PCConfigType Config;  /**< [Config] */
} EthIf_PCConfigsType;

/** 
  \}
*/ 

[!ENDMACRO!][!//

[!MACRO "EthIf_EmitLcfgMacros"!][!//
/** 
  \defgroup  EthIfPCGetDataMacros  EthIf Get Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read CONST and VAR data.
  \{
*/ 
#define EthIf_GetEthDrvApiIdxOfEthCtrl(Index)                                                       (EthIf_GetEthCtrlOfPCConfig()[(Index)].EthDrvApiIdxOfEthCtrl)
#define EthIf_GetSnvOfEthCtrl(Index)                                                                (EthIf_GetEthCtrlOfPCConfig()[(Index)].SnvOfEthCtrl)
#define EthIf_GetTxContextEndIdxOfEthCtrl(Index)                                                    (EthIf_GetEthCtrlOfPCConfig()[(Index)].TxContextEndIdxOfEthCtrl)
#define EthIf_GetTxContextStartIdxOfEthCtrl(Index)                                                  (EthIf_GetEthCtrlOfPCConfig()[(Index)].TxContextStartIdxOfEthCtrl)
#define EthIf_GetEthCtrlInitCnt(Index)                                                              (EthIf_GetEthCtrlInitCntOfPCConfig()[(Index)])
#define EthIf_GetEthCtrlModeCnt(Index)                                                              (EthIf_GetEthCtrlModeCntOfPCConfig()[(Index)])
#define EthIf_GetEthCtrlRxFrameCnt(Index)                                                           (EthIf_GetEthCtrlRxFrameCntOfPCConfig()[(Index)])
#define EthIf_GetEthCtrlState(Index)                                                                (EthIf_GetEthCtrlStateOfPCConfig()[(Index)])
#define EthIf_GetCtrlInitOfEthDrvApi(Index)                                                         (EthIf_GetEthDrvApiOfPCConfig()[(Index)].CtrlInitOfEthDrvApi)
#define EthIf_GetEnableEgressTimeStampOfEthDrvApi(Index)                                            (EthIf_GetEthDrvApiOfPCConfig()[(Index)].EnableEgressTimeStampOfEthDrvApi)
#define EthIf_GetGetBandwidthLimitOfEthDrvApi(Index)                                                (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetBandwidthLimitOfEthDrvApi)
#define EthIf_GetGetCtrlModeOfEthDrvApi(Index)                                                      (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetCtrlModeOfEthDrvApi)
#define EthIf_GetGetCurrentTimeOfEthDrvApi(Index)                                                   (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetCurrentTimeOfEthDrvApi)
#define EthIf_GetGetEgressTimeStampOfEthDrvApi(Index)                                               (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetEgressTimeStampOfEthDrvApi)
#define EthIf_GetGetIngressTimeStampOfEthDrvApi(Index)                                              (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetIngressTimeStampOfEthDrvApi)
#define EthIf_GetGetPhysAddrOfEthDrvApi(Index)                                                      (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetPhysAddrOfEthDrvApi)
#define EthIf_GetGetRxHeaderPtrOfEthDrvApi(Index)                                                   (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetRxHeaderPtrOfEthDrvApi)
#define EthIf_GetGetRxStatsOfEthDrvApi(Index)                                                       (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetRxStatsOfEthDrvApi)
#define EthIf_GetGetSpiStatusOfEthDrvApi(Index)                                                     (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetSpiStatusOfEthDrvApi)
#define EthIf_GetGetTxHeaderPtrOfEthDrvApi(Index)                                                   (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetTxHeaderPtrOfEthDrvApi)
#define EthIf_GetGetTxStatsOfEthDrvApi(Index)                                                       (EthIf_GetEthDrvApiOfPCConfig()[(Index)].GetTxStatsOfEthDrvApi)
#define EthIf_GetProvideExtTxBufferOfEthDrvApi(Index)                                               (EthIf_GetEthDrvApiOfPCConfig()[(Index)].ProvideExtTxBufferOfEthDrvApi)
#define EthIf_GetProvideTxBufferOfEthDrvApi(Index)                                                  (EthIf_GetEthDrvApiOfPCConfig()[(Index)].ProvideTxBufferOfEthDrvApi)
#define EthIf_GetReceiveOfEthDrvApi(Index)                                                          (EthIf_GetEthDrvApiOfPCConfig()[(Index)].ReceiveOfEthDrvApi)
#define EthIf_GetReleaseRxBufferOfEthDrvApi(Index)                                                  (EthIf_GetEthDrvApiOfPCConfig()[(Index)].ReleaseRxBufferOfEthDrvApi)
#define EthIf_GetSetBandwidthLimitOfEthDrvApi(Index)                                                (EthIf_GetEthDrvApiOfPCConfig()[(Index)].SetBandwidthLimitOfEthDrvApi)
#define EthIf_GetSetCtrlModeOfEthDrvApi(Index)                                                      (EthIf_GetEthDrvApiOfPCConfig()[(Index)].SetCtrlModeOfEthDrvApi)
#define EthIf_GetSetPhysAddrOfEthDrvApi(Index)                                                      (EthIf_GetEthDrvApiOfPCConfig()[(Index)].SetPhysAddrOfEthDrvApi)
#define EthIf_GetTransmitOfEthDrvApi(Index)                                                         (EthIf_GetEthDrvApiOfPCConfig()[(Index)].TransmitOfEthDrvApi)
#define EthIf_GetTxConfOfEthDrvApi(Index)                                                           (EthIf_GetEthDrvApiOfPCConfig()[(Index)].TxConfOfEthDrvApi)
#define EthIf_GetUpdatePhysAddrFilterOfEthDrvApi(Index)                                             (EthIf_GetEthDrvApiOfPCConfig()[(Index)].UpdatePhysAddrFilterOfEthDrvApi)
#define EthIf_GetVTransmitOfEthDrvApi(Index)                                                        (EthIf_GetEthDrvApiOfPCConfig()[(Index)].VTransmitOfEthDrvApi)
#define EthIf_GetEthClkUnitIdxOfEthIfClkUnit(Index)                                                 (EthIf_GetEthIfClkUnitOfPCConfig()[(Index)].EthClkUnitIdxOfEthIfClkUnit)
#define EthIf_GetEthIfClkUnitIdxOfEthIfClkUnit(Index)                                               (EthIf_GetEthIfClkUnitOfPCConfig()[(Index)].EthIfClkUnitIdxOfEthIfClkUnit)
#define EthIf_GetEthCtrlIdxOfEthIfCtrl(Index)                                                       (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].EthCtrlIdxOfEthIfCtrl)
#define EthIf_GetEthIfPhysCtrlCfgIdxOfEthIfCtrl(Index)                                              (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].EthIfPhysCtrlCfgIdxOfEthIfCtrl)
#define EthIf_GetEthSwtDrvApiIdxOfEthIfCtrl(Index)                                                  (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].EthSwtDrvApiIdxOfEthIfCtrl)
#define EthIf_GetGatewayDestEthIfCtrlIdxIdxOfEthIfCtrl(Index)                                       (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].GatewayDestEthIfCtrlIdxIdxOfEthIfCtrl)
#define EthIf_GetGatewayDestEthIfCtrlIdxOfEthIfCtrl(Index)                                          (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].GatewayDestEthIfCtrlIdxOfEthIfCtrl)
#define EthIf_GetLinkAggrThresholdOfEthIfCtrl(Index)                                                (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].LinkAggrThresholdOfEthIfCtrl)
#define EthIf_GetMacSecTypeOfEthIfCtrl(Index)                                                       (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].MacSecTypeOfEthIfCtrl)
#define EthIf_GetMirrorRxDestIdxIdxOfEthIfCtrl(Index)                                               (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].MirrorRxDestIdxIdxOfEthIfCtrl)
#define EthIf_GetMirrorRxDestIdxOfEthIfCtrl(Index)                                                  (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].MirrorRxDestIdxOfEthIfCtrl)
#define EthIf_GetMirrorTxDestIdxIdxOfEthIfCtrl(Index)                                               (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].MirrorTxDestIdxIdxOfEthIfCtrl)
#define EthIf_GetMirrorTxDestIdxOfEthIfCtrl(Index)                                                  (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].MirrorTxDestIdxOfEthIfCtrl)
#define EthIf_GetMtuOfEthIfCtrl(Index)                                                              (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].MtuOfEthIfCtrl)
#define EthIf_GetPhysLayerInitElemsIdxOfEthIfCtrl(Index)                                            (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].PhysLayerInitElemsIdxOfEthIfCtrl)
#define EthIf_GetPhysLayerModeElemsIdxOfEthIfCtrl(Index)                                            (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].PhysLayerModeElemsIdxOfEthIfCtrl)
#define EthIf_GetSnvOfEthIfCtrl(Index)                                                              (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].SnvOfEthIfCtrl)
#define EthIf_GetTypeOfEthIfCtrl(Index)                                                             (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].TypeOfEthIfCtrl)
#define EthIf_GetVlanIdOfEthIfCtrl(Index)                                                           (EthIf_GetEthIfCtrlOfPCConfig()[(Index)].VlanIdOfEthIfCtrl)
#define EthIf_GetEthIfCtrlInitState(Index)                                                          (EthIf_GetEthIfCtrlInitStateOfPCConfig()[(Index)])
#define EthIf_GetEthIfCtrlLinkCount(Index)                                                          (EthIf_GetEthIfCtrlLinkCountOfPCConfig()[(Index)])
#define EthIf_GetEthIfCtrlLinkState(Index)                                                          (EthIf_GetEthIfCtrlLinkStateOfPCConfig()[(Index)])
#define EthIf_GetEthIfCtrlMode(Index)                                                               (EthIf_GetEthIfCtrlModeOfPCConfig()[(Index)])
#define EthIf_GetEthIfCtrlOfEthTrcvInd(Index)                                                       (EthIf_GetEthIfCtrlOfEthTrcvIndOfPCConfig()[(Index)])
#define EthIf_GetEthIfCtrlOfPortGroupInd(Index)                                                     (EthIf_GetEthIfCtrlOfPortGroupIndOfPCConfig()[(Index)])
#define EthIf_GetNumRxBytesOfEthIfCtrlRxStats(Index)                                                (EthIf_GetEthIfCtrlRxStatsOfPCConfig()[(Index)].NumRxBytesOfEthIfCtrlRxStats)
#define EthIf_GetNumRxPktsOfEthIfCtrlRxStats(Index)                                                 (EthIf_GetEthIfCtrlRxStatsOfPCConfig()[(Index)].NumRxPktsOfEthIfCtrlRxStats)
#define EthIf_GetNumTxBytesOfEthIfCtrlTxStats(Index)                                                (EthIf_GetEthIfCtrlTxStatsOfPCConfig()[(Index)].NumTxBytesOfEthIfCtrlTxStats)
#define EthIf_GetNumTxPktsOfEthIfCtrlTxStats(Index)                                                 (EthIf_GetEthIfCtrlTxStatsOfPCConfig()[(Index)].NumTxPktsOfEthIfCtrlTxStats)
#define EthIf_GetEthIfFrameRxPduIdOfEthIfFrameRxPdu(Index)                                          (EthIf_GetEthIfFrameRxPduOfPCConfig()[(Index)].EthIfFrameRxPduIdOfEthIfFrameRxPdu)
#define EthIf_IsKeepLocalBufferOfEthIfFrameRxPdu(Index)                                             ((EthIf_GetEthIfFrameRxPduOfPCConfig()[(Index)].KeepLocalBufferOfEthIfFrameRxPdu) != FALSE)
#define EthIf_GetUlPduIdOfEthIfFrameRxPdu(Index)                                                    (EthIf_GetEthIfFrameRxPduOfPCConfig()[(Index)].UlPduIdOfEthIfFrameRxPdu)
#define EthIf_GetLinkedRxPduIdxOfEthIfFrameRxPduState(Index)                                        (EthIf_GetEthIfFrameRxPduStateOfPCConfig()[(Index)].LinkedRxPduIdxOfEthIfFrameRxPduState)
#define EthIf_GetStateOfEthIfFrameRxPduState(Index)                                                 (EthIf_GetEthIfFrameRxPduStateOfPCConfig()[(Index)].StateOfEthIfFrameRxPduState)
#define EthIf_GetEthIfCtrlIdxOfEthIfFrameRxPool(Index)                                              (EthIf_GetEthIfFrameRxPoolOfPCConfig()[(Index)].EthIfCtrlIdxOfEthIfFrameRxPool)
#define EthIf_GetEthIfFrameRxPduEndIdxOfEthIfFrameRxPool(Index)                                     (EthIf_GetEthIfFrameRxPoolOfPCConfig()[(Index)].EthIfFrameRxPduEndIdxOfEthIfFrameRxPool)
#define EthIf_GetEthIfFrameRxPduStartIdxOfEthIfFrameRxPool(Index)                                   (EthIf_GetEthIfFrameRxPoolOfPCConfig()[(Index)].EthIfFrameRxPduStartIdxOfEthIfFrameRxPool)
#define EthIf_GetEthIfFrameRxPoolInd(Index)                                                         (EthIf_GetEthIfFrameRxPoolIndOfPCConfig()[(Index)])
#define EthIf_GetEthIfFrameTxPduIdOfEthIfFrameTxPdu(Index)                                          (EthIf_GetEthIfFrameTxPduOfPCConfig()[(Index)].EthIfFrameTxPduIdOfEthIfFrameTxPdu)
#define EthIf_IsKeepLocalBufferOfEthIfFrameTxPdu(Index)                                             ((EthIf_GetEthIfFrameTxPduOfPCConfig()[(Index)].KeepLocalBufferOfEthIfFrameTxPdu) != FALSE)
#define EthIf_GetUlPduIdOfEthIfFrameTxPdu(Index)                                                    (EthIf_GetEthIfFrameTxPduOfPCConfig()[(Index)].UlPduIdOfEthIfFrameTxPdu)
#define EthIf_GetLinkedTxPduIdxOfEthIfFrameTxPduState(Index)                                        (EthIf_GetEthIfFrameTxPduStateOfPCConfig()[(Index)].LinkedTxPduIdxOfEthIfFrameTxPduState)
#define EthIf_GetStateOfEthIfFrameTxPduState(Index)                                                 (EthIf_GetEthIfFrameTxPduStateOfPCConfig()[(Index)].StateOfEthIfFrameTxPduState)
#define EthIf_GetEthIfCtrlIdxOfEthIfFrameTxPools(Index)                                             (EthIf_GetEthIfFrameTxPoolsOfPCConfig()[(Index)].EthIfCtrlIdxOfEthIfFrameTxPools)
#define EthIf_GetEthIfFrameTxPduEndIdxOfEthIfFrameTxPools(Index)                                    (EthIf_GetEthIfFrameTxPoolsOfPCConfig()[(Index)].EthIfFrameTxPduEndIdxOfEthIfFrameTxPools)
#define EthIf_GetEthIfFrameTxPduStartIdxOfEthIfFrameTxPools(Index)                                  (EthIf_GetEthIfFrameTxPoolsOfPCConfig()[(Index)].EthIfFrameTxPduStartIdxOfEthIfFrameTxPools)
#define EthIf_GetFrameTxPriorityOfEthIfFrameTxPools(Index)                                          (EthIf_GetEthIfFrameTxPoolsOfPCConfig()[(Index)].FrameTxPriorityOfEthIfFrameTxPools)
#define EthIf_GetEthIfFrameTxPoolsInd(Index)                                                        (EthIf_GetEthIfFrameTxPoolsIndOfPCConfig()[(Index)])
#define EthIf_GetDropCtrlIdxOfEthIfMeasurementData(Index)                                           (EthIf_GetEthIfMeasurementDataOfPCConfig()[(Index)].DropCtrlIdxOfEthIfMeasurementData)
#define EthIf_GetUnknownEtherTypeOfEthIfMeasurementData(Index)                                      (EthIf_GetEthIfMeasurementDataOfPCConfig()[(Index)].UnknownEtherTypeOfEthIfMeasurementData)
#define EthIf_GetVlanDoubleTaggedOfEthIfMeasurementData(Index)                                      (EthIf_GetEthIfMeasurementDataOfPCConfig()[(Index)].VlanDoubleTaggedOfEthIfMeasurementData)
#define EthIf_GetEthCtrlIdxOfEthIfPhysCtrlCfg(Index)                                                (EthIf_GetEthIfPhysCtrlCfgOfPCConfig()[(Index)].EthCtrlIdxOfEthIfPhysCtrlCfg)
#define EthIf_GetEthDrvApiIdxOfEthIfPhysCtrlCfg(Index)                                              (EthIf_GetEthIfPhysCtrlCfgOfPCConfig()[(Index)].EthDrvApiIdxOfEthIfPhysCtrlCfg)
#define EthIf_GetEthIfClkUnitEndIdxOfEthIfPhysCtrlCfg(Index)                                        (EthIf_GetEthIfPhysCtrlCfgOfPCConfig()[(Index)].EthIfClkUnitEndIdxOfEthIfPhysCtrlCfg)
#define EthIf_GetEthIfClkUnitStartIdxOfEthIfPhysCtrlCfg(Index)                                      (EthIf_GetEthIfPhysCtrlCfgOfPCConfig()[(Index)].EthIfClkUnitStartIdxOfEthIfPhysCtrlCfg)
#define EthIf_GetEthIfPhysControllerIdxOfEthIfPhysCtrlCfg(Index)                                    (EthIf_GetEthIfPhysCtrlCfgOfPCConfig()[(Index)].EthIfPhysControllerIdxOfEthIfPhysCtrlCfg)
#define EthIf_IsEthPhcSupportAvailableOfEthIfPhysCtrlCfg(Index)                                     ((EthIf_GetEthIfPhysCtrlCfgOfPCConfig()[(Index)].EthPhcSupportAvailableOfEthIfPhysCtrlCfg) != FALSE)
#define EthIf_GetEthIfSwtPortGroupState(Index)                                                      (EthIf_GetEthIfSwtPortGroupStateOfPCConfig()[(Index)])
#define EthIf_GetEthSwtDrvApiIdxOfEthSwt(Index)                                                     (EthIf_GetEthSwtOfPCConfig()[(Index)].EthSwtDrvApiIdxOfEthSwt)
#define EthIf_GetEthSwtPortInEthSwtContextEndIdxOfEthSwt(Index)                                     (EthIf_GetEthSwtOfPCConfig()[(Index)].EthSwtPortInEthSwtContextEndIdxOfEthSwt)
#define EthIf_GetEthSwtPortInEthSwtContextStartIdxOfEthSwt(Index)                                   (EthIf_GetEthSwtOfPCConfig()[(Index)].EthSwtPortInEthSwtContextStartIdxOfEthSwt)
#define EthIf_GetSnvOfEthSwt(Index)                                                                 (EthIf_GetEthSwtOfPCConfig()[(Index)].SnvOfEthSwt)
#define EthIf_GetEthSwtEndIdxOfEthSwtDrv(Index)                                                     (EthIf_GetEthSwtDrvOfPCConfig()[(Index)].EthSwtEndIdxOfEthSwtDrv)
#define EthIf_GetEthSwtStartIdxOfEthSwtDrv(Index)                                                   (EthIf_GetEthSwtDrvOfPCConfig()[(Index)].EthSwtStartIdxOfEthSwtDrv)
#define EthIf_GetEnableVlanOfEthSwtDrvApi(Index)                                                    (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].EnableVlanOfEthSwtDrvApi)
#define EthIf_GetGetArlTableOfEthSwtDrvApi(Index)                                                   (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetArlTableOfEthSwtDrvApi)
#define EthIf_GetGetBaudRateOfEthSwtDrvApi(Index)                                                   (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetBaudRateOfEthSwtDrvApi)
#define EthIf_GetGetBufferLevelOfEthSwtDrvApi(Index)                                                (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetBufferLevelOfEthSwtDrvApi)
#define EthIf_GetGetDropCountOfEthSwtDrvApi(Index)                                                  (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetDropCountOfEthSwtDrvApi)
#define EthIf_GetGetDuplexModeOfEthSwtDrvApi(Index)                                                 (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetDuplexModeOfEthSwtDrvApi)
#define EthIf_GetGetLinkStateOfEthSwtDrvApi(Index)                                                  (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetLinkStateOfEthSwtDrvApi)
#define EthIf_GetGetMacLearningModeOfEthSwtDrvApi(Index)                                            (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetMacLearningModeOfEthSwtDrvApi)
#define EthIf_GetGetPortCableDiagnosticsResultOfEthSwtDrvApi(Index)                                 (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetPortCableDiagnosticsResultOfEthSwtDrvApi)
#define EthIf_GetGetPortMacAddrOfEthSwtDrvApi(Index)                                                (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetPortMacAddrOfEthSwtDrvApi)
#define EthIf_GetGetPortSignalQualityOfEthSwtDrvApi(Index)                                          (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetPortSignalQualityOfEthSwtDrvApi)
#define EthIf_GetGetRxMgmtObjectOfEthSwtDrvApi(Index)                                               (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetRxMgmtObjectOfEthSwtDrvApi)
#define EthIf_GetGetSwtPortModeOfEthSwtDrvApi(Index)                                                (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetSwtPortModeOfEthSwtDrvApi)
#define EthIf_GetGetTxMgmtObjectOfEthSwtDrvApi(Index)                                               (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].GetTxMgmtObjectOfEthSwtDrvApi)
#define EthIf_GetPortEnableTimeStampOfEthSwtDrvApi(Index)                                           (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].PortEnableTimeStampOfEthSwtDrvApi)
#define EthIf_GetResetConfigOfEthSwtDrvApi(Index)                                                   (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].ResetConfigOfEthSwtDrvApi)
#define EthIf_GetRunPortCableDiagnosticOfEthSwtDrvApi(Index)                                        (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].RunPortCableDiagnosticOfEthSwtDrvApi)
#define EthIf_GetSetCorrectionTimeOfEthSwtDrvApi(Index)                                             (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].SetCorrectionTimeOfEthSwtDrvApi)
#define EthIf_GetSetMacLearningModeOfEthSwtDrvApi(Index)                                            (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].SetMacLearningModeOfEthSwtDrvApi)
#define EthIf_GetSetSwtMgmtInfoOfEthSwtDrvApi(Index)                                                (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].SetSwtMgmtInfoOfEthSwtDrvApi)
#define EthIf_GetSetSwtPortModeOfEthSwtDrvApi(Index)                                                (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].SetSwtPortModeOfEthSwtDrvApi)
#define EthIf_GetStartQbvScheduleOfEthSwtDrvApi(Index)                                              (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].StartQbvScheduleOfEthSwtDrvApi)
#define EthIf_GetStartSwtPortAutoNegOfEthSwtDrvApi(Index)                                           (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].StartSwtPortAutoNegOfEthSwtDrvApi)
#define EthIf_GetStopQbvScheduleOfEthSwtDrvApi(Index)                                               (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].StopQbvScheduleOfEthSwtDrvApi)
#define EthIf_GetStoreConfigOfEthSwtDrvApi(Index)                                                   (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].StoreConfigOfEthSwtDrvApi)
#define EthIf_GetSwtInitOfEthSwtDrvApi(Index)                                                       (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].SwtInitOfEthSwtDrvApi)
#define EthIf_GetUpdateMCastPortAssignmentOfEthSwtDrvApi(Index)                                     (EthIf_GetEthSwtDrvApiOfPCConfig()[(Index)].UpdateMCastPortAssignmentOfEthSwtDrvApi)
#define EthIf_GetEthSwtInd(Index)                                                                   (EthIf_GetEthSwtIndOfPCConfig()[(Index)])
#define EthIf_GetEthSwtInitCnt(Index)                                                               (EthIf_GetEthSwtInitCntOfPCConfig()[(Index)])
#define EthIf_GetEthSwtIdxOfEthSwtPort(Index)                                                       (EthIf_GetEthSwtPortOfPCConfig()[(Index)].EthSwtIdxOfEthSwtPort)
#define EthIf_GetEthSwtPortHostOrUpLinkPortIdxOfEthSwtPort(Index)                                   (EthIf_GetEthSwtPortOfPCConfig()[(Index)].EthSwtPortHostOrUpLinkPortIdxOfEthSwtPort)
#define EthIf_IsMacSecSecuredOfEthSwtPort(Index)                                                    ((EthIf_GetEthSwtPortOfPCConfig()[(Index)].MacSecSecuredOfEthSwtPort) != FALSE)
#define EthIf_GetMkaPaeIdxOfEthSwtPort(Index)                                                       (EthIf_GetEthSwtPortOfPCConfig()[(Index)].MkaPaeIdxOfEthSwtPort)
#define EthIf_GetPortGroupIndEndIdxOfEthSwtPort(Index)                                              (EthIf_GetEthSwtPortOfPCConfig()[(Index)].PortGroupIndEndIdxOfEthSwtPort)
#define EthIf_GetPortGroupIndStartIdxOfEthSwtPort(Index)                                            (EthIf_GetEthSwtPortOfPCConfig()[(Index)].PortGroupIndStartIdxOfEthSwtPort)
#define EthIf_GetPortRoleOfEthSwtPort(Index)                                                        (EthIf_GetEthSwtPortOfPCConfig()[(Index)].PortRoleOfEthSwtPort)
#define EthIf_GetSnvOfEthSwtPort(Index)                                                             (EthIf_GetEthSwtPortOfPCConfig()[(Index)].SnvOfEthSwtPort)
#define EthIf_GetEthSwtPortIdxOfEthSwtPortInEthSwtContext(Index)                                    (EthIf_GetEthSwtPortInEthSwtContextOfPCConfig()[(Index)].EthSwtPortIdxOfEthSwtPortInEthSwtContext)
#define EthIf_GetEthSwtPortInd(Index)                                                               (EthIf_GetEthSwtPortIndOfPCConfig()[(Index)])
#define EthIf_GetEthSwtPortLinkState(Index)                                                         (EthIf_GetEthSwtPortLinkStateOfPCConfig()[(Index)])
#define EthIf_GetEthSwtPortModeCnt(Index)                                                           (EthIf_GetEthSwtPortModeCntOfPCConfig()[(Index)])
#define EthIf_GetEthIfCtrlOfEthTrcvIndEndIdxOfEthTrcv(Index)                                        (EthIf_GetEthTrcvOfPCConfig()[(Index)].EthIfCtrlOfEthTrcvIndEndIdxOfEthTrcv)
#define EthIf_GetEthIfCtrlOfEthTrcvIndStartIdxOfEthTrcv(Index)                                      (EthIf_GetEthTrcvOfPCConfig()[(Index)].EthIfCtrlOfEthTrcvIndStartIdxOfEthTrcv)
#define EthIf_GetEthTrcvDrvApiIdxOfEthTrcv(Index)                                                   (EthIf_GetEthTrcvOfPCConfig()[(Index)].EthTrcvDrvApiIdxOfEthTrcv)
#define EthIf_IsMacSecSecuredOfEthTrcv(Index)                                                       ((EthIf_GetEthTrcvOfPCConfig()[(Index)].MacSecSecuredOfEthTrcv) != FALSE)
#define EthIf_GetMkaPaeIdxOfEthTrcv(Index)                                                          (EthIf_GetEthTrcvOfPCConfig()[(Index)].MkaPaeIdxOfEthTrcv)
#define EthIf_GetSnvOfEthTrcv(Index)                                                                (EthIf_GetEthTrcvOfPCConfig()[(Index)].SnvOfEthTrcv)
#define EthIf_GetCheckWakeupOfEthTrcvDrvApi(Index)                                                  (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].CheckWakeupOfEthTrcvDrvApi)
#define EthIf_GetGetBaudRateOfEthTrcvDrvApi(Index)                                                  (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].GetBaudRateOfEthTrcvDrvApi)
#define EthIf_GetGetCableDiagnosticsResultOfEthTrcvDrvApi(Index)                                    (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].GetCableDiagnosticsResultOfEthTrcvDrvApi)
#define EthIf_GetGetDuplexModeOfEthTrcvDrvApi(Index)                                                (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].GetDuplexModeOfEthTrcvDrvApi)
#define EthIf_GetGetLinkStateOfEthTrcvDrvApi(Index)                                                 (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].GetLinkStateOfEthTrcvDrvApi)
#define EthIf_GetGetPhySignalQualityOfEthTrcvDrvApi(Index)                                          (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].GetPhySignalQualityOfEthTrcvDrvApi)
#define EthIf_GetGetTrcvModeOfEthTrcvDrvApi(Index)                                                  (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].GetTrcvModeOfEthTrcvDrvApi)
#define EthIf_GetGetTrcvWakeupModeOfEthTrcvDrvApi(Index)                                            (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].GetTrcvWakeupModeOfEthTrcvDrvApi)
#define EthIf_GetRunCableDiagnosticOfEthTrcvDrvApi(Index)                                           (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].RunCableDiagnosticOfEthTrcvDrvApi)
#define EthIf_GetSetPhyLoopbackModeOfEthTrcvDrvApi(Index)                                           (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].SetPhyLoopbackModeOfEthTrcvDrvApi)
#define EthIf_GetSetPhyTestModeOfEthTrcvDrvApi(Index)                                               (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].SetPhyTestModeOfEthTrcvDrvApi)
#define EthIf_GetSetPhyTxModeOfEthTrcvDrvApi(Index)                                                 (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].SetPhyTxModeOfEthTrcvDrvApi)
#define EthIf_GetSetTrcvModeOfEthTrcvDrvApi(Index)                                                  (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].SetTrcvModeOfEthTrcvDrvApi)
#define EthIf_GetSetTrcvWakeupModeOfEthTrcvDrvApi(Index)                                            (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].SetTrcvWakeupModeOfEthTrcvDrvApi)
#define EthIf_GetStartAutoNegOfEthTrcvDrvApi(Index)                                                 (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].StartAutoNegOfEthTrcvDrvApi)
#define EthIf_GetTrcvInitOfEthTrcvDrvApi(Index)                                                     (EthIf_GetEthTrcvDrvApiOfPCConfig()[(Index)].TrcvInitOfEthTrcvDrvApi)
#define EthIf_GetEthTrcvInitCnt(Index)                                                              (EthIf_GetEthTrcvInitCntOfPCConfig()[(Index)])
#define EthIf_GetEthTrcvLinkState(Index)                                                            (EthIf_GetEthTrcvLinkStateOfPCConfig()[(Index)])
#define EthIf_GetEthTrcvModeCnt(Index)                                                              (EthIf_GetEthTrcvModeCntOfPCConfig()[(Index)])
#define EthIf_GetEthTrcvState(Index)                                                                (EthIf_GetEthTrcvStateOfPCConfig()[(Index)])
#define EthIf_GetEthIfCtrlIdxOfExplicitBufReleaseFilter(Index)                                      (EthIf_GetExplicitBufReleaseFilterOfPCConfig()[(Index)].EthIfCtrlIdxOfExplicitBufReleaseFilter)
#define EthIf_GetUserIdxOfExplicitBufReleaseFilter(Index)                                           (EthIf_GetExplicitBufReleaseFilterOfPCConfig()[(Index)].UserIdxOfExplicitBufReleaseFilter)
#define EthIf_GetMacAddrOfGatewaySrcMacBlackList(Index)                                             (EthIf_GetGatewaySrcMacBlackListOfPCConfig()[(Index)].MacAddrOfGatewaySrcMacBlackList)
#define EthIf_IsInitLocked()                                                                        (((*(EthIf_GetInitLockedOfPCConfig()))) != FALSE)
#define EthIf_GetLinkStateChgIndications(Index)                                                     (EthIf_GetLinkStateChgIndicationsOfPCConfig()[(Index)])
#define EthIf_GetMainFuncStateDecoupleFreqCnt()                                                     ((*(EthIf_GetMainFuncStateDecoupleFreqCntOfPCConfig())))
#define EthIf_GetEthCtrlIdxOfMirrorDest(Index)                                                      (EthIf_GetMirrorDestOfPCConfig()[(Index)].EthCtrlIdxOfMirrorDest)
#define EthIf_IsKeepSrcMacEnabledOfMirrorDest(Index)                                                ((EthIf_GetMirrorDestOfPCConfig()[(Index)].KeepSrcMacEnabledOfMirrorDest) != FALSE)
#define EthIf_GetDestEthTxBufferIdxOfMirrorTxInfo(Index)                                            (EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].DestEthTxBufferIdxOfMirrorTxInfo)
#define EthIf_GetDestPayloadPtrOfMirrorTxInfo(Index)                                                (EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].DestPayloadPtrOfMirrorTxInfo)
#define EthIf_GetEthIfCtrlIdxOfMirrorTxInfo(Index)                                                  (EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].EthIfCtrlIdxOfMirrorTxInfo)
#define EthIf_IsInfoValidOfMirrorTxInfo(Index)                                                      ((EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].InfoValidOfMirrorTxInfo) != FALSE)
#define EthIf_GetSrcEthTxBufferIdxOfMirrorTxInfo(Index)                                             (EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].SrcEthTxBufferIdxOfMirrorTxInfo)
#define EthIf_GetSrcPayloadPtrOfMirrorTxInfo(Index)                                                 (EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].SrcPayloadPtrOfMirrorTxInfo)
#define EthIf_IsUsedOfMirrorTxInfo(Index)                                                           ((EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].UsedOfMirrorTxInfo) != FALSE)
#define EthIf_IsModeChangeLocked()                                                                  (((*(EthIf_GetModeChangeLockedOfPCConfig()))) != FALSE)
#define EthIf_GetEthIfFrameRxPoolIndEndIdxOfPduUser(Index)                                          (EthIf_GetPduUserOfPCConfig()[(Index)].EthIfFrameRxPoolIndEndIdxOfPduUser)
#define EthIf_GetEthIfFrameRxPoolIndStartIdxOfPduUser(Index)                                        (EthIf_GetPduUserOfPCConfig()[(Index)].EthIfFrameRxPoolIndStartIdxOfPduUser)
#define EthIf_GetEthIfFrameTxPoolsIndEndIdxOfPduUser(Index)                                         (EthIf_GetPduUserOfPCConfig()[(Index)].EthIfFrameTxPoolsIndEndIdxOfPduUser)
#define EthIf_GetEthIfFrameTxPoolsIndStartIdxOfPduUser(Index)                                       (EthIf_GetPduUserOfPCConfig()[(Index)].EthIfFrameTxPoolsIndStartIdxOfPduUser)
#define EthIf_GetEtherTypeOfPduUser(Index)                                                          (EthIf_GetPduUserOfPCConfig()[(Index)].EtherTypeOfPduUser)
#define EthIf_GetEthSwtIndEndIdxOfPhysLayerInitElems(Index)                                         (EthIf_GetPhysLayerInitElemsOfPCConfig()[(Index)].EthSwtIndEndIdxOfPhysLayerInitElems)
#define EthIf_GetEthSwtIndStartIdxOfPhysLayerInitElems(Index)                                       (EthIf_GetPhysLayerInitElemsOfPCConfig()[(Index)].EthSwtIndStartIdxOfPhysLayerInitElems)
#define EthIf_GetEthTrcvIdxOfPhysLayerInitElems(Index)                                              (EthIf_GetPhysLayerInitElemsOfPCConfig()[(Index)].EthTrcvIdxOfPhysLayerInitElems)
#define EthIf_GetEthTrcvIdxOfPhysLayerModeElems(Index)                                              (EthIf_GetPhysLayerModeElemsOfPCConfig()[(Index)].EthTrcvIdxOfPhysLayerModeElems)
#define EthIf_GetPortGroupIdxOfPhysLayerModeElems(Index)                                            (EthIf_GetPhysLayerModeElemsOfPCConfig()[(Index)].PortGroupIdxOfPhysLayerModeElems)
#define EthIf_GetEthIfCtrlOfPortGroupIndEndIdxOfPortGroup(Index)                                    (EthIf_GetPortGroupOfPCConfig()[(Index)].EthIfCtrlOfPortGroupIndEndIdxOfPortGroup)
#define EthIf_GetEthIfCtrlOfPortGroupIndStartIdxOfPortGroup(Index)                                  (EthIf_GetPortGroupOfPCConfig()[(Index)].EthIfCtrlOfPortGroupIndStartIdxOfPortGroup)
#define EthIf_GetEthSwtPortIndEndIdxOfPortGroup(Index)                                              (EthIf_GetPortGroupOfPCConfig()[(Index)].EthSwtPortIndEndIdxOfPortGroup)
#define EthIf_GetEthSwtPortIndStartIdxOfPortGroup(Index)                                            (EthIf_GetPortGroupOfPCConfig()[(Index)].EthSwtPortIndStartIdxOfPortGroup)
#define EthIf_GetHostAndUpLinkPortThresholdOfPortGroup(Index)                                       (EthIf_GetPortGroupOfPCConfig()[(Index)].HostAndUpLinkPortThresholdOfPortGroup)
#define EthIf_IsLaxLinkAggregationEnabledOfPortGroup(Index)                                         ((EthIf_GetPortGroupOfPCConfig()[(Index)].LaxLinkAggregationEnabledOfPortGroup) != FALSE)
#define EthIf_GetLinkAggrThresholdOfPortGroup(Index)                                                (EthIf_GetPortGroupOfPCConfig()[(Index)].LinkAggrThresholdOfPortGroup)
#define EthIf_GetNoRolePortThresholdOfPortGroup(Index)                                              (EthIf_GetPortGroupOfPCConfig()[(Index)].NoRolePortThresholdOfPortGroup)
#define EthIf_GetSemanticOfPortGroup(Index)                                                         (EthIf_GetPortGroupOfPCConfig()[(Index)].SemanticOfPortGroup)
#define EthIf_GetSnvOfPortGroup(Index)                                                              (EthIf_GetPortGroupOfPCConfig()[(Index)].SnvOfPortGroup)
#define EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCount(Index)                                      (EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig()[(Index)])
#define EthIf_GetPortGroupInd(Index)                                                                (EthIf_GetPortGroupIndOfPCConfig()[(Index)])
#define EthIf_GetPortGroupLaxLinkAggregationCount(Index)                                            (EthIf_GetPortGroupLaxLinkAggregationCountOfPCConfig()[(Index)])
#define EthIf_GetPortGroupLinkState(Index)                                                          (EthIf_GetPortGroupLinkStateOfPCConfig()[(Index)])
#define EthIf_GetPortGroupMode(Index)                                                               (EthIf_GetPortGroupModeOfPCConfig()[(Index)])
#define EthIf_GetPortGroupNoRoleLinkCount(Index)                                                    (EthIf_GetPortGroupNoRoleLinkCountOfPCConfig()[(Index)])
#define EthIf_GetPortSignalQualityResult(Index)                                                     (EthIf_GetPortSignalQualityResultOfPCConfig()[(Index)])
#define EthIf_GetPortStartupActiveTimeCounter()                                                     ((*(EthIf_GetPortStartupActiveTimeCounterOfPCConfig())))
#define EthIf_IsPortStartupActiveTimerActive()                                                      (((*(EthIf_GetPortStartupActiveTimerActiveOfPCConfig()))) != FALSE)
#define EthIf_GetRxIndications(Index)                                                               (EthIf_GetRxIndicationsOfPCConfig()[(Index)])
#define EthIf_GetRxIndicationsInd(Index)                                                            (EthIf_GetRxIndicationsIndOfPCConfig()[(Index)])
#define EthIf_GetSignalQualityDecoupleFreqCnt()                                                     ((*(EthIf_GetSignalQualityDecoupleFreqCntOfPCConfig())))
#define EthIf_GetSignalQualityResult(Index)                                                         (EthIf_GetSignalQualityResultOfPCConfig()[(Index)])
#define EthIf_GetSrcMacOfSrcMacAddrBuffer(Index)                                                    (EthIf_GetSrcMacAddrBufferOfPCConfig()[(Index)].SrcMacOfSrcMacAddrBuffer)
#define EthIf_IsValidOfSrcMacAddrBuffer(Index)                                                      ((EthIf_GetSrcMacAddrBufferOfPCConfig()[(Index)].ValidOfSrcMacAddrBuffer) != FALSE)
#define EthIf_GetTxConfirmations(Index)                                                             (EthIf_GetTxConfirmationsOfPCConfig()[(Index)])
#define EthIf_GetTxConfirmationsInd(Index)                                                          (EthIf_GetTxConfirmationsIndOfPCConfig()[(Index)])
#define EthIf_GetEthIfCtrlIdxOfTxContext(Index)                                                     (EthIf_GetTxContextOfPCConfig()[(Index)].EthIfCtrlIdxOfTxContext)
#define EthIf_GetFrameHdrOfTxContext(Index)                                                         (EthIf_GetTxContextOfPCConfig()[(Index)].FrameHdrOfTxContext)
#define EthIf_GetPayloadLenOfTxContext(Index)                                                       (EthIf_GetTxContextOfPCConfig()[(Index)].PayloadLenOfTxContext)
#define EthIf_GetPayloadPtrOfTxContext(Index)                                                       (EthIf_GetTxContextOfPCConfig()[(Index)].PayloadPtrOfTxContext)
#define EthIf_IsTxPendingOfTxContext(Index)                                                         ((EthIf_GetTxContextOfPCConfig()[(Index)].TxPendingOfTxContext) != FALSE)
#define EthIf_GetUserIdxOfTxContext(Index)                                                          (EthIf_GetTxContextOfPCConfig()[(Index)].UserIdxOfTxContext)
#define EthIf_IsValidOfTxContext(Index)                                                             ((EthIf_GetTxContextOfPCConfig()[(Index)].ValidOfTxContext) != FALSE)
#define EthIf_GetEtherTypeOfUser(Index)                                                             (EthIf_GetUserOfPCConfig()[(Index)].EtherTypeOfUser)
#define EthIf_GetRxIndicationsIndEndIdxOfUser(Index)                                                (EthIf_GetUserOfPCConfig()[(Index)].RxIndicationsIndEndIdxOfUser)
#define EthIf_GetRxIndicationsIndStartIdxOfUser(Index)                                              (EthIf_GetUserOfPCConfig()[(Index)].RxIndicationsIndStartIdxOfUser)
#define EthIf_GetTxConfirmationsIndEndIdxOfUser(Index)                                              (EthIf_GetUserOfPCConfig()[(Index)].TxConfirmationsIndEndIdxOfUser)
#define EthIf_GetTxConfirmationsIndStartIdxOfUser(Index)                                            (EthIf_GetUserOfPCConfig()[(Index)].TxConfirmationsIndStartIdxOfUser)
#define EthIf_GetEthTrcvIdxOfWakeupMap(Index)                                                       (EthIf_GetWakeupMapOfPCConfig()[(Index)].EthTrcvIdxOfWakeupMap)
#define EthIf_GetWakeupSourceOfWakeupMap(Index)                                                     (EthIf_GetWakeupMapOfPCConfig()[(Index)].WakeupSourceOfWakeupMap)
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCGetDeduplicatedDataMacros  EthIf Get Deduplicated Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated data elements.
  \{
*/ 
#define EthIf_IsEthSwtDrvApiUsedOfEthIfCtrl(Index)                                                  (((boolean)(EthIf_GetEthSwtDrvApiIdxOfEthIfCtrl(Index) != ETHIF_NO_ETHSWTDRVAPIIDXOFETHIFCTRL)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_EthSwtDrvApi */
#define EthIf_IsGatewayDestEthIfCtrlIdxUsedOfEthIfCtrl(Index)                                       (((boolean)(EthIf_GetGatewayDestEthIfCtrlIdxIdxOfEthIfCtrl(Index) != ETHIF_NO_GATEWAYDESTETHIFCTRLIDXIDXOFETHIFCTRL)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_EthIfCtrl */
#define EthIf_IsMirrorRxDestIdxUsedOfEthIfCtrl(Index)                                               (((boolean)(EthIf_GetMirrorRxDestIdxIdxOfEthIfCtrl(Index) != ETHIF_NO_MIRRORRXDESTIDXIDXOFETHIFCTRL)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_MirrorDest */
#define EthIf_IsMirrorTxDestIdxUsedOfEthIfCtrl(Index)                                               (((boolean)(EthIf_GetMirrorTxDestIdxIdxOfEthIfCtrl(Index) != ETHIF_NO_MIRRORTXDESTIDXIDXOFETHIFCTRL)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_MirrorDest */
#define EthIf_IsEthIfCtrlUsedOfEthIfFrameRxPool(Index)                                              (((boolean)(EthIf_GetEthIfCtrlIdxOfEthIfFrameRxPool(Index) != ETHIF_NO_ETHIFCTRLIDXOFETHIFFRAMERXPOOL)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_EthIfCtrl */
#define EthIf_IsEthIfFrameRxPduUsedOfEthIfFrameRxPool(Index)                                        (((boolean)(EthIf_GetEthIfFrameRxPduStartIdxOfEthIfFrameRxPool(Index) != ETHIF_NO_ETHIFFRAMERXPDUSTARTIDXOFETHIFFRAMERXPOOL)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_EthIfFrameRxPdu */
#define EthIf_IsEthIfCtrlUsedOfEthIfFrameTxPools(Index)                                             (((boolean)(EthIf_GetEthIfCtrlIdxOfEthIfFrameTxPools(Index) != ETHIF_NO_ETHIFCTRLIDXOFETHIFFRAMETXPOOLS)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_EthIfCtrl */
#define EthIf_IsEthIfFrameTxPduUsedOfEthIfFrameTxPools(Index)                                       (((boolean)(EthIf_GetEthIfFrameTxPduStartIdxOfEthIfFrameTxPools(Index) != ETHIF_NO_ETHIFFRAMETXPDUSTARTIDXOFETHIFFRAMETXPOOLS)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_EthIfFrameTxPdu */
#define EthIf_IsEthIfClkUnitUsedOfEthIfPhysCtrlCfg(Index)                                           (((boolean)(EthIf_GetEthIfClkUnitStartIdxOfEthIfPhysCtrlCfg(Index) != ETHIF_NO_ETHIFCLKUNITSTARTIDXOFETHIFPHYSCTRLCFG)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_EthIfClkUnit */
#define EthIf_IsEthSwtPortInEthSwtContextUsedOfEthSwt(Index)                                        (((boolean)(EthIf_GetEthSwtPortInEthSwtContextStartIdxOfEthSwt(Index) != ETHIF_NO_ETHSWTPORTINETHSWTCONTEXTSTARTIDXOFETHSWT)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_EthSwtPortInEthSwtContext */
#define EthIf_IsEthSwtPortUsedOfEthSwtPortInEthSwtContext(Index)                                    (((boolean)(EthIf_GetEthSwtPortIdxOfEthSwtPortInEthSwtContext(Index) != ETHIF_NO_ETHSWTPORTIDXOFETHSWTPORTINETHSWTCONTEXT)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_EthSwtPort */
#define EthIf_IsEthIfCtrlOfEthTrcvIndUsedOfEthTrcv(Index)                                           (((boolean)(EthIf_GetEthIfCtrlOfEthTrcvIndStartIdxOfEthTrcv(Index) != ETHIF_NO_ETHIFCTRLOFETHTRCVINDSTARTIDXOFETHTRCV)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_EthIfCtrlOfEthTrcvInd */
#define EthIf_IsUserUsedOfExplicitBufReleaseFilter(Index)                                           (((boolean)(EthIf_GetUserIdxOfExplicitBufReleaseFilter(Index) != ETHIF_NO_USERIDXOFEXPLICITBUFRELEASEFILTER)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_User */
#define EthIf_GetLinkStateChgMainReload()                                                           EthIf_GetLinkStateChgMainReloadOfPCConfig()
#define EthIf_GetMaxFrameRxPerEthCtrl()                                                             EthIf_GetMaxFrameRxPerEthCtrlOfPCConfig()
#define EthIf_GetMaxTxBufPerEthCtrl()                                                               EthIf_GetMaxTxBufPerEthCtrlOfPCConfig()
#define EthIf_IsEthIfFrameRxPoolIndUsedOfPduUser(Index)                                             (((boolean)(EthIf_GetEthIfFrameRxPoolIndStartIdxOfPduUser(Index) != ETHIF_NO_ETHIFFRAMERXPOOLINDSTARTIDXOFPDUUSER)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_EthIfFrameRxPoolInd */
#define EthIf_IsEthIfFrameTxPoolsIndUsedOfPduUser(Index)                                            (((boolean)(EthIf_GetEthIfFrameTxPoolsIndStartIdxOfPduUser(Index) != ETHIF_NO_ETHIFFRAMETXPOOLSINDSTARTIDXOFPDUUSER)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_EthIfFrameTxPoolsInd */
#define EthIf_IsEthSwtIndUsedOfPhysLayerInitElems(Index)                                            (((boolean)(EthIf_GetEthSwtIndStartIdxOfPhysLayerInitElems(Index) != ETHIF_NO_ETHSWTINDSTARTIDXOFPHYSLAYERINITELEMS)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_EthSwtInd */
#define EthIf_IsEthTrcvUsedOfPhysLayerInitElems(Index)                                              (((boolean)(EthIf_GetEthTrcvIdxOfPhysLayerInitElems(Index) != ETHIF_NO_ETHTRCVIDXOFPHYSLAYERINITELEMS)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_EthTrcv */
#define EthIf_IsEthTrcvUsedOfPhysLayerModeElems(Index)                                              (((boolean)(EthIf_GetEthTrcvIdxOfPhysLayerModeElems(Index) != ETHIF_NO_ETHTRCVIDXOFPHYSLAYERMODEELEMS)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_EthTrcv */
#define EthIf_IsPortGroupUsedOfPhysLayerModeElems(Index)                                            (((boolean)(EthIf_GetPortGroupIdxOfPhysLayerModeElems(Index) != ETHIF_NO_PORTGROUPIDXOFPHYSLAYERMODEELEMS)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to EthIf_PortGroup */
#define EthIf_IsEthIfCtrlOfPortGroupIndUsedOfPortGroup(Index)                                       (((boolean)(EthIf_GetEthIfCtrlOfPortGroupIndStartIdxOfPortGroup(Index) != ETHIF_NO_ETHIFCTRLOFPORTGROUPINDSTARTIDXOFPORTGROUP)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_EthIfCtrlOfPortGroupInd */
#define EthIf_GetPortStartupActiveTimeFreq()                                                        EthIf_GetPortStartupActiveTimeFreqOfPCConfig()
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!]
#define EthIf_GetSetControllerModeTimeout()                                                         EthIf_GetSetControllerModeTimeoutOfPCConfig()
[!ENDIF!]
#define EthIf_GetSignalQualityChgMainReload()                                                       EthIf_GetSignalQualityChgMainReloadOfPCConfig()
#define EthIf_GetSizeOfEthCtrl()                                                                    EthIf_GetSizeOfEthCtrlOfPCConfig()
#define EthIf_GetSizeOfEthCtrlInitCnt()                                                             EthIf_GetSizeOfEthCtrlInitCntOfPCConfig()
#define EthIf_GetSizeOfEthCtrlModeCnt()                                                             EthIf_GetSizeOfEthCtrlModeCntOfPCConfig()
#define EthIf_GetSizeOfEthCtrlRxFrameCnt()                                                          EthIf_GetSizeOfEthCtrlRxFrameCntOfPCConfig()
#define EthIf_GetSizeOfEthCtrlState()                                                               EthIf_GetSizeOfEthCtrlStateOfPCConfig()
#define EthIf_GetSizeOfEthDrvApi()                                                                  EthIf_GetSizeOfEthDrvApiOfPCConfig()
#define EthIf_GetSizeOfEthIfClkUnit()                                                               EthIf_GetSizeOfEthIfClkUnitOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrl()                                                                  EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlInitState()                                                         EthIf_GetSizeOfEthIfCtrlInitStateOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlLinkCount()                                                         EthIf_GetSizeOfEthIfCtrlLinkCountOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlLinkState()                                                         EthIf_GetSizeOfEthIfCtrlLinkStateOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlMode()                                                              EthIf_GetSizeOfEthIfCtrlModeOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlOfEthTrcvInd()                                                      EthIf_GetSizeOfEthIfCtrlOfEthTrcvIndOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlOfPortGroupInd()                                                    EthIf_GetSizeOfEthIfCtrlOfPortGroupIndOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlRxStats()                                                           EthIf_GetSizeOfEthIfCtrlRxStatsOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlTxStats()                                                           EthIf_GetSizeOfEthIfCtrlTxStatsOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameRxPdu()                                                            EthIf_GetSizeOfEthIfFrameRxPduOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameRxPduState()                                                       EthIf_GetSizeOfEthIfFrameRxPduStateOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameRxPool()                                                           EthIf_GetSizeOfEthIfFrameRxPoolOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameRxPoolInd()                                                        EthIf_GetSizeOfEthIfFrameRxPoolIndOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameTxPdu()                                                            EthIf_GetSizeOfEthIfFrameTxPduOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameTxPduState()                                                       EthIf_GetSizeOfEthIfFrameTxPduStateOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameTxPools()                                                          EthIf_GetSizeOfEthIfFrameTxPoolsOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameTxPoolsInd()                                                       EthIf_GetSizeOfEthIfFrameTxPoolsIndOfPCConfig()
#define EthIf_GetSizeOfEthIfMeasurementData()                                                       EthIf_GetSizeOfEthIfMeasurementDataOfPCConfig()
#define EthIf_GetSizeOfEthIfPhysCtrlCfg()                                                           EthIf_GetSizeOfEthIfPhysCtrlCfgOfPCConfig()
#define EthIf_GetSizeOfEthIfSwtPortGroupState()                                                     EthIf_GetSizeOfEthIfSwtPortGroupStateOfPCConfig()
#define EthIf_GetSizeOfEthSwt()                                                                     EthIf_GetSizeOfEthSwtOfPCConfig()
#define EthIf_GetSizeOfEthSwtDrv()                                                                  EthIf_GetSizeOfEthSwtDrvOfPCConfig()
#define EthIf_GetSizeOfEthSwtDrvApi()                                                               EthIf_GetSizeOfEthSwtDrvApiOfPCConfig()
#define EthIf_GetSizeOfEthSwtInd()                                                                  EthIf_GetSizeOfEthSwtIndOfPCConfig()
#define EthIf_GetSizeOfEthSwtInitCnt()                                                              EthIf_GetSizeOfEthSwtInitCntOfPCConfig()
#define EthIf_GetSizeOfEthSwtPort()                                                                 EthIf_GetSizeOfEthSwtPortOfPCConfig()
#define EthIf_GetSizeOfEthSwtPortInEthSwtContext()                                                  EthIf_GetSizeOfEthSwtPortInEthSwtContextOfPCConfig()
#define EthIf_GetSizeOfEthSwtPortInd()                                                              EthIf_GetSizeOfEthSwtPortIndOfPCConfig()
#define EthIf_GetSizeOfEthSwtPortLinkState()                                                        EthIf_GetSizeOfEthSwtPortLinkStateOfPCConfig()
#define EthIf_GetSizeOfEthSwtPortModeCnt()                                                          EthIf_GetSizeOfEthSwtPortModeCntOfPCConfig()
#define EthIf_GetSizeOfEthTrcv()                                                                    EthIf_GetSizeOfEthTrcvOfPCConfig()
#define EthIf_GetSizeOfEthTrcvDrvApi()                                                              EthIf_GetSizeOfEthTrcvDrvApiOfPCConfig()
#define EthIf_GetSizeOfEthTrcvInitCnt()                                                             EthIf_GetSizeOfEthTrcvInitCntOfPCConfig()
#define EthIf_GetSizeOfEthTrcvLinkState()                                                           EthIf_GetSizeOfEthTrcvLinkStateOfPCConfig()
#define EthIf_GetSizeOfEthTrcvModeCnt()                                                             EthIf_GetSizeOfEthTrcvModeCntOfPCConfig()
#define EthIf_GetSizeOfEthTrcvState()                                                               EthIf_GetSizeOfEthTrcvStateOfPCConfig()
#define EthIf_GetSizeOfExplicitBufReleaseFilter()                                                   EthIf_GetSizeOfExplicitBufReleaseFilterOfPCConfig()
#define EthIf_GetSizeOfGatewaySrcMacBlackList()                                                     EthIf_GetSizeOfGatewaySrcMacBlackListOfPCConfig()
#define EthIf_GetSizeOfLinkStateChgIndications()                                                    EthIf_GetSizeOfLinkStateChgIndicationsOfPCConfig()
#define EthIf_GetSizeOfMirrorDest()                                                                 EthIf_GetSizeOfMirrorDestOfPCConfig()
#define EthIf_GetSizeOfMirrorTxInfo()                                                               EthIf_GetSizeOfMirrorTxInfoOfPCConfig()
#define EthIf_GetSizeOfPduUser()                                                                    EthIf_GetSizeOfPduUserOfPCConfig()
#define EthIf_GetSizeOfPhysLayerInitElems()                                                         EthIf_GetSizeOfPhysLayerInitElemsOfPCConfig()
#define EthIf_GetSizeOfPhysLayerModeElems()                                                         EthIf_GetSizeOfPhysLayerModeElemsOfPCConfig()
#define EthIf_GetSizeOfPortGroup()                                                                  EthIf_GetSizeOfPortGroupOfPCConfig()
#define EthIf_GetSizeOfPortGroupHostOrUpLinkPortRoleLinkCount()                                     EthIf_GetSizeOfPortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig()
#define EthIf_GetSizeOfPortGroupInd()                                                               EthIf_GetSizeOfPortGroupIndOfPCConfig()
#define EthIf_GetSizeOfPortGroupLaxLinkAggregationCount()                                           EthIf_GetSizeOfPortGroupLaxLinkAggregationCountOfPCConfig()
#define EthIf_GetSizeOfPortGroupLinkState()                                                         EthIf_GetSizeOfPortGroupLinkStateOfPCConfig()
#define EthIf_GetSizeOfPortGroupMode()                                                              EthIf_GetSizeOfPortGroupModeOfPCConfig()
#define EthIf_GetSizeOfPortGroupNoRoleLinkCount()                                                   EthIf_GetSizeOfPortGroupNoRoleLinkCountOfPCConfig()
#define EthIf_GetSizeOfPortSignalQualityResult()                                                    EthIf_GetSizeOfPortSignalQualityResultOfPCConfig()
#define EthIf_GetSizeOfRxIndications()                                                              EthIf_GetSizeOfRxIndicationsOfPCConfig()
#define EthIf_GetSizeOfRxIndicationsInd()                                                           EthIf_GetSizeOfRxIndicationsIndOfPCConfig()
#define EthIf_GetSizeOfSignalQualityResult()                                                        EthIf_GetSizeOfSignalQualityResultOfPCConfig()
#define EthIf_GetSizeOfSrcMacAddrBuffer()                                                           EthIf_GetSizeOfSrcMacAddrBufferOfPCConfig()
#define EthIf_GetSizeOfTxConfirmations()                                                            EthIf_GetSizeOfTxConfirmationsOfPCConfig()
#define EthIf_GetSizeOfTxConfirmationsInd()                                                         EthIf_GetSizeOfTxConfirmationsIndOfPCConfig()
#define EthIf_GetSizeOfTxContext()                                                                  EthIf_GetSizeOfTxContextOfPCConfig()
#define EthIf_GetSizeOfUser()                                                                       EthIf_GetSizeOfUserOfPCConfig()
#define EthIf_GetSizeOfWakeupMap()                                                                  EthIf_GetSizeOfWakeupMapOfPCConfig()
#define EthIf_IsRxIndicationsIndUsedOfUser(Index)                                                   (((boolean)(EthIf_GetRxIndicationsIndStartIdxOfUser(Index) != ETHIF_NO_RXINDICATIONSINDSTARTIDXOFUSER)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_RxIndicationsInd */
#define EthIf_IsTxConfirmationsIndUsedOfUser(Index)                                                 (((boolean)(EthIf_GetTxConfirmationsIndStartIdxOfUser(Index) != ETHIF_NO_TXCONFIRMATIONSINDSTARTIDXOFUSER)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to EthIf_TxConfirmationsInd */
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCSetDataMacros  EthIf Set Data Macros (PRE_COMPILE)
  \brief  These macros can be used to write data.
  \{
*/ 
#define EthIf_SetEthCtrlInitCnt(Index, Value)                                                       EthIf_GetEthCtrlInitCntOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthCtrlModeCnt(Index, Value)                                                       EthIf_GetEthCtrlModeCntOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthCtrlRxFrameCnt(Index, Value)                                                    EthIf_GetEthCtrlRxFrameCntOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthCtrlState(Index, Value)                                                         EthIf_GetEthCtrlStateOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthIfCtrlInitState(Index, Value)                                                   EthIf_GetEthIfCtrlInitStateOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthIfCtrlLinkCount(Index, Value)                                                   EthIf_GetEthIfCtrlLinkCountOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthIfCtrlLinkState(Index, Value)                                                   EthIf_GetEthIfCtrlLinkStateOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthIfCtrlMode(Index, Value)                                                        EthIf_GetEthIfCtrlModeOfPCConfig()[(Index)] = (Value)
#define EthIf_SetNumRxBytesOfEthIfCtrlRxStats(Index, Value)                                         EthIf_GetEthIfCtrlRxStatsOfPCConfig()[(Index)].NumRxBytesOfEthIfCtrlRxStats = (Value)
#define EthIf_SetNumRxPktsOfEthIfCtrlRxStats(Index, Value)                                          EthIf_GetEthIfCtrlRxStatsOfPCConfig()[(Index)].NumRxPktsOfEthIfCtrlRxStats = (Value)
#define EthIf_SetNumTxBytesOfEthIfCtrlTxStats(Index, Value)                                         EthIf_GetEthIfCtrlTxStatsOfPCConfig()[(Index)].NumTxBytesOfEthIfCtrlTxStats = (Value)
#define EthIf_SetNumTxPktsOfEthIfCtrlTxStats(Index, Value)                                          EthIf_GetEthIfCtrlTxStatsOfPCConfig()[(Index)].NumTxPktsOfEthIfCtrlTxStats = (Value)
#define EthIf_SetLinkedRxPduIdxOfEthIfFrameRxPduState(Index, Value)                                 EthIf_GetEthIfFrameRxPduStateOfPCConfig()[(Index)].LinkedRxPduIdxOfEthIfFrameRxPduState = (Value)
#define EthIf_SetStateOfEthIfFrameRxPduState(Index, Value)                                          EthIf_GetEthIfFrameRxPduStateOfPCConfig()[(Index)].StateOfEthIfFrameRxPduState = (Value)
#define EthIf_SetLinkedTxPduIdxOfEthIfFrameTxPduState(Index, Value)                                 EthIf_GetEthIfFrameTxPduStateOfPCConfig()[(Index)].LinkedTxPduIdxOfEthIfFrameTxPduState = (Value)
#define EthIf_SetStateOfEthIfFrameTxPduState(Index, Value)                                          EthIf_GetEthIfFrameTxPduStateOfPCConfig()[(Index)].StateOfEthIfFrameTxPduState = (Value)
#define EthIf_SetDropCtrlIdxOfEthIfMeasurementData(Index, Value)                                    EthIf_GetEthIfMeasurementDataOfPCConfig()[(Index)].DropCtrlIdxOfEthIfMeasurementData = (Value)
#define EthIf_SetUnknownEtherTypeOfEthIfMeasurementData(Index, Value)                               EthIf_GetEthIfMeasurementDataOfPCConfig()[(Index)].UnknownEtherTypeOfEthIfMeasurementData = (Value)
#define EthIf_SetVlanDoubleTaggedOfEthIfMeasurementData(Index, Value)                               EthIf_GetEthIfMeasurementDataOfPCConfig()[(Index)].VlanDoubleTaggedOfEthIfMeasurementData = (Value)
#define EthIf_SetEthIfSwtPortGroupState(Index, Value)                                               EthIf_GetEthIfSwtPortGroupStateOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthSwtInitCnt(Index, Value)                                                        EthIf_GetEthSwtInitCntOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthSwtPortLinkState(Index, Value)                                                  EthIf_GetEthSwtPortLinkStateOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthSwtPortModeCnt(Index, Value)                                                    EthIf_GetEthSwtPortModeCntOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthTrcvInitCnt(Index, Value)                                                       EthIf_GetEthTrcvInitCntOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthTrcvLinkState(Index, Value)                                                     EthIf_GetEthTrcvLinkStateOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthTrcvModeCnt(Index, Value)                                                       EthIf_GetEthTrcvModeCntOfPCConfig()[(Index)] = (Value)
#define EthIf_SetEthTrcvState(Index, Value)                                                         EthIf_GetEthTrcvStateOfPCConfig()[(Index)] = (Value)
#define EthIf_SetInitLocked(Value)                                                                  (*(EthIf_GetInitLockedOfPCConfig())) = (Value)
#define EthIf_SetMainFuncStateDecoupleFreqCnt(Value)                                                (*(EthIf_GetMainFuncStateDecoupleFreqCntOfPCConfig())) = (Value)
#define EthIf_SetDestEthTxBufferIdxOfMirrorTxInfo(Index, Value)                                     EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].DestEthTxBufferIdxOfMirrorTxInfo = (Value)
#define EthIf_SetDestPayloadPtrOfMirrorTxInfo(Index, Value)                                         EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].DestPayloadPtrOfMirrorTxInfo = (Value)
#define EthIf_SetEthIfCtrlIdxOfMirrorTxInfo(Index, Value)                                           EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].EthIfCtrlIdxOfMirrorTxInfo = (Value)
#define EthIf_SetInfoValidOfMirrorTxInfo(Index, Value)                                              EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].InfoValidOfMirrorTxInfo = (Value)
#define EthIf_SetSrcEthTxBufferIdxOfMirrorTxInfo(Index, Value)                                      EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].SrcEthTxBufferIdxOfMirrorTxInfo = (Value)
#define EthIf_SetSrcPayloadPtrOfMirrorTxInfo(Index, Value)                                          EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].SrcPayloadPtrOfMirrorTxInfo = (Value)
#define EthIf_SetUsedOfMirrorTxInfo(Index, Value)                                                   EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].UsedOfMirrorTxInfo = (Value)
#define EthIf_SetModeChangeLocked(Value)                                                            (*(EthIf_GetModeChangeLockedOfPCConfig())) = (Value)
#define EthIf_SetPortGroupHostOrUpLinkPortRoleLinkCount(Index, Value)                               EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig()[(Index)] = (Value)
#define EthIf_SetPortGroupLaxLinkAggregationCount(Index, Value)                                     EthIf_GetPortGroupLaxLinkAggregationCountOfPCConfig()[(Index)] = (Value)
#define EthIf_SetPortGroupLinkState(Index, Value)                                                   EthIf_GetPortGroupLinkStateOfPCConfig()[(Index)] = (Value)
#define EthIf_SetPortGroupMode(Index, Value)                                                        EthIf_GetPortGroupModeOfPCConfig()[(Index)] = (Value)
#define EthIf_SetPortGroupNoRoleLinkCount(Index, Value)                                             EthIf_GetPortGroupNoRoleLinkCountOfPCConfig()[(Index)] = (Value)
#define EthIf_SetPortSignalQualityResult(Index, Value)                                              EthIf_GetPortSignalQualityResultOfPCConfig()[(Index)] = (Value)
#define EthIf_SetPortStartupActiveTimeCounter(Value)                                                (*(EthIf_GetPortStartupActiveTimeCounterOfPCConfig())) = (Value)
#define EthIf_SetPortStartupActiveTimerActive(Value)                                                (*(EthIf_GetPortStartupActiveTimerActiveOfPCConfig())) = (Value)
#define EthIf_SetSignalQualityDecoupleFreqCnt(Value)                                                (*(EthIf_GetSignalQualityDecoupleFreqCntOfPCConfig())) = (Value)
#define EthIf_SetSignalQualityResult(Index, Value)                                                  EthIf_GetSignalQualityResultOfPCConfig()[(Index)] = (Value)
#define EthIf_SetSrcMacOfSrcMacAddrBuffer(Index, Value)                                             EthIf_GetSrcMacAddrBufferOfPCConfig()[(Index)].SrcMacOfSrcMacAddrBuffer = (Value)
#define EthIf_SetValidOfSrcMacAddrBuffer(Index, Value)                                              EthIf_GetSrcMacAddrBufferOfPCConfig()[(Index)].ValidOfSrcMacAddrBuffer = (Value)
#define EthIf_SetEthIfCtrlIdxOfTxContext(Index, Value)                                              EthIf_GetTxContextOfPCConfig()[(Index)].EthIfCtrlIdxOfTxContext = (Value)
#define EthIf_SetFrameHdrOfTxContext(Index, Value)                                                  EthIf_GetTxContextOfPCConfig()[(Index)].FrameHdrOfTxContext = (Value)
#define EthIf_SetPayloadLenOfTxContext(Index, Value)                                                EthIf_GetTxContextOfPCConfig()[(Index)].PayloadLenOfTxContext = (Value)
#define EthIf_SetPayloadPtrOfTxContext(Index, Value)                                                EthIf_GetTxContextOfPCConfig()[(Index)].PayloadPtrOfTxContext = (Value)
#define EthIf_SetTxPendingOfTxContext(Index, Value)                                                 EthIf_GetTxContextOfPCConfig()[(Index)].TxPendingOfTxContext = (Value)
#define EthIf_SetUserIdxOfTxContext(Index, Value)                                                   EthIf_GetTxContextOfPCConfig()[(Index)].UserIdxOfTxContext = (Value)
#define EthIf_SetValidOfTxContext(Index, Value)                                                     EthIf_GetTxContextOfPCConfig()[(Index)].ValidOfTxContext = (Value)
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCGetAddressOfDataMacros  EthIf Get Address Of Data Macros (PRE_COMPILE)
  \brief  These macros can be used to get the data by the address operator.
  \{
*/ 
#define EthIf_GetAddrEthCtrlInitCnt(Index)                                                          (&EthIf_GetEthCtrlInitCnt(Index))
#define EthIf_GetAddrEthCtrlModeCnt(Index)                                                          (&EthIf_GetEthCtrlModeCnt(Index))
#define EthIf_GetAddrEthCtrlRxFrameCnt(Index)                                                       (&EthIf_GetEthCtrlRxFrameCnt(Index))
#define EthIf_GetAddrEthCtrlState(Index)                                                            (&EthIf_GetEthCtrlState(Index))
#define EthIf_GetAddrEthIfCtrlInitState(Index)                                                      (&EthIf_GetEthIfCtrlInitState(Index))
#define EthIf_GetAddrEthIfCtrlLinkCount(Index)                                                      (&EthIf_GetEthIfCtrlLinkCount(Index))
#define EthIf_GetAddrEthIfCtrlLinkState(Index)                                                      (&EthIf_GetEthIfCtrlLinkState(Index))
#define EthIf_GetAddrEthIfCtrlMode(Index)                                                           (&EthIf_GetEthIfCtrlMode(Index))
#define EthIf_GetAddrNumRxBytesOfEthIfCtrlRxStats(Index)                                            (&EthIf_GetNumRxBytesOfEthIfCtrlRxStats(Index))
#define EthIf_GetAddrNumRxPktsOfEthIfCtrlRxStats(Index)                                             (&EthIf_GetNumRxPktsOfEthIfCtrlRxStats(Index))
#define EthIf_GetAddrNumTxBytesOfEthIfCtrlTxStats(Index)                                            (&EthIf_GetNumTxBytesOfEthIfCtrlTxStats(Index))
#define EthIf_GetAddrNumTxPktsOfEthIfCtrlTxStats(Index)                                             (&EthIf_GetNumTxPktsOfEthIfCtrlTxStats(Index))
#define EthIf_GetAddrStateOfEthIfFrameRxPduState(Index)                                             (&EthIf_GetStateOfEthIfFrameRxPduState(Index))
#define EthIf_GetAddrStateOfEthIfFrameTxPduState(Index)                                             (&EthIf_GetStateOfEthIfFrameTxPduState(Index))
#define EthIf_GetAddrDropCtrlIdxOfEthIfMeasurementData(Index)                                       (&EthIf_GetDropCtrlIdxOfEthIfMeasurementData(Index))
#define EthIf_GetAddrUnknownEtherTypeOfEthIfMeasurementData(Index)                                  (&EthIf_GetUnknownEtherTypeOfEthIfMeasurementData(Index))
#define EthIf_GetAddrVlanDoubleTaggedOfEthIfMeasurementData(Index)                                  (&EthIf_GetVlanDoubleTaggedOfEthIfMeasurementData(Index))
#define EthIf_GetAddrEthIfSwtPortGroupState(Index)                                                  (&EthIf_GetEthIfSwtPortGroupState(Index))
#define EthIf_GetAddrEthSwtInitCnt(Index)                                                           (&EthIf_GetEthSwtInitCnt(Index))
#define EthIf_GetAddrEthSwtPortLinkState(Index)                                                     (&EthIf_GetEthSwtPortLinkState(Index))
#define EthIf_GetAddrEthSwtPortModeCnt(Index)                                                       (&EthIf_GetEthSwtPortModeCnt(Index))
#define EthIf_GetAddrEthTrcvInitCnt(Index)                                                          (&EthIf_GetEthTrcvInitCnt(Index))
#define EthIf_GetAddrEthTrcvLinkState(Index)                                                        (&EthIf_GetEthTrcvLinkState(Index))
#define EthIf_GetAddrEthTrcvModeCnt(Index)                                                          (&EthIf_GetEthTrcvModeCnt(Index))
#define EthIf_GetAddrEthTrcvState(Index)                                                            (&EthIf_GetEthTrcvState(Index))
#define EthIf_GetAddrInitLocked()                                                                   (&((*(EthIf_GetInitLockedOfPCConfig()))))
#define EthIf_GetAddrMainFuncStateDecoupleFreqCnt()                                                 (&EthIf_GetMainFuncStateDecoupleFreqCnt())
#define EthIf_GetAddrDestEthTxBufferIdxOfMirrorTxInfo(Index)                                        (&EthIf_GetDestEthTxBufferIdxOfMirrorTxInfo(Index))
#define EthIf_GetAddrDestPayloadPtrOfMirrorTxInfo(Index)                                            (&EthIf_GetDestPayloadPtrOfMirrorTxInfo(Index))
#define EthIf_GetAddrEthIfCtrlIdxOfMirrorTxInfo(Index)                                              (&EthIf_GetEthIfCtrlIdxOfMirrorTxInfo(Index))
#define EthIf_GetAddrInfoValidOfMirrorTxInfo(Index)                                                 (&(EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].InfoValidOfMirrorTxInfo))
#define EthIf_GetAddrSrcEthTxBufferIdxOfMirrorTxInfo(Index)                                         (&EthIf_GetSrcEthTxBufferIdxOfMirrorTxInfo(Index))
#define EthIf_GetAddrSrcPayloadPtrOfMirrorTxInfo(Index)                                             (&EthIf_GetSrcPayloadPtrOfMirrorTxInfo(Index))
#define EthIf_GetAddrUsedOfMirrorTxInfo(Index)                                                      (&(EthIf_GetMirrorTxInfoOfPCConfig()[(Index)].UsedOfMirrorTxInfo))
#define EthIf_GetAddrModeChangeLocked()                                                             (&((*(EthIf_GetModeChangeLockedOfPCConfig()))))
#define EthIf_GetAddrPortGroupHostOrUpLinkPortRoleLinkCount(Index)                                  (&EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCount(Index))
#define EthIf_GetAddrPortGroupLaxLinkAggregationCount(Index)                                        (&EthIf_GetPortGroupLaxLinkAggregationCount(Index))
#define EthIf_GetAddrPortGroupLinkState(Index)                                                      (&EthIf_GetPortGroupLinkState(Index))
#define EthIf_GetAddrPortGroupMode(Index)                                                           (&EthIf_GetPortGroupMode(Index))
#define EthIf_GetAddrPortGroupNoRoleLinkCount(Index)                                                (&EthIf_GetPortGroupNoRoleLinkCount(Index))
#define EthIf_GetAddrPortSignalQualityResult(Index)                                                 (&EthIf_GetPortSignalQualityResult(Index))
#define EthIf_GetAddrPortStartupActiveTimeCounter()                                                 (&EthIf_GetPortStartupActiveTimeCounter())
#define EthIf_GetAddrPortStartupActiveTimerActive()                                                 (&((*(EthIf_GetPortStartupActiveTimerActiveOfPCConfig()))))
#define EthIf_GetAddrSignalQualityDecoupleFreqCnt()                                                 (&EthIf_GetSignalQualityDecoupleFreqCnt())
#define EthIf_GetAddrSignalQualityResult(Index)                                                     (&EthIf_GetSignalQualityResult(Index))
#define EthIf_GetAddrSrcMacOfSrcMacAddrBuffer(Index)                                                (&EthIf_GetSrcMacOfSrcMacAddrBuffer(Index))
#define EthIf_GetAddrValidOfSrcMacAddrBuffer(Index)                                                 (&(EthIf_GetSrcMacAddrBufferOfPCConfig()[(Index)].ValidOfSrcMacAddrBuffer))
#define EthIf_GetAddrEthIfCtrlIdxOfTxContext(Index)                                                 (&EthIf_GetEthIfCtrlIdxOfTxContext(Index))
#define EthIf_GetAddrFrameHdrOfTxContext(Index)                                                     (&EthIf_GetFrameHdrOfTxContext(Index))
#define EthIf_GetAddrPayloadLenOfTxContext(Index)                                                   (&EthIf_GetPayloadLenOfTxContext(Index))
#define EthIf_GetAddrPayloadPtrOfTxContext(Index)                                                   (&EthIf_GetPayloadPtrOfTxContext(Index))
#define EthIf_GetAddrTxPendingOfTxContext(Index)                                                    (&(EthIf_GetTxContextOfPCConfig()[(Index)].TxPendingOfTxContext))
#define EthIf_GetAddrUserIdxOfTxContext(Index)                                                      (&EthIf_GetUserIdxOfTxContext(Index))
#define EthIf_GetAddrValidOfTxContext(Index)                                                        (&(EthIf_GetTxContextOfPCConfig()[(Index)].ValidOfTxContext))
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCHasMacros  EthIf Has Macros (PRE_COMPILE)
  \brief  These macros can be used to detect at runtime a deactivated piece of information. TRUE in the CONFIGURATION_VARIANT PRE-COMPILE, TRUE or FALSE in the CONFIGURATION_VARIANT POST-BUILD.
  \{
*/ 
#define EthIf_HasEthCtrl()                                                                          (EthIf_GetEthCtrlOfPCConfig() != NULL_PTR)
#define EthIf_HasEthDrvApiIdxOfEthCtrl()                                                            (TRUE != FALSE)
#define EthIf_HasSnvOfEthCtrl()                                                                     (TRUE != FALSE)
#define EthIf_HasTxContextEndIdxOfEthCtrl()                                                         (TRUE != FALSE)
#define EthIf_HasTxContextStartIdxOfEthCtrl()                                                       (TRUE != FALSE)
#define EthIf_HasEthCtrlInitCnt()                                                                   (EthIf_GetEthCtrlInitCntOfPCConfig() != NULL_PTR)
#define EthIf_HasEthCtrlModeCnt()                                                                   (EthIf_GetEthCtrlModeCntOfPCConfig() != NULL_PTR)
#define EthIf_HasEthCtrlRxFrameCnt()                                                                (EthIf_GetEthCtrlRxFrameCntOfPCConfig() != NULL_PTR)
#define EthIf_HasEthCtrlState()                                                                     (EthIf_GetEthCtrlStateOfPCConfig() != NULL_PTR)
#define EthIf_HasEthDrvApi()                                                                        (EthIf_GetEthDrvApiOfPCConfig() != NULL_PTR)
#define EthIf_HasCtrlInitOfEthDrvApi()                                                              (TRUE != FALSE)
#define EthIf_HasEnableEgressTimeStampOfEthDrvApi()                                                 (TRUE != FALSE)
#define EthIf_HasGetBandwidthLimitOfEthDrvApi()                                                     (TRUE != FALSE)
#define EthIf_HasGetCtrlModeOfEthDrvApi()                                                           (TRUE != FALSE)
#define EthIf_HasGetCurrentTimeOfEthDrvApi()                                                        (TRUE != FALSE)
#define EthIf_HasGetEgressTimeStampOfEthDrvApi()                                                    (TRUE != FALSE)
#define EthIf_HasGetIngressTimeStampOfEthDrvApi()                                                   (TRUE != FALSE)
#define EthIf_HasGetPhysAddrOfEthDrvApi()                                                           (TRUE != FALSE)
#define EthIf_HasGetRxHeaderPtrOfEthDrvApi()                                                        (TRUE != FALSE)
#define EthIf_HasGetRxStatsOfEthDrvApi()                                                            (TRUE != FALSE)
#define EthIf_HasGetSpiStatusOfEthDrvApi()                                                          (TRUE != FALSE)
#define EthIf_HasGetTxHeaderPtrOfEthDrvApi()                                                        (TRUE != FALSE)
#define EthIf_HasGetTxStatsOfEthDrvApi()                                                            (TRUE != FALSE)
#define EthIf_HasProvideExtTxBufferOfEthDrvApi()                                                    (TRUE != FALSE)
#define EthIf_HasProvideTxBufferOfEthDrvApi()                                                       (TRUE != FALSE)
#define EthIf_HasReceiveOfEthDrvApi()                                                               (TRUE != FALSE)
#define EthIf_HasReleaseRxBufferOfEthDrvApi()                                                       (TRUE != FALSE)
#define EthIf_HasSetBandwidthLimitOfEthDrvApi()                                                     (TRUE != FALSE)
#define EthIf_HasSetCtrlModeOfEthDrvApi()                                                           (TRUE != FALSE)
#define EthIf_HasSetPhysAddrOfEthDrvApi()                                                           (TRUE != FALSE)
#define EthIf_HasTransmitOfEthDrvApi()                                                              (TRUE != FALSE)
#define EthIf_HasTxConfOfEthDrvApi()                                                                (TRUE != FALSE)
#define EthIf_HasUpdatePhysAddrFilterOfEthDrvApi()                                                  (TRUE != FALSE)
#define EthIf_HasVTransmitOfEthDrvApi()                                                             (TRUE != FALSE)
#define EthIf_HasEthIfClkUnit()                                                                     (EthIf_GetEthIfClkUnitOfPCConfig() != NULL_PTR)
#define EthIf_HasEthClkUnitIdxOfEthIfClkUnit()                                                      (TRUE != FALSE)
#define EthIf_HasEthIfClkUnitIdxOfEthIfClkUnit()                                                    (TRUE != FALSE)
#define EthIf_HasEthIfCtrl()                                                                        (EthIf_GetEthIfCtrlOfPCConfig() != NULL_PTR)
#define EthIf_HasEthCtrlIdxOfEthIfCtrl()                                                            (TRUE != FALSE)
#define EthIf_HasEthIfPhysCtrlCfgIdxOfEthIfCtrl()                                                   (TRUE != FALSE)
#define EthIf_HasEthSwtDrvApiIdxOfEthIfCtrl()                                                       (TRUE != FALSE)
#define EthIf_HasEthSwtDrvApiUsedOfEthIfCtrl()                                                      (TRUE != FALSE)
#define EthIf_HasGatewayDestEthIfCtrlIdxIdxOfEthIfCtrl()                                            (TRUE != FALSE)
#define EthIf_HasGatewayDestEthIfCtrlIdxOfEthIfCtrl()                                               (TRUE != FALSE)
#define EthIf_HasGatewayDestEthIfCtrlIdxUsedOfEthIfCtrl()                                           (TRUE != FALSE)
#define EthIf_HasLinkAggrThresholdOfEthIfCtrl()                                                     (TRUE != FALSE)
#define EthIf_HasMacSecTypeOfEthIfCtrl()                                                            (TRUE != FALSE)
#define EthIf_HasMirrorRxDestIdxIdxOfEthIfCtrl()                                                    (TRUE != FALSE)
#define EthIf_HasMirrorRxDestIdxOfEthIfCtrl()                                                       (TRUE != FALSE)
#define EthIf_HasMirrorRxDestIdxUsedOfEthIfCtrl()                                                   (TRUE != FALSE)
#define EthIf_HasMirrorTxDestIdxIdxOfEthIfCtrl()                                                    (TRUE != FALSE)
#define EthIf_HasMirrorTxDestIdxOfEthIfCtrl()                                                       (TRUE != FALSE)
#define EthIf_HasMirrorTxDestIdxUsedOfEthIfCtrl()                                                   (TRUE != FALSE)
#define EthIf_HasMtuOfEthIfCtrl()                                                                   (TRUE != FALSE)
#define EthIf_HasPhysLayerInitElemsIdxOfEthIfCtrl()                                                 (TRUE != FALSE)
#define EthIf_HasPhysLayerModeElemsIdxOfEthIfCtrl()                                                 (TRUE != FALSE)
#define EthIf_HasSnvOfEthIfCtrl()                                                                   (TRUE != FALSE)
#define EthIf_HasTypeOfEthIfCtrl()                                                                  (TRUE != FALSE)
#define EthIf_HasVlanIdOfEthIfCtrl()                                                                (TRUE != FALSE)
#define EthIf_HasEthIfCtrlInitState()                                                               (EthIf_GetEthIfCtrlInitStateOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlLinkCount()                                                               (EthIf_GetEthIfCtrlLinkCountOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlLinkState()                                                               (EthIf_GetEthIfCtrlLinkStateOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlMode()                                                                    (EthIf_GetEthIfCtrlModeOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlOfEthTrcvInd()                                                            (EthIf_GetEthIfCtrlOfEthTrcvIndOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlOfPortGroupInd()                                                          (EthIf_GetEthIfCtrlOfPortGroupIndOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlRxStats()                                                                 (EthIf_GetEthIfCtrlRxStatsOfPCConfig() != NULL_PTR)
#define EthIf_HasNumRxBytesOfEthIfCtrlRxStats()                                                     (TRUE != FALSE)
#define EthIf_HasNumRxPktsOfEthIfCtrlRxStats()                                                      (TRUE != FALSE)
#define EthIf_HasEthIfCtrlTxStats()                                                                 (EthIf_GetEthIfCtrlTxStatsOfPCConfig() != NULL_PTR)
#define EthIf_HasNumTxBytesOfEthIfCtrlTxStats()                                                     (TRUE != FALSE)
#define EthIf_HasNumTxPktsOfEthIfCtrlTxStats()                                                      (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPdu()                                                                  (EthIf_GetEthIfFrameRxPduOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfFrameRxPduIdOfEthIfFrameRxPdu()                                               (TRUE != FALSE)
#define EthIf_HasKeepLocalBufferOfEthIfFrameRxPdu()                                                 (TRUE != FALSE)
#define EthIf_HasUlPduIdOfEthIfFrameRxPdu()                                                         (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPduState()                                                             (EthIf_GetEthIfFrameRxPduStateOfPCConfig() != NULL_PTR)
#define EthIf_HasLinkedRxPduIdxOfEthIfFrameRxPduState()                                             (TRUE != FALSE)
#define EthIf_HasStateOfEthIfFrameRxPduState()                                                      (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPool()                                                                 (EthIf_GetEthIfFrameRxPoolOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlIdxOfEthIfFrameRxPool()                                                   (TRUE != FALSE)
#define EthIf_HasEthIfCtrlUsedOfEthIfFrameRxPool()                                                  (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPduEndIdxOfEthIfFrameRxPool()                                          (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPduStartIdxOfEthIfFrameRxPool()                                        (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPduUsedOfEthIfFrameRxPool()                                            (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPoolInd()                                                              (EthIf_GetEthIfFrameRxPoolIndOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfFrameTxPdu()                                                                  (EthIf_GetEthIfFrameTxPduOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfFrameTxPduIdOfEthIfFrameTxPdu()                                               (TRUE != FALSE)
#define EthIf_HasKeepLocalBufferOfEthIfFrameTxPdu()                                                 (TRUE != FALSE)
#define EthIf_HasUlPduIdOfEthIfFrameTxPdu()                                                         (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPduState()                                                             (EthIf_GetEthIfFrameTxPduStateOfPCConfig() != NULL_PTR)
#define EthIf_HasLinkedTxPduIdxOfEthIfFrameTxPduState()                                             (TRUE != FALSE)
#define EthIf_HasStateOfEthIfFrameTxPduState()                                                      (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPools()                                                                (EthIf_GetEthIfFrameTxPoolsOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlIdxOfEthIfFrameTxPools()                                                  (TRUE != FALSE)
#define EthIf_HasEthIfCtrlUsedOfEthIfFrameTxPools()                                                 (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPduEndIdxOfEthIfFrameTxPools()                                         (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPduStartIdxOfEthIfFrameTxPools()                                       (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPduUsedOfEthIfFrameTxPools()                                           (TRUE != FALSE)
#define EthIf_HasFrameTxPriorityOfEthIfFrameTxPools()                                               (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPoolsInd()                                                             (EthIf_GetEthIfFrameTxPoolsIndOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfMeasurementData()                                                             (EthIf_GetEthIfMeasurementDataOfPCConfig() != NULL_PTR)
#define EthIf_HasDropCtrlIdxOfEthIfMeasurementData()                                                (TRUE != FALSE)
#define EthIf_HasUnknownEtherTypeOfEthIfMeasurementData()                                           (TRUE != FALSE)
#define EthIf_HasVlanDoubleTaggedOfEthIfMeasurementData()                                           (TRUE != FALSE)
#define EthIf_HasEthIfPhysCtrlCfg()                                                                 (EthIf_GetEthIfPhysCtrlCfgOfPCConfig() != NULL_PTR)
#define EthIf_HasEthCtrlIdxOfEthIfPhysCtrlCfg()                                                     (TRUE != FALSE)
#define EthIf_HasEthDrvApiIdxOfEthIfPhysCtrlCfg()                                                   (TRUE != FALSE)
#define EthIf_HasEthIfClkUnitEndIdxOfEthIfPhysCtrlCfg()                                             (TRUE != FALSE)
#define EthIf_HasEthIfClkUnitStartIdxOfEthIfPhysCtrlCfg()                                           (TRUE != FALSE)
#define EthIf_HasEthIfClkUnitUsedOfEthIfPhysCtrlCfg()                                               (TRUE != FALSE)
#define EthIf_HasEthIfPhysControllerIdxOfEthIfPhysCtrlCfg()                                         (TRUE != FALSE)
#define EthIf_HasEthPhcSupportAvailableOfEthIfPhysCtrlCfg()                                         (TRUE != FALSE)
#define EthIf_HasEthIfSwtPortGroupState()                                                           (EthIf_GetEthIfSwtPortGroupStateOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwt()                                                                           (EthIf_GetEthSwtOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwtDrvApiIdxOfEthSwt()                                                          (TRUE != FALSE)
#define EthIf_HasEthSwtPortInEthSwtContextEndIdxOfEthSwt()                                          (TRUE != FALSE)
#define EthIf_HasEthSwtPortInEthSwtContextStartIdxOfEthSwt()                                        (TRUE != FALSE)
#define EthIf_HasEthSwtPortInEthSwtContextUsedOfEthSwt()                                            (TRUE != FALSE)
#define EthIf_HasSnvOfEthSwt()                                                                      (TRUE != FALSE)
#define EthIf_HasEthSwtDrv()                                                                        (EthIf_GetEthSwtDrvOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwtEndIdxOfEthSwtDrv()                                                          (TRUE != FALSE)
#define EthIf_HasEthSwtStartIdxOfEthSwtDrv()                                                        (TRUE != FALSE)
#define EthIf_HasEthSwtDrvApi()                                                                     (EthIf_GetEthSwtDrvApiOfPCConfig() != NULL_PTR)
#define EthIf_HasEnableVlanOfEthSwtDrvApi()                                                         (TRUE != FALSE)
#define EthIf_HasGetArlTableOfEthSwtDrvApi()                                                        (TRUE != FALSE)
#define EthIf_HasGetBaudRateOfEthSwtDrvApi()                                                        (TRUE != FALSE)
#define EthIf_HasGetBufferLevelOfEthSwtDrvApi()                                                     (TRUE != FALSE)
#define EthIf_HasGetDropCountOfEthSwtDrvApi()                                                       (TRUE != FALSE)
#define EthIf_HasGetDuplexModeOfEthSwtDrvApi()                                                      (TRUE != FALSE)
#define EthIf_HasGetLinkStateOfEthSwtDrvApi()                                                       (TRUE != FALSE)
#define EthIf_HasGetMacLearningModeOfEthSwtDrvApi()                                                 (TRUE != FALSE)
#define EthIf_HasGetPortCableDiagnosticsResultOfEthSwtDrvApi()                                      (TRUE != FALSE)
#define EthIf_HasGetPortMacAddrOfEthSwtDrvApi()                                                     (TRUE != FALSE)
#define EthIf_HasGetPortSignalQualityOfEthSwtDrvApi()                                               (TRUE != FALSE)
#define EthIf_HasGetRxMgmtObjectOfEthSwtDrvApi()                                                    (TRUE != FALSE)
#define EthIf_HasGetSwtPortModeOfEthSwtDrvApi()                                                     (TRUE != FALSE)
#define EthIf_HasGetTxMgmtObjectOfEthSwtDrvApi()                                                    (TRUE != FALSE)
#define EthIf_HasPortEnableTimeStampOfEthSwtDrvApi()                                                (TRUE != FALSE)
#define EthIf_HasResetConfigOfEthSwtDrvApi()                                                        (TRUE != FALSE)
#define EthIf_HasRunPortCableDiagnosticOfEthSwtDrvApi()                                             (TRUE != FALSE)
#define EthIf_HasSetCorrectionTimeOfEthSwtDrvApi()                                                  (TRUE != FALSE)
#define EthIf_HasSetMacLearningModeOfEthSwtDrvApi()                                                 (TRUE != FALSE)
#define EthIf_HasSetSwtMgmtInfoOfEthSwtDrvApi()                                                     (TRUE != FALSE)
#define EthIf_HasSetSwtPortModeOfEthSwtDrvApi()                                                     (TRUE != FALSE)
#define EthIf_HasStartQbvScheduleOfEthSwtDrvApi()                                                   (TRUE != FALSE)
#define EthIf_HasStartSwtPortAutoNegOfEthSwtDrvApi()                                                (TRUE != FALSE)
#define EthIf_HasStopQbvScheduleOfEthSwtDrvApi()                                                    (TRUE != FALSE)
#define EthIf_HasStoreConfigOfEthSwtDrvApi()                                                        (TRUE != FALSE)
#define EthIf_HasSwtInitOfEthSwtDrvApi()                                                            (TRUE != FALSE)
#define EthIf_HasUpdateMCastPortAssignmentOfEthSwtDrvApi()                                          (TRUE != FALSE)
#define EthIf_HasEthSwtInd()                                                                        (EthIf_GetEthSwtIndOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwtInitCnt()                                                                    (EthIf_GetEthSwtInitCntOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwtPort()                                                                       (EthIf_GetEthSwtPortOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwtIdxOfEthSwtPort()                                                            (TRUE != FALSE)
#define EthIf_HasEthSwtPortHostOrUpLinkPortIdxOfEthSwtPort()                                        (TRUE != FALSE)
#define EthIf_HasMacSecSecuredOfEthSwtPort()                                                        (TRUE != FALSE)
#define EthIf_HasMkaPaeIdxOfEthSwtPort()                                                            (TRUE != FALSE)
#define EthIf_HasPortGroupIndEndIdxOfEthSwtPort()                                                   (TRUE != FALSE)
#define EthIf_HasPortGroupIndStartIdxOfEthSwtPort()                                                 (TRUE != FALSE)
#define EthIf_HasPortRoleOfEthSwtPort()                                                             (TRUE != FALSE)
#define EthIf_HasSnvOfEthSwtPort()                                                                  (TRUE != FALSE)
#define EthIf_HasEthSwtPortInEthSwtContext()                                                        (EthIf_GetEthSwtPortInEthSwtContextOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwtPortIdxOfEthSwtPortInEthSwtContext()                                         (TRUE != FALSE)
#define EthIf_HasEthSwtPortUsedOfEthSwtPortInEthSwtContext()                                        (TRUE != FALSE)
#define EthIf_HasEthSwtPortInd()                                                                    (EthIf_GetEthSwtPortIndOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwtPortLinkState()                                                              (EthIf_GetEthSwtPortLinkStateOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwtPortModeCnt()                                                                (EthIf_GetEthSwtPortModeCntOfPCConfig() != NULL_PTR)
#define EthIf_HasEthTrcv()                                                                          (EthIf_GetEthTrcvOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlOfEthTrcvIndEndIdxOfEthTrcv()                                             (TRUE != FALSE)
#define EthIf_HasEthIfCtrlOfEthTrcvIndStartIdxOfEthTrcv()                                           (TRUE != FALSE)
#define EthIf_HasEthIfCtrlOfEthTrcvIndUsedOfEthTrcv()                                               (TRUE != FALSE)
#define EthIf_HasEthTrcvDrvApiIdxOfEthTrcv()                                                        (TRUE != FALSE)
#define EthIf_HasMacSecSecuredOfEthTrcv()                                                           (TRUE != FALSE)
#define EthIf_HasMkaPaeIdxOfEthTrcv()                                                               (TRUE != FALSE)
#define EthIf_HasSnvOfEthTrcv()                                                                     (TRUE != FALSE)
#define EthIf_HasEthTrcvDrvApi()                                                                    (EthIf_GetEthTrcvDrvApiOfPCConfig() != NULL_PTR)
#define EthIf_HasCheckWakeupOfEthTrcvDrvApi()                                                       (TRUE != FALSE)
#define EthIf_HasGetBaudRateOfEthTrcvDrvApi()                                                       (TRUE != FALSE)
#define EthIf_HasGetCableDiagnosticsResultOfEthTrcvDrvApi()                                         (TRUE != FALSE)
#define EthIf_HasGetDuplexModeOfEthTrcvDrvApi()                                                     (TRUE != FALSE)
#define EthIf_HasGetLinkStateOfEthTrcvDrvApi()                                                      (TRUE != FALSE)
#define EthIf_HasGetPhySignalQualityOfEthTrcvDrvApi()                                               (TRUE != FALSE)
#define EthIf_HasGetTrcvModeOfEthTrcvDrvApi()                                                       (TRUE != FALSE)
#define EthIf_HasGetTrcvWakeupModeOfEthTrcvDrvApi()                                                 (TRUE != FALSE)
#define EthIf_HasRunCableDiagnosticOfEthTrcvDrvApi()                                                (TRUE != FALSE)
#define EthIf_HasSetPhyLoopbackModeOfEthTrcvDrvApi()                                                (TRUE != FALSE)
#define EthIf_HasSetPhyTestModeOfEthTrcvDrvApi()                                                    (TRUE != FALSE)
#define EthIf_HasSetPhyTxModeOfEthTrcvDrvApi()                                                      (TRUE != FALSE)
#define EthIf_HasSetTrcvModeOfEthTrcvDrvApi()                                                       (TRUE != FALSE)
#define EthIf_HasSetTrcvWakeupModeOfEthTrcvDrvApi()                                                 (TRUE != FALSE)
#define EthIf_HasStartAutoNegOfEthTrcvDrvApi()                                                      (TRUE != FALSE)
#define EthIf_HasTrcvInitOfEthTrcvDrvApi()                                                          (TRUE != FALSE)
#define EthIf_HasEthTrcvInitCnt()                                                                   (EthIf_GetEthTrcvInitCntOfPCConfig() != NULL_PTR)
#define EthIf_HasEthTrcvLinkState()                                                                 (EthIf_GetEthTrcvLinkStateOfPCConfig() != NULL_PTR)
#define EthIf_HasEthTrcvModeCnt()                                                                   (EthIf_GetEthTrcvModeCntOfPCConfig() != NULL_PTR)
#define EthIf_HasEthTrcvState()                                                                     (EthIf_GetEthTrcvStateOfPCConfig() != NULL_PTR)
#define EthIf_HasExplicitBufReleaseFilter()                                                         (EthIf_GetExplicitBufReleaseFilterOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlIdxOfExplicitBufReleaseFilter()                                           (TRUE != FALSE)
#define EthIf_HasUserIdxOfExplicitBufReleaseFilter()                                                (TRUE != FALSE)
#define EthIf_HasUserUsedOfExplicitBufReleaseFilter()                                               (TRUE != FALSE)
#define EthIf_HasGatewaySrcMacBlackList()                                                           (EthIf_GetGatewaySrcMacBlackListOfPCConfig() != NULL_PTR)
#define EthIf_HasMacAddrOfGatewaySrcMacBlackList()                                                  (TRUE != FALSE)
#define EthIf_HasInitLocked()                                                                       (EthIf_GetInitLockedOfPCConfig() != NULL_PTR)
#define EthIf_HasLinkStateChgIndications()                                                          (EthIf_GetLinkStateChgIndicationsOfPCConfig() != NULL_PTR)
#define EthIf_HasLinkStateChgMainReload()                                                           (TRUE != FALSE)
#define EthIf_HasMainFuncStateDecoupleFreqCnt()                                                     (EthIf_GetMainFuncStateDecoupleFreqCntOfPCConfig() != NULL_PTR)
#define EthIf_HasMaxFrameRxPerEthCtrl()                                                             (TRUE != FALSE)
#define EthIf_HasMaxTxBufPerEthCtrl()                                                               (TRUE != FALSE)
#define EthIf_HasMirrorDest()                                                                       (EthIf_GetMirrorDestOfPCConfig() != NULL_PTR)
#define EthIf_HasEthCtrlIdxOfMirrorDest()                                                           (TRUE != FALSE)
#define EthIf_HasKeepSrcMacEnabledOfMirrorDest()                                                    (TRUE != FALSE)
#define EthIf_HasMirrorTxInfo()                                                                     (EthIf_GetMirrorTxInfoOfPCConfig() != NULL_PTR)
#define EthIf_HasDestEthTxBufferIdxOfMirrorTxInfo()                                                 (TRUE != FALSE)
#define EthIf_HasDestPayloadPtrOfMirrorTxInfo()                                                     (TRUE != FALSE)
#define EthIf_HasEthIfCtrlIdxOfMirrorTxInfo()                                                       (TRUE != FALSE)
#define EthIf_HasInfoValidOfMirrorTxInfo()                                                          (TRUE != FALSE)
#define EthIf_HasSrcEthTxBufferIdxOfMirrorTxInfo()                                                  (TRUE != FALSE)
#define EthIf_HasSrcPayloadPtrOfMirrorTxInfo()                                                      (TRUE != FALSE)
#define EthIf_HasUsedOfMirrorTxInfo()                                                               (TRUE != FALSE)
#define EthIf_HasModeChangeLocked()                                                                 (EthIf_GetModeChangeLockedOfPCConfig() != NULL_PTR)
#define EthIf_HasPduUser()                                                                          (EthIf_GetPduUserOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfFrameRxPoolIndEndIdxOfPduUser()                                               (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPoolIndStartIdxOfPduUser()                                             (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPoolIndUsedOfPduUser()                                                 (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPoolsIndEndIdxOfPduUser()                                              (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPoolsIndStartIdxOfPduUser()                                            (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPoolsIndUsedOfPduUser()                                                (TRUE != FALSE)
#define EthIf_HasEtherTypeOfPduUser()                                                               (TRUE != FALSE)
#define EthIf_HasPhysLayerInitElems()                                                               (EthIf_GetPhysLayerInitElemsOfPCConfig() != NULL_PTR)
#define EthIf_HasEthSwtIndEndIdxOfPhysLayerInitElems()                                              (TRUE != FALSE)
#define EthIf_HasEthSwtIndStartIdxOfPhysLayerInitElems()                                            (TRUE != FALSE)
#define EthIf_HasEthSwtIndUsedOfPhysLayerInitElems()                                                (TRUE != FALSE)
#define EthIf_HasEthTrcvIdxOfPhysLayerInitElems()                                                   (TRUE != FALSE)
#define EthIf_HasEthTrcvUsedOfPhysLayerInitElems()                                                  (TRUE != FALSE)
#define EthIf_HasPhysLayerModeElems()                                                               (EthIf_GetPhysLayerModeElemsOfPCConfig() != NULL_PTR)
#define EthIf_HasEthTrcvIdxOfPhysLayerModeElems()                                                   (TRUE != FALSE)
#define EthIf_HasEthTrcvUsedOfPhysLayerModeElems()                                                  (TRUE != FALSE)
#define EthIf_HasPortGroupIdxOfPhysLayerModeElems()                                                 (TRUE != FALSE)
#define EthIf_HasPortGroupUsedOfPhysLayerModeElems()                                                (TRUE != FALSE)
#define EthIf_HasPortGroup()                                                                        (EthIf_GetPortGroupOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlOfPortGroupIndEndIdxOfPortGroup()                                         (TRUE != FALSE)
#define EthIf_HasEthIfCtrlOfPortGroupIndStartIdxOfPortGroup()                                       (TRUE != FALSE)
#define EthIf_HasEthIfCtrlOfPortGroupIndUsedOfPortGroup()                                           (TRUE != FALSE)
#define EthIf_HasEthSwtPortIndEndIdxOfPortGroup()                                                   (TRUE != FALSE)
#define EthIf_HasEthSwtPortIndStartIdxOfPortGroup()                                                 (TRUE != FALSE)
#define EthIf_HasHostAndUpLinkPortThresholdOfPortGroup()                                            (TRUE != FALSE)
#define EthIf_HasLaxLinkAggregationEnabledOfPortGroup()                                             (TRUE != FALSE)
#define EthIf_HasLinkAggrThresholdOfPortGroup()                                                     (TRUE != FALSE)
#define EthIf_HasNoRolePortThresholdOfPortGroup()                                                   (TRUE != FALSE)
#define EthIf_HasSemanticOfPortGroup()                                                              (TRUE != FALSE)
#define EthIf_HasSnvOfPortGroup()                                                                   (TRUE != FALSE)
#define EthIf_HasPortGroupHostOrUpLinkPortRoleLinkCount()                                           (EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig() != NULL_PTR)
#define EthIf_HasPortGroupInd()                                                                     (EthIf_GetPortGroupIndOfPCConfig() != NULL_PTR)
#define EthIf_HasPortGroupLaxLinkAggregationCount()                                                 (EthIf_GetPortGroupLaxLinkAggregationCountOfPCConfig() != NULL_PTR)
#define EthIf_HasPortGroupLinkState()                                                               (EthIf_GetPortGroupLinkStateOfPCConfig() != NULL_PTR)
#define EthIf_HasPortGroupMode()                                                                    (EthIf_GetPortGroupModeOfPCConfig() != NULL_PTR)
#define EthIf_HasPortGroupNoRoleLinkCount()                                                         (EthIf_GetPortGroupNoRoleLinkCountOfPCConfig() != NULL_PTR)
#define EthIf_HasPortSignalQualityResult()                                                          (EthIf_GetPortSignalQualityResultOfPCConfig() != NULL_PTR)
#define EthIf_HasPortStartupActiveTimeCounter()                                                     (EthIf_GetPortStartupActiveTimeCounterOfPCConfig() != NULL_PTR)
#define EthIf_HasPortStartupActiveTimeFreq()                                                        (TRUE != FALSE)
#define EthIf_HasPortStartupActiveTimerActive()                                                     (EthIf_GetPortStartupActiveTimerActiveOfPCConfig() != NULL_PTR)
#define EthIf_HasRxIndications()                                                                    (EthIf_GetRxIndicationsOfPCConfig() != NULL_PTR)
#define EthIf_HasRxIndicationsInd()                                                                 (EthIf_GetRxIndicationsIndOfPCConfig() != NULL_PTR)
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!]
#define EthIf_HasSetControllerModeTimeout()                                                         (TRUE != FALSE)
[!ENDIF!]
#define EthIf_HasSignalQualityChgMainReload()                                                       (TRUE != FALSE)
#define EthIf_HasSignalQualityDecoupleFreqCnt()                                                     (EthIf_GetSignalQualityDecoupleFreqCntOfPCConfig() != NULL_PTR)
#define EthIf_HasSignalQualityResult()                                                              (EthIf_GetSignalQualityResultOfPCConfig() != NULL_PTR)
#define EthIf_HasSizeOfEthCtrl()                                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfEthCtrlInitCnt()                                                             (TRUE != FALSE)
#define EthIf_HasSizeOfEthCtrlModeCnt()                                                             (TRUE != FALSE)
#define EthIf_HasSizeOfEthCtrlRxFrameCnt()                                                          (TRUE != FALSE)
#define EthIf_HasSizeOfEthCtrlState()                                                               (TRUE != FALSE)
#define EthIf_HasSizeOfEthDrvApi()                                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfClkUnit()                                                               (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrl()                                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlInitState()                                                         (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlLinkCount()                                                         (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlLinkState()                                                         (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlMode()                                                              (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlOfEthTrcvInd()                                                      (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlOfPortGroupInd()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlRxStats()                                                           (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlTxStats()                                                           (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameRxPdu()                                                            (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameRxPduState()                                                       (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameRxPool()                                                           (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameRxPoolInd()                                                        (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameTxPdu()                                                            (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameTxPduState()                                                       (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameTxPools()                                                          (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameTxPoolsInd()                                                       (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfMeasurementData()                                                       (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfPhysCtrlCfg()                                                           (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfSwtPortGroupState()                                                     (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwt()                                                                     (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtDrv()                                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtDrvApi()                                                               (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtInd()                                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtInitCnt()                                                              (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPort()                                                                 (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPortInEthSwtContext()                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPortInd()                                                              (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPortLinkState()                                                        (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPortModeCnt()                                                          (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcv()                                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvDrvApi()                                                              (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvInitCnt()                                                             (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvLinkState()                                                           (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvModeCnt()                                                             (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvState()                                                               (TRUE != FALSE)
#define EthIf_HasSizeOfExplicitBufReleaseFilter()                                                   (TRUE != FALSE)
#define EthIf_HasSizeOfGatewaySrcMacBlackList()                                                     (TRUE != FALSE)
#define EthIf_HasSizeOfLinkStateChgIndications()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfMirrorDest()                                                                 (TRUE != FALSE)
#define EthIf_HasSizeOfMirrorTxInfo()                                                               (TRUE != FALSE)
#define EthIf_HasSizeOfPduUser()                                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfPhysLayerInitElems()                                                         (TRUE != FALSE)
#define EthIf_HasSizeOfPhysLayerModeElems()                                                         (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroup()                                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupHostOrUpLinkPortRoleLinkCount()                                     (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupInd()                                                               (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupLaxLinkAggregationCount()                                           (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupLinkState()                                                         (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupMode()                                                              (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupNoRoleLinkCount()                                                   (TRUE != FALSE)
#define EthIf_HasSizeOfPortSignalQualityResult()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfRxIndications()                                                              (TRUE != FALSE)
#define EthIf_HasSizeOfRxIndicationsInd()                                                           (TRUE != FALSE)
#define EthIf_HasSizeOfSignalQualityResult()                                                        (TRUE != FALSE)
#define EthIf_HasSizeOfSrcMacAddrBuffer()                                                           (TRUE != FALSE)
#define EthIf_HasSizeOfTxConfirmations()                                                            (TRUE != FALSE)
#define EthIf_HasSizeOfTxConfirmationsInd()                                                         (TRUE != FALSE)
#define EthIf_HasSizeOfTxContext()                                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfUser()                                                                       (TRUE != FALSE)
#define EthIf_HasSizeOfWakeupMap()                                                                  (TRUE != FALSE)
#define EthIf_HasSrcMacAddrBuffer()                                                                 (EthIf_GetSrcMacAddrBufferOfPCConfig() != NULL_PTR)
#define EthIf_HasSrcMacOfSrcMacAddrBuffer()                                                         (TRUE != FALSE)
#define EthIf_HasValidOfSrcMacAddrBuffer()                                                          (TRUE != FALSE)
#define EthIf_HasTxConfirmations()                                                                  (EthIf_GetTxConfirmationsOfPCConfig() != NULL_PTR)
#define EthIf_HasTxConfirmationsInd()                                                               (EthIf_GetTxConfirmationsIndOfPCConfig() != NULL_PTR)
#define EthIf_HasTxContext()                                                                        (EthIf_GetTxContextOfPCConfig() != NULL_PTR)
#define EthIf_HasEthIfCtrlIdxOfTxContext()                                                          (TRUE != FALSE)
#define EthIf_HasFrameHdrOfTxContext()                                                              (TRUE != FALSE)
#define EthIf_HasPayloadLenOfTxContext()                                                            (TRUE != FALSE)
#define EthIf_HasPayloadPtrOfTxContext()                                                            (TRUE != FALSE)
#define EthIf_HasTxPendingOfTxContext()                                                             (TRUE != FALSE)
#define EthIf_HasUserIdxOfTxContext()                                                               (TRUE != FALSE)
#define EthIf_HasValidOfTxContext()                                                                 (TRUE != FALSE)
#define EthIf_HasUser()                                                                             (EthIf_GetUserOfPCConfig() != NULL_PTR)
#define EthIf_HasEtherTypeOfUser()                                                                  (TRUE != FALSE)
#define EthIf_HasRxIndicationsIndEndIdxOfUser()                                                     (TRUE != FALSE)
#define EthIf_HasRxIndicationsIndStartIdxOfUser()                                                   (TRUE != FALSE)
#define EthIf_HasRxIndicationsIndUsedOfUser()                                                       (TRUE != FALSE)
#define EthIf_HasTxConfirmationsIndEndIdxOfUser()                                                   (TRUE != FALSE)
#define EthIf_HasTxConfirmationsIndStartIdxOfUser()                                                 (TRUE != FALSE)
#define EthIf_HasTxConfirmationsIndUsedOfUser()                                                     (TRUE != FALSE)
#define EthIf_HasWakeupMap()                                                                        (EthIf_GetWakeupMapOfPCConfig() != NULL_PTR)
#define EthIf_HasEthTrcvIdxOfWakeupMap()                                                            (TRUE != FALSE)
#define EthIf_HasWakeupSourceOfWakeupMap()                                                          (TRUE != FALSE)
#define EthIf_HasPCConfig()                                                                         (TRUE != FALSE)
#define EthIf_HasEthCtrlInitCntOfPCConfig()                                                         (TRUE != FALSE)
#define EthIf_HasEthCtrlModeCntOfPCConfig()                                                         (TRUE != FALSE)
#define EthIf_HasEthCtrlOfPCConfig()                                                                (TRUE != FALSE)
#define EthIf_HasEthCtrlRxFrameCntOfPCConfig()                                                      (TRUE != FALSE)
#define EthIf_HasEthCtrlStateOfPCConfig()                                                           (TRUE != FALSE)
#define EthIf_HasEthDrvApiOfPCConfig()                                                              (TRUE != FALSE)
#define EthIf_HasEthIfClkUnitOfPCConfig()                                                           (TRUE != FALSE)
#define EthIf_HasEthIfCtrlInitStateOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasEthIfCtrlLinkCountOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasEthIfCtrlLinkStateOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasEthIfCtrlModeOfPCConfig()                                                          (TRUE != FALSE)
#define EthIf_HasEthIfCtrlOfEthTrcvIndOfPCConfig()                                                  (TRUE != FALSE)
#define EthIf_HasEthIfCtrlOfPCConfig()                                                              (TRUE != FALSE)
#define EthIf_HasEthIfCtrlOfPortGroupIndOfPCConfig()                                                (TRUE != FALSE)
#define EthIf_HasEthIfCtrlRxStatsOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasEthIfCtrlTxStatsOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPduOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPduStateOfPCConfig()                                                   (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPoolIndOfPCConfig()                                                    (TRUE != FALSE)
#define EthIf_HasEthIfFrameRxPoolOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPduOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPduStateOfPCConfig()                                                   (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPoolsIndOfPCConfig()                                                   (TRUE != FALSE)
#define EthIf_HasEthIfFrameTxPoolsOfPCConfig()                                                      (TRUE != FALSE)
#define EthIf_HasEthIfMeasurementDataOfPCConfig()                                                   (TRUE != FALSE)
#define EthIf_HasEthIfPhysCtrlCfgOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasEthIfSwtPortGroupStateOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasEthSwtDrvApiOfPCConfig()                                                           (TRUE != FALSE)
#define EthIf_HasEthSwtDrvOfPCConfig()                                                              (TRUE != FALSE)
#define EthIf_HasEthSwtIndOfPCConfig()                                                              (TRUE != FALSE)
#define EthIf_HasEthSwtInitCntOfPCConfig()                                                          (TRUE != FALSE)
#define EthIf_HasEthSwtOfPCConfig()                                                                 (TRUE != FALSE)
#define EthIf_HasEthSwtPortInEthSwtContextOfPCConfig()                                              (TRUE != FALSE)
#define EthIf_HasEthSwtPortIndOfPCConfig()                                                          (TRUE != FALSE)
#define EthIf_HasEthSwtPortLinkStateOfPCConfig()                                                    (TRUE != FALSE)
#define EthIf_HasEthSwtPortModeCntOfPCConfig()                                                      (TRUE != FALSE)
#define EthIf_HasEthSwtPortOfPCConfig()                                                             (TRUE != FALSE)
#define EthIf_HasEthTrcvDrvApiOfPCConfig()                                                          (TRUE != FALSE)
#define EthIf_HasEthTrcvInitCntOfPCConfig()                                                         (TRUE != FALSE)
#define EthIf_HasEthTrcvLinkStateOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasEthTrcvModeCntOfPCConfig()                                                         (TRUE != FALSE)
#define EthIf_HasEthTrcvOfPCConfig()                                                                (TRUE != FALSE)
#define EthIf_HasEthTrcvStateOfPCConfig()                                                           (TRUE != FALSE)
#define EthIf_HasExplicitBufReleaseFilterOfPCConfig()                                               (TRUE != FALSE)
#define EthIf_HasGatewaySrcMacBlackListOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasInitLockedOfPCConfig()                                                             (TRUE != FALSE)
#define EthIf_HasLinkStateChgIndicationsOfPCConfig()                                                (TRUE != FALSE)
#define EthIf_HasLinkStateChgMainReloadOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasMainFuncStateDecoupleFreqCntOfPCConfig()                                           (TRUE != FALSE)
#define EthIf_HasMaxFrameRxPerEthCtrlOfPCConfig()                                                   (TRUE != FALSE)
#define EthIf_HasMaxTxBufPerEthCtrlOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasMirrorDestOfPCConfig()                                                             (TRUE != FALSE)
#define EthIf_HasMirrorTxInfoOfPCConfig()                                                           (TRUE != FALSE)
#define EthIf_HasModeChangeLockedOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasPduUserOfPCConfig()                                                                (TRUE != FALSE)
#define EthIf_HasPhysLayerInitElemsOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasPhysLayerModeElemsOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasPortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig()                                 (TRUE != FALSE)
#define EthIf_HasPortGroupIndOfPCConfig()                                                           (TRUE != FALSE)
#define EthIf_HasPortGroupLaxLinkAggregationCountOfPCConfig()                                       (TRUE != FALSE)
#define EthIf_HasPortGroupLinkStateOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasPortGroupModeOfPCConfig()                                                          (TRUE != FALSE)
#define EthIf_HasPortGroupNoRoleLinkCountOfPCConfig()                                               (TRUE != FALSE)
#define EthIf_HasPortGroupOfPCConfig()                                                              (TRUE != FALSE)
#define EthIf_HasPortSignalQualityResultOfPCConfig()                                                (TRUE != FALSE)
#define EthIf_HasPortStartupActiveTimeCounterOfPCConfig()                                           (TRUE != FALSE)
#define EthIf_HasPortStartupActiveTimeFreqOfPCConfig()                                              (TRUE != FALSE)
#define EthIf_HasPortStartupActiveTimerActiveOfPCConfig()                                           (TRUE != FALSE)
#define EthIf_HasRxIndicationsIndOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasRxIndicationsOfPCConfig()                                                          (TRUE != FALSE)
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!]
#define EthIf_HasSetControllerModeTimeoutOfPCConfig()                                               (TRUE != FALSE)
[!ENDIF!]
#define EthIf_HasSignalQualityChgMainReloadOfPCConfig()                                             (TRUE != FALSE)
#define EthIf_HasSignalQualityDecoupleFreqCntOfPCConfig()                                           (TRUE != FALSE)
#define EthIf_HasSignalQualityResultOfPCConfig()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfEthCtrlInitCntOfPCConfig()                                                   (TRUE != FALSE)
#define EthIf_HasSizeOfEthCtrlModeCntOfPCConfig()                                                   (TRUE != FALSE)
#define EthIf_HasSizeOfEthCtrlOfPCConfig()                                                          (TRUE != FALSE)
#define EthIf_HasSizeOfEthCtrlRxFrameCntOfPCConfig()                                                (TRUE != FALSE)
#define EthIf_HasSizeOfEthCtrlStateOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasSizeOfEthDrvApiOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfClkUnitOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlInitStateOfPCConfig()                                               (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlLinkCountOfPCConfig()                                               (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlLinkStateOfPCConfig()                                               (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlModeOfPCConfig()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlOfEthTrcvIndOfPCConfig()                                            (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlOfPortGroupIndOfPCConfig()                                          (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlRxStatsOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfCtrlTxStatsOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameRxPduOfPCConfig()                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameRxPduStateOfPCConfig()                                             (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameRxPoolIndOfPCConfig()                                              (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameRxPoolOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameTxPduOfPCConfig()                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameTxPduStateOfPCConfig()                                             (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameTxPoolsIndOfPCConfig()                                             (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfFrameTxPoolsOfPCConfig()                                                (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfMeasurementDataOfPCConfig()                                             (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfPhysCtrlCfgOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasSizeOfEthIfSwtPortGroupStateOfPCConfig()                                           (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtDrvApiOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtDrvOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtIndOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtInitCntOfPCConfig()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtOfPCConfig()                                                           (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPortInEthSwtContextOfPCConfig()                                        (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPortIndOfPCConfig()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPortLinkStateOfPCConfig()                                              (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPortModeCntOfPCConfig()                                                (TRUE != FALSE)
#define EthIf_HasSizeOfEthSwtPortOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvDrvApiOfPCConfig()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvInitCntOfPCConfig()                                                   (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvLinkStateOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvModeCntOfPCConfig()                                                   (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvOfPCConfig()                                                          (TRUE != FALSE)
#define EthIf_HasSizeOfEthTrcvStateOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasSizeOfExplicitBufReleaseFilterOfPCConfig()                                         (TRUE != FALSE)
#define EthIf_HasSizeOfGatewaySrcMacBlackListOfPCConfig()                                           (TRUE != FALSE)
#define EthIf_HasSizeOfLinkStateChgIndicationsOfPCConfig()                                          (TRUE != FALSE)
#define EthIf_HasSizeOfMirrorDestOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasSizeOfMirrorTxInfoOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasSizeOfPduUserOfPCConfig()                                                          (TRUE != FALSE)
#define EthIf_HasSizeOfPhysLayerInitElemsOfPCConfig()                                               (TRUE != FALSE)
#define EthIf_HasSizeOfPhysLayerModeElemsOfPCConfig()                                               (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig()                           (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupIndOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupLaxLinkAggregationCountOfPCConfig()                                 (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupLinkStateOfPCConfig()                                               (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupModeOfPCConfig()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupNoRoleLinkCountOfPCConfig()                                         (TRUE != FALSE)
#define EthIf_HasSizeOfPortGroupOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasSizeOfPortSignalQualityResultOfPCConfig()                                          (TRUE != FALSE)
#define EthIf_HasSizeOfRxIndicationsIndOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasSizeOfRxIndicationsOfPCConfig()                                                    (TRUE != FALSE)
#define EthIf_HasSizeOfSignalQualityResultOfPCConfig()                                              (TRUE != FALSE)
#define EthIf_HasSizeOfSrcMacAddrBufferOfPCConfig()                                                 (TRUE != FALSE)
#define EthIf_HasSizeOfTxConfirmationsIndOfPCConfig()                                               (TRUE != FALSE)
#define EthIf_HasSizeOfTxConfirmationsOfPCConfig()                                                  (TRUE != FALSE)
#define EthIf_HasSizeOfTxContextOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasSizeOfUserOfPCConfig()                                                             (TRUE != FALSE)
#define EthIf_HasSizeOfWakeupMapOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasSrcMacAddrBufferOfPCConfig()                                                       (TRUE != FALSE)
#define EthIf_HasTxConfirmationsIndOfPCConfig()                                                     (TRUE != FALSE)
#define EthIf_HasTxConfirmationsOfPCConfig()                                                        (TRUE != FALSE)
#define EthIf_HasTxContextOfPCConfig()                                                              (TRUE != FALSE)
#define EthIf_HasUserOfPCConfig()                                                                   (TRUE != FALSE)
#define EthIf_HasWakeupMapOfPCConfig()                                                              (TRUE != FALSE)
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCIncrementDataMacros  EthIf Increment Data Macros (PRE_COMPILE)
  \brief  These macros can be used to increment VAR data with numerical nature.
  \{
*/ 
#define EthIf_IncEthCtrlInitCnt(Index)                                                              EthIf_GetEthCtrlInitCnt(Index)++
#define EthIf_IncEthCtrlModeCnt(Index)                                                              EthIf_GetEthCtrlModeCnt(Index)++
#define EthIf_IncEthCtrlRxFrameCnt(Index)                                                           EthIf_GetEthCtrlRxFrameCnt(Index)++
#define EthIf_IncEthIfCtrlLinkCount(Index)                                                          EthIf_GetEthIfCtrlLinkCount(Index)++
#define EthIf_IncNumRxBytesOfEthIfCtrlRxStats(Index)                                                EthIf_GetNumRxBytesOfEthIfCtrlRxStats(Index)++
#define EthIf_IncNumRxPktsOfEthIfCtrlRxStats(Index)                                                 EthIf_GetNumRxPktsOfEthIfCtrlRxStats(Index)++
#define EthIf_IncNumTxBytesOfEthIfCtrlTxStats(Index)                                                EthIf_GetNumTxBytesOfEthIfCtrlTxStats(Index)++
#define EthIf_IncNumTxPktsOfEthIfCtrlTxStats(Index)                                                 EthIf_GetNumTxPktsOfEthIfCtrlTxStats(Index)++
#define EthIf_IncLinkedRxPduIdxOfEthIfFrameRxPduState(Index)                                        EthIf_GetLinkedRxPduIdxOfEthIfFrameRxPduState(Index)++
#define EthIf_IncLinkedTxPduIdxOfEthIfFrameTxPduState(Index)                                        EthIf_GetLinkedTxPduIdxOfEthIfFrameTxPduState(Index)++
#define EthIf_IncDropCtrlIdxOfEthIfMeasurementData(Index)                                           EthIf_GetDropCtrlIdxOfEthIfMeasurementData(Index)++
#define EthIf_IncUnknownEtherTypeOfEthIfMeasurementData(Index)                                      EthIf_GetUnknownEtherTypeOfEthIfMeasurementData(Index)++
#define EthIf_IncVlanDoubleTaggedOfEthIfMeasurementData(Index)                                      EthIf_GetVlanDoubleTaggedOfEthIfMeasurementData(Index)++
#define EthIf_IncEthSwtInitCnt(Index)                                                               EthIf_GetEthSwtInitCnt(Index)++
#define EthIf_IncEthSwtPortModeCnt(Index)                                                           EthIf_GetEthSwtPortModeCnt(Index)++
#define EthIf_IncEthTrcvInitCnt(Index)                                                              EthIf_GetEthTrcvInitCnt(Index)++
#define EthIf_IncEthTrcvModeCnt(Index)                                                              EthIf_GetEthTrcvModeCnt(Index)++
#define EthIf_IncMainFuncStateDecoupleFreqCnt()                                                     EthIf_GetMainFuncStateDecoupleFreqCnt()++
#define EthIf_IncDestEthTxBufferIdxOfMirrorTxInfo(Index)                                            EthIf_GetDestEthTxBufferIdxOfMirrorTxInfo(Index)++
#define EthIf_IncEthIfCtrlIdxOfMirrorTxInfo(Index)                                                  EthIf_GetEthIfCtrlIdxOfMirrorTxInfo(Index)++
#define EthIf_IncSrcEthTxBufferIdxOfMirrorTxInfo(Index)                                             EthIf_GetSrcEthTxBufferIdxOfMirrorTxInfo(Index)++
#define EthIf_IncPortGroupHostOrUpLinkPortRoleLinkCount(Index)                                      EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCount(Index)++
#define EthIf_IncPortGroupLaxLinkAggregationCount(Index)                                            EthIf_GetPortGroupLaxLinkAggregationCount(Index)++
#define EthIf_IncPortGroupNoRoleLinkCount(Index)                                                    EthIf_GetPortGroupNoRoleLinkCount(Index)++
#define EthIf_IncPortStartupActiveTimeCounter()                                                     EthIf_GetPortStartupActiveTimeCounter()++
#define EthIf_IncSignalQualityDecoupleFreqCnt()                                                     EthIf_GetSignalQualityDecoupleFreqCnt()++
#define EthIf_IncEthIfCtrlIdxOfTxContext(Index)                                                     EthIf_GetEthIfCtrlIdxOfTxContext(Index)++
#define EthIf_IncPayloadLenOfTxContext(Index)                                                       EthIf_GetPayloadLenOfTxContext(Index)++
#define EthIf_IncUserIdxOfTxContext(Index)                                                          EthIf_GetUserIdxOfTxContext(Index)++
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCDecrementDataMacros  EthIf Decrement Data Macros (PRE_COMPILE)
  \brief  These macros can be used to decrement VAR data with numerical nature.
  \{
*/ 
#define EthIf_DecEthCtrlInitCnt(Index)                                                              EthIf_GetEthCtrlInitCnt(Index)--
#define EthIf_DecEthCtrlModeCnt(Index)                                                              EthIf_GetEthCtrlModeCnt(Index)--
#define EthIf_DecEthCtrlRxFrameCnt(Index)                                                           EthIf_GetEthCtrlRxFrameCnt(Index)--
#define EthIf_DecEthIfCtrlLinkCount(Index)                                                          EthIf_GetEthIfCtrlLinkCount(Index)--
#define EthIf_DecNumRxBytesOfEthIfCtrlRxStats(Index)                                                EthIf_GetNumRxBytesOfEthIfCtrlRxStats(Index)--
#define EthIf_DecNumRxPktsOfEthIfCtrlRxStats(Index)                                                 EthIf_GetNumRxPktsOfEthIfCtrlRxStats(Index)--
#define EthIf_DecNumTxBytesOfEthIfCtrlTxStats(Index)                                                EthIf_GetNumTxBytesOfEthIfCtrlTxStats(Index)--
#define EthIf_DecNumTxPktsOfEthIfCtrlTxStats(Index)                                                 EthIf_GetNumTxPktsOfEthIfCtrlTxStats(Index)--
#define EthIf_DecLinkedRxPduIdxOfEthIfFrameRxPduState(Index)                                        EthIf_GetLinkedRxPduIdxOfEthIfFrameRxPduState(Index)--
#define EthIf_DecLinkedTxPduIdxOfEthIfFrameTxPduState(Index)                                        EthIf_GetLinkedTxPduIdxOfEthIfFrameTxPduState(Index)--
#define EthIf_DecDropCtrlIdxOfEthIfMeasurementData(Index)                                           EthIf_GetDropCtrlIdxOfEthIfMeasurementData(Index)--
#define EthIf_DecUnknownEtherTypeOfEthIfMeasurementData(Index)                                      EthIf_GetUnknownEtherTypeOfEthIfMeasurementData(Index)--
#define EthIf_DecVlanDoubleTaggedOfEthIfMeasurementData(Index)                                      EthIf_GetVlanDoubleTaggedOfEthIfMeasurementData(Index)--
#define EthIf_DecEthSwtInitCnt(Index)                                                               EthIf_GetEthSwtInitCnt(Index)--
#define EthIf_DecEthSwtPortModeCnt(Index)                                                           EthIf_GetEthSwtPortModeCnt(Index)--
#define EthIf_DecEthTrcvInitCnt(Index)                                                              EthIf_GetEthTrcvInitCnt(Index)--
#define EthIf_DecEthTrcvModeCnt(Index)                                                              EthIf_GetEthTrcvModeCnt(Index)--
#define EthIf_DecMainFuncStateDecoupleFreqCnt()                                                     EthIf_GetMainFuncStateDecoupleFreqCnt()--
#define EthIf_DecDestEthTxBufferIdxOfMirrorTxInfo(Index)                                            EthIf_GetDestEthTxBufferIdxOfMirrorTxInfo(Index)--
#define EthIf_DecEthIfCtrlIdxOfMirrorTxInfo(Index)                                                  EthIf_GetEthIfCtrlIdxOfMirrorTxInfo(Index)--
#define EthIf_DecSrcEthTxBufferIdxOfMirrorTxInfo(Index)                                             EthIf_GetSrcEthTxBufferIdxOfMirrorTxInfo(Index)--
#define EthIf_DecPortGroupHostOrUpLinkPortRoleLinkCount(Index)                                      EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCount(Index)--
#define EthIf_DecPortGroupLaxLinkAggregationCount(Index)                                            EthIf_GetPortGroupLaxLinkAggregationCount(Index)--
#define EthIf_DecPortGroupNoRoleLinkCount(Index)                                                    EthIf_GetPortGroupNoRoleLinkCount(Index)--
#define EthIf_DecPortStartupActiveTimeCounter()                                                     EthIf_GetPortStartupActiveTimeCounter()--
#define EthIf_DecSignalQualityDecoupleFreqCnt()                                                     EthIf_GetSignalQualityDecoupleFreqCnt()--
#define EthIf_DecEthIfCtrlIdxOfTxContext(Index)                                                     EthIf_GetEthIfCtrlIdxOfTxContext(Index)--
#define EthIf_DecPayloadLenOfTxContext(Index)                                                       EthIf_GetPayloadLenOfTxContext(Index)--
#define EthIf_DecUserIdxOfTxContext(Index)                                                          EthIf_GetUserIdxOfTxContext(Index)--
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCAddDataMacros  EthIf Add Data Macros (PRE_COMPILE)
  \brief  These macros can be used to add VAR data with numerical nature.
  \{
*/ 
#define EthIf_AddEthCtrlInitCnt(Index, Value)                                                       EthIf_SetEthCtrlInitCnt(Index, (EthIf_GetEthCtrlInitCnt(Index) + Value))
#define EthIf_AddEthCtrlModeCnt(Index, Value)                                                       EthIf_SetEthCtrlModeCnt(Index, (EthIf_GetEthCtrlModeCnt(Index) + Value))
#define EthIf_AddEthCtrlRxFrameCnt(Index, Value)                                                    EthIf_SetEthCtrlRxFrameCnt(Index, (EthIf_GetEthCtrlRxFrameCnt(Index) + Value))
#define EthIf_AddEthIfCtrlLinkCount(Index, Value)                                                   EthIf_SetEthIfCtrlLinkCount(Index, (EthIf_GetEthIfCtrlLinkCount(Index) + Value))
#define EthIf_AddNumRxBytesOfEthIfCtrlRxStats(Index, Value)                                         EthIf_SetNumRxBytesOfEthIfCtrlRxStats(Index, (EthIf_GetNumRxBytesOfEthIfCtrlRxStats(Index) + Value))
#define EthIf_AddNumRxPktsOfEthIfCtrlRxStats(Index, Value)                                          EthIf_SetNumRxPktsOfEthIfCtrlRxStats(Index, (EthIf_GetNumRxPktsOfEthIfCtrlRxStats(Index) + Value))
#define EthIf_AddNumTxBytesOfEthIfCtrlTxStats(Index, Value)                                         EthIf_SetNumTxBytesOfEthIfCtrlTxStats(Index, (EthIf_GetNumTxBytesOfEthIfCtrlTxStats(Index) + Value))
#define EthIf_AddNumTxPktsOfEthIfCtrlTxStats(Index, Value)                                          EthIf_SetNumTxPktsOfEthIfCtrlTxStats(Index, (EthIf_GetNumTxPktsOfEthIfCtrlTxStats(Index) + Value))
#define EthIf_AddLinkedRxPduIdxOfEthIfFrameRxPduState(Index, Value)                                 EthIf_SetLinkedRxPduIdxOfEthIfFrameRxPduState(Index, (EthIf_GetLinkedRxPduIdxOfEthIfFrameRxPduState(Index) + Value))
#define EthIf_AddLinkedTxPduIdxOfEthIfFrameTxPduState(Index, Value)                                 EthIf_SetLinkedTxPduIdxOfEthIfFrameTxPduState(Index, (EthIf_GetLinkedTxPduIdxOfEthIfFrameTxPduState(Index) + Value))
#define EthIf_AddDropCtrlIdxOfEthIfMeasurementData(Index, Value)                                    EthIf_SetDropCtrlIdxOfEthIfMeasurementData(Index, (EthIf_GetDropCtrlIdxOfEthIfMeasurementData(Index) + Value))
#define EthIf_AddUnknownEtherTypeOfEthIfMeasurementData(Index, Value)                               EthIf_SetUnknownEtherTypeOfEthIfMeasurementData(Index, (EthIf_GetUnknownEtherTypeOfEthIfMeasurementData(Index) + Value))
#define EthIf_AddVlanDoubleTaggedOfEthIfMeasurementData(Index, Value)                               EthIf_SetVlanDoubleTaggedOfEthIfMeasurementData(Index, (EthIf_GetVlanDoubleTaggedOfEthIfMeasurementData(Index) + Value))
#define EthIf_AddEthSwtInitCnt(Index, Value)                                                        EthIf_SetEthSwtInitCnt(Index, (EthIf_GetEthSwtInitCnt(Index) + Value))
#define EthIf_AddEthSwtPortModeCnt(Index, Value)                                                    EthIf_SetEthSwtPortModeCnt(Index, (EthIf_GetEthSwtPortModeCnt(Index) + Value))
#define EthIf_AddEthTrcvInitCnt(Index, Value)                                                       EthIf_SetEthTrcvInitCnt(Index, (EthIf_GetEthTrcvInitCnt(Index) + Value))
#define EthIf_AddEthTrcvModeCnt(Index, Value)                                                       EthIf_SetEthTrcvModeCnt(Index, (EthIf_GetEthTrcvModeCnt(Index) + Value))
#define EthIf_AddMainFuncStateDecoupleFreqCnt(Value)                                                EthIf_SetMainFuncStateDecoupleFreqCnt((EthIf_GetMainFuncStateDecoupleFreqCnt() + Value))
#define EthIf_AddDestEthTxBufferIdxOfMirrorTxInfo(Index, Value)                                     EthIf_SetDestEthTxBufferIdxOfMirrorTxInfo(Index, (EthIf_GetDestEthTxBufferIdxOfMirrorTxInfo(Index) + Value))
#define EthIf_AddEthIfCtrlIdxOfMirrorTxInfo(Index, Value)                                           EthIf_SetEthIfCtrlIdxOfMirrorTxInfo(Index, (EthIf_GetEthIfCtrlIdxOfMirrorTxInfo(Index) + Value))
#define EthIf_AddSrcEthTxBufferIdxOfMirrorTxInfo(Index, Value)                                      EthIf_SetSrcEthTxBufferIdxOfMirrorTxInfo(Index, (EthIf_GetSrcEthTxBufferIdxOfMirrorTxInfo(Index) + Value))
#define EthIf_AddPortGroupHostOrUpLinkPortRoleLinkCount(Index, Value)                               EthIf_SetPortGroupHostOrUpLinkPortRoleLinkCount(Index, (EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCount(Index) + Value))
#define EthIf_AddPortGroupLaxLinkAggregationCount(Index, Value)                                     EthIf_SetPortGroupLaxLinkAggregationCount(Index, (EthIf_GetPortGroupLaxLinkAggregationCount(Index) + Value))
#define EthIf_AddPortGroupNoRoleLinkCount(Index, Value)                                             EthIf_SetPortGroupNoRoleLinkCount(Index, (EthIf_GetPortGroupNoRoleLinkCount(Index) + Value))
#define EthIf_AddPortStartupActiveTimeCounter(Value)                                                EthIf_SetPortStartupActiveTimeCounter((EthIf_GetPortStartupActiveTimeCounter() + Value))
#define EthIf_AddSignalQualityDecoupleFreqCnt(Value)                                                EthIf_SetSignalQualityDecoupleFreqCnt((EthIf_GetSignalQualityDecoupleFreqCnt() + Value))
#define EthIf_AddEthIfCtrlIdxOfTxContext(Index, Value)                                              EthIf_SetEthIfCtrlIdxOfTxContext(Index, (EthIf_GetEthIfCtrlIdxOfTxContext(Index) + Value))
#define EthIf_AddPayloadLenOfTxContext(Index, Value)                                                EthIf_SetPayloadLenOfTxContext(Index, (EthIf_GetPayloadLenOfTxContext(Index) + Value))
#define EthIf_AddUserIdxOfTxContext(Index, Value)                                                   EthIf_SetUserIdxOfTxContext(Index, (EthIf_GetUserIdxOfTxContext(Index) + Value))
/** 
  \}
*/ 

/** 
  \defgroup  EthIfPCSubstractDataMacros  EthIf Substract Data Macros (PRE_COMPILE)
  \brief  These macros can be used to substract VAR data with numerical nature.
  \{
*/ 
#define EthIf_SubEthCtrlInitCnt(Index, Value)                                                       EthIf_SetEthCtrlInitCnt(Index, (EthIf_GetEthCtrlInitCnt(Index) - Value))
#define EthIf_SubEthCtrlModeCnt(Index, Value)                                                       EthIf_SetEthCtrlModeCnt(Index, (EthIf_GetEthCtrlModeCnt(Index) - Value))
#define EthIf_SubEthCtrlRxFrameCnt(Index, Value)                                                    EthIf_SetEthCtrlRxFrameCnt(Index, (EthIf_GetEthCtrlRxFrameCnt(Index) - Value))
#define EthIf_SubEthIfCtrlLinkCount(Index, Value)                                                   EthIf_SetEthIfCtrlLinkCount(Index, (EthIf_GetEthIfCtrlLinkCount(Index) - Value))
#define EthIf_SubNumRxBytesOfEthIfCtrlRxStats(Index, Value)                                         EthIf_SetNumRxBytesOfEthIfCtrlRxStats(Index, (EthIf_GetNumRxBytesOfEthIfCtrlRxStats(Index) - Value))
#define EthIf_SubNumRxPktsOfEthIfCtrlRxStats(Index, Value)                                          EthIf_SetNumRxPktsOfEthIfCtrlRxStats(Index, (EthIf_GetNumRxPktsOfEthIfCtrlRxStats(Index) - Value))
#define EthIf_SubNumTxBytesOfEthIfCtrlTxStats(Index, Value)                                         EthIf_SetNumTxBytesOfEthIfCtrlTxStats(Index, (EthIf_GetNumTxBytesOfEthIfCtrlTxStats(Index) - Value))
#define EthIf_SubNumTxPktsOfEthIfCtrlTxStats(Index, Value)                                          EthIf_SetNumTxPktsOfEthIfCtrlTxStats(Index, (EthIf_GetNumTxPktsOfEthIfCtrlTxStats(Index) - Value))
#define EthIf_SubLinkedRxPduIdxOfEthIfFrameRxPduState(Index, Value)                                 EthIf_SetLinkedRxPduIdxOfEthIfFrameRxPduState(Index, (EthIf_GetLinkedRxPduIdxOfEthIfFrameRxPduState(Index) - Value))
#define EthIf_SubLinkedTxPduIdxOfEthIfFrameTxPduState(Index, Value)                                 EthIf_SetLinkedTxPduIdxOfEthIfFrameTxPduState(Index, (EthIf_GetLinkedTxPduIdxOfEthIfFrameTxPduState(Index) - Value))
#define EthIf_SubDropCtrlIdxOfEthIfMeasurementData(Index, Value)                                    EthIf_SetDropCtrlIdxOfEthIfMeasurementData(Index, (EthIf_GetDropCtrlIdxOfEthIfMeasurementData(Index) - Value))
#define EthIf_SubUnknownEtherTypeOfEthIfMeasurementData(Index, Value)                               EthIf_SetUnknownEtherTypeOfEthIfMeasurementData(Index, (EthIf_GetUnknownEtherTypeOfEthIfMeasurementData(Index) - Value))
#define EthIf_SubVlanDoubleTaggedOfEthIfMeasurementData(Index, Value)                               EthIf_SetVlanDoubleTaggedOfEthIfMeasurementData(Index, (EthIf_GetVlanDoubleTaggedOfEthIfMeasurementData(Index) - Value))
#define EthIf_SubEthSwtInitCnt(Index, Value)                                                        EthIf_SetEthSwtInitCnt(Index, (EthIf_GetEthSwtInitCnt(Index) - Value))
#define EthIf_SubEthSwtPortModeCnt(Index, Value)                                                    EthIf_SetEthSwtPortModeCnt(Index, (EthIf_GetEthSwtPortModeCnt(Index) - Value))
#define EthIf_SubEthTrcvInitCnt(Index, Value)                                                       EthIf_SetEthTrcvInitCnt(Index, (EthIf_GetEthTrcvInitCnt(Index) - Value))
#define EthIf_SubEthTrcvModeCnt(Index, Value)                                                       EthIf_SetEthTrcvModeCnt(Index, (EthIf_GetEthTrcvModeCnt(Index) - Value))
#define EthIf_SubMainFuncStateDecoupleFreqCnt(Value)                                                EthIf_SetMainFuncStateDecoupleFreqCnt((EthIf_GetMainFuncStateDecoupleFreqCnt() - Value))
#define EthIf_SubDestEthTxBufferIdxOfMirrorTxInfo(Index, Value)                                     EthIf_SetDestEthTxBufferIdxOfMirrorTxInfo(Index, (EthIf_GetDestEthTxBufferIdxOfMirrorTxInfo(Index) - Value))
#define EthIf_SubEthIfCtrlIdxOfMirrorTxInfo(Index, Value)                                           EthIf_SetEthIfCtrlIdxOfMirrorTxInfo(Index, (EthIf_GetEthIfCtrlIdxOfMirrorTxInfo(Index) - Value))
#define EthIf_SubSrcEthTxBufferIdxOfMirrorTxInfo(Index, Value)                                      EthIf_SetSrcEthTxBufferIdxOfMirrorTxInfo(Index, (EthIf_GetSrcEthTxBufferIdxOfMirrorTxInfo(Index) - Value))
#define EthIf_SubPortGroupHostOrUpLinkPortRoleLinkCount(Index, Value)                               EthIf_SetPortGroupHostOrUpLinkPortRoleLinkCount(Index, (EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCount(Index) - Value))
#define EthIf_SubPortGroupLaxLinkAggregationCount(Index, Value)                                     EthIf_SetPortGroupLaxLinkAggregationCount(Index, (EthIf_GetPortGroupLaxLinkAggregationCount(Index) - Value))
#define EthIf_SubPortGroupNoRoleLinkCount(Index, Value)                                             EthIf_SetPortGroupNoRoleLinkCount(Index, (EthIf_GetPortGroupNoRoleLinkCount(Index) - Value))
#define EthIf_SubPortStartupActiveTimeCounter(Value)                                                EthIf_SetPortStartupActiveTimeCounter((EthIf_GetPortStartupActiveTimeCounter() - Value))
#define EthIf_SubSignalQualityDecoupleFreqCnt(Value)                                                EthIf_SetSignalQualityDecoupleFreqCnt((EthIf_GetSignalQualityDecoupleFreqCnt() - Value))
#define EthIf_SubEthIfCtrlIdxOfTxContext(Index, Value)                                              EthIf_SetEthIfCtrlIdxOfTxContext(Index, (EthIf_GetEthIfCtrlIdxOfTxContext(Index) - Value))
#define EthIf_SubPayloadLenOfTxContext(Index, Value)                                                EthIf_SetPayloadLenOfTxContext(Index, (EthIf_GetPayloadLenOfTxContext(Index) - Value))
#define EthIf_SubUserIdxOfTxContext(Index, Value)                                                   EthIf_SetUserIdxOfTxContext(Index, (EthIf_GetUserIdxOfTxContext(Index) - Value))
/** 
  \}
*/ 

  /* PRQA L:Macros_3453 */
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL ACCESS FUNCTION MACROS
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL INLINE FUNCTION PROTOTYPES
**********************************************************************************************************************/

[!ENDMACRO!][!//
