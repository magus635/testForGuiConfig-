[!INCLUDE "../EthIf_Common.m"!][!//
[!CALL "EthIf_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: EthIf_Lcfg.h
 *            Module: EthIf
 *         Generator: Pure EB Template (If_AsrIfEth 18.07.03)
 *********************************************************************************************************************/

#if !defined (ETHIF_LCFG_H)
# define ETHIF_LCFG_H

/**********************************************************************************************************************
 *  INCLUDE
 *********************************************************************************************************************/
# include "EthIf_GenTypes.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# if !defined (ETHIF_LOCAL_INLINE)
#  define ETHIF_LOCAL_INLINE LOCAL_INLINE
# endif

/**********************************************************************************************************************
 *  CONFIGURATION CLASS: PRE_COMPILE
 *  SECTION: GLOBAL DATA PROTOTYPES (NOT COMSTACKLIB GENERATED)
 *********************************************************************************************************************/
#define ETHIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern P2CONST(EthIf_ConfigType, ETHIF_VAR_NO_INIT, ETHIF_INIT_DATA) EthIf_ConfigDataPtr;
#define ETHIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "EthIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

/**********************************************************************************************************************
 *  CONFIGURATION CLASS: PRE_COMPILE
 *  SECTION: GLOBAL FUNCTION MACROS
 *********************************************************************************************************************/
/**
  \defgroup  EthIfPCGetRootDataMacros  EthIf Get Root Data Macros (PRE_COMPILE)
  \{
*/
#define EthIf_GetEthCtrlInitCntOfPCConfig()                                                         EthIf_ConfigDataPtr->EthCtrlInitCntOfPCConfig
#define EthIf_GetEthCtrlModeCntOfPCConfig()                                                         EthIf_ConfigDataPtr->EthCtrlModeCntOfPCConfig
#define EthIf_GetEthCtrlOfPCConfig()                                                                EthIf_ConfigDataPtr->EthCtrlOfPCConfig
#define EthIf_GetEthCtrlRxFrameCntOfPCConfig()                                                      EthIf_ConfigDataPtr->EthCtrlRxFrameCntOfPCConfig
#define EthIf_GetEthCtrlStateOfPCConfig()                                                           EthIf_ConfigDataPtr->EthCtrlStateOfPCConfig
#define EthIf_GetEthDrvApiOfPCConfig()                                                              EthIf_ConfigDataPtr->EthDrvApiOfPCConfig
#define EthIf_GetEthIfClkUnitOfPCConfig()                                                           EthIf_ConfigDataPtr->EthIfClkUnitOfPCConfig
#define EthIf_GetEthIfCtrlInitStateOfPCConfig()                                                     EthIf_ConfigDataPtr->EthIfCtrlInitStateOfPCConfig
#define EthIf_GetEthIfCtrlLinkCountOfPCConfig()                                                     EthIf_ConfigDataPtr->EthIfCtrlLinkCountOfPCConfig
#define EthIf_GetEthIfCtrlLinkStateOfPCConfig()                                                     EthIf_ConfigDataPtr->EthIfCtrlLinkStateOfPCConfig
#define EthIf_GetEthIfCtrlModeOfPCConfig()                                                          EthIf_ConfigDataPtr->EthIfCtrlModeOfPCConfig
#define EthIf_GetEthIfCtrlOfEthTrcvIndOfPCConfig()                                                  EthIf_ConfigDataPtr->EthIfCtrlOfEthTrcvIndOfPCConfig
#define EthIf_GetEthIfCtrlOfPCConfig()                                                              EthIf_ConfigDataPtr->EthIfCtrlOfPCConfig
#define EthIf_GetEthIfCtrlOfPortGroupIndOfPCConfig()                                                EthIf_ConfigDataPtr->EthIfCtrlOfPortGroupIndOfPCConfig
#define EthIf_GetEthIfCtrlRxStatsOfPCConfig()                                                       EthIf_ConfigDataPtr->EthIfCtrlRxStatsOfPCConfig
#define EthIf_GetEthIfCtrlTxStatsOfPCConfig()                                                       EthIf_ConfigDataPtr->EthIfCtrlTxStatsOfPCConfig
#define EthIf_GetEthIfFrameRxPduOfPCConfig()                                                        EthIf_ConfigDataPtr->EthIfFrameRxPduOfPCConfig
#define EthIf_GetEthIfFrameRxPduStateOfPCConfig()                                                   EthIf_ConfigDataPtr->EthIfFrameRxPduStateOfPCConfig
#define EthIf_GetEthIfFrameRxPoolIndOfPCConfig()                                                    EthIf_ConfigDataPtr->EthIfFrameRxPoolIndOfPCConfig
#define EthIf_GetEthIfFrameRxPoolOfPCConfig()                                                       EthIf_ConfigDataPtr->EthIfFrameRxPoolOfPCConfig
#define EthIf_GetEthIfFrameTxPduOfPCConfig()                                                        EthIf_ConfigDataPtr->EthIfFrameTxPduOfPCConfig
#define EthIf_GetEthIfFrameTxPduStateOfPCConfig()                                                   EthIf_ConfigDataPtr->EthIfFrameTxPduStateOfPCConfig
#define EthIf_GetEthIfFrameTxPoolsIndOfPCConfig()                                                   EthIf_ConfigDataPtr->EthIfFrameTxPoolsIndOfPCConfig
#define EthIf_GetEthIfFrameTxPoolsOfPCConfig()                                                      EthIf_ConfigDataPtr->EthIfFrameTxPoolsOfPCConfig
#define EthIf_GetEthIfMeasurementDataOfPCConfig()                                                   EthIf_ConfigDataPtr->EthIfMeasurementDataOfPCConfig
#define EthIf_GetEthIfPhysCtrlCfgOfPCConfig()                                                       EthIf_ConfigDataPtr->EthIfPhysCtrlCfgOfPCConfig
#define EthIf_GetEthIfSwtPortGroupStateOfPCConfig()                                                 EthIf_ConfigDataPtr->EthIfSwtPortGroupStateOfPCConfig
#define EthIf_GetEthSwtDrvApiOfPCConfig()                                                           EthIf_ConfigDataPtr->EthSwtDrvApiOfPCConfig
#define EthIf_GetEthSwtDrvOfPCConfig()                                                              EthIf_ConfigDataPtr->EthSwtDrvOfPCConfig
#define EthIf_GetEthSwtIndOfPCConfig()                                                              EthIf_ConfigDataPtr->EthSwtIndOfPCConfig
#define EthIf_GetEthSwtInitCntOfPCConfig()                                                          EthIf_ConfigDataPtr->EthSwtInitCntOfPCConfig
#define EthIf_GetEthSwtOfPCConfig()                                                                 EthIf_ConfigDataPtr->EthSwtOfPCConfig
#define EthIf_GetEthSwtPortInEthSwtContextOfPCConfig()                                              EthIf_ConfigDataPtr->EthSwtPortInEthSwtContextOfPCConfig
#define EthIf_GetEthSwtPortIndOfPCConfig()                                                          EthIf_ConfigDataPtr->EthSwtPortIndOfPCConfig
#define EthIf_GetEthSwtPortLinkStateOfPCConfig()                                                    EthIf_ConfigDataPtr->EthSwtPortLinkStateOfPCConfig
#define EthIf_GetEthSwtPortModeCntOfPCConfig()                                                      EthIf_ConfigDataPtr->EthSwtPortModeCntOfPCConfig
#define EthIf_GetEthSwtPortOfPCConfig()                                                             EthIf_ConfigDataPtr->EthSwtPortOfPCConfig
#define EthIf_GetEthTrcvDrvApiOfPCConfig()                                                          EthIf_ConfigDataPtr->EthTrcvDrvApiOfPCConfig
#define EthIf_GetEthTrcvInitCntOfPCConfig()                                                         EthIf_ConfigDataPtr->EthTrcvInitCntOfPCConfig
#define EthIf_GetEthTrcvLinkStateOfPCConfig()                                                       EthIf_ConfigDataPtr->EthTrcvLinkStateOfPCConfig
#define EthIf_GetEthTrcvModeCntOfPCConfig()                                                         EthIf_ConfigDataPtr->EthTrcvModeCntOfPCConfig
#define EthIf_GetEthTrcvOfPCConfig()                                                                EthIf_ConfigDataPtr->EthTrcvOfPCConfig
#define EthIf_GetEthTrcvStateOfPCConfig()                                                           EthIf_ConfigDataPtr->EthTrcvStateOfPCConfig
#define EthIf_GetExplicitBufReleaseFilterOfPCConfig()                                               EthIf_ConfigDataPtr->ExplicitBufReleaseFilterOfPCConfig
#define EthIf_GetGatewaySrcMacBlackListOfPCConfig()                                                 EthIf_ConfigDataPtr->GatewaySrcMacBlackListOfPCConfig
#define EthIf_GetInitLockedOfPCConfig()                                                             EthIf_ConfigDataPtr->InitLockedOfPCConfig
#define EthIf_GetLinkStateChgIndicationsOfPCConfig()                                                EthIf_ConfigDataPtr->LinkStateChgIndicationsOfPCConfig
#define EthIf_GetLinkStateChgMainReloadOfPCConfig()                                                 EthIf_ConfigDataPtr->LinkStateChgMainReloadOfPCConfig
#define EthIf_GetMainFuncStateDecoupleFreqCntOfPCConfig()                                           EthIf_ConfigDataPtr->MainFuncStateDecoupleFreqCntOfPCConfig
#define EthIf_GetMaxFrameRxPerEthCtrlOfPCConfig()                                                   EthIf_ConfigDataPtr->MaxFrameRxPerEthCtrlOfPCConfig
#define EthIf_GetMaxTxBufPerEthCtrlOfPCConfig()                                                     EthIf_ConfigDataPtr->MaxTxBufPerEthCtrlOfPCConfig
#define EthIf_GetMirrorDestOfPCConfig()                                                             EthIf_ConfigDataPtr->MirrorDestOfPCConfig
#define EthIf_GetMirrorTxInfoOfPCConfig()                                                           EthIf_ConfigDataPtr->MirrorTxInfoOfPCConfig
#define EthIf_GetModeChangeLockedOfPCConfig()                                                       EthIf_ConfigDataPtr->ModeChangeLockedOfPCConfig
#define EthIf_GetPduUserOfPCConfig()                                                                EthIf_ConfigDataPtr->PduUserOfPCConfig
#define EthIf_GetPhysLayerInitElemsOfPCConfig()                                                     EthIf_ConfigDataPtr->PhysLayerInitElemsOfPCConfig
#define EthIf_GetPhysLayerModeElemsOfPCConfig()                                                     EthIf_ConfigDataPtr->PhysLayerModeElemsOfPCConfig
#define EthIf_GetPortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig()                                 EthIf_ConfigDataPtr->PortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig
#define EthIf_GetPortGroupIndOfPCConfig()                                                           EthIf_ConfigDataPtr->PortGroupIndOfPCConfig
#define EthIf_GetPortGroupLaxLinkAggregationCountOfPCConfig()                                       EthIf_ConfigDataPtr->PortGroupLaxLinkAggregationCountOfPCConfig
#define EthIf_GetPortGroupLinkStateOfPCConfig()                                                     EthIf_ConfigDataPtr->PortGroupLinkStateOfPCConfig
#define EthIf_GetPortGroupModeOfPCConfig()                                                          EthIf_ConfigDataPtr->PortGroupModeOfPCConfig
#define EthIf_GetPortGroupNoRoleLinkCountOfPCConfig()                                               EthIf_ConfigDataPtr->PortGroupNoRoleLinkCountOfPCConfig
#define EthIf_GetPortGroupOfPCConfig()                                                              EthIf_ConfigDataPtr->PortGroupOfPCConfig
#define EthIf_GetPortSignalQualityResultOfPCConfig()                                                EthIf_ConfigDataPtr->PortSignalQualityResultOfPCConfig
#define EthIf_GetPortStartupActiveTimeCounterOfPCConfig()                                           EthIf_ConfigDataPtr->PortStartupActiveTimeCounterOfPCConfig
#define EthIf_GetPortStartupActiveTimeFreqOfPCConfig()                                              EthIf_ConfigDataPtr->PortStartupActiveTimeFreqOfPCConfig
#define EthIf_GetPortStartupActiveTimerActiveOfPCConfig()                                           EthIf_ConfigDataPtr->PortStartupActiveTimerActiveOfPCConfig
#define EthIf_GetRxIndicationsIndOfPCConfig()                                                       EthIf_ConfigDataPtr->RxIndicationsIndOfPCConfig
#define EthIf_GetRxIndicationsOfPCConfig()                                                          EthIf_ConfigDataPtr->RxIndicationsOfPCConfig
[!IF "$ethif_ar_ver != 'AR_4_1_1'"!][!//
#define EthIf_GetSetControllerModeTimeoutOfPCConfig()                                               EthIf_ConfigDataPtr->SetControllerModeTimeoutOfPCConfig
[!ENDIF!][!//
#define EthIf_GetSignalQualityChgMainReloadOfPCConfig()                                             EthIf_ConfigDataPtr->SignalQualityChgMainReloadOfPCConfig
#define EthIf_GetSignalQualityDecoupleFreqCntOfPCConfig()                                           EthIf_ConfigDataPtr->SignalQualityDecoupleFreqCntOfPCConfig
#define EthIf_GetSignalQualityResultOfPCConfig()                                                    EthIf_ConfigDataPtr->SignalQualityResultOfPCConfig
#define EthIf_GetSizeOfEthCtrlOfPCConfig()                                                          EthIf_ConfigDataPtr->SizeOfEthCtrlOfPCConfig
#define EthIf_GetSizeOfEthCtrlRxFrameCntOfPCConfig()                                                EthIf_ConfigDataPtr->SizeOfEthCtrlRxFrameCntOfPCConfig
#define EthIf_GetSizeOfEthDrvApiOfPCConfig()                                                        EthIf_ConfigDataPtr->SizeOfEthDrvApiOfPCConfig
#define EthIf_GetSizeOfEthIfClkUnitOfPCConfig()                                                     EthIf_ConfigDataPtr->SizeOfEthIfClkUnitOfPCConfig
#define EthIf_GetSizeOfEthIfCtrlOfEthTrcvIndOfPCConfig()                                            EthIf_ConfigDataPtr->SizeOfEthIfCtrlOfEthTrcvIndOfPCConfig
#define EthIf_GetSizeOfEthIfCtrlOfPCConfig()                                                        EthIf_ConfigDataPtr->SizeOfEthIfCtrlOfPCConfig
#define EthIf_GetSizeOfEthIfCtrlOfPortGroupIndOfPCConfig()                                          EthIf_ConfigDataPtr->SizeOfEthIfCtrlOfPortGroupIndOfPCConfig
#define EthIf_GetSizeOfEthIfFrameRxPduOfPCConfig()                                                  EthIf_ConfigDataPtr->SizeOfEthIfFrameRxPduOfPCConfig
#define EthIf_GetSizeOfEthIfFrameRxPoolIndOfPCConfig()                                              EthIf_ConfigDataPtr->SizeOfEthIfFrameRxPoolIndOfPCConfig
#define EthIf_GetSizeOfEthIfFrameRxPoolOfPCConfig()                                                 EthIf_ConfigDataPtr->SizeOfEthIfFrameRxPoolOfPCConfig
#define EthIf_GetSizeOfEthIfFrameTxPduOfPCConfig()                                                  EthIf_ConfigDataPtr->SizeOfEthIfFrameTxPduOfPCConfig
#define EthIf_GetSizeOfEthIfFrameTxPoolsIndOfPCConfig()                                             EthIf_ConfigDataPtr->SizeOfEthIfFrameTxPoolsIndOfPCConfig
#define EthIf_GetSizeOfEthIfFrameTxPoolsOfPCConfig()                                                EthIf_ConfigDataPtr->SizeOfEthIfFrameTxPoolsOfPCConfig
#define EthIf_GetSizeOfEthIfMeasurementDataOfPCConfig()                                             EthIf_ConfigDataPtr->SizeOfEthIfMeasurementDataOfPCConfig
#define EthIf_GetSizeOfEthIfPhysCtrlCfgOfPCConfig()                                                 EthIf_ConfigDataPtr->SizeOfEthIfPhysCtrlCfgOfPCConfig
#define EthIf_GetSizeOfEthSwtDrvApiOfPCConfig()                                                     EthIf_ConfigDataPtr->SizeOfEthSwtDrvApiOfPCConfig
#define EthIf_GetSizeOfEthSwtDrvOfPCConfig()                                                        EthIf_ConfigDataPtr->SizeOfEthSwtDrvOfPCConfig
#define EthIf_GetSizeOfEthSwtIndOfPCConfig()                                                        EthIf_ConfigDataPtr->SizeOfEthSwtIndOfPCConfig
#define EthIf_GetSizeOfEthSwtOfPCConfig()                                                           EthIf_ConfigDataPtr->SizeOfEthSwtOfPCConfig
#define EthIf_GetSizeOfEthSwtPortInEthSwtContextOfPCConfig()                                        EthIf_ConfigDataPtr->SizeOfEthSwtPortInEthSwtContextOfPCConfig
#define EthIf_GetSizeOfEthSwtPortIndOfPCConfig()                                                    EthIf_ConfigDataPtr->SizeOfEthSwtPortIndOfPCConfig
#define EthIf_GetSizeOfEthSwtPortOfPCConfig()                                                       EthIf_ConfigDataPtr->SizeOfEthSwtPortOfPCConfig
#define EthIf_GetSizeOfEthTrcvDrvApiOfPCConfig()                                                    EthIf_ConfigDataPtr->SizeOfEthTrcvDrvApiOfPCConfig
#define EthIf_GetSizeOfEthTrcvOfPCConfig()                                                          EthIf_ConfigDataPtr->SizeOfEthTrcvOfPCConfig
#define EthIf_GetSizeOfExplicitBufReleaseFilterOfPCConfig()                                         EthIf_ConfigDataPtr->SizeOfExplicitBufReleaseFilterOfPCConfig
#define EthIf_GetSizeOfGatewaySrcMacBlackListOfPCConfig()                                           EthIf_ConfigDataPtr->SizeOfGatewaySrcMacBlackListOfPCConfig
#define EthIf_GetSizeOfLinkStateChgIndicationsOfPCConfig()                                          EthIf_ConfigDataPtr->SizeOfLinkStateChgIndicationsOfPCConfig
#define EthIf_GetSizeOfMirrorDestOfPCConfig()                                                       EthIf_ConfigDataPtr->SizeOfMirrorDestOfPCConfig
#define EthIf_GetSizeOfMirrorTxInfoOfPCConfig()                                                     EthIf_ConfigDataPtr->SizeOfMirrorTxInfoOfPCConfig
#define EthIf_GetSizeOfPduUserOfPCConfig()                                                          EthIf_ConfigDataPtr->SizeOfPduUserOfPCConfig
#define EthIf_GetSizeOfPhysLayerInitElemsOfPCConfig()                                               EthIf_ConfigDataPtr->SizeOfPhysLayerInitElemsOfPCConfig
#define EthIf_GetSizeOfPhysLayerModeElemsOfPCConfig()                                               EthIf_ConfigDataPtr->SizeOfPhysLayerModeElemsOfPCConfig
#define EthIf_GetSizeOfPortGroupIndOfPCConfig()                                                     EthIf_ConfigDataPtr->SizeOfPortGroupIndOfPCConfig
#define EthIf_GetSizeOfPortGroupOfPCConfig()                                                        EthIf_ConfigDataPtr->SizeOfPortGroupOfPCConfig
#define EthIf_GetSizeOfRxIndicationsIndOfPCConfig()                                                 EthIf_ConfigDataPtr->SizeOfRxIndicationsIndOfPCConfig
#define EthIf_GetSizeOfRxIndicationsOfPCConfig()                                                    EthIf_ConfigDataPtr->SizeOfRxIndicationsOfPCConfig
#define EthIf_GetSizeOfTxConfirmationsIndOfPCConfig()                                               EthIf_ConfigDataPtr->SizeOfTxConfirmationsIndOfPCConfig
#define EthIf_GetSizeOfTxConfirmationsOfPCConfig()                                                  EthIf_ConfigDataPtr->SizeOfTxConfirmationsOfPCConfig
#define EthIf_GetSizeOfTxContextOfPCConfig()                                                        EthIf_ConfigDataPtr->SizeOfTxContextOfPCConfig
#define EthIf_GetSizeOfUserOfPCConfig()                                                             EthIf_ConfigDataPtr->SizeOfUserOfPCConfig
#define EthIf_GetSizeOfWakeupMapOfPCConfig()                                                        EthIf_ConfigDataPtr->SizeOfWakeupMapOfPCConfig
#define EthIf_GetSrcMacAddrBufferOfPCConfig()                                                       EthIf_ConfigDataPtr->SrcMacAddrBufferOfPCConfig
#define EthIf_GetTxConfirmationsIndOfPCConfig()                                                     EthIf_ConfigDataPtr->TxConfirmationsIndOfPCConfig
#define EthIf_GetTxConfirmationsOfPCConfig()                                                        EthIf_ConfigDataPtr->TxConfirmationsOfPCConfig
#define EthIf_GetTxContextOfPCConfig()                                                              EthIf_ConfigDataPtr->TxContextOfPCConfig
#define EthIf_GetUserOfPCConfig()                                                                   EthIf_ConfigDataPtr->UserOfPCConfig
#define EthIf_GetWakeupMapOfPCConfig()                                                              EthIf_ConfigDataPtr->WakeupMapOfPCConfig
/**
  \}
*/

/**
  \defgroup  EthIfPCGetSizeOfDataMacros  EthIf Get Size Of Data Macros (PRE_COMPILE)
  \{
*/
#define EthIf_GetSizeOfEthCtrlInitCntOfPCConfig()                                                   EthIf_GetSizeOfEthCtrlOfPCConfig()
#define EthIf_GetSizeOfEthCtrlModeCntOfPCConfig()                                                   EthIf_GetSizeOfEthCtrlOfPCConfig()
#define EthIf_GetSizeOfEthCtrlStateOfPCConfig()                                                     EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlInitStateOfPCConfig()                                               EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlLinkCountOfPCConfig()                                               EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlLinkStateOfPCConfig()                                               EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlModeOfPCConfig()                                                    EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlRxStatsOfPCConfig()                                                 EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfEthIfCtrlTxStatsOfPCConfig()                                                 EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameRxPduStateOfPCConfig()                                             EthIf_GetSizeOfEthIfFrameRxPduOfPCConfig()
#define EthIf_GetSizeOfEthIfFrameTxPduStateOfPCConfig()                                             EthIf_GetSizeOfEthIfFrameTxPduOfPCConfig()
#define EthIf_GetSizeOfEthIfSwtPortGroupStateOfPCConfig()                                           EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfEthSwtInitCntOfPCConfig()                                                    EthIf_GetSizeOfEthSwtOfPCConfig()
#define EthIf_GetSizeOfEthSwtPortLinkStateOfPCConfig()                                              EthIf_GetSizeOfEthSwtPortOfPCConfig()
#define EthIf_GetSizeOfEthSwtPortModeCntOfPCConfig()                                                EthIf_GetSizeOfEthSwtPortOfPCConfig()
#define EthIf_GetSizeOfEthTrcvInitCntOfPCConfig()                                                   EthIf_GetSizeOfEthTrcvOfPCConfig()
#define EthIf_GetSizeOfEthTrcvLinkStateOfPCConfig()                                                 EthIf_GetSizeOfEthTrcvOfPCConfig()
#define EthIf_GetSizeOfEthTrcvModeCntOfPCConfig()                                                   EthIf_GetSizeOfEthTrcvOfPCConfig()
#define EthIf_GetSizeOfEthTrcvStateOfPCConfig()                                                     EthIf_GetSizeOfEthIfCtrlOfPCConfig()
#define EthIf_GetSizeOfPortGroupHostOrUpLinkPortRoleLinkCountOfPCConfig()                           EthIf_GetSizeOfPortGroupOfPCConfig()
#define EthIf_GetSizeOfPortGroupLaxLinkAggregationCountOfPCConfig()                                 EthIf_GetSizeOfPortGroupOfPCConfig()
#define EthIf_GetSizeOfPortGroupLinkStateOfPCConfig()                                               EthIf_GetSizeOfPortGroupOfPCConfig()
#define EthIf_GetSizeOfPortGroupModeOfPCConfig()                                                    EthIf_GetSizeOfPortGroupOfPCConfig()
#define EthIf_GetSizeOfPortGroupNoRoleLinkCountOfPCConfig()                                         EthIf_GetSizeOfPortGroupOfPCConfig()
#define EthIf_GetSizeOfPortSignalQualityResultOfPCConfig()                                          EthIf_GetSizeOfEthSwtPortOfPCConfig()
#define EthIf_GetSizeOfSignalQualityResultOfPCConfig()                                              EthIf_GetSizeOfEthTrcvOfPCConfig()
#define EthIf_GetSizeOfSrcMacAddrBufferOfPCConfig()                                                 EthIf_GetSizeOfEthCtrlOfPCConfig()
/**
  \}
*/

[!INCLUDE "../EthIf_Csl.m"!][!//
[!CALL "EthIf_EmitLcfgMacros"!][!//

# if !defined(ETHIF_UNIT_TEST)
# endif

#endif /* ETHIF_LCFG_H */

/**********************************************************************************************************************
 *  END OF FILE: EthIf_Lcfg.h
 *********************************************************************************************************************/
