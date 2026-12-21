[!INCLUDE "../EthSM_Common.m"!][!//
[!CALL "EthSM_CollectModel"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: EthSM_Cfg.h
 *            Module: EthSM
 *         Generator: Pure EB Template (Ccl_AsrSmEth 7.0.0)
 *********************************************************************************************************************/

#if !defined (ETHSM_CFG_H)
# define ETHSM_CFG_H

/**********************************************************************************************************************
 * MISRA JUSTIFICATION
 *********************************************************************************************************************/
/* PRQA S 0779 EOF */ /* MD_MSR_Rule5.2 */

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
#include "ComStack_Types.h"

/**********************************************************************************************************************
 *  GENERAL DEFINES
 *********************************************************************************************************************/
#ifndef ETHSM_DEV_ERROR_DETECT
#define ETHSM_DEV_ERROR_DETECT [!"$ethsm_dev_err_det"!]
#endif
#ifndef ETHSM_DEV_ERROR_REPORT
#define ETHSM_DEV_ERROR_REPORT [!"$ethsm_dev_err_rpt"!]
#endif
#ifndef ETHSM_USE_DUMMY_STATEMENT
#define ETHSM_USE_DUMMY_STATEMENT STD_ON /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef ETHSM_DUMMY_STATEMENT
#define ETHSM_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef ETHSM_DUMMY_STATEMENT_CONST
#define ETHSM_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef ETHSM_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define ETHSM_ATOMIC_BIT_ACCESS_IN_BITFIELD STD_OFF /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef ETHSM_ATOMIC_VARIABLE_ACCESS
#define ETHSM_ATOMIC_VARIABLE_ACCESS 32u /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef ETHSM_PROCESSOR_TONGXIN_THA6206
#define ETHSM_PROCESSOR_TONGXIN_THA6206
#endif
#ifndef ETHSM_COMP_LLVMHIGHTEC
#define ETHSM_COMP_LLVMHIGHTEC
#endif
#ifndef ETHSM_GEN_GENERATOR_MSR
#define ETHSM_GEN_GENERATOR_MSR
#endif
#ifndef ETHSM_CPUTYPE_BITORDER_LSB2MSB
#define ETHSM_CPUTYPE_BITORDER_LSB2MSB /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef ETHSM_CONFIGURATION_VARIANT_PRECOMPILE
#define ETHSM_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef ETHSM_CONFIGURATION_VARIANT_LINKTIME
#define ETHSM_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef ETHSM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define ETHSM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef ETHSM_CONFIGURATION_VARIANT
#define ETHSM_CONFIGURATION_VARIANT ETHSM_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef ETHSM_POSTBUILD_VARIANT_SUPPORT
#define ETHSM_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif


/**********************************************************************************************************************
 *  DEM EVENTS
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  SWITCH DEFINES
 *********************************************************************************************************************/
#define ETHSM_VERSION_INFO_API             [!"$ethsm_ver_info"!]

#define ETHSM_IS_LINK_DOWN_DEM_ENABLED     [!"$ethsm_link_dem_en"!]
#define ETHSM_IS_ETHIF_TIMEOUT_DEM_ENABLED [!"$ethsm_to_dem_en"!]
#define ETHSM_IS_TCPIP_ENABLED             [!"$ethsm_tcpip_en"!]
#define ETHSM_IS_VECTOR_ETHIF              [!"$ethsm_vector_ethif"!]

#define ETHSM_ENABLE_ETHIF_API_TIMEOUT     [!"$ethsm_api_timeout"!]


/**********************************************************************************************************************
 *  INTEGER DEFINES
 *********************************************************************************************************************/
#define ETHSM_MAIN_FUNCTION_PERIOD         [!"num:i($ethsm_period_ms)"!]u

/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  EthSMPCDataSwitches  EthSM Data Switches  (PRE_COMPILE)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
#define ETHSM_CHANNELCONFIG                                                                         STD_ON
#define ETHSM_COMMNETWORKHANDLEOFCHANNELCONFIG                                                      STD_ON
#define ETHSM_CONFIRMATIONTIMEOUTOFCHANNELCONFIG                                                    STD_ON
#define ETHSM_ETHIFCONTROLLEROFCHANNELCONFIG                                                        STD_ON
#define ETHSM_LINKDOWNDEMENABLEDOFCHANNELCONFIG                                                     [!"$ethsm_link_dem_en"!]
#define ETHSM_MAXRETRIESOFCHANNELCONFIG                                                             STD_ON
#define ETHSM_STACKTYPEOFCHANNELCONFIG                                                              STD_ON
#define ETHSM_TIMEOUTDEMENABLEDOFCHANNELCONFIG                                                      [!"$ethsm_to_dem_en"!]
#define ETHSM_FINALMAGICNUMBER                                                                      STD_OFF
#define ETHSM_INITDATAHASHCODE                                                                      STD_OFF
#define ETHSM_INITIALIZED                                                                           STD_ON
#define ETHSM_LASTREPORTEDSTATE                                                                     STD_ON
#define ETHSM_MODE                                                                                  STD_ON
#define ETHSM_NETIDXBYCOMMNETWHND                                                                   STD_ON
#define ETHSM_NETIDXBYETHIFCTRLIDX                                                                  STD_ON
#define ETHSM_REQUESTEDMODE                                                                         STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_RETRIESLEFT                                                                           STD_ON
#define ETHSM_RETRYTIMER                                                                            STD_ON
[!ENDIF!][!//
#define ETHSM_SIZEOFCHANNELCONFIG                                                                   STD_ON
#define ETHSM_SIZEOFLASTREPORTEDSTATE                                                               STD_ON
#define ETHSM_SIZEOFMODE                                                                            STD_ON
#define ETHSM_SIZEOFNETIDXBYCOMMNETWHND                                                             STD_ON
#define ETHSM_SIZEOFNETIDXBYETHIFCTRLIDX                                                            STD_ON
#define ETHSM_SIZEOFREQUESTEDMODE                                                                   STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_SIZEOFRETRIESLEFT                                                                     STD_ON
#define ETHSM_SIZEOFRETRYTIMER                                                                      STD_ON
[!ENDIF!][!//
#define ETHSM_SIZEOFSTATE                                                                           STD_ON
#define ETHSM_SIZEOFTCPIPSTATE                                                                      STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_SIZEOFTIMEOUTOCCURED                                                                  STD_ON
[!ENDIF!][!//
#define ETHSM_SIZEOFTRCVLINKSTATE                                                                   STD_ON
#define ETHSM_STATE                                                                                 STD_ON
#define ETHSM_TCPIPSTATE                                                                            STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_TIMEOUTOCCURED                                                                        STD_ON
[!ENDIF!][!//
#define ETHSM_TRCVLINKSTATE                                                                         STD_ON
#define ETHSM_PCCONFIG                                                                              STD_ON
#define ETHSM_CHANNELCONFIGOFPCCONFIG                                                               STD_ON
#define ETHSM_FINALMAGICNUMBEROFPCCONFIG                                                            STD_OFF
#define ETHSM_INITDATAHASHCODEOFPCCONFIG                                                            STD_OFF
#define ETHSM_INITIALIZEDOFPCCONFIG                                                                 STD_ON
#define ETHSM_LASTREPORTEDSTATEOFPCCONFIG                                                           STD_ON
#define ETHSM_MODEOFPCCONFIG                                                                        STD_ON
#define ETHSM_NETIDXBYCOMMNETWHNDOFPCCONFIG                                                         STD_ON
#define ETHSM_NETIDXBYETHIFCTRLIDXOFPCCONFIG                                                        STD_ON
#define ETHSM_REQUESTEDMODEOFPCCONFIG                                                               STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_RETRIESLEFTOFPCCONFIG                                                                 STD_ON
#define ETHSM_RETRYTIMEROFPCCONFIG                                                                  STD_ON
[!ENDIF!][!//
#define ETHSM_SIZEOFCHANNELCONFIGOFPCCONFIG                                                         STD_ON
#define ETHSM_SIZEOFLASTREPORTEDSTATEOFPCCONFIG                                                     STD_ON
#define ETHSM_SIZEOFMODEOFPCCONFIG                                                                  STD_ON
#define ETHSM_SIZEOFNETIDXBYCOMMNETWHNDOFPCCONFIG                                                   STD_ON
#define ETHSM_SIZEOFNETIDXBYETHIFCTRLIDXOFPCCONFIG                                                  STD_ON
#define ETHSM_SIZEOFREQUESTEDMODEOFPCCONFIG                                                         STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_SIZEOFRETRIESLEFTOFPCCONFIG                                                           STD_ON
#define ETHSM_SIZEOFRETRYTIMEROFPCCONFIG                                                            STD_ON
[!ENDIF!][!//
#define ETHSM_SIZEOFSTATEOFPCCONFIG                                                                 STD_ON
#define ETHSM_SIZEOFTCPIPSTATEOFPCCONFIG                                                            STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_SIZEOFTIMEOUTOCCUREDOFPCCONFIG                                                        STD_ON
[!ENDIF!][!//
#define ETHSM_SIZEOFTRCVLINKSTATEOFPCCONFIG                                                         STD_ON
#define ETHSM_STATEOFPCCONFIG                                                                       STD_ON
#define ETHSM_TCPIPSTATEOFPCCONFIG                                                                  STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_TIMEOUTOCCUREDOFPCCONFIG                                                              STD_ON
[!ENDIF!][!//
#define ETHSM_TRCVLINKSTATEOFPCCONFIG                                                               STD_ON
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCMinNumericValueDefines  EthSM Min Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the minimum value in numerical based data.
  \{
*/ 
#define ETHSM_MIN_LASTREPORTEDSTATE                                                                 0u
#define ETHSM_MIN_MODE                                                                              0u
#define ETHSM_MIN_REQUESTEDMODE                                                                     0u
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_MIN_RETRIESLEFT                                                                       0u
#define ETHSM_MIN_RETRYTIMER                                                                        0u
[!ENDIF!][!//
#define ETHSM_MIN_STATE                                                                             0u
#define ETHSM_MIN_TCPIPSTATE                                                                        0u
#define ETHSM_MIN_TRCVLINKSTATE                                                                     0u
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCMaxNumericValueDefines  EthSM Max Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the maximum value in numerical based data.
  \{
*/ 
#define ETHSM_MAX_LASTREPORTEDSTATE                                                                 255u
#define ETHSM_MAX_MODE                                                                              255u
#define ETHSM_MAX_REQUESTEDMODE                                                                     255u
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_MAX_RETRIESLEFT                                                                       255u
#define ETHSM_MAX_RETRYTIMER                                                                        65535u
[!ENDIF!][!//
#define ETHSM_MAX_STATE                                                                             255u
#define ETHSM_MAX_TCPIPSTATE                                                                        255u
#define ETHSM_MAX_TRCVLINKSTATE                                                                     255u
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCNoReferenceDefines  EthSM No Reference Defines (PRE_COMPILE)
  \brief  These defines are used to indicate unused indexes in data relations.
  \{
*/ 
#define ETHSM_NO_NETIDXBYCOMMNETWHND                                                                255u
#define ETHSM_NO_NETIDXBYETHIFCTRLIDX                                                               255u
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCIsReducedToDefineDefines  EthSM Is Reduced To Define Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/ 
#define ETHSM_ISDEF_COMMNETWORKHANDLEOFCHANNELCONFIG                                                [!IF "$ethsm_eq_comm = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define ETHSM_ISDEF_CONFIRMATIONTIMEOUTOFCHANNELCONFIG                                              [!IF "$ethsm_eq_to = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define ETHSM_ISDEF_ETHIFCONTROLLEROFCHANNELCONFIG                                                  [!IF "$ethsm_eq_ctrl = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!IF "$ethsm_link_dem_en = 'STD_ON'"!][!//
#define ETHSM_ISDEF_LINKDOWNDEMENABLEDOFCHANNELCONFIG                                               [!IF "$ethsm_eq_ldem = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!ENDIF!][!//
#define ETHSM_ISDEF_MAXRETRIESOFCHANNELCONFIG                                                       [!IF "$ethsm_eq_ret = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define ETHSM_ISDEF_STACKTYPEOFCHANNELCONFIG                                                        [!IF "$ethsm_eq_stk = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!IF "$ethsm_to_dem_en = 'STD_ON'"!][!//
#define ETHSM_ISDEF_TIMEOUTDEMENABLEDOFCHANNELCONFIG                                                [!IF "$ethsm_eq_tdem = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
[!ENDIF!][!//
#define ETHSM_ISDEF_NETIDXBYCOMMNETWHND                                                             [!IF "$ethsm_eq_comm_idx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define ETHSM_ISDEF_NETIDXBYETHIFCTRLIDX                                                            [!IF "$ethsm_eq_ethif_idx = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!]
#define ETHSM_ISDEF_CHANNELCONFIGOFPCCONFIG                                                         STD_ON
#define ETHSM_ISDEF_INITIALIZEDOFPCCONFIG                                                           STD_ON
#define ETHSM_ISDEF_LASTREPORTEDSTATEOFPCCONFIG                                                     STD_ON
#define ETHSM_ISDEF_MODEOFPCCONFIG                                                                  STD_ON
#define ETHSM_ISDEF_NETIDXBYCOMMNETWHNDOFPCCONFIG                                                   STD_ON
#define ETHSM_ISDEF_NETIDXBYETHIFCTRLIDXOFPCCONFIG                                                  STD_ON
#define ETHSM_ISDEF_REQUESTEDMODEOFPCCONFIG                                                         STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_ISDEF_RETRIESLEFTOFPCCONFIG                                                           STD_ON
#define ETHSM_ISDEF_RETRYTIMEROFPCCONFIG                                                            STD_ON
[!ENDIF!][!//
#define ETHSM_ISDEF_STATEOFPCCONFIG                                                                 STD_ON
#define ETHSM_ISDEF_TCPIPSTATEOFPCCONFIG                                                            STD_ON
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_ISDEF_TIMEOUTOCCUREDOFPCCONFIG                                                        STD_ON
[!ENDIF!][!//
#define ETHSM_ISDEF_TRCVLINKSTATEOFPCCONFIG                                                         STD_ON
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCEqualsAlwaysToDefines  EthSM Equals Always To Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define contains the always equals value.
  \{
*/ 
#define ETHSM_EQ2_COMMNETWORKHANDLEOFCHANNELCONFIG                                                  [!IF "$ethsm_eq_comm = 'true'"!][!"$ethsm_first_comm"!][!ENDIF!]
#define ETHSM_EQ2_CONFIRMATIONTIMEOUTOFCHANNELCONFIG                                                [!IF "$ethsm_eq_to = 'true'"!][!"$ethsm_first_to"!][!ENDIF!]
#define ETHSM_EQ2_ETHIFCONTROLLEROFCHANNELCONFIG                                                    [!IF "$ethsm_eq_ctrl = 'true'"!][!"$ethsm_first_ctrl"!][!ENDIF!]
[!IF "$ethsm_link_dem_en = 'STD_ON'"!][!//
#define ETHSM_EQ2_LINKDOWNDEMENABLEDOFCHANNELCONFIG                                                 [!IF "$ethsm_eq_ldem = 'true'"!][!"$ethsm_first_ldem"!][!ENDIF!]
[!ENDIF!][!//
#define ETHSM_EQ2_MAXRETRIESOFCHANNELCONFIG                                                         [!IF "$ethsm_eq_ret = 'true'"!][!"$ethsm_first_ret"!][!ENDIF!]
#define ETHSM_EQ2_STACKTYPEOFCHANNELCONFIG                                                          [!IF "$ethsm_eq_stk = 'true'"!][!"$ethsm_first_stk"!][!ENDIF!]
[!IF "$ethsm_to_dem_en = 'STD_ON'"!][!//
#define ETHSM_EQ2_TIMEOUTDEMENABLEDOFCHANNELCONFIG                                                  [!IF "$ethsm_eq_tdem = 'true'"!][!"$ethsm_first_tdem"!][!ENDIF!]
[!ENDIF!][!//
#define ETHSM_EQ2_NETIDXBYCOMMNETWHND                                                               [!IF "$ethsm_eq_comm_idx = 'true'"!][!"$ethsm_first_comm_idx"!][!ENDIF!]
#define ETHSM_EQ2_NETIDXBYETHIFCTRLIDX                                                              [!IF "$ethsm_eq_ethif_idx = 'true'"!][!"$ethsm_first_ethif_idx"!][!ENDIF!]
#define ETHSM_EQ2_CHANNELCONFIGOFPCCONFIG                                                           EthSM_ChannelConfig
#define ETHSM_EQ2_INITIALIZEDOFPCCONFIG                                                             (&(EthSM_Initialized))
#define ETHSM_EQ2_LASTREPORTEDSTATEOFPCCONFIG                                                       EthSM_LastReportedState.raw
#define ETHSM_EQ2_MODEOFPCCONFIG                                                                    EthSM_Mode.raw
#define ETHSM_EQ2_NETIDXBYCOMMNETWHNDOFPCCONFIG                                                     EthSM_NetIdxByComMNetwHnd
#define ETHSM_EQ2_NETIDXBYETHIFCTRLIDXOFPCCONFIG                                                    EthSM_NetIdxByEthIfCtrlIdx
#define ETHSM_EQ2_REQUESTEDMODEOFPCCONFIG                                                           EthSM_RequestedMode.raw
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_EQ2_RETRIESLEFTOFPCCONFIG                                                             EthSM_RetriesLeft.raw
#define ETHSM_EQ2_RETRYTIMEROFPCCONFIG                                                              EthSM_RetryTimer.raw
[!ENDIF!][!//
#define ETHSM_EQ2_STATEOFPCCONFIG                                                                   EthSM_State.raw
#define ETHSM_EQ2_TCPIPSTATEOFPCCONFIG                                                              EthSM_TcpIpState.raw
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_EQ2_TIMEOUTOCCUREDOFPCCONFIG                                                          EthSM_TimeoutOccured.raw
[!ENDIF!][!//
#define ETHSM_EQ2_TRCVLINKSTATEOFPCCONFIG                                                           EthSM_TrcvLinkState.raw
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCSymbolicInitializationPointers  EthSM Symbolic Initialization Pointers (PRE_COMPILE)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/ 
#define EthSM_Config_Ptr                                                                            NULL_PTR  /**< symbolic identifier which shall be used to initialize 'EthSM' */
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCInitializationSymbols  EthSM Initialization Symbols (PRE_COMPILE)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/ 
#define EthSM_Config                                                                                NULL_PTR  /**< symbolic identifier which could be used to initialize 'EthSM */
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCGeneral  EthSM General (PRE_COMPILE)
  \brief  General constant defines not associated with a group of defines.
  \{
*/ 
#define ETHSM_CHECK_INIT_POINTER                                                                    STD_OFF
#define ETHSM_FINAL_MAGIC_NUMBER                                                                    0x8F1Eu
#define ETHSM_INDIVIDUAL_POSTBUILD                                                                  STD_OFF
#define ETHSM_INIT_DATA                                                                             ETHSM_CONST
#define ETHSM_INIT_DATA_HASH_CODE                                                                   -2061256265
#define ETHSM_USE_ECUM_BSW_ERROR_HOOK                                                               STD_OFF
#define ETHSM_USE_INIT_POINTER                                                                      STD_OFF
/** 
  \}
*/ 



/**********************************************************************************************************************
  GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/** 
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to read and write CONST or VAR data.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/** 
  \defgroup  EthSMPCGetConstantDuplicatedRootDataMacros  EthSM Get Constant Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated by constance root data elements.
  \{
*/ 
#define EthSM_GetChannelConfigOfPCConfig()                                                          EthSM_ChannelConfig
#define EthSM_GetInitializedOfPCConfig()                                                            (&(EthSM_Initialized))
#define EthSM_GetLastReportedStateOfPCConfig()                                                      EthSM_LastReportedState.raw
#define EthSM_GetModeOfPCConfig()                                                                   EthSM_Mode.raw
#define EthSM_GetNetIdxByComMNetwHndOfPCConfig()                                                    EthSM_NetIdxByComMNetwHnd
#define EthSM_GetNetIdxByEthIfCtrlIdxOfPCConfig()                                                   EthSM_NetIdxByEthIfCtrlIdx
#define EthSM_GetRequestedModeOfPCConfig()                                                          EthSM_RequestedMode.raw
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_GetRetriesLeftOfPCConfig()                                                            EthSM_RetriesLeft.raw
#define EthSM_GetRetryTimerOfPCConfig()                                                             EthSM_RetryTimer.raw
[!ENDIF!][!//
#define EthSM_GetSizeOfChannelConfigOfPCConfig()                                                    [!"num:i($ethsm_net_cnt)"!]u
#define EthSM_GetSizeOfNetIdxByComMNetwHndOfPCConfig()                                              [!"num:i($ethsm_comm_cnt)"!]u
#define EthSM_GetSizeOfNetIdxByEthIfCtrlIdxOfPCConfig()                                             [!"num:i($ethsm_ethif_cnt)"!]u
#define EthSM_GetStateOfPCConfig()                                                                  EthSM_State.raw
#define EthSM_GetTcpIpStateOfPCConfig()                                                             EthSM_TcpIpState.raw
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_GetTimeoutOccuredOfPCConfig()                                                         EthSM_TimeoutOccured.raw
[!ENDIF!][!//
#define EthSM_GetTrcvLinkStateOfPCConfig()                                                          EthSM_TrcvLinkState.raw
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCGetDuplicatedRootDataMacros  EthSM Get Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated root data elements.
  \{
*/ 
#define EthSM_GetSizeOfLastReportedStateOfPCConfig()                                                EthSM_GetSizeOfChannelConfigOfPCConfig()
#define EthSM_GetSizeOfModeOfPCConfig()                                                             EthSM_GetSizeOfChannelConfigOfPCConfig()
#define EthSM_GetSizeOfRequestedModeOfPCConfig()                                                    EthSM_GetSizeOfChannelConfigOfPCConfig()
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_GetSizeOfRetriesLeftOfPCConfig()                                                      EthSM_GetSizeOfChannelConfigOfPCConfig()
#define EthSM_GetSizeOfRetryTimerOfPCConfig()                                                       EthSM_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
#define EthSM_GetSizeOfStateOfPCConfig()                                                            EthSM_GetSizeOfChannelConfigOfPCConfig()
#define EthSM_GetSizeOfTcpIpStateOfPCConfig()                                                       EthSM_GetSizeOfChannelConfigOfPCConfig()
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_GetSizeOfTimeoutOccuredOfPCConfig()                                                   EthSM_GetSizeOfChannelConfigOfPCConfig()
[!ENDIF!][!//
#define EthSM_GetSizeOfTrcvLinkStateOfPCConfig()                                                    EthSM_GetSizeOfChannelConfigOfPCConfig()
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCGetDataMacros  EthSM Get Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read CONST and VAR data.
  \{
*/ 
[!IF "$ethsm_eq_comm = 'false'"!][!//
#define EthSM_GetComMNetworkHandleOfChannelConfig(Index)                                            (EthSM_GetChannelConfigOfPCConfig()[(Index)].ComMNetworkHandleOfChannelConfig)
[!ENDIF!][!//
[!IF "$ethsm_eq_to = 'false'"!][!//
#define EthSM_GetConfirmationTimeoutOfChannelConfig(Index)                                          (EthSM_GetChannelConfigOfPCConfig()[(Index)].ConfirmationTimeoutOfChannelConfig)
[!ENDIF!][!//
[!IF "$ethsm_eq_ctrl = 'false'"!][!//
#define EthSM_GetEthIfControllerOfChannelConfig(Index)                                              (EthSM_GetChannelConfigOfPCConfig()[(Index)].EthIfControllerOfChannelConfig)
[!ENDIF!][!//
[!IF "$ethsm_link_dem_en = 'STD_ON' and $ethsm_eq_ldem = 'false'"!][!//
#define EthSM_GetLinkDownDemEnabledOfChannelConfig(Index)                                           (EthSM_GetChannelConfigOfPCConfig()[(Index)].LinkDownDemEnabledOfChannelConfig)
[!ENDIF!][!//
[!IF "$ethsm_eq_ret = 'false'"!][!//
#define EthSM_GetMaxRetriesOfChannelConfig(Index)                                                   (EthSM_GetChannelConfigOfPCConfig()[(Index)].MaxRetriesOfChannelConfig)
[!ENDIF!][!//
[!IF "$ethsm_eq_stk = 'false'"!][!//
#define EthSM_GetStackTypeOfChannelConfig(Index)                                                    (EthSM_GetChannelConfigOfPCConfig()[(Index)].StackTypeOfChannelConfig)
[!ENDIF!][!//
[!IF "$ethsm_to_dem_en = 'STD_ON' and $ethsm_eq_tdem = 'false'"!][!//
#define EthSM_GetTimeoutDemEnabledOfChannelConfig(Index)                                            (EthSM_GetChannelConfigOfPCConfig()[(Index)].TimeoutDemEnabledOfChannelConfig)
[!ENDIF!][!//
#define EthSM_IsInitialized()                                                                       (((*(EthSM_GetInitializedOfPCConfig()))) != FALSE)
#define EthSM_GetLastReportedState(Index)                                                           (EthSM_GetLastReportedStateOfPCConfig()[(Index)])
#define EthSM_GetMode(Index)                                                                        (EthSM_GetModeOfPCConfig()[(Index)])
[!IF "$ethsm_eq_comm_idx = 'false'"!][!//
#define EthSM_GetNetIdxByComMNetwHnd(Index)                                                         (EthSM_GetNetIdxByComMNetwHndOfPCConfig()[(Index)])
[!ENDIF!][!//
[!IF "$ethsm_eq_ethif_idx = 'false'"!][!//
#define EthSM_GetNetIdxByEthIfCtrlIdx(Index)                                                        (EthSM_GetNetIdxByEthIfCtrlIdxOfPCConfig()[(Index)])
[!ENDIF!][!//
#define EthSM_GetRequestedMode(Index)                                                               (EthSM_GetRequestedModeOfPCConfig()[(Index)])
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_GetRetriesLeft(Index)                                                                 (EthSM_GetRetriesLeftOfPCConfig()[(Index)])
#define EthSM_GetRetryTimer(Index)                                                                  (EthSM_GetRetryTimerOfPCConfig()[(Index)])
[!ENDIF!][!//
#define EthSM_GetState(Index)                                                                       (EthSM_GetStateOfPCConfig()[(Index)])
#define EthSM_GetTcpIpState(Index)                                                                  (EthSM_GetTcpIpStateOfPCConfig()[(Index)])
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_IsTimeoutOccured(Index)                                                               ((EthSM_GetTimeoutOccuredOfPCConfig()[(Index)]) != FALSE)
[!ENDIF!][!//
#define EthSM_GetTrcvLinkState(Index)                                                               (EthSM_GetTrcvLinkStateOfPCConfig()[(Index)])
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCGetDeduplicatedDataMacros  EthSM Get Deduplicated Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated data elements.
  \{
*/ 
[!IF "$ethsm_eq_comm = 'true'"!][!//
#define EthSM_GetComMNetworkHandleOfChannelConfig(Index)                                            [!"$ethsm_first_comm"!]
[!ENDIF!][!//
[!IF "$ethsm_eq_to = 'true'"!][!//
#define EthSM_GetConfirmationTimeoutOfChannelConfig(Index)                                          [!"$ethsm_first_to"!]
[!ENDIF!][!//
[!IF "$ethsm_eq_ctrl = 'true'"!][!//
#define EthSM_GetEthIfControllerOfChannelConfig(Index)                                              [!"$ethsm_first_ctrl"!]
[!ENDIF!][!//
[!IF "$ethsm_link_dem_en = 'STD_ON' and $ethsm_eq_ldem = 'true'"!][!//
#define EthSM_GetLinkDownDemEnabledOfChannelConfig(Index)                                           [!"$ethsm_first_ldem"!]
[!ENDIF!][!//
[!IF "$ethsm_eq_ret = 'true'"!][!//
#define EthSM_GetMaxRetriesOfChannelConfig(Index)                                                   [!"$ethsm_first_ret"!]
[!ENDIF!][!//
[!IF "$ethsm_eq_stk = 'true'"!][!//
#define EthSM_GetStackTypeOfChannelConfig(Index)                                                    [!"$ethsm_first_stk"!]
[!ENDIF!][!//
[!IF "$ethsm_to_dem_en = 'STD_ON' and $ethsm_eq_tdem = 'true'"!][!//
#define EthSM_GetTimeoutDemEnabledOfChannelConfig(Index)                                            [!"$ethsm_first_tdem"!]
[!ENDIF!][!//
[!IF "$ethsm_eq_comm_idx = 'true'"!][!//
#define EthSM_GetNetIdxByComMNetwHnd(Index)                                                         [!"$ethsm_first_comm_idx"!]
[!ENDIF!][!//
[!IF "$ethsm_eq_ethif_idx = 'true'"!][!//
#define EthSM_GetNetIdxByEthIfCtrlIdx(Index)                                                        [!"$ethsm_first_ethif_idx"!]
[!ENDIF!][!//
#define EthSM_GetSizeOfChannelConfig()                                                              EthSM_GetSizeOfChannelConfigOfPCConfig()
#define EthSM_GetSizeOfLastReportedState()                                                          EthSM_GetSizeOfLastReportedStateOfPCConfig()
#define EthSM_GetSizeOfMode()                                                                       EthSM_GetSizeOfModeOfPCConfig()
#define EthSM_GetSizeOfNetIdxByComMNetwHnd()                                                        EthSM_GetSizeOfNetIdxByComMNetwHndOfPCConfig()
#define EthSM_GetSizeOfNetIdxByEthIfCtrlIdx()                                                       EthSM_GetSizeOfNetIdxByEthIfCtrlIdxOfPCConfig()
#define EthSM_GetSizeOfRequestedMode()                                                              EthSM_GetSizeOfRequestedModeOfPCConfig()
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_GetSizeOfRetriesLeft()                                                                EthSM_GetSizeOfRetriesLeftOfPCConfig()
#define EthSM_GetSizeOfRetryTimer()                                                                 EthSM_GetSizeOfRetryTimerOfPCConfig()
[!ENDIF!][!//
#define EthSM_GetSizeOfState()                                                                      EthSM_GetSizeOfStateOfPCConfig()
#define EthSM_GetSizeOfTcpIpState()                                                                 EthSM_GetSizeOfTcpIpStateOfPCConfig()
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_GetSizeOfTimeoutOccured()                                                             EthSM_GetSizeOfTimeoutOccuredOfPCConfig()
[!ENDIF!][!//
#define EthSM_GetSizeOfTrcvLinkState()                                                              EthSM_GetSizeOfTrcvLinkStateOfPCConfig()
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCSetDataMacros  EthSM Set Data Macros (PRE_COMPILE)
  \brief  These macros can be used to write data.
  \{
*/ 
#define EthSM_SetInitialized(Value)                                                                 (*(EthSM_GetInitializedOfPCConfig())) = (Value)
#define EthSM_SetLastReportedState(Index, Value)                                                    EthSM_GetLastReportedStateOfPCConfig()[(Index)] = (Value)
#define EthSM_SetMode(Index, Value)                                                                 EthSM_GetModeOfPCConfig()[(Index)] = (Value)
#define EthSM_SetRequestedMode(Index, Value)                                                        EthSM_GetRequestedModeOfPCConfig()[(Index)] = (Value)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_SetRetriesLeft(Index, Value)                                                          EthSM_GetRetriesLeftOfPCConfig()[(Index)] = (Value)
#define EthSM_SetRetryTimer(Index, Value)                                                           EthSM_GetRetryTimerOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
#define EthSM_SetState(Index, Value)                                                                EthSM_GetStateOfPCConfig()[(Index)] = (Value)
#define EthSM_SetTcpIpState(Index, Value)                                                           EthSM_GetTcpIpStateOfPCConfig()[(Index)] = (Value)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_SetTimeoutOccured(Index, Value)                                                       EthSM_GetTimeoutOccuredOfPCConfig()[(Index)] = (Value)
[!ENDIF!][!//
#define EthSM_SetTrcvLinkState(Index, Value)                                                        EthSM_GetTrcvLinkStateOfPCConfig()[(Index)] = (Value)
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCHasMacros  EthSM Has Macros (PRE_COMPILE)
  \brief  These macros can be used to detect at runtime a deactivated piece of information. TRUE in the CONFIGURATION_VARIANT PRE-COMPILE, TRUE or FALSE in the CONFIGURATION_VARIANT POST-BUILD.
  \{
*/ 
#define EthSM_HasChannelConfig()                                                                    (TRUE != FALSE)
#define EthSM_HasComMNetworkHandleOfChannelConfig()                                                 (TRUE != FALSE)
#define EthSM_HasConfirmationTimeoutOfChannelConfig()                                               (TRUE != FALSE)
#define EthSM_HasEthIfControllerOfChannelConfig()                                                   (TRUE != FALSE)
[!IF "$ethsm_link_dem_en = 'STD_ON'"!][!//
#define EthSM_HasLinkDownDemEnabledOfChannelConfig()                                                (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasMaxRetriesOfChannelConfig()                                                        (TRUE != FALSE)
#define EthSM_HasStackTypeOfChannelConfig()                                                         (TRUE != FALSE)
[!IF "$ethsm_to_dem_en = 'STD_ON'"!][!//
#define EthSM_HasTimeoutDemEnabledOfChannelConfig()                                                 (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasInitialized()                                                                      (TRUE != FALSE)
#define EthSM_HasLastReportedState()                                                                (TRUE != FALSE)
#define EthSM_HasMode()                                                                             (TRUE != FALSE)
#define EthSM_HasNetIdxByComMNetwHnd()                                                              (TRUE != FALSE)
#define EthSM_HasNetIdxByEthIfCtrlIdx()                                                             (TRUE != FALSE)
#define EthSM_HasRequestedMode()                                                                    (TRUE != FALSE)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_HasRetriesLeft()                                                                      (TRUE != FALSE)
#define EthSM_HasRetryTimer()                                                                       (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasSizeOfChannelConfig()                                                              (TRUE != FALSE)
#define EthSM_HasSizeOfLastReportedState()                                                          (TRUE != FALSE)
#define EthSM_HasSizeOfMode()                                                                       (TRUE != FALSE)
#define EthSM_HasSizeOfNetIdxByComMNetwHnd()                                                        (TRUE != FALSE)
#define EthSM_HasSizeOfNetIdxByEthIfCtrlIdx()                                                       (TRUE != FALSE)
#define EthSM_HasSizeOfRequestedMode()                                                              (TRUE != FALSE)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_HasSizeOfRetriesLeft()                                                                (TRUE != FALSE)
#define EthSM_HasSizeOfRetryTimer()                                                                 (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasSizeOfState()                                                                      (TRUE != FALSE)
#define EthSM_HasSizeOfTcpIpState()                                                                 (TRUE != FALSE)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_HasSizeOfTimeoutOccured()                                                             (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasSizeOfTrcvLinkState()                                                              (TRUE != FALSE)
#define EthSM_HasState()                                                                            (TRUE != FALSE)
#define EthSM_HasTcpIpState()                                                                       (TRUE != FALSE)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_HasTimeoutOccured()                                                                   (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasTrcvLinkState()                                                                    (TRUE != FALSE)
#define EthSM_HasPCConfig()                                                                         (TRUE != FALSE)
#define EthSM_HasChannelConfigOfPCConfig()                                                          (TRUE != FALSE)
#define EthSM_HasInitializedOfPCConfig()                                                            (TRUE != FALSE)
#define EthSM_HasLastReportedStateOfPCConfig()                                                      (TRUE != FALSE)
#define EthSM_HasModeOfPCConfig()                                                                   (TRUE != FALSE)
#define EthSM_HasNetIdxByComMNetwHndOfPCConfig()                                                    (TRUE != FALSE)
#define EthSM_HasNetIdxByEthIfCtrlIdxOfPCConfig()                                                   (TRUE != FALSE)
#define EthSM_HasRequestedModeOfPCConfig()                                                          (TRUE != FALSE)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_HasRetriesLeftOfPCConfig()                                                            (TRUE != FALSE)
#define EthSM_HasRetryTimerOfPCConfig()                                                             (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasSizeOfChannelConfigOfPCConfig()                                                    (TRUE != FALSE)
#define EthSM_HasSizeOfLastReportedStateOfPCConfig()                                                (TRUE != FALSE)
#define EthSM_HasSizeOfModeOfPCConfig()                                                             (TRUE != FALSE)
#define EthSM_HasSizeOfNetIdxByComMNetwHndOfPCConfig()                                              (TRUE != FALSE)
#define EthSM_HasSizeOfNetIdxByEthIfCtrlIdxOfPCConfig()                                             (TRUE != FALSE)
#define EthSM_HasSizeOfRequestedModeOfPCConfig()                                                    (TRUE != FALSE)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_HasSizeOfRetriesLeftOfPCConfig()                                                      (TRUE != FALSE)
#define EthSM_HasSizeOfRetryTimerOfPCConfig()                                                       (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasSizeOfStateOfPCConfig()                                                            (TRUE != FALSE)
#define EthSM_HasSizeOfTcpIpStateOfPCConfig()                                                       (TRUE != FALSE)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_HasSizeOfTimeoutOccuredOfPCConfig()                                                   (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasSizeOfTrcvLinkStateOfPCConfig()                                                    (TRUE != FALSE)
#define EthSM_HasStateOfPCConfig()                                                                  (TRUE != FALSE)
#define EthSM_HasTcpIpStateOfPCConfig()                                                             (TRUE != FALSE)
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_HasTimeoutOccuredOfPCConfig()                                                         (TRUE != FALSE)
[!ENDIF!][!//
#define EthSM_HasTrcvLinkStateOfPCConfig()                                                          (TRUE != FALSE)
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCIncrementDataMacros  EthSM Increment Data Macros (PRE_COMPILE)
  \brief  These macros can be used to increment VAR data with numerical nature.
  \{
*/ 
#define EthSM_IncLastReportedState(Index)                                                           EthSM_GetLastReportedState(Index)++
#define EthSM_IncMode(Index)                                                                        EthSM_GetMode(Index)++
#define EthSM_IncRequestedMode(Index)                                                               EthSM_GetRequestedMode(Index)++
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_IncRetriesLeft(Index)                                                                 EthSM_GetRetriesLeft(Index)++
#define EthSM_IncRetryTimer(Index)                                                                  EthSM_GetRetryTimer(Index)++
[!ENDIF!][!//
#define EthSM_IncState(Index)                                                                       EthSM_GetState(Index)++
#define EthSM_IncTcpIpState(Index)                                                                  EthSM_GetTcpIpState(Index)++
#define EthSM_IncTrcvLinkState(Index)                                                               EthSM_GetTrcvLinkState(Index)++
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCDecrementDataMacros  EthSM Decrement Data Macros (PRE_COMPILE)
  \brief  These macros can be used to decrement VAR data with numerical nature.
  \{
*/ 
#define EthSM_DecLastReportedState(Index)                                                           EthSM_GetLastReportedState(Index)--
#define EthSM_DecMode(Index)                                                                        EthSM_GetMode(Index)--
#define EthSM_DecRequestedMode(Index)                                                               EthSM_GetRequestedMode(Index)--
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_DecRetriesLeft(Index)                                                                 EthSM_GetRetriesLeft(Index)--
#define EthSM_DecRetryTimer(Index)                                                                  EthSM_GetRetryTimer(Index)--
[!ENDIF!][!//
#define EthSM_DecState(Index)                                                                       EthSM_GetState(Index)--
#define EthSM_DecTcpIpState(Index)                                                                  EthSM_GetTcpIpState(Index)--
#define EthSM_DecTrcvLinkState(Index)                                                               EthSM_GetTrcvLinkState(Index)--
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCAddDataMacros  EthSM Add Data Macros (PRE_COMPILE)
  \brief  These macros can be used to add VAR data with numerical nature.
  \{
*/ 
#define EthSM_AddLastReportedState(Index, Value)                                                    EthSM_SetLastReportedState(Index, (EthSM_GetLastReportedState(Index) + Value))
#define EthSM_AddMode(Index, Value)                                                                 EthSM_SetMode(Index, (EthSM_GetMode(Index) + Value))
#define EthSM_AddRequestedMode(Index, Value)                                                        EthSM_SetRequestedMode(Index, (EthSM_GetRequestedMode(Index) + Value))
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_AddRetriesLeft(Index, Value)                                                          EthSM_SetRetriesLeft(Index, (EthSM_GetRetriesLeft(Index) + Value))
#define EthSM_AddRetryTimer(Index, Value)                                                           EthSM_SetRetryTimer(Index, (EthSM_GetRetryTimer(Index) + Value))
[!ENDIF!][!//
#define EthSM_AddState(Index, Value)                                                                EthSM_SetState(Index, (EthSM_GetState(Index) + Value))
#define EthSM_AddTcpIpState(Index, Value)                                                           EthSM_SetTcpIpState(Index, (EthSM_GetTcpIpState(Index) + Value))
#define EthSM_AddTrcvLinkState(Index, Value)                                                        EthSM_SetTrcvLinkState(Index, (EthSM_GetTrcvLinkState(Index) + Value))
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCSubstractDataMacros  EthSM Substract Data Macros (PRE_COMPILE)
  \brief  These macros can be used to substract VAR data with numerical nature.
  \{
*/ 
#define EthSM_SubLastReportedState(Index, Value)                                                    EthSM_SetLastReportedState(Index, (EthSM_GetLastReportedState(Index) - Value))
#define EthSM_SubMode(Index, Value)                                                                 EthSM_SetMode(Index, (EthSM_GetMode(Index) - Value))
#define EthSM_SubRequestedMode(Index, Value)                                                        EthSM_SetRequestedMode(Index, (EthSM_GetRequestedMode(Index) - Value))
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define EthSM_SubRetriesLeft(Index, Value)                                                          EthSM_SetRetriesLeft(Index, (EthSM_GetRetriesLeft(Index) - Value))
#define EthSM_SubRetryTimer(Index, Value)                                                           EthSM_SetRetryTimer(Index, (EthSM_GetRetryTimer(Index) - Value))
[!ENDIF!][!//
#define EthSM_SubState(Index, Value)                                                                EthSM_SetState(Index, (EthSM_GetState(Index) - Value))
#define EthSM_SubTcpIpState(Index, Value)                                                           EthSM_SetTcpIpState(Index, (EthSM_GetTcpIpState(Index) - Value))
#define EthSM_SubTrcvLinkState(Index, Value)                                                        EthSM_SetTrcvLinkState(Index, (EthSM_GetTrcvLinkState(Index) - Value))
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
  GLOBAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: SIZEOF DATA TYPES
**********************************************************************************************************************/
/** 
  \defgroup  EthSMPCSizeOfTypes  EthSM SizeOf Types (PRE_COMPILE)
  \brief  These type definitions are used for the SizeOf information.
  \{
*/ 
typedef uint8 EthSM_SizeOfChannelConfigType;
typedef uint8 EthSM_SizeOfLastReportedStateType;
typedef uint8 EthSM_SizeOfModeType;
typedef uint8 EthSM_SizeOfNetIdxByComMNetwHndType;
typedef uint8 EthSM_SizeOfNetIdxByEthIfCtrlIdxType;
typedef uint8 EthSM_SizeOfRequestedModeType;
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef uint8 EthSM_SizeOfRetriesLeftType;
typedef uint8 EthSM_SizeOfRetryTimerType;
[!ENDIF!][!//
typedef uint8 EthSM_SizeOfStateType;
typedef uint8 EthSM_SizeOfTcpIpStateType;
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef uint8 EthSM_SizeOfTimeoutOccuredType;
[!ENDIF!][!//
typedef uint8 EthSM_SizeOfTrcvLinkStateType;
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  EthSMPCIterableTypes  EthSM Iterable Types (PRE_COMPILE)
  \brief  These type definitions are used to iterate over an array with least processor cycles for variable access as possible.
  \{
*/ 
typedef uint8_least EthSM_ChannelConfigIterType;
typedef uint8_least EthSM_NetIdxByComMNetwHndIterType;
typedef uint8_least EthSM_NetIdxByEthIfCtrlIdxIterType;
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCIterableTypesWithSizeRelations  EthSM Iterable Types With Size Relations (PRE_COMPILE)
  \brief  These type definitions are used to iterate over a VAR based array with the same iterator as the related CONST array.
  \{
*/ 
typedef EthSM_ChannelConfigIterType EthSM_LastReportedStateIterType;
typedef EthSM_ChannelConfigIterType EthSM_ModeIterType;
typedef EthSM_ChannelConfigIterType EthSM_RequestedModeIterType;
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef EthSM_ChannelConfigIterType EthSM_RetriesLeftIterType;
typedef EthSM_ChannelConfigIterType EthSM_RetryTimerIterType;
[!ENDIF!][!//
typedef EthSM_ChannelConfigIterType EthSM_StateIterType;
typedef EthSM_ChannelConfigIterType EthSM_TcpIpStateIterType;
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef EthSM_ChannelConfigIterType EthSM_TimeoutOccuredIterType;
[!ENDIF!][!//
typedef EthSM_ChannelConfigIterType EthSM_TrcvLinkStateIterType;
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCValueTypes  EthSM Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
typedef uint8 EthSM_ComMNetworkHandleOfChannelConfigType;
typedef [!"$ethsm_conf_to_type"!] EthSM_ConfirmationTimeoutOfChannelConfigType;
typedef uint8 EthSM_EthIfControllerOfChannelConfigType;
[!IF "$ethsm_link_dem_en = 'STD_ON'"!][!//
typedef uint16 EthSM_LinkDownDemEnabledOfChannelConfigType;
[!ENDIF!][!//
typedef uint8 EthSM_MaxRetriesOfChannelConfigType;
typedef uint8 EthSM_StackTypeOfChannelConfigType;
[!IF "$ethsm_to_dem_en = 'STD_ON'"!][!//
typedef uint16 EthSM_TimeoutDemEnabledOfChannelConfigType;
[!ENDIF!][!//
typedef boolean EthSM_InitializedType;
typedef uint8 EthSM_LastReportedStateType;
typedef uint8 EthSM_ModeType;
typedef uint8 EthSM_NetIdxByComMNetwHndType;
typedef uint8 EthSM_NetIdxByEthIfCtrlIdxType;
typedef uint8 EthSM_RequestedModeType;
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef uint8 EthSM_RetriesLeftType;
typedef uint16 EthSM_RetryTimerType;
[!ENDIF!][!//
typedef uint8 EthSM_StateType;
typedef uint8 EthSM_TcpIpStateType;
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef boolean EthSM_TimeoutOccuredType;
[!ENDIF!][!//
typedef uint8 EthSM_TrcvLinkStateType;
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  EthSMPCStructTypes  EthSM Struct Types (PRE_COMPILE)
  \brief  These type definitions are used for structured data representations.
  \{
*/ 
typedef struct sEthSM_ChannelConfigType
{
[!IF "$ethsm_ch_has_struct = 'false'"!][!//
  uint8 EthSM_ChannelConfigNeverUsed;
[!ELSE!][!//
  [!IF "$ethsm_eq_comm = 'false'"!][!//
  EthSM_ComMNetworkHandleOfChannelConfigType ComMNetworkHandleOfChannelConfig;
  [!ENDIF!][!//
  [!IF "$ethsm_eq_to = 'false'"!][!//
  EthSM_ConfirmationTimeoutOfChannelConfigType ConfirmationTimeoutOfChannelConfig;
  [!ENDIF!][!//
  [!IF "$ethsm_eq_ctrl = 'false'"!][!//
  EthSM_EthIfControllerOfChannelConfigType EthIfControllerOfChannelConfig;
  [!ENDIF!][!//
  [!IF "$ethsm_link_dem_en = 'STD_ON' and $ethsm_eq_ldem = 'false'"!][!//
  EthSM_LinkDownDemEnabledOfChannelConfigType LinkDownDemEnabledOfChannelConfig;
  [!ENDIF!][!//
  [!IF "$ethsm_eq_ret = 'false'"!][!//
  EthSM_MaxRetriesOfChannelConfigType MaxRetriesOfChannelConfig;
  [!ENDIF!][!//
  [!IF "$ethsm_eq_stk = 'false'"!][!//
  EthSM_StackTypeOfChannelConfigType StackTypeOfChannelConfig;
  [!ENDIF!][!//
  [!IF "$ethsm_to_dem_en = 'STD_ON' and $ethsm_eq_tdem = 'false'"!][!//
  EthSM_TimeoutDemEnabledOfChannelConfigType TimeoutDemEnabledOfChannelConfig;
  [!ENDIF!][!//
[!ENDIF!][!//
} EthSM_ChannelConfigType;
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCSymbolicStructTypes  EthSM Symbolic Struct Types (PRE_COMPILE)
  \brief  These structs are used in unions to have a symbol based data representation style.
  \{
*/ 
typedef struct EthSM_LastReportedStateStructSTag
{
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  EthSM_LastReportedStateType [!"node:name(.)"!];
[!ENDLOOP!][!//
} EthSM_LastReportedStateStructSType;

typedef struct EthSM_ModeStructSTag
{
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  EthSM_ModeType [!"node:name(.)"!];
[!ENDLOOP!][!//
} EthSM_ModeStructSType;

typedef struct EthSM_RequestedModeStructSTag
{
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  EthSM_RequestedModeType [!"node:name(.)"!];
[!ENDLOOP!][!//
} EthSM_RequestedModeStructSType;

[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef struct EthSM_RetriesLeftStructSTag
{
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  EthSM_RetriesLeftType [!"node:name(.)"!];
[!ENDLOOP!][!//
} EthSM_RetriesLeftStructSType;

typedef struct EthSM_RetryTimerStructSTag
{
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  EthSM_RetryTimerType [!"node:name(.)"!];
[!ENDLOOP!][!//
} EthSM_RetryTimerStructSType;

[!ENDIF!][!//
typedef struct EthSM_StateStructSTag
{
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  EthSM_StateType [!"node:name(.)"!];
[!ENDLOOP!][!//
} EthSM_StateStructSType;

typedef struct EthSM_TcpIpStateStructSTag
{
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  EthSM_TcpIpStateType [!"node:name(.)"!];
[!ENDLOOP!][!//
} EthSM_TcpIpStateStructSType;

[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef struct EthSM_TimeoutOccuredStructSTag
{
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  EthSM_TimeoutOccuredType [!"node:name(.)"!];
[!ENDLOOP!][!//
} EthSM_TimeoutOccuredStructSType;

[!ENDIF!][!//
typedef struct EthSM_TrcvLinkStateStructSTag
{
[!LOOP "as:modconf('EthSM')/EthSMNetwork/*"!][!//
  EthSM_TrcvLinkStateType [!"node:name(.)"!];
[!ENDLOOP!][!//
} EthSM_TrcvLinkStateStructSType;
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCUnionIndexAndSymbolTypes  EthSM Union Index And Symbol Types (PRE_COMPILE)
  \brief  These unions are used to access arrays in an index and symbol based style.
  \{
*/ 
typedef union EthSM_LastReportedStateUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthSM_LastReportedStateType raw[[!"num:i($ethsm_net_cnt)"!]];
  EthSM_LastReportedStateStructSType str;
} EthSM_LastReportedStateUType;

typedef union EthSM_ModeUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthSM_ModeType raw[[!"num:i($ethsm_net_cnt)"!]];
  EthSM_ModeStructSType str;
} EthSM_ModeUType;

typedef union EthSM_RequestedModeUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthSM_RequestedModeType raw[[!"num:i($ethsm_net_cnt)"!]];
  EthSM_RequestedModeStructSType str;
} EthSM_RequestedModeUType;

[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef union EthSM_RetriesLeftUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthSM_RetriesLeftType raw[[!"num:i($ethsm_net_cnt)"!]];
  EthSM_RetriesLeftStructSType str;
} EthSM_RetriesLeftUType;

typedef union EthSM_RetryTimerUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthSM_RetryTimerType raw[[!"num:i($ethsm_net_cnt)"!]];
  EthSM_RetryTimerStructSType str;
} EthSM_RetryTimerUType;

[!ENDIF!][!//
typedef union EthSM_StateUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthSM_StateType raw[[!"num:i($ethsm_net_cnt)"!]];
  EthSM_StateStructSType str;
} EthSM_StateUType;

typedef union EthSM_TcpIpStateUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthSM_TcpIpStateType raw[[!"num:i($ethsm_net_cnt)"!]];
  EthSM_TcpIpStateStructSType str;
} EthSM_TcpIpStateUType;

[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef union EthSM_TimeoutOccuredUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthSM_TimeoutOccuredType raw[[!"num:i($ethsm_net_cnt)"!]];
  EthSM_TimeoutOccuredStructSType str;
} EthSM_TimeoutOccuredUType;

[!ENDIF!][!//
typedef union EthSM_TrcvLinkStateUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  EthSM_TrcvLinkStateType raw[[!"num:i($ethsm_net_cnt)"!]];
  EthSM_TrcvLinkStateStructSType str;
} EthSM_TrcvLinkStateUType;
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCRootPointerTypes  EthSM Root Pointer Types (PRE_COMPILE)
  \brief  These type definitions are used to point from the config root to symbol instances.
  \{
*/ 
typedef P2CONST(EthSM_ChannelConfigType, TYPEDEF, ETHSM_CONST) EthSM_ChannelConfigPtrType;
typedef P2VAR(EthSM_InitializedType, TYPEDEF, ETHSM_VAR_CLEARED) EthSM_InitializedPtrType;
typedef P2VAR(EthSM_LastReportedStateType, TYPEDEF, ETHSM_VAR_NO_INIT) EthSM_LastReportedStatePtrType;
typedef P2VAR(EthSM_ModeType, TYPEDEF, ETHSM_VAR_NO_INIT) EthSM_ModePtrType;
typedef P2CONST(EthSM_NetIdxByComMNetwHndType, TYPEDEF, ETHSM_CONST) EthSM_NetIdxByComMNetwHndPtrType;
typedef P2CONST(EthSM_NetIdxByEthIfCtrlIdxType, TYPEDEF, ETHSM_CONST) EthSM_NetIdxByEthIfCtrlIdxPtrType;
typedef P2VAR(EthSM_RequestedModeType, TYPEDEF, ETHSM_VAR_NO_INIT) EthSM_RequestedModePtrType;
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef P2VAR(EthSM_RetriesLeftType, TYPEDEF, ETHSM_VAR_NO_INIT) EthSM_RetriesLeftPtrType;
typedef P2VAR(EthSM_RetryTimerType, TYPEDEF, ETHSM_VAR_NO_INIT) EthSM_RetryTimerPtrType;
[!ENDIF!][!//
typedef P2VAR(EthSM_StateType, TYPEDEF, ETHSM_VAR_NO_INIT) EthSM_StatePtrType;
typedef P2VAR(EthSM_TcpIpStateType, TYPEDEF, ETHSM_VAR_NO_INIT) EthSM_TcpIpStatePtrType;
[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
typedef P2VAR(EthSM_TimeoutOccuredType, TYPEDEF, ETHSM_VAR_NO_INIT) EthSM_TimeoutOccuredPtrType;
[!ENDIF!][!//
typedef P2VAR(EthSM_TrcvLinkStateType, TYPEDEF, ETHSM_VAR_NO_INIT) EthSM_TrcvLinkStatePtrType;
/** 
  \}
*/ 

/** 
  \defgroup  EthSMPCRootValueTypes  EthSM Root Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value representations in root arrays.
  \{
*/ 
typedef struct sEthSM_PCConfigType
{
  uint8 EthSM_PCConfigNeverUsed;
} EthSM_PCConfigType;

typedef EthSM_PCConfigType EthSM_ConfigType;
/** 
  \}
*/ 



/**********************************************************************************************************************
  GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
[!IF "$ethsm_ch_has_struct = 'true'"!][!//
#define ETHSM_START_SEC_CONST_UNSPECIFIED
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthSM_ChannelConfigType, ETHSM_CONST) EthSM_ChannelConfig[[!"num:i($ethsm_net_cnt)"!]];
#define ETHSM_STOP_SEC_CONST_UNSPECIFIED
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$ethsm_eq_comm_idx = 'false'"!][!//
#define ETHSM_START_SEC_CONST_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthSM_NetIdxByComMNetwHndType, ETHSM_CONST) EthSM_NetIdxByComMNetwHnd[[!"num:i($ethsm_comm_cnt)"!]];
#define ETHSM_STOP_SEC_CONST_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
[!IF "$ethsm_eq_ethif_idx = 'false'"!][!//
#define ETHSM_START_SEC_CONST_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern CONST(EthSM_NetIdxByEthIfCtrlIdxType, ETHSM_CONST) EthSM_NetIdxByEthIfCtrlIdx[[!"num:i($ethsm_ethif_cnt)"!]];
#define ETHSM_STOP_SEC_CONST_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
#define ETHSM_START_SEC_VAR_CLEARED_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_InitializedType, ETHSM_VAR_CLEARED) EthSM_Initialized;
#define ETHSM_STOP_SEC_VAR_CLEARED_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_LastReportedStateUType, ETHSM_VAR_NO_INIT) EthSM_LastReportedState;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_ModeUType, ETHSM_VAR_NO_INIT) EthSM_Mode;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_RequestedModeUType, ETHSM_VAR_NO_INIT) EthSM_RequestedMode;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_RetriesLeftUType, ETHSM_VAR_NO_INIT) EthSM_RetriesLeft;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_16
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_RetryTimerUType, ETHSM_VAR_NO_INIT) EthSM_RetryTimer;
#define ETHSM_STOP_SEC_VAR_NO_INIT_16
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_StateUType, ETHSM_VAR_NO_INIT) EthSM_State;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_TcpIpStateUType, ETHSM_VAR_NO_INIT) EthSM_TcpIpState;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!IF "$ethsm_api_timeout = 'STD_ON'"!][!//
#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_TimeoutOccuredUType, ETHSM_VAR_NO_INIT) EthSM_TimeoutOccured;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */

[!ENDIF!][!//
#define ETHSM_START_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
extern VAR(EthSM_TrcvLinkStateUType, ETHSM_VAR_NO_INIT) EthSM_TrcvLinkState;
#define ETHSM_STOP_SEC_VAR_NO_INIT_8
#include "EthSM_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */



/**********************************************************************************************************************
  GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/



#endif /* ETHSM_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: EthSM_Cfg.h
 *********************************************************************************************************************/
