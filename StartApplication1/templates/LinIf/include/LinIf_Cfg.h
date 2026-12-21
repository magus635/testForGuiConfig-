[!INCLUDE "LinIf_Csl.m"!][!//
[!CALL "LinIf_InitModel"!][!//
[!CALL "LinIf_FileHeader", "fileName"="'LinIf_Cfg.h'"!][!//

#if !defined(LINIF_CFG_H)
#define LINIF_CFG_H

/* If_Asr4IfLin CFG5 Generatorversion 14.00.00 */

/**********************************************************************************************************************
 *  Justifications
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  Includes
 *********************************************************************************************************************/
#include "ComStack_Types.h"
#include "Com.h"
[!LOOP "text:split($g_CddHeaders, ';')"!][!//
[!IF ". != ''"!][!//
#include "[!"."!]"
[!ENDIF!][!//
[!ENDLOOP!][!//


/**********************************************************************************************************************
 *  Node type defines
 *********************************************************************************************************************/
[!CALL "LinIf_DefineBool", "name"="'LINIF_NODETYPE_MASTER_SUPPORTED'", "cond"="$g_HasMaster", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NODETYPE_SLAVE_SUPPORTED'", "cond"="$g_HasSlave", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NODETYPE_MASTER_ONLY'", "cond"="$g_IsMasterOnly", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NODETYPE_SLAVE_ONLY'", "cond"="$g_IsSlaveOnly", "width"="62"!]

/**********************************************************************************************************************
 *  Configuration defines
 *********************************************************************************************************************/
[!CALL "LinIf_DefineBool", "name"="'LINIF_VERSION_INFO_API'", "cond"="$g_VersionInfoApi", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_TP_SUPPORTED'", "cond"="$g_TpSupported", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_TRCV_HANDLING'", "cond"="$g_TrcvSupported", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_CANCEL_TRANSMIT_SUPPORTED'", "cond"="$g_CancelTxSupported", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_LIN_CHANNEL_WAKEUP_SUPPORT'", "cond"="$g_LinWakeupSup", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_LINTRCV_WAKEUP_SUPPORT'", "cond"="$g_LinTrcvWakeupSup", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_MULTIPLE_DRIVER_SUPPORT'", "cond"="$g_MultipleDrivers", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_SPORADIC_FRM_SUPPORTED'", "cond"="$g_SporadicSupported", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_EVT_FRM_MASTER_SUPPORTED'", "cond"="$g_EvtMasterOn", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_EVT_FRM_SLAVE_SUPPORTED'", "cond"="$g_EvtSlaveOn", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_RUNTIME_MEASUREMENT_SUPPORT'", "cond"="$g_RtmSupport", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_SCHEDULE_END_NOTIFICATION'", "cond"="$g_SchedEndNotif", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_J2602_FRAME_TOLERANCE_SUPPORT'", "cond"="$g_J2602RespTol", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_SCHEDULE_INFO_API'", "cond"="$g_SchedInfoApi", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_BUSMIRRORING'", "cond"="$g_BusMirroring", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_RESPERRSIG_CHANGED_CALLOUT'", "cond"="$g_RespErrCalloutOn", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_MAINFUNC_POSTPROCESSING_MANUAL_HANDLING'", "cond"="$g_SeparatePostProc", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_USE_LEGACY_FRAMERESPONSETYPE'", "cond"="$g_LegacyFrameResp", "width"="62"!]

#define [!CALL "LinIf_Pad", "name"="'LinIf_NumberOfChannels'", "width"="62"!][!CALL "LinIf_Hex", "val"="$g_NumChannels", "width"="2"!] 
#define [!CALL "LinIf_Pad", "name"="'LinIf_NumberOfSlaveChannels'", "width"="62"!][!CALL "LinIf_Hex", "val"="$g_NumSlave", "width"="2"!] 
#define [!CALL "LinIf_Pad", "name"="'LinIf_NumberOfMasterChannels'", "width"="62"!][!CALL "LinIf_Hex", "val"="$g_NumMaster", "width"="2"!] 


/**********************************************************************************************************************
 *  General Defines
 *********************************************************************************************************************/
#ifndef LINIF_USE_DUMMY_STATEMENT
#define LINIF_USE_DUMMY_STATEMENT [!CALL "LinIf_StdOnOff", "cond"="$g_DummyStmt"!] /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef LINIF_DUMMY_STATEMENT
#define LINIF_DUMMY_STATEMENT(v) [!"$g_DummyStmtExpr"!]  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef LINIF_DUMMY_STATEMENT_CONST
#define LINIF_DUMMY_STATEMENT_CONST(v) [!"$g_DummyStmtConstExpr"!]  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef LINIF_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define LINIF_ATOMIC_BIT_ACCESS_IN_BITFIELD [!"$g_AtomicBitAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef LINIF_ATOMIC_VARIABLE_ACCESS
#define LINIF_ATOMIC_VARIABLE_ACCESS [!"$g_AtomicVarAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef LINIF_PROCESSOR_TONGXIN_THA6206
#define LINIF_PROCESSOR_TONGXIN_THA6206
#endif
#ifndef LINIF_COMP_LLVMHIGHTEC
#define LINIF_COMP_LLVMHIGHTEC
#endif
#ifndef LINIF_GEN_GENERATOR_MSR
#define LINIF_GEN_GENERATOR_MSR
#endif
#ifndef [!"$g_BitOrderDefine"!]
#define [!"$g_BitOrderDefine"!] /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef LINIF_CONFIGURATION_VARIANT_PRECOMPILE
#define LINIF_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef LINIF_CONFIGURATION_VARIANT_LINKTIME
#define LINIF_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef LINIF_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define LINIF_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef LINIF_CONFIGURATION_VARIANT
#define LINIF_CONFIGURATION_VARIANT LINIF_CONFIGURATION_VARIANT_[!"$g_ConfigVariant"!]
#endif
#ifndef LINIF_POSTBUILD_VARIANT_SUPPORT
#define LINIF_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif


[!CALL "LinIf_DefineBool", "name"="'LINIF_DEV_ERROR_DETECT'", "cond"="$g_DevErrorDetect", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_DEV_ERROR_REPORT'", "cond"="$g_DevErrorReport", "width"="62"!]

/**********************************************************************************************************************
 *  Slave node configuration services
 *********************************************************************************************************************/
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_GENERAL_SUPPORTED'", "cond"="$g_NcGeneral", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_ASSIGN_NAD_SUPPORTED'", "cond"="$g_NcAssignNad", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_ASSIGN_FRAME_ID_RANGE_SUPPORTED'", "cond"="$g_NcAssignFrameIdRange", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_SAVE_CONFIGURATION_SUPPORTED'", "cond"="$g_NcSaveCfg", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_READ_BY_IDENTIFIER_0_SUPPORTED'", "cond"="$g_NcRbi0", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_READ_BY_IDENTIFIER_1_SUPPORTED'", "cond"="$g_NcRbi1", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_READ_BY_IDENTIFIER_2_SUPPORTED'", "cond"="$g_NcRbi2", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_READ_BY_IDENTIFIER_3_SUPPORTED'", "cond"="$g_NcRbi3", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_READ_BY_IDENTIFIER_32_63_SUPPORTED'", "cond"="$g_NcRbi3263", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_LIN20_ASSIGN_FRAME_ID_SUPPORTED'", "cond"="$g_NcLin20AssignFrameId", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_DATA_DUMP_SUPPORTED'", "cond"="$g_NcDataDump", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_AUTO_ADDRESSING_SUPPORTED'", "cond"="$g_NcAutoAddr", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_PRODUCT_ID_CONFIGURABLE_SUPPORTED'", "cond"="$g_ProdIdCfg", "width"="62"!]

[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_ASSIGN_FRAME_ID_RANGE_ON_ALL_CHANNELS_SUPPORTED'", "cond"="$g_NcAssignFrameIdRangeAll", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_SAVE_CONFIGURATION_ON_ALL_CHANNELS_SUPPORTED'", "cond"="$g_NcSaveCfgAll", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_NC_LIN20_ASSIGN_FRAME_ID_ON_ALL_CHANNELS_SUPPORTED'", "cond"="$g_NcLin20AssignFrameIdAll", "width"="62"!]

[!CALL "LinIf_DefineBool", "name"="'LINIF_SLAVE_J2602_SUPPORTED'", "cond"="$g_SlaveJ2602Sup", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_SLAVE_J2602_ON_ALL_CHANNELS_SUPPORTED'", "cond"="$g_SlaveJ2602All", "width"="62"!]

/**********************************************************************************************************************
 *  Precompile optimizations
 *********************************************************************************************************************/
[!CALL "LinIf_DefineBool", "name"="'LINIF_PDUR_ONLY_UL_OPTIMIZATION'", "cond"="$g_PduROnlyUL", "width"="62"!]
[!CALL "LinIf_DefineBool", "name"="'LINIF_LINSM_ONLY_UL_OPTIMIZATION'", "cond"="$g_LinSmOnlyUL", "width"="62"!]
/* FBL usecase */
[!CALL "LinIf_DefineBool", "name"="'LINIF_DIAGNOSTIC_FRAMES_ONLY'", "cond"="$g_OnlyDiagFrames", "width"="62"!]
/* LIN master driver dummy functions */
[!CALL "LinIf_DefineBool", "name"="'LINIF_LINDRIVER_MASTER_DUMMY_FUNCTIONS'", "cond"="$g_DrvDummyMasterReq", "width"="62"!]

[!IF "$g_MultipleDrivers = 'false'"!][!//
/* Single LIN driver instance */
#define LinIf_Lin_SendFrame_FctCall(a,b)                              [!"$g_SingleDrvName"!]_SendFrame((a), (b)) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#define LinIf_Lin_GoToSleep_FctCall(a)                                [!"$g_SingleDrvName"!]_GoToSleep((a)) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#define LinIf_Lin_GoToSleepInternal_FctCall(a)                        [!"$g_SingleDrvName"!]_GoToSleepInternal((a)) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#define LinIf_Lin_Wakeup_FctCall(a)                                   [!"$g_SingleDrvName"!]_Wakeup((a)) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#define LinIf_Lin_WakeupInternal_FctCall(a)                           [!"$g_SingleDrvName"!]_WakeupInternal((a)) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#define LinIf_Lin_CheckWakeup_FctCall(a)                              [!"$g_SingleDrvName"!]_CheckWakeup((a)) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#define LinIf_Lin_GetStatus_FctCall(a,b)                              [!"$g_SingleDrvName"!]_GetStatus((a), (b)) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */

[!ENDIF!][!//
/* Master / Slave only configuration optimizations */
#if ( LINIF_NODETYPE_SLAVE_ONLY == STD_ON ) || ( LINIF_NODETYPE_MASTER_ONLY == STD_ON )
# define LinIf_GetNodeChannelConfigIdxOfLinIfChannel(c)               (c) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
# define LinIf_GetNodeChannelDataIdxOfLinIfChannel(c)                 (c) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#else
# define LinIf_GetNodeChannelConfigIdxOfLinIfChannel(c)               LinIf_GetNodeChannelConfigIdxOfChannelConfig((c)) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
# define LinIf_GetNodeChannelDataIdxOfLinIfChannel(c)                 LinIf_GetNodeChannelDataIdxOfChannelConfig((c)) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#endif

/**********************************************************************************************************************
 *  Channel main function / timebase
 *********************************************************************************************************************/
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_tbMs" = "num:i(round(number(LinIfClusterTimeBase) * 1000.0))"!][!IF "$_tbMs < 1"!][!VAR "_tbMs" = "num:i(1)"!][!ENDIF!][!//
#define [!CALL "LinIf_Pad", "name"="concat('LinIf_ChannelTimeBase_', node:name(.))", "width"="62"!][!CALL "LinIf_Hex", "val"="$_tbMs", "width"="8"!] 
[!ENDLOOP!][!//

#define [!CALL "LinIf_Pad", "name"="'LinIf_NumberOfGlobalChannelMainFunctions'", "width"="62"!][!CALL "LinIf_Hex", "val"="$g_NumChannels", "width"="2"!]
[!VAR "_mfi" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
#define [!CALL "LinIf_Pad", "name"="concat('LinIf_MainFunctionMapping_', $_mfi)", "width"="62"!]LinIf_MainFunction_[!"node:name(.)"!] 
[!VAR "_mfi" = "num:i($_mfi + 1)"!][!//
[!ENDLOOP!][!//
[!IF "$g_SeparatePostProc = 'true'"!][!//
[!VAR "_mfi" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_IsMasterChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
#define [!CALL "LinIf_Pad", "name"="concat('LinIf_MainFunctionPostProcessingMapping_', $_mfi)", "width"="62"!]LinIf_MainFunctionPostProcessing_[!"node:name(.)"!] 
[!ELSE!][!//
#define LinIf_MainFunctionPostProcessingMapping_[!"$_mfi"!]
[!ENDIF!][!//
[!VAR "_mfi" = "num:i($_mfi + 1)"!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//


/**********************************************************************************************************************
 *  Symbolic Name Values For LinIf Channels
 *********************************************************************************************************************/



/**
 * \defgroup LinIfHandleIds Handle IDs.
 * \{
 */

/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'node:name(.)')"!][!//
#define [!CALL "LinIf_Pad", "name"="concat('LinIfConf_LinIfChannel_', node:name(.))", "width"="62"!][!"num:i(LinIfChannelId)"!]u
[!ENDLOOP!][!//
/**\} */

/**********************************************************************************************************************
 *  Symbolic Name Values For Tx Frames
 *********************************************************************************************************************/



/**
 * \defgroup LinIfHandleIds Handle IDs.
 * \{
 */

/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*/LinIfFrame/*[node:exists(LinIfPduDirection/LinIfTxPdu/LinIfTxPduRef) and string(LinIfPduDirection/LinIfTxPdu/LinIfTxPduRef) != ''], 'as:name(LinIfPduDirection/LinIfTxPdu)')"!][!//
#define [!CALL "LinIf_Pad", "name"="concat('LinIfConf_LinIfTxPdu_', as:name(LinIfPduDirection/LinIfTxPdu))", "width"="62"!][!"num:i(LinIfPduDirection/LinIfTxPdu/LinIfTxPduId)"!]u
[!ENDLOOP!][!//
/**\} */

/**********************************************************************************************************************
 *  Symbolic Name Values For Schedule Tables
 *********************************************************************************************************************/
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*[count(LinIfScheduleTable/*) > 0], 'LinIfChannelId')"!][!//



/**
 * \defgroup LinIfHandleIds[!"node:name(.)"!] Handle IDs of handle space [!"node:name(.)"!].
 * \brief 
 * \{
 */

/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "node:order(LinIfScheduleTable/*, 'node:name(.)')"!][!//
#define [!CALL "LinIf_Pad", "name"="concat('LinIfConf_LinIfScheduleTable_', node:name(.))", "width"="62"!][!"num:i(LinIfScheduleTableIndex)"!]u
[!ENDLOOP!][!//
/**\} */
[!ENDLOOP!][!//

/**********************************************************************************************************************
 *  Enumeration defines
 *********************************************************************************************************************/
/* Channel node types */
#define LinIf_ChannelNodeType_Master                                  0x00u 
#define LinIf_ChannelNodeType_Slave                                   0x01u 


/* LIN protocol version defines */
#define LinIf_LinProtocolVersion_13                                   0x13u 
#define LinIf_LinProtocolVersion_20                                   0x20u 
#define LinIf_LinProtocolVersion_21                                   0x21u 
#define LinIf_LinProtocolVersion_22                                   0x22u 
#define LinIf_LinProtocolVersion_ISO17987_2015                        0x30u 
#define LinIf_LinProtocolVersion_SAE_J2602_2012                       0x20u 


/* LinIf and Lin driver startup states */
#define LinIf_StartupState_Sleep                                      0x00u 
#define LinIf_StartupState_Normal                                     0x01u 

#define LinIf_LinDrvStartupState_Sleep                                0x00u 
#define LinIf_LinDrvStartupState_Normal                               0x01u 


[!IF "$g_HasSlave = 'true'"!][!//
/* Database source defines */
#define LinIf_DatabaseSource_LDF                                      0x01u 
#define LinIf_DatabaseSource_NCF                                      0x02u 
#define LinIf_DatabaseSource_ASR                                      0x03u 
#define LinIf_DatabaseSource_UNUSED                                   0xFFu 

[!ENDIF!][!//

#if ( LINIF_USE_LEGACY_FRAMERESPONSETYPE == STD_ON )
/* mapping of Lin_FrameResponseType members to legacy values */
# define LIN_FRAMERESPONSE_TX        LIN_MASTER_RESPONSE
# define LIN_FRAMERESPONSE_RX        LIN_SLAVE_RESPONSE
# define LIN_FRAMERESPONSE_IGNORE    LIN_SLAVE_TO_SLAVE
#endif

[!IF "$g_SaveCfgCalloutOn = 'true' or $g_RespErrCalloutOn = 'true'"!][!//
/**********************************************************************************************************************
 *  Callout declarations
 *********************************************************************************************************************/
[!IF "$g_SaveCfgCalloutOn = 'true'"!][!//
FUNC(boolean, LINIF_CODE) [!"$g_SaveCfgCallout"!](  VAR(NetworkHandleType, AUTOMATIC) Channel );
[!ENDIF!][!//
[!IF "$g_RespErrCalloutOn = 'true'"!][!//
FUNC(void, LINIF_CODE) [!"$g_RespErrCallout"!]( VAR(NetworkHandleType, AUTOMATIC) Channel, VAR(boolean, AUTOMATIC) RespErrSigValue);
[!ENDIF!][!//
[!ENDIF!][!//

/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
[!CALL "LinIf_Emit_PCDataSwitches"!][!//
/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
[!CALL "LinIf_Emit_LTDataSwitches"!][!//


/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
[!CALL "LinIf_Emit_PBDataSwitches"!][!//



/**********************************************************************************************************************
 *  Includes
 *********************************************************************************************************************/
#include "Lin_GeneralTypes.h"
#include "LinIf_Types.h"

/**********************************************************************************************************************
  GLOBAL FUNCTION MACROS
 *********************************************************************************************************************/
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
[!CALL "LinIf_Emit_PCFunctionMacros"!][!//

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
[!CALL "LinIf_Emit_LTFunctionMacros"!][!//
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
 *********************************************************************************************************************/
[!CALL "LinIf_Emit_PCTypes"!][!//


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
 *********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
[!CALL "LinIf_Emit_PCDataPrototypes"!][!//


/**********************************************************************************************************************
  CONFIGURATION CLASS: LINK
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
[!CALL "LinIf_Emit_LTDataPrototypes"!][!//

/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/


/**********************************************************************************************************************
  GLOBAL FUNCTION PROTOTYPES
 *********************************************************************************************************************/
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
[!IF "$g_DrvDummyMasterReq = 'true'"!][!//

/**********************************************************************************************************************
 *  LIN driver master stub functions declarations
 *********************************************************************************************************************/
#define LINIF_START_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

FUNC(Std_ReturnType, LINIF_CODE) Lin_LinIfDummy_SendFrame(uint8 Channel, P2VAR(Lin_PduType, AUTOMATIC, LINIF_APPL_VAR) PduInfoPtr);
FUNC(Lin_StatusType, LINIF_CODE) Lin_LinIfDummy_GetStatus(uint8 Channel, P2VAR(Lin_u8PtrType, AUTOMATIC, LINIF_APPL_VAR) Lin_SduPtr);
FUNC(Std_ReturnType, LINIF_CODE) Lin_LinIfDummy_GoToSleep(uint8 Channel);

#define LINIF_STOP_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$g_OnlyDiagFrames = 'true'"!][!//

/**********************************************************************************************************************
 *  PduR declarations for to handle diagnostic frames only configuration (only MRF and SRF, LinIf not configured)
 *********************************************************************************************************************/
#define LINIF_START_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

FUNC(void, PDUR_CODE) PduR_LinIfRxIndication(PduIdType RxPduId, P2CONST(PduInfoType, AUTOMATIC, PDUR_APPL_DATA) PduInfoPtr);
FUNC(void, PDUR_CODE) PduR_LinIfTxConfirmation(PduIdType TxPduId);

#define LINIF_STOP_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$g_OnlyDiagFrames = 'true' or $g_PduRTriggerTxEnabled = 'false'"!][!//

#define LINIF_START_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

FUNC(Std_ReturnType, PDUR_CODE) PduR_LinIfTriggerTransmit(PduIdType TxPduId, P2VAR(PduInfoType, AUTOMATIC, PDUR_APPL_DATA) PduInfoPtr);

#define LINIF_STOP_SEC_CODE
#include "LinIf_MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */
[!ENDIF!][!//
[!IF "$g_UserConfigFile != ''"!][!//

/**********************************************************************************************************************
 *  LinIf User Config File
 *********************************************************************************************************************/
#include "[!"$g_UserConfigFile"!]"
[!ENDIF!][!//

#endif
