[!INCLUDE "LinTp_Common.m"!][!//
[!CALL "LinTp_InitModel"!][!//
[!CALL "LinTp_FileHeader", "fileName"="'LinTp_Cfg.h'"!][!//


#if !defined(LINTP_CFG_H)
#define LINTP_CFG_H

/* Tp_Asr4TpLin CFG5 Generatorversion 10.00.01 */

/**********************************************************************************************************************
 *  Includes
 *********************************************************************************************************************/
#include "ComStack_Types.h"
#include "Lin_GeneralTypes.h"


/**********************************************************************************************************************
 *  Defines
 *********************************************************************************************************************/
#define LINTP_VERSION_INFO_API                          [!CALL "LinTp_StdOnOff", "cond"="$g_VersionInfoApi"!]
#define LINTP_CANCEL_RECEIVE_SUPPORTED                  [!CALL "LinTp_StdOnOff", "cond"="$g_CancelRxSup"!]
#define LINTP_CANCEL_TRANSMIT_SUPPORTED                 [!CALL "LinTp_StdOnOff", "cond"="$g_CancelTxSup"!]
#define LINTP_CHANGE_PARAMETER_SUPPORTED                [!CALL "LinTp_StdOnOff", "cond"="$g_ChangeParamSup"!]
#define LINTP_FUNCTIONAL_REQUEST_SUPPORTED              [!CALL "LinTp_StdOnOff", "cond"="$g_FuncReqSup"!]
#define LINTP_FORWARD_RESPONSEPENDING_TO_PDUR           [!CALL "LinTp_StdOnOff", "cond"="$g_FwdRespPend"!]
#define LINTP_RUNTIME_MEASUREMENT_SUPPORT               [!CALL "LinTp_StdOnOff", "cond"="$g_RtmSup"!]
#define LINTP_BROADCAST_REQUEST_HANDLING                [!CALL "LinTp_StdOnOff", "cond"="$g_BcastHandling"!]
#define LINTP_META_DATA_SUPPORTED                       [!CALL "LinTp_StdOnOff", "cond"="$g_MetaDataSup"!]

/* above defines are required inside LinTp_Types.h */
#include "LinTp_Types.h"

/**********************************************************************************************************************
 *  General Defines
 *********************************************************************************************************************/
#ifndef LINTP_USE_DUMMY_STATEMENT
#define LINTP_USE_DUMMY_STATEMENT [!"$g_UseDummyStmt"!] /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef LINTP_DUMMY_STATEMENT
[!IF "$g_DummyStmtKind = 'NONE'"!][!//
#define LINTP_DUMMY_STATEMENT(v)  /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSEIF "$g_DummyStmtKind = 'VOID_CAST'"!][!//
#define LINTP_DUMMY_STATEMENT(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSE!][!//
#define LINTP_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ENDIF!][!//
#endif
#ifndef LINTP_DUMMY_STATEMENT_CONST
#define LINTP_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef LINTP_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define LINTP_ATOMIC_BIT_ACCESS_IN_BITFIELD [!"$g_AtomicBitAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef LINTP_ATOMIC_VARIABLE_ACCESS
#define LINTP_ATOMIC_VARIABLE_ACCESS [!"$g_AtomicVarAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef [!"$g_ProcMacro"!]
#define [!"$g_ProcMacro"!]
#endif
#ifndef [!"$g_CompMacro"!]
#define [!"$g_CompMacro"!]
#endif
#ifndef LINTP_GEN_GENERATOR_MSR
#define LINTP_GEN_GENERATOR_MSR
#endif
#ifndef LINTP_CPUTYPE_BITORDER_[!"$g_BitOrder"!]
#define LINTP_CPUTYPE_BITORDER_[!"$g_BitOrder"!] /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef LINTP_CONFIGURATION_VARIANT_PRECOMPILE
#define LINTP_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef LINTP_CONFIGURATION_VARIANT_LINKTIME
#define LINTP_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef LINTP_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define LINTP_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef LINTP_CONFIGURATION_VARIANT
#define LINTP_CONFIGURATION_VARIANT LINTP_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef LINTP_POSTBUILD_VARIANT_SUPPORT
#define LINTP_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif


/**********************************************************************************************************************
 *  Symbolic Name Values for TxNSdus
 *********************************************************************************************************************/



/**
 * \defgroup LinTpHandleIds Handle IDs.
 * \{
 */

/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "text:split($g_TxSnvRecords, ';')"!][!//
[!IF ". != ''"!][!//
[!CALL "LinTp_Define", "name"="concat('LinTpConf_LinTpTxNSdu_', text:split(., '~')[1])", "value"="concat(text:split(., '~')[2], 'u')", "width"="62"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
/**\} */


/**********************************************************************************************************************
 *  Symbolic Name Values for RxNSdus
 *********************************************************************************************************************/



/**
 * \defgroup LinTpHandleIds Handle IDs.
 * \{
 */

/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "text:split($g_RxSnvRecords, ';')"!][!//
[!IF ". != ''"!][!//
[!CALL "LinTp_Define", "name"="concat('LinTpConf_LinTpRxNSdu_', text:split(., '~')[1])", "value"="concat(text:split(., '~')[2], 'u')", "width"="62"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
/**\} */


/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  LinTpPCDataSwitches  LinTp Data Switches  (PRE_COMPILE)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
[!CALL "LinTp_CslSw", "name"="'LINTP_CHANNELCONFIG'", "on"="'true'"!][!//
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_P2MAXTIMEOFCHANNELCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_P2TIMEOFCHANNELCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_SCHEDCHANGENOTIFYOFCHANNELCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_STRICTNADCHECKOFCHANNELCONFIG'", "on"="'true'"!][!//
[!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_RXNSDUINDENDIDXOFCHANNELCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_RXNSDUINDSTARTIDXOFCHANNELCONFIG'", "on"="'true'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_CTRL'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_FINALMAGICNUMBER'", "on"="'false'", "reason"="'Deactivateable: ''LinTp_FinalMagicNumber'' Reason: ''the module configuration does not support flashing of data.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_INITDATAHASHCODE'", "on"="'false'", "reason"="'Deactivateable: ''LinTp_InitDataHashCode'' Reason: ''the module configuration does not support flashing of data.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_LINIFTOLINTPCHANNEL'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_CHANNELOFLINIFTOLINTPCHANNEL'", "on"="'true'"!][!//
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_MAXRESPPENDINGFRAMES'", "on"="'true'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_NUMBEROFLINTPRXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_NUMBEROFLINTPTXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_RXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_CONFIGURABLENADUSEDOFRXNSDU'", "on"="$g_HasSlaveTp", "reason"="'Deactivateable: ''LinTp_RxNSdu.ConfigurableNadUsed'' Reason: ''Configurable NAD not used in master-only configurations.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_CTRLIDXOFRXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_INVALIDHNDOFRXNSDU'", "on"="$g_RxHasInvalidHnd", "reason"="'Deactivateable: ''LinTp_RxNSdu.InvalidHnd'' Reason: ''the value of LinTp_InvalidHndOfRxNSdu is always ''false'' due to this, the array is deactivated.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_METADATASUPPORTEDOFRXNSDU'", "on"="$g_MetaDataSup", "reason"="'Deactivateable: ''LinTp_RxNSdu.MetaDataSupported'' Reason: ''General support for meta data handling disabled.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_NADOFRXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_NCROFRXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_UPPERLAYERPDUIDOFRXNSDU'", "on"="'true'"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_RXNSDUIND'", "on"="'true'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_SIZEOFCHANNELCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_SIZEOFCTRL'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_TXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ASSOCIATEDRXNSDUIDOFTXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_CONFIGURABLENADUSEDOFTXNSDU'", "on"="$g_HasSlaveTp", "reason"="'Deactivateable: ''LinTp_TxNSdu.ConfigurableNadUsed'' Reason: ''Configurable NAD not used in master-only configurations.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_CTRLIDXOFTXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_INVALIDHNDOFTXNSDU'", "on"="$g_TxHasInvalidHnd", "reason"="'Deactivateable: ''LinTp_TxNSdu.InvalidHnd'' Reason: ''the value of LinTp_InvalidHndOfTxNSdu is always ''false'' due to this, the array is deactivated.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_METADATASUPPORTEDOFTXNSDU'", "on"="$g_MetaDataSup", "reason"="'Deactivateable: ''LinTp_TxNSdu.MetaDataSupported'' Reason: ''General support for meta data handling disabled.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_NADOFTXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_NASOFTXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_NCSOFTXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_UPPERLAYERPDUIDOFTXNSDU'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_PCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_CHANNELCONFIGOFPCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_CTRLOFPCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_FINALMAGICNUMBEROFPCCONFIG'", "on"="'false'", "reason"="'Deactivateable: ''LinTp_PCConfig.FinalMagicNumber'' Reason: ''the module configuration does not support flashing of data.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_INITDATAHASHCODEOFPCCONFIG'", "on"="'false'", "reason"="'Deactivateable: ''LinTp_PCConfig.InitDataHashCode'' Reason: ''the module configuration does not support flashing of data.'''"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_LINIFTOLINTPCHANNELOFPCCONFIG'", "on"="'true'"!][!//
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_MAXRESPPENDINGFRAMESOFPCCONFIG'", "on"="'true'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_NUMBEROFLINTPRXNSDUOFPCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_NUMBEROFLINTPTXNSDUOFPCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_RXNSDUOFPCCONFIG'", "on"="'true'"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_RXNSDUINDOFPCCONFIG'", "on"="'true'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_SIZEOFCHANNELCONFIGOFPCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_SIZEOFCTRLOFPCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_TXNSDUOFPCCONFIG'", "on"="'true'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCIsReducedToDefineDefines  LinTp Is Reduced To Define Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/ 
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_P2MAXTIMEOFCHANNELCONFIG'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_P2TIMEOFCHANNELCONFIG'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_SCHEDCHANGENOTIFYOFCHANNELCONFIG'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_STRICTNADCHECKOFCHANNELCONFIG'", "on"="'false'"!][!//
[!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_RXNSDUINDENDIDXOFCHANNELCONFIG'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_RXNSDUINDSTARTIDXOFCHANNELCONFIG'", "on"="'false'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_CHANNELOFLINIFTOLINTPCHANNEL'", "on"="'false'"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_CONFIGURABLENADUSEDOFRXNSDU'", "on"="'false'"!][!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_CTRLIDXOFRXNSDU'", "on"="'false'"!][!//
[!IF "$g_RxHasInvalidHnd = 'true'"!][!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_INVALIDHNDOFRXNSDU'", "on"="'false'"!][!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_METADATASUPPORTEDOFRXNSDU'", "on"="'false'"!][!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_NADOFRXNSDU'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_NCROFRXNSDU'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_UPPERLAYERPDUIDOFRXNSDU'", "on"="'false'"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_RXNSDUIND'", "on"="'false'"!][!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_ASSOCIATEDRXNSDUIDOFTXNSDU'", "on"="'false'"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_CONFIGURABLENADUSEDOFTXNSDU'", "on"="'false'"!][!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_CTRLIDXOFTXNSDU'", "on"="'false'"!][!//
[!IF "$g_TxHasInvalidHnd = 'true'"!][!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_INVALIDHNDOFTXNSDU'", "on"="'false'"!][!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_METADATASUPPORTEDOFTXNSDU'", "on"="'false'"!][!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_NADOFTXNSDU'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_NASOFTXNSDU'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_NCSOFTXNSDU'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_UPPERLAYERPDUIDOFTXNSDU'", "on"="'false'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_CHANNELCONFIGOFPCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_CTRLOFPCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_LINIFTOLINTPCHANNELOFPCCONFIG'", "on"="'true'"!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_RXNSDUOFPCCONFIG'", "on"="'true'"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_RXNSDUINDOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinTp_CslSw", "name"="'LINTP_ISDEF_TXNSDUOFPCCONFIG'", "on"="'true'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCEqualsAlwaysToDefines  LinTp Equals Always To Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define contains the always equals value.
  \{
*/ 
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_P2MAXTIMEOFCHANNELCONFIG'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_P2TIMEOFCHANNELCONFIG'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_SCHEDCHANGENOTIFYOFCHANNELCONFIG'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_STRICTNADCHECKOFCHANNELCONFIG'", "value"="''"!][!//
[!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_RXNSDUINDENDIDXOFCHANNELCONFIG'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_RXNSDUINDSTARTIDXOFCHANNELCONFIG'", "value"="''"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_CHANNELOFLINIFTOLINTPCHANNEL'", "value"="''"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!CALL "LinTp_Define", "name"="'LINTP_EQ2_CONFIGURABLENADUSEDOFRXNSDU'", "value"="''"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_CTRLIDXOFRXNSDU'", "value"="''"!][!//
[!IF "$g_RxHasInvalidHnd = 'true'"!][!CALL "LinTp_Define", "name"="'LINTP_EQ2_INVALIDHNDOFRXNSDU'", "value"="''"!][!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!CALL "LinTp_Define", "name"="'LINTP_EQ2_METADATASUPPORTEDOFRXNSDU'", "value"="''"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_NADOFRXNSDU'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_NCROFRXNSDU'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_UPPERLAYERPDUIDOFRXNSDU'", "value"="''"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!CALL "LinTp_Define", "name"="'LINTP_EQ2_RXNSDUIND'", "value"="''"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_ASSOCIATEDRXNSDUIDOFTXNSDU'", "value"="''"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!CALL "LinTp_Define", "name"="'LINTP_EQ2_CONFIGURABLENADUSEDOFTXNSDU'", "value"="''"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_CTRLIDXOFTXNSDU'", "value"="''"!][!//
[!IF "$g_TxHasInvalidHnd = 'true'"!][!CALL "LinTp_Define", "name"="'LINTP_EQ2_INVALIDHNDOFTXNSDU'", "value"="''"!][!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!CALL "LinTp_Define", "name"="'LINTP_EQ2_METADATASUPPORTEDOFTXNSDU'", "value"="''"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_NADOFTXNSDU'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_NASOFTXNSDU'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_NCSOFTXNSDU'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_UPPERLAYERPDUIDOFTXNSDU'", "value"="''"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_CHANNELCONFIGOFPCCONFIG'", "value"="'LinTp_ChannelConfig'"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_CTRLOFPCCONFIG'", "value"="'LinTp_Ctrl.raw'"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_LINIFTOLINTPCHANNELOFPCCONFIG'", "value"="'LinTp_LinIfToLinTpChannel'"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_RXNSDUOFPCCONFIG'", "value"="'LinTp_RxNSdu'"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!CALL "LinTp_Define", "name"="'LINTP_EQ2_RXNSDUINDOFPCCONFIG'", "value"="'LinTp_RxNSduInd'"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LINTP_EQ2_TXNSDUOFPCCONFIG'", "value"="'LinTp_TxNSdu'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCSymbolicInitializationPointers  LinTp Symbolic Initialization Pointers (PRE_COMPILE)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_Config_Ptr'", "value"="'NULL_PTR'", "comment"="'symbolic identifier which shall be used to initialize ''LinTp'''"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCInitializationSymbols  LinTp Initialization Symbols (PRE_COMPILE)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_Config'", "value"="'NULL_PTR'", "comment"="'symbolic identifier which could be used to initialize ''LinTp'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCGeneral  LinTp General (PRE_COMPILE)
  \brief  General constant defines not associated with a group of defines.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LINTP_CHECK_INIT_POINTER'", "value"="'STD_OFF'", "comment"="'STD_ON if the init pointer shall not be used as NULL_PTR and a check shall validate this.'", "width"="100"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_FINAL_MAGIC_NUMBER'", "value"="'0x3E1Eu'", "comment"="'the precompile constant to validate the size of the initialization structure at initialization time of LinTp'", "width"="100"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_INDIVIDUAL_POSTBUILD'", "value"="'STD_OFF'", "comment"="'the precompile constant to check, that the module is individual postbuildable. The module ''LinTp'' is not configured to be postbuild capable.'", "width"="100"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_INIT_DATA'", "value"="'LINTP_CONST'", "comment"="'CompilerMemClassDefine for the initialization data.'", "width"="100"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_INIT_DATA_HASH_CODE'", "value"="'1633764943'", "comment"="'the precompile constant to validate the initialization structure at initialization time of LinTp with a hashcode. The seed value is ''0x3E1Eu'''", "width"="100"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_USE_ECUM_BSW_ERROR_HOOK'", "value"="'STD_OFF'", "comment"="'STD_ON if the EcuM_BswErrorHook shall be called in the ConfigPtr check.'", "width"="100"!][!//
[!CALL "LinTp_Define", "name"="'LINTP_USE_INIT_POINTER'", "value"="'STD_OFF'", "comment"="'STD_ON if the init pointer LinTp shall be used.'", "width"="100"!][!//
/** 
  \}
*/ 


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  LinTpLTDataSwitches  LinTp Data Switches  (LINK)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
#define LINTP_LTCONFIG                                                                              STD_OFF  /**< Deactivateable: 'LinTp_LTConfig' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
/** 
  \}
*/ 


/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  LinTpPBDataSwitches  LinTp Data Switches  (POST_BUILD)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
#define LINTP_PBCONFIG                                                                              STD_OFF  /**< Deactivateable: 'LinTp_PBConfig' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define LINTP_LTCONFIGIDXOFPBCONFIG                                                                 STD_OFF  /**< Deactivateable: 'LinTp_PBConfig.LTConfigIdx' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define LINTP_PCCONFIGIDXOFPBCONFIG                                                                 STD_OFF  /**< Deactivateable: 'LinTp_PBConfig.PCConfigIdx' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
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
  \defgroup  LinTpPCGetConstantDuplicatedRootDataMacros  LinTp Get Constant Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated by constance root data elements.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_GetChannelConfigOfPCConfig()'", "value"="'LinTp_ChannelConfig'", "comment"="'the pointer to LinTp_ChannelConfig'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetCtrlOfPCConfig()'", "value"="'LinTp_Ctrl.raw'", "comment"="'the pointer to LinTp_Ctrl'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetLinIfToLinTpChannelOfPCConfig()'", "value"="'LinTp_LinIfToLinTpChannel'", "comment"="'the pointer to LinTp_LinIfToLinTpChannel'"!][!//
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_HexVar", "val"="$g_MaxRespPending", "width"="2"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetMaxRespPendingFramesOfPCConfig()'", "value"="$g_Ret", "comment"="'Max number of RP frames'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetNumberOfLinTpRxNSduOfPCConfig()'", "value"="concat(num:i($g_NumRxNSdu), 'u')", "comment"="'Size of LinTp_RxNSdu'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetNumberOfLinTpTxNSduOfPCConfig()'", "value"="concat(num:i($g_NumTxNSdu), 'u')", "comment"="'Size of LinTp_TxNSdu'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetRxNSduOfPCConfig()'", "value"="'LinTp_RxNSdu'", "comment"="'the pointer to LinTp_RxNSdu'"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetRxNSduIndOfPCConfig()'", "value"="'LinTp_RxNSduInd'", "comment"="'the pointer to LinTp_RxNSduInd'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetSizeOfChannelConfigOfPCConfig()'", "value"="concat(num:i($g_NumTpCh), 'u')", "comment"="'the number of accomplishable value elements in LinTp_ChannelConfig'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetSizeOfCtrlOfPCConfig()'", "value"="concat(num:i($g_NumLinIfCh), 'u')", "comment"="'the number of accomplishable value elements in LinTp_Ctrl'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetTxNSduOfPCConfig()'", "value"="'LinTp_TxNSdu'", "comment"="'the pointer to LinTp_TxNSdu'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCGetDataMacros  LinTp Get Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read CONST and VAR data.
  \{
*/ 
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetP2MaxTimeOfChannelConfig(Index)'", "value"="'(LinTp_GetChannelConfigOfPCConfig()[(Index)].P2MaxTimeOfChannelConfig)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetP2TimeOfChannelConfig(Index)'", "value"="'(LinTp_GetChannelConfigOfPCConfig()[(Index)].P2TimeOfChannelConfig)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_IsSchedChangeNotifyOfChannelConfig(Index)'", "value"="'((LinTp_GetChannelConfigOfPCConfig()[(Index)].SchedChangeNotifyOfChannelConfig) != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_IsStrictNADCheckOfChannelConfig(Index)'", "value"="'((LinTp_GetChannelConfigOfPCConfig()[(Index)].StrictNADCheckOfChannelConfig) != FALSE)'"!][!//
[!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetRxNSduIndEndIdxOfChannelConfig(Index)'", "value"="'(LinTp_GetChannelConfigOfPCConfig()[(Index)].RxNSduIndEndIdxOfChannelConfig)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetRxNSduIndStartIdxOfChannelConfig(Index)'", "value"="'(LinTp_GetChannelConfigOfPCConfig()[(Index)].RxNSduIndStartIdxOfChannelConfig)'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetCtrl(Index)'", "value"="'(LinTp_GetCtrlOfPCConfig()[(Index)])'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetChannelOfLinIfToLinTpChannel(Index)'", "value"="'(LinTp_GetLinIfToLinTpChannelOfPCConfig()[(Index)].ChannelOfLinIfToLinTpChannel)'"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_IsConfigurableNadUsedOfRxNSdu(Index)'", "value"="'((LinTp_GetRxNSduOfPCConfig()[(Index)].ConfigurableNadUsedOfRxNSdu) != FALSE)'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetCtrlIdxOfRxNSdu(Index)'", "value"="'(LinTp_GetRxNSduOfPCConfig()[(Index)].CtrlIdxOfRxNSdu)'"!][!//
[!IF "$g_RxHasInvalidHnd = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_IsInvalidHndOfRxNSdu(Index)'", "value"="'((LinTp_GetRxNSduOfPCConfig()[(Index)].InvalidHndOfRxNSdu) != FALSE)'"!][!//
[!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_IsMetaDataSupportedOfRxNSdu(Index)'", "value"="'((LinTp_GetRxNSduOfPCConfig()[(Index)].MetaDataSupportedOfRxNSdu) != FALSE)'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetNADOfRxNSdu(Index)'", "value"="'(LinTp_GetRxNSduOfPCConfig()[(Index)].NADOfRxNSdu)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetNcrOfRxNSdu(Index)'", "value"="'(LinTp_GetRxNSduOfPCConfig()[(Index)].NcrOfRxNSdu)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetUpperLayerPduIdOfRxNSdu(Index)'", "value"="'(LinTp_GetRxNSduOfPCConfig()[(Index)].UpperLayerPduIdOfRxNSdu)'"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetRxNSduInd(Index)'", "value"="'(LinTp_GetRxNSduIndOfPCConfig()[(Index)])'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetAssociatedRxNSduIdOfTxNSdu(Index)'", "value"="'(LinTp_GetTxNSduOfPCConfig()[(Index)].AssociatedRxNSduIdOfTxNSdu)'"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_IsConfigurableNadUsedOfTxNSdu(Index)'", "value"="'((LinTp_GetTxNSduOfPCConfig()[(Index)].ConfigurableNadUsedOfTxNSdu) != FALSE)'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetCtrlIdxOfTxNSdu(Index)'", "value"="'(LinTp_GetTxNSduOfPCConfig()[(Index)].CtrlIdxOfTxNSdu)'"!][!//
[!IF "$g_TxHasInvalidHnd = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_IsInvalidHndOfTxNSdu(Index)'", "value"="'((LinTp_GetTxNSduOfPCConfig()[(Index)].InvalidHndOfTxNSdu) != FALSE)'"!][!//
[!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_IsMetaDataSupportedOfTxNSdu(Index)'", "value"="'((LinTp_GetTxNSduOfPCConfig()[(Index)].MetaDataSupportedOfTxNSdu) != FALSE)'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetNADOfTxNSdu(Index)'", "value"="'(LinTp_GetTxNSduOfPCConfig()[(Index)].NADOfTxNSdu)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetNasOfTxNSdu(Index)'", "value"="'(LinTp_GetTxNSduOfPCConfig()[(Index)].NasOfTxNSdu)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetNcsOfTxNSdu(Index)'", "value"="'(LinTp_GetTxNSduOfPCConfig()[(Index)].NcsOfTxNSdu)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetUpperLayerPduIdOfTxNSdu(Index)'", "value"="'(LinTp_GetTxNSduOfPCConfig()[(Index)].UpperLayerPduIdOfTxNSdu)'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCGetDeduplicatedDataMacros  LinTp Get Deduplicated Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated data elements.
  \{
*/ 
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetMaxRespPendingFrames()'", "value"="'LinTp_GetMaxRespPendingFramesOfPCConfig()'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetNumberOfLinTpRxNSdu()'", "value"="'LinTp_GetNumberOfLinTpRxNSduOfPCConfig()'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetNumberOfLinTpTxNSdu()'", "value"="'LinTp_GetNumberOfLinTpTxNSduOfPCConfig()'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetSizeOfChannelConfig()'", "value"="'LinTp_GetSizeOfChannelConfigOfPCConfig()'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_GetSizeOfCtrl()'", "value"="'LinTp_GetSizeOfCtrlOfPCConfig()'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCSetDataMacros  LinTp Set Data Macros (PRE_COMPILE)
  \brief  These macros can be used to write data.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_SetCtrl(Index, Value)'", "value"="'LinTp_GetCtrlOfPCConfig()[(Index)] = (Value)'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCGetAddressOfDataMacros  LinTp Get Address Of Data Macros (PRE_COMPILE)
  \brief  These macros can be used to get the data by the address operator.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_GetAddrCtrl(Index)'", "value"="'(&LinTp_GetCtrl(Index))'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCHasMacros  LinTp Has Macros (PRE_COMPILE)
  \brief  These macros can be used to detect at runtime a deactivated piece of information. TRUE in the CONFIGURATION_VARIANT PRE-COMPILE, TRUE or FALSE in the CONFIGURATION_VARIANT POST-BUILD.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_HasChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasP2MaxTimeOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasP2TimeOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasSchedChangeNotifyOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasStrictNADCheckOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasRxNSduIndEndIdxOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasRxNSduIndStartIdxOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasCtrl()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasLinIfToLinTpChannel()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasChannelOfLinIfToLinTpChannel()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_HasMasterTp = 'true'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasMaxRespPendingFrames()'", "value"="'(TRUE != FALSE)'"!][!//
[!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasNumberOfLinTpRxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasNumberOfLinTpTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasRxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!CALL "LinTp_Define", "name"="'LinTp_HasConfigurableNadUsedOfRxNSdu()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasCtrlIdxOfRxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_RxHasInvalidHnd = 'true'"!][!CALL "LinTp_Define", "name"="'LinTp_HasInvalidHndOfRxNSdu()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!CALL "LinTp_Define", "name"="'LinTp_HasMetaDataSupportedOfRxNSdu()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasNADOfRxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasNcrOfRxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasUpperLayerPduIdOfRxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!CALL "LinTp_Define", "name"="'LinTp_HasRxNSduInd()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasSizeOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasSizeOfCtrl()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasAssociatedRxNSduIdOfTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!CALL "LinTp_Define", "name"="'LinTp_HasConfigurableNadUsedOfTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasCtrlIdxOfTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_TxHasInvalidHnd = 'true'"!][!CALL "LinTp_Define", "name"="'LinTp_HasInvalidHndOfTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!CALL "LinTp_Define", "name"="'LinTp_HasMetaDataSupportedOfTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasNADOfTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasNasOfTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasNcsOfTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasUpperLayerPduIdOfTxNSdu()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasChannelConfigOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasCtrlOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasLinIfToLinTpChannelOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_HasMasterTp = 'true'"!][!CALL "LinTp_Define", "name"="'LinTp_HasMaxRespPendingFramesOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasNumberOfLinTpRxNSduOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasNumberOfLinTpTxNSduOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasRxNSduOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!CALL "LinTp_Define", "name"="'LinTp_HasRxNSduIndOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasSizeOfChannelConfigOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasSizeOfCtrlOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinTp_Define", "name"="'LinTp_HasTxNSduOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCIncrementDataMacros  LinTp Increment Data Macros (PRE_COMPILE)
  \brief  These macros can be used to increment VAR data with numerical nature.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_IncCtrl(Index)'", "value"="'LinTp_GetCtrl(Index)++'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCDecrementDataMacros  LinTp Decrement Data Macros (PRE_COMPILE)
  \brief  These macros can be used to decrement VAR data with numerical nature.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_DecCtrl(Index)'", "value"="'LinTp_GetCtrl(Index)--'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCAddDataMacros  LinTp Add Data Macros (PRE_COMPILE)
  \brief  These macros can be used to add VAR data with numerical nature.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_AddCtrl(Index, Value)'", "value"="'LinTp_SetCtrl(Index, (LinTp_GetCtrl(Index) + Value))'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCSubstractDataMacros  LinTp Substract Data Macros (PRE_COMPILE)
  \brief  These macros can be used to substract VAR data with numerical nature.
  \{
*/ 
[!CALL "LinTp_Define", "name"="'LinTp_SubCtrl(Index, Value)'", "value"="'LinTp_SetCtrl(Index, (LinTp_GetCtrl(Index) - Value))'"!][!//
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

/** 
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to read and write CONST or VAR data.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
  /* PRQA L:Macros_3453 */
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL ACCESS FUNCTION MACROS
**********************************************************************************************************************/

/** 
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to read and write CONST or VAR data.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
  /* PRQA L:Macros_3453 */
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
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
  \defgroup  LinTpPCSizeOfTypes  LinTp SizeOf Types (PRE_COMPILE)
  \brief  These type definitions are used for the SizeOf information.
  \{
*/ 
/**   \brief  value based type definition for LinTp_SizeOfChannelConfig */
typedef uint8 LinTp_SizeOfChannelConfigType;

/**   \brief  value based type definition for LinTp_SizeOfCtrl */
typedef uint8 LinTp_SizeOfCtrlType;

/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  LinTpPCIterableTypes  LinTp Iterable Types (PRE_COMPILE)
  \brief  These type definitions are used to iterate over an array with least processor cycles for variable access as possible.
  \{
*/ 
/**   \brief  type used to iterate LinTp_ChannelConfig */
typedef uint8_least LinTp_ChannelConfigIterType;

/**   \brief  type used to iterate LinTp_Ctrl */
typedef uint8_least LinTp_CtrlIterType;

/**   \brief  type used to iterate LinTp_LinIfToLinTpChannel */
typedef uint8_least LinTp_LinIfToLinTpChannelIterType;

/**   \brief  type used to iterate LinTp_RxNSdu */
typedef uint8_least LinTp_RxNSduIterType;

[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!//
/**   \brief  type used to iterate LinTp_RxNSduInd */
typedef uint8_least LinTp_RxNSduIndIterType;

[!ENDIF!][!//
/**   \brief  type used to iterate LinTp_TxNSdu */
typedef uint8_least LinTp_TxNSduIterType;

/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCValueTypes  LinTp Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
[!IF "$g_HasMasterTp = 'true'"!][!//
/**   \brief  value based type definition for LinTp_P2MaxTimeOfChannelConfig */
typedef [!"$g_P2MaxTimeType"!] LinTp_P2MaxTimeOfChannelConfigType;

/**   \brief  value based type definition for LinTp_P2TimeOfChannelConfig */
typedef [!"$g_P2TimeType"!] LinTp_P2TimeOfChannelConfigType;

/**   \brief  value based type definition for LinTp_SchedChangeNotifyOfChannelConfig */
typedef boolean LinTp_SchedChangeNotifyOfChannelConfigType;

/**   \brief  value based type definition for LinTp_StrictNADCheckOfChannelConfig */
typedef boolean LinTp_StrictNADCheckOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!][!//
/**   \brief  value based type definition for LinTp_RxNSduIndEndIdxOfChannelConfig */
typedef uint8 LinTp_RxNSduIndEndIdxOfChannelConfigType;

/**   \brief  value based type definition for LinTp_RxNSduIndStartIdxOfChannelConfig */
typedef uint8 LinTp_RxNSduIndStartIdxOfChannelConfigType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinTp_ChannelOfLinIfToLinTpChannel */
typedef uint8 LinTp_ChannelOfLinIfToLinTpChannelType;

[!IF "$g_HasMasterTp = 'true'"!][!//
/**   \brief  value based type definition for LinTp_MaxRespPendingFrames */
typedef [!"$g_MaxRespPendingType"!] LinTp_MaxRespPendingFramesType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinTp_NumberOfLinTpRxNSdu */
typedef uint8 LinTp_NumberOfLinTpRxNSduType;

/**   \brief  value based type definition for LinTp_NumberOfLinTpTxNSdu */
typedef uint8 LinTp_NumberOfLinTpTxNSduType;

[!IF "$g_HasSlaveTp = 'true'"!][!//
/**   \brief  value based type definition for LinTp_ConfigurableNadUsedOfRxNSdu */
typedef boolean LinTp_ConfigurableNadUsedOfRxNSduType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinTp_CtrlIdxOfRxNSdu */
typedef uint8 LinTp_CtrlIdxOfRxNSduType;

[!IF "$g_RxHasInvalidHnd = 'true'"!][!//
/**   \brief  value based type definition for LinTp_InvalidHndOfRxNSdu */
typedef boolean LinTp_InvalidHndOfRxNSduType;

[!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!//
/**   \brief  value based type definition for LinTp_MetaDataSupportedOfRxNSdu */
typedef boolean LinTp_MetaDataSupportedOfRxNSduType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinTp_NADOfRxNSdu */
typedef uint8 LinTp_NADOfRxNSduType;

/**   \brief  value based type definition for LinTp_NcrOfRxNSdu */
typedef [!"$g_NcrType"!] LinTp_NcrOfRxNSduType;

/**   \brief  value based type definition for LinTp_UpperLayerPduIdOfRxNSdu */
typedef PduIdType LinTp_UpperLayerPduIdOfRxNSduType;

[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!//
/**   \brief  value based type definition for LinTp_RxNSduInd */
typedef uint8 LinTp_RxNSduIndType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinTp_AssociatedRxNSduIdOfTxNSdu */
typedef uint8 LinTp_AssociatedRxNSduIdOfTxNSduType;

[!IF "$g_HasSlaveTp = 'true'"!][!//
/**   \brief  value based type definition for LinTp_ConfigurableNadUsedOfTxNSdu */
typedef boolean LinTp_ConfigurableNadUsedOfTxNSduType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinTp_CtrlIdxOfTxNSdu */
typedef uint8 LinTp_CtrlIdxOfTxNSduType;

[!IF "$g_TxHasInvalidHnd = 'true'"!][!//
/**   \brief  value based type definition for LinTp_InvalidHndOfTxNSdu */
typedef boolean LinTp_InvalidHndOfTxNSduType;

[!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!][!//
/**   \brief  value based type definition for LinTp_MetaDataSupportedOfTxNSdu */
typedef boolean LinTp_MetaDataSupportedOfTxNSduType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinTp_NADOfTxNSdu */
typedef uint8 LinTp_NADOfTxNSduType;

/**   \brief  value based type definition for LinTp_NasOfTxNSdu */
typedef [!"$g_NasType"!] LinTp_NasOfTxNSduType;

/**   \brief  value based type definition for LinTp_NcsOfTxNSdu */
typedef [!"$g_NcsType"!] LinTp_NcsOfTxNSduType;

/**   \brief  value based type definition for LinTp_UpperLayerPduIdOfTxNSdu */
typedef PduIdType LinTp_UpperLayerPduIdOfTxNSduType;

/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  LinTpPCStructTypes  LinTp Struct Types (PRE_COMPILE)
  \brief  These type definitions are used for structured data representations.
  \{
*/ 
/**   \brief  type used in LinTp_ChannelConfig */
typedef struct sLinTp_ChannelConfigType
{
[!IF "$g_HasMasterTp = 'true' and $g_P2MaxTimeType = 'uint16'"!]  LinTp_P2MaxTimeOfChannelConfigType P2MaxTimeOfChannelConfig;
[!ENDIF!][!//
[!IF "$g_HasMasterTp = 'true' and $g_P2TimeType = 'uint16'"!]  LinTp_P2TimeOfChannelConfigType P2TimeOfChannelConfig;  /**< P2Max timeout in ticks */
[!ENDIF!][!//
[!IF "$g_HasMasterTp = 'true'"!]  LinTp_SchedChangeNotifyOfChannelConfigType SchedChangeNotifyOfChannelConfig;  /**< Notification to BswM about schedule mode */
  LinTp_StrictNADCheckOfChannelConfigType StrictNADCheckOfChannelConfig;  /**< Check for received NAD, if TRUE then drop responses with not requested NADs */
[!ENDIF!][!//
[!IF "$g_HasMasterTp = 'true' and $g_P2TimeType = 'uint8'"!]  LinTp_P2TimeOfChannelConfigType P2TimeOfChannelConfig;  /**< P2Max timeout in ticks */
[!ENDIF!][!//
[!IF "$g_HasMasterTp = 'true' and $g_P2MaxTimeType = 'uint8'"!]  LinTp_P2MaxTimeOfChannelConfigType P2MaxTimeOfChannelConfig;
[!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!]  LinTp_RxNSduIndEndIdxOfChannelConfigType RxNSduIndEndIdxOfChannelConfig;
  LinTp_RxNSduIndStartIdxOfChannelConfigType RxNSduIndStartIdxOfChannelConfig;
[!ENDIF!][!//
} LinTp_ChannelConfigType;

/**   \brief  type used in LinTp_LinIfToLinTpChannel */
typedef struct sLinTp_LinIfToLinTpChannelType
{
  LinTp_ChannelOfLinIfToLinTpChannelType ChannelOfLinIfToLinTpChannel;  /**< Index into LinTp_ChannelConfig structure */
} LinTp_LinIfToLinTpChannelType;

/**   \brief  type used in LinTp_RxNSdu */
typedef struct sLinTp_RxNSduType
{
  LinTp_UpperLayerPduIdOfRxNSduType UpperLayerPduIdOfRxNSdu;  /**< RxNSdu external ID (SNV) */
[!IF "$g_NcrType = 'uint16'"!]  LinTp_NcrOfRxNSduType NcrOfRxNSdu;  /**< Ncr timeout in ticks */
[!ENDIF!][!//
[!IF "$g_HasSlaveTp = 'true'"!]  LinTp_ConfigurableNadUsedOfRxNSduType ConfigurableNadUsedOfRxNSdu;
[!ENDIF!][!//
  LinTp_CtrlIdxOfRxNSduType CtrlIdxOfRxNSdu;  /**< the index of the 1:1 relation pointing to LinTp_Ctrl */
[!IF "$g_RxHasInvalidHnd = 'true'"!]  LinTp_InvalidHndOfRxNSduType InvalidHndOfRxNSdu;
[!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!]  LinTp_MetaDataSupportedOfRxNSduType MetaDataSupportedOfRxNSdu;
[!ENDIF!][!//
  LinTp_NADOfRxNSduType NADOfRxNSdu;  /**< NAD */
[!IF "$g_NcrType = 'uint8'"!]  LinTp_NcrOfRxNSduType NcrOfRxNSdu;  /**< Ncr timeout in ticks */
[!ENDIF!][!//
} LinTp_RxNSduType;

/**   \brief  type used in LinTp_TxNSdu */
typedef struct sLinTp_TxNSduType
{
  LinTp_UpperLayerPduIdOfTxNSduType UpperLayerPduIdOfTxNSdu;  /**< TxNSdu external ID (SNV) */
[!IF "$g_NasType = 'uint16'"!]  LinTp_NasOfTxNSduType NasOfTxNSdu;  /**< Nas timeout in ticks */
[!ENDIF!][!//
[!IF "$g_NcsType = 'uint16'"!]  LinTp_NcsOfTxNSduType NcsOfTxNSdu;  /**< Ncs timeout in ticks */
[!ENDIF!][!//
  LinTp_AssociatedRxNSduIdOfTxNSduType AssociatedRxNSduIdOfTxNSdu;  /**< Id of associated RxNSdu that is connected to this TxNSdu (only relevant for master nodes) */
[!IF "$g_HasSlaveTp = 'true'"!]  LinTp_ConfigurableNadUsedOfTxNSduType ConfigurableNadUsedOfTxNSdu;
[!ENDIF!][!//
  LinTp_CtrlIdxOfTxNSduType CtrlIdxOfTxNSdu;  /**< the index of the 1:1 relation pointing to LinTp_Ctrl */
[!IF "$g_TxHasInvalidHnd = 'true'"!]  LinTp_InvalidHndOfTxNSduType InvalidHndOfTxNSdu;
[!ENDIF!][!//
[!IF "$g_MetaDataSup = 'true'"!]  LinTp_MetaDataSupportedOfTxNSduType MetaDataSupportedOfTxNSdu;
[!ENDIF!][!//
  LinTp_NADOfTxNSduType NADOfTxNSdu;  /**< NAD */
[!IF "$g_NasType = 'uint8'"!]  LinTp_NasOfTxNSduType NasOfTxNSdu;  /**< Nas timeout in ticks */
[!ENDIF!][!//
[!IF "$g_NcsType = 'uint8'"!]  LinTp_NcsOfTxNSduType NcsOfTxNSdu;  /**< Ncs timeout in ticks */
[!ENDIF!][!//
} LinTp_TxNSduType;

/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCSymbolicStructTypes  LinTp Symbolic Struct Types (PRE_COMPILE)
  \brief  These structs are used in unions to have a symbol based data representation style.
  \{
*/ 
/**   \brief  type to be used as symbolic data element access to LinTp_Ctrl */
typedef struct LinTp_CtrlStructSTag
{
[!LOOP "text:split($g_LinIfChRecords, ';')"!][!IF ". != ''"!][!//
  LinTp_ControlType [!"text:split(., '~')[2]"!];
[!ENDIF!][!ENDLOOP!][!//
} LinTp_CtrlStructSType;

/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCUnionIndexAndSymbolTypes  LinTp Union Index And Symbol Types (PRE_COMPILE)
  \brief  These unions are used to access arrays in an index and symbol based style.
  \{
*/ 
/**   \brief  type to access LinTp_Ctrl in an index and symbol based style. */
typedef union LinTp_CtrlUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  LinTp_ControlType raw[[!"num:i($g_NumLinIfCh)"!]];
  LinTp_CtrlStructSType str;
} LinTp_CtrlUType;

/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCRootPointerTypes  LinTp Root Pointer Types (PRE_COMPILE)
  \brief  These type definitions are used to point from the config root to symbol instances.
  \{
*/ 
/**   \brief  type used to point to LinTp_ChannelConfig */
typedef P2CONST(LinTp_ChannelConfigType, TYPEDEF, LINTP_CONST) LinTp_ChannelConfigPtrType;

/**   \brief  type used to point to LinTp_Ctrl */
typedef P2VAR(LinTp_ControlType, TYPEDEF, LINTP_VAR_NO_INIT) LinTp_CtrlPtrType;

/**   \brief  type used to point to LinTp_LinIfToLinTpChannel */
typedef P2CONST(LinTp_LinIfToLinTpChannelType, TYPEDEF, LINTP_CONST) LinTp_LinIfToLinTpChannelPtrType;

/**   \brief  type used to point to LinTp_RxNSdu */
typedef P2CONST(LinTp_RxNSduType, TYPEDEF, LINTP_CONST) LinTp_RxNSduPtrType;

[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!//
/**   \brief  type used to point to LinTp_RxNSduInd */
typedef P2CONST(LinTp_RxNSduIndType, TYPEDEF, LINTP_CONST) LinTp_RxNSduIndPtrType;

[!ENDIF!][!//
/**   \brief  type used to point to LinTp_TxNSdu */
typedef P2CONST(LinTp_TxNSduType, TYPEDEF, LINTP_CONST) LinTp_TxNSduPtrType;

/** 
  \}
*/ 

/** 
  \defgroup  LinTpPCRootValueTypes  LinTp Root Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value representations in root arrays.
  \{
*/ 
/**   \brief  type used in LinTp_PCConfig */
typedef struct sLinTp_PCConfigType
{
  uint8 LinTp_PCConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
} LinTp_PCConfigType;

typedef LinTp_PCConfigType LinTp_ConfigType;  /**< A structure type is present for data in each configuration class. This typedef redefines the probably different name to the specified one. */

/** 
  \}
*/ 


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: SIZEOF DATA TYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: SIZEOF DATA TYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/


/**********************************************************************************************************************
  GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
[!CALL "LinTp_EmitExternConst", "cType"="'LinTp_ChannelConfigType'", "sym"="'LinTp_ChannelConfig'", "size"="$g_NumTpCh"!]
[!CALL "LinTp_EmitExternConst", "cType"="'LinTp_LinIfToLinTpChannelType'", "sym"="'LinTp_LinIfToLinTpChannel'", "size"="$g_NumLinIfCh"!]
[!CALL "LinTp_EmitExternConst", "cType"="'LinTp_RxNSduType'", "sym"="'LinTp_RxNSdu'", "size"="$g_NumRxNSdu"!]
[!IF "$g_HasSlaveTp = 'true' and $g_RxNSduIndCount > 0"!][!//
[!CALL "LinTp_EmitExternConst", "cType"="'LinTp_RxNSduIndType'", "sym"="'LinTp_RxNSduInd'", "size"="$g_RxNSduIndCount"!]
[!ENDIF!][!//
[!CALL "LinTp_EmitExternConst", "cType"="'LinTp_TxNSduType'", "sym"="'LinTp_TxNSdu'", "size"="$g_NumTxNSdu"!]
/**********************************************************************************************************************
  LinTp_Ctrl
**********************************************************************************************************************/
#define LINTP_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern VAR(LinTp_CtrlUType, LINTP_VAR_NO_INIT) LinTp_Ctrl;  /* PRQA S 0759 */  /* MD_CSL_Union */  /* Data structure per LinIf channel */
#define LINTP_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/


/**********************************************************************************************************************
  GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/

/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/


[!IF "$g_UserConfigFile != ''"!][!//
/**********************************************************************************************************************
  USER CONFIG FILE
**********************************************************************************************************************/
#include "[!"$g_UserConfigFile"!]"

[!ENDIF!][!//

#endif