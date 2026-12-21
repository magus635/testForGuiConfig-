[!INCLUDE "LinSM_Common.m"!][!//
[!CALL "LinSM_InitModel"!][!//
[!CALL "LinSM_FileHeader", "fileName"="'LinSM_Cfg.h'"!][!//



#if !defined (LINSM_CFG_H)
# define LINSM_CFG_H

/**********************************************************************************************************************
 * MISRA JUSTIFICATION
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "LinSM_PBcfg.h"

/**********************************************************************************************************************
    Pre-Compile Options
**********************************************************************************************************************/
#define LINSM_VERSION_INFO_API           [!CALL "LinSM_StdOnOff", "cond"="$g_VersionInfoApi"!]

/**********************************************************************************************************************
    General Defines
**********************************************************************************************************************/
#ifndef LINSM_DEV_ERROR_DETECT
#define LINSM_DEV_ERROR_DETECT [!CALL "LinSM_StdOnOff", "cond"="$g_DevErrorDetect"!]
#endif
#ifndef LINSM_DEV_ERROR_REPORT
#define LINSM_DEV_ERROR_REPORT [!CALL "LinSM_StdOnOff", "cond"="$g_DevErrorReport"!]
#endif
#ifndef LINSM_USE_DUMMY_STATEMENT
#define LINSM_USE_DUMMY_STATEMENT [!"$g_UseDummyStmt"!] /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef LINSM_DUMMY_STATEMENT
[!IF "$g_DummyStmtKind = 'NONE'"!][!//
#define LINSM_DUMMY_STATEMENT(v)  /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSEIF "$g_DummyStmtKind = 'VOID_CAST'"!][!//
#define LINSM_DUMMY_STATEMENT(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ELSE!][!//
#define LINSM_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
[!ENDIF!][!//
#endif
#ifndef LINSM_DUMMY_STATEMENT_CONST
#define LINSM_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* /MICROSAR/vSet/vSetGeneral/vSetDummyStatementKind */
#endif
#ifndef LINSM_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define LINSM_ATOMIC_BIT_ACCESS_IN_BITFIELD [!"$g_AtomicBitAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef LINSM_ATOMIC_VARIABLE_ACCESS
#define LINSM_ATOMIC_VARIABLE_ACCESS [!"$g_AtomicVarAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef [!"$g_ProcMacro"!]
#define [!"$g_ProcMacro"!]
#endif
#ifndef [!"$g_CompMacro"!]
#define [!"$g_CompMacro"!]
#endif
#ifndef LINSM_GEN_GENERATOR_MSR
#define LINSM_GEN_GENERATOR_MSR
#endif
#ifndef LINSM_CPUTYPE_BITORDER_[!"$g_BitOrder"!]
#define LINSM_CPUTYPE_BITORDER_[!"$g_BitOrder"!] /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
#endif
#ifndef LINSM_CONFIGURATION_VARIANT_PRECOMPILE
#define LINSM_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef LINSM_CONFIGURATION_VARIANT_LINKTIME
#define LINSM_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef LINSM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define LINSM_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef LINSM_CONFIGURATION_VARIANT
#define LINSM_CONFIGURATION_VARIANT LINSM_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef LINSM_POSTBUILD_VARIANT_SUPPORT
#define LINSM_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif



/* ----- Component version information ----- */
# define LINSM_CFG_MAJOR_VERSION                                   (9u)
# define LINSM_CFG_MINOR_VERSION                                   (0u)
# define LINSM_CFG_PATCH_VERSION                                   (0u)

/**********************************************************************************************************************
    Symbolic Name Values
**********************************************************************************************************************/
 /*  Schedule table Handle IDs  */ 


/**
 * \defgroup LinSMHandleIds Handle IDs.
 * \{
 */

/* Handle IDs active in all predefined variants (the application has not to take the active variant into account) */
/*      Symbolic Name                                                 Value   Active in predefined variant(s) */
[!LOOP "text:split($g_SchedSnvRecords, ';')"!][!//
[!IF ". != ''"!][!//
[!CALL "LinSM_Define", "name"="concat('LinSMConf_LinSMSchedule_', text:split(., '~')[1])", "value"="concat(text:split(., '~')[2], 'u')", "width"="62"!][!//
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
  \defgroup  LinSMPCDataSwitches  LinSM Data Switches  (PRE_COMPILE)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
[!CALL "LinSM_CslSw", "name"="'LINSM_CHANNELCONFIG'", "on"="'true'"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_COMMCHANNELHANDLEOFCHANNELCONFIG'", "on"="$g_ComMChActive"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_CONFIRMATIONTIMEOUTOFCHANNELCONFIG'", "on"="$g_ConfToOn", "reason"="'Deactivateable: ''LinSM_ChannelConfig.ConfirmationTimeout'' Reason: ''the value of LinSM_ConfirmationTimeoutOfChannelConfig is always ''0'' due to this, the array is deactivated.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_MASTERNODETYPEOFCHANNELCONFIG'", "on"="$g_MasterNodeActive"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_SCHEDULEENDNOTIFICATIONOFCHANNELCONFIG'", "on"="$g_SchedEndOn", "reason"="'Deactivateable: ''LinSM_ChannelConfig.ScheduleEndNotification'' Reason: ''the value of LinSM_ScheduleEndNotificationOfChannelConfig is always ''false'' due to this, the array is deactivated.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_SILENCEAFTERWAKEUPTIMEOUTOFCHANNELCONFIG'", "on"="$g_SilToOn", "reason"="'Deactivateable: ''LinSM_ChannelConfig.SilenceAfterWakeupTimeout'' Reason: ''the value of LinSM_SilenceAfterWakeupTimeoutOfChannelConfig is always ''0'' due to this, the array is deactivated.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_SLEEPSUPPORTOFCHANNELCONFIG'", "on"="$g_SleepSupOn", "reason"="'Deactivateable: ''LinSM_ChannelConfig.SleepSupport'' Reason: ''the value of LinSM_SleepSupportOfChannelConfig is always ''false'' due to this, the array is deactivated.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_TRANSCEIVERHANDLINGOFCHANNELCONFIG'", "on"="$g_TrcvOn", "reason"="'Deactivateable: ''LinSM_ChannelConfig.TransceiverHandling'' Reason: ''the value of LinSM_TransceiverHandlingOfChannelConfig is always ''0'' due to this, the array is deactivated.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_CHANNELPOSTBUILDCONFIG'", "on"="$g_PbCfgOn", "reason"="'Deactivateable: ''LinSM_ChannelPostBuildConfig'' Reason: ''the struct is deactivated because all elements are deactivated.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_SCHEDULETABLEIDRANGEOFCHANNELPOSTBUILDCONFIG'", "on"="$g_SchedRangeOn", "reason"="'Deactivateable: ''LinSM_ChannelPostBuildConfig.ScheduleTableIdRange'' Reason: ''Max Schedule Table ID is only needed for Development Error Detection.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_COMMTOLINSMCHANNEL'", "on"="$g_ComMToLinSMOn", "reason"="'Deactivateable: ''LinSM_ComMToLinSMChannel'' Reason: ''Local channel ID is always equal ComM channel ID.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_COMSTATE'", "on"="$g_RamComStateOn"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_CONFIRMATIONTIMER'", "on"="$g_RamConfTimerOn", "reason"="'Deactivateable: ''LinSM_ConfirmationTimer'' Reason: ''ConfirmationTimeout is always 0.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_DESIREDCONFIRMATION'", "on"="$g_RamDesConfOn", "reason"="'Deactivateable: ''LinSM_DesiredConfirmation'' Reason: ''SleepSupport is always false.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_FINALMAGICNUMBER'", "on"="'false'", "reason"="'Deactivateable: ''LinSM_FinalMagicNumber'' Reason: ''the module configuration does not support flashing of data.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_INITDATAHASHCODE'", "on"="'false'", "reason"="'Deactivateable: ''LinSM_InitDataHashCode'' Reason: ''the module configuration does not support flashing of data.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_INITIALIZED'", "on"="$g_RamInitOn", "reason"="'Deactivateable: ''LinSM_Initialized'' Reason: ''Initialized flag is only needed for Development Error Detection.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_MODEREQUESTREPETITIONMAX'", "on"="$g_ModeReqRepMaxOn", "reason"="'Deactivateable: ''LinSM_ModeRequestRepetitionMax'' Reason: ''the value of LinSM_ModeRequestRepetitionMax is always ''0'' due to this, the array is deactivated.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_NEGATIVECONFIRMATION'", "on"="$g_RamNegConfOn", "reason"="'Deactivateable: ''LinSM_NegativeConfirmation'' Reason: ''SleepSupport is always false.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_REQUESTEDCOMMODE'", "on"="$g_RamReqModeOn", "reason"="'Deactivateable: ''LinSM_RequestedComMode'' Reason: ''SleepSupport is always false.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_SILENCEAFTERWAKEUPTIMER'", "on"="$g_RamSilTimerOn", "reason"="'Deactivateable: ''LinSM_SilenceAfterWakeupTimer'' Reason: ''SilenceAfterWakeupTimeout is always 0.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFCHANNELCONFIG'", "on"="'true'"!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFCOMMTOLINSMCHANNEL'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFCOMSTATE'", "on"="$g_RamComStateOn"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFCONFIRMATIONTIMER'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFDESIREDCONFIRMATION'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFNEGATIVECONFIRMATION'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFREQUESTEDCOMMODE'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFSILENCEAFTERWAKEUPTIMER'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFWAKEUPRETRYCOUNTER'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_WAKEUPRETRYCOUNTER'", "on"="$g_RamWuRetryOn", "reason"="'Deactivateable: ''LinSM_WakeUpRetryCounter'' Reason: ''SleepSupport is always false.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_PCCONFIG'", "on"="'true'"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_CHANNELCONFIGOFPCCONFIG'", "on"="'true'"!][!//
[!IF "$g_PbCfgOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_CHANNELPOSTBUILDCONFIGOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_COMMTOLINSMCHANNELOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_COMSTATEOFPCCONFIG'", "on"="'true'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_CONFIRMATIONTIMEROFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_DESIREDCONFIRMATIONOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_FINALMAGICNUMBEROFPCCONFIG'", "on"="'false'", "reason"="'Deactivateable: ''LinSM_PCConfig.FinalMagicNumber'' Reason: ''the module configuration does not support flashing of data.'''"!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_INITDATAHASHCODEOFPCCONFIG'", "on"="'false'", "reason"="'Deactivateable: ''LinSM_PCConfig.InitDataHashCode'' Reason: ''the module configuration does not support flashing of data.'''"!][!//
[!IF "$g_RamInitOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_INITIALIZEDOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_MODEREQUESTREPETITIONMAXOFPCCONFIG'", "on"="$g_ModeReqRepMaxOn", "reason"="'Deactivateable: ''LinSM_PCConfig.ModeRequestRepetitionMaxOfPCConfig'' Reason: ''the value of LinSM_ModeRequestRepetitionMaxOfPCConfig is always ''0'' due to this, the array is deactivated.'''"!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_NEGATIVECONFIRMATIONOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_REQUESTEDCOMMODEOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SILENCEAFTERWAKEUPTIMEROFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFCHANNELCONFIGOFPCCONFIG'", "on"="'true'"!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFCOMMTOLINSMCHANNELOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFCOMSTATEOFPCCONFIG'", "on"="'true'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFCONFIRMATIONTIMEROFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFDESIREDCONFIRMATIONOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFNEGATIVECONFIRMATIONOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFREQUESTEDCOMMODEOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFSILENCEAFTERWAKEUPTIMEROFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_SIZEOFWAKEUPRETRYCOUNTEROFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_WAKEUPRETRYCOUNTEROFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCMinNumericValueDefines  LinSM Min Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the minimum value in numerical based data.
  \{
*/ 
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MIN_CONFIRMATIONTIMER'", "value"="'0u'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MIN_DESIREDCONFIRMATION'", "value"="'0u'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MIN_REQUESTEDCOMMODE'", "value"="'0u'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MIN_SILENCEAFTERWAKEUPTIMER'", "value"="'0u'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MIN_WAKEUPRETRYCOUNTER'", "value"="'0u'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCMaxNumericValueDefines  LinSM Max Numeric Value Defines (PRE_COMPILE)
  \brief  These defines are used to implement against the maximum value in numerical based data.
  \{
*/ 
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MAX_CONFIRMATIONTIMER'", "value"="$g_ConfToMax"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MAX_DESIREDCONFIRMATION'", "value"="'255u'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MAX_REQUESTEDCOMMODE'", "value"="'255u'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MAX_SILENCEAFTERWAKEUPTIMER'", "value"="$g_SilToMax"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_MAX_WAKEUPRETRYCOUNTER'", "value"="'255u'"!][!ENDIF!][!//
/** 
  \}
*/ 

[!IF "$g_ComMToLinSMOn = 'true'"!][!//
/** 
  \defgroup  LinSMPCNoReferenceDefines  LinSM No Reference Defines (PRE_COMPILE)
  \brief  These defines are used to indicate unused indexes in data relations.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LINSM_NO_COMMTOLINSMCHANNEL'", "value"="'255u'"!][!//
/** 
  \}
*/ 

[!ENDIF!][!//
/** 
  \defgroup  LinSMPCIsReducedToDefineDefines  LinSM Is Reduced To Define Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/ 
[!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_COMMCHANNELHANDLEOFCHANNELCONFIG'", "on"="$g_ComMChIsDef"!][!//
[!IF "$g_ConfToOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_CONFIRMATIONTIMEOUTOFCHANNELCONFIG'", "on"="$g_ConfToIsDef"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_MASTERNODETYPEOFCHANNELCONFIG'", "on"="$g_MasterNodeIsDef"!][!//
[!IF "$g_SchedEndOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_SCHEDULEENDNOTIFICATIONOFCHANNELCONFIG'", "on"="$g_SchedEndIsDef"!][!ENDIF!][!//
[!IF "$g_SilToOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_SILENCEAFTERWAKEUPTIMEOUTOFCHANNELCONFIG'", "on"="$g_SilToIsDef"!][!ENDIF!][!//
[!IF "$g_SleepSupOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_SLEEPSUPPORTOFCHANNELCONFIG'", "on"="$g_SleepSupIsDef"!][!ENDIF!][!//
[!IF "$g_TrcvOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_TRANSCEIVERHANDLINGOFCHANNELCONFIG'", "on"="$g_TrcvIsDef"!][!ENDIF!][!//
[!IF "$g_SchedRangeOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_SCHEDULETABLEIDRANGEOFCHANNELPOSTBUILDCONFIG'", "on"="$g_SchedRangeIsDef"!][!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_COMMTOLINSMCHANNEL'", "on"="$g_ComMToLinSMIsDef"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_CHANNELCONFIGOFPCCONFIG'", "on"="'true'"!][!//
[!IF "$g_PbCfgOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_CHANNELPOSTBUILDCONFIGOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_COMMTOLINSMCHANNELOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_COMSTATEOFPCCONFIG'", "on"="'true'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_CONFIRMATIONTIMEROFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_DESIREDCONFIRMATIONOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_INITIALIZEDOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_ModeReqRepMaxOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_MODEREQUESTREPETITIONMAXOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_NEGATIVECONFIRMATIONOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_REQUESTEDCOMMODEOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_SILENCEAFTERWAKEUPTIMEROFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_CslSw", "name"="'LINSM_ISDEF_WAKEUPRETRYCOUNTEROFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCEqualsAlwaysToDefines  LinSM Equals Always To Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define contains the always equals value.
  \{
*/ 
[!IF "$g_ComMChIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_COMMCHANNELHANDLEOFCHANNELCONFIG'", "value"="$g_ComMChEq2"!][!ELSE!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_COMMCHANNELHANDLEOFCHANNELCONFIG'", "value"="''"!][!ENDIF!][!//
[!IF "$g_ConfToOn = 'true'"!][!IF "$g_ConfToIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_CONFIRMATIONTIMEOUTOFCHANNELCONFIG'", "value"="$g_ConfToEq2"!][!ELSE!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_CONFIRMATIONTIMEOUTOFCHANNELCONFIG'", "value"="''"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_MasterNodeIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_MASTERNODETYPEOFCHANNELCONFIG'", "value"="$g_MasterNodeEq2"!][!ELSE!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_MASTERNODETYPEOFCHANNELCONFIG'", "value"="''"!][!ENDIF!][!//
[!IF "$g_SchedEndOn = 'true'"!][!IF "$g_SchedEndIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_SCHEDULEENDNOTIFICATIONOFCHANNELCONFIG'", "value"="$g_SchedEndEq2"!][!ELSE!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_SCHEDULEENDNOTIFICATIONOFCHANNELCONFIG'", "value"="''"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_SilToOn = 'true'"!][!IF "$g_SilToIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_SILENCEAFTERWAKEUPTIMEOUTOFCHANNELCONFIG'", "value"="$g_SilToEq2"!][!ELSE!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_SILENCEAFTERWAKEUPTIMEOUTOFCHANNELCONFIG'", "value"="''"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_SleepSupOn = 'true'"!][!IF "$g_SleepSupIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_SLEEPSUPPORTOFCHANNELCONFIG'", "value"="$g_SleepSupEq2"!][!ELSE!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_SLEEPSUPPORTOFCHANNELCONFIG'", "value"="''"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_TrcvOn = 'true'"!][!IF "$g_TrcvIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_TRANSCEIVERHANDLINGOFCHANNELCONFIG'", "value"="$g_TrcvEq2"!][!ELSE!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_TRANSCEIVERHANDLINGOFCHANNELCONFIG'", "value"="''"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_SchedRangeOn = 'true'"!][!IF "$g_SchedRangeIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_SCHEDULETABLEIDRANGEOFCHANNELPOSTBUILDCONFIG'", "value"="$g_SchedRangeEq2"!][!ELSE!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_SCHEDULETABLEIDRANGEOFCHANNELPOSTBUILDCONFIG'", "value"="''"!][!ENDIF!][!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_COMMTOLINSMCHANNEL'", "value"="''"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LINSM_EQ2_CHANNELCONFIGOFPCCONFIG'", "value"="'LinSM_ChannelConfig'"!][!//
[!IF "$g_PbCfgOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_CHANNELPOSTBUILDCONFIGOFPCCONFIG'", "value"="'LinSM_ChannelPostBuildConfig'"!][!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_COMMTOLINSMCHANNELOFPCCONFIG'", "value"="'LinSM_ComMToLinSMChannel'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LINSM_EQ2_COMSTATEOFPCCONFIG'", "value"="'LinSM_ComState.raw'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_CONFIRMATIONTIMEROFPCCONFIG'", "value"="'LinSM_ConfirmationTimer.raw'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_DESIREDCONFIRMATIONOFPCCONFIG'", "value"="'LinSM_DesiredConfirmation.raw'"!][!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_INITIALIZEDOFPCCONFIG'", "value"="'(&(LinSM_Initialized))'"!][!ENDIF!][!//
[!IF "$g_ModeReqRepMaxOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_MODEREQUESTREPETITIONMAXOFPCCONFIG'", "value"="concat(num:i($g_ModeReqRepMax), 'u')"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_NEGATIVECONFIRMATIONOFPCCONFIG'", "value"="'LinSM_NegativeConfirmation.raw'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_REQUESTEDCOMMODEOFPCCONFIG'", "value"="'LinSM_RequestedComMode.raw'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_SILENCEAFTERWAKEUPTIMEROFPCCONFIG'", "value"="'LinSM_SilenceAfterWakeupTimer.raw'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LINSM_EQ2_WAKEUPRETRYCOUNTEROFPCCONFIG'", "value"="'LinSM_WakeUpRetryCounter.raw'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCSymbolicInitializationPointers  LinSM Symbolic Initialization Pointers (PRE_COMPILE)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_Config_Ptr'", "value"="'NULL_PTR'", "comment"="'symbolic identifier which shall be used to initialize ''LinSM'''"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCInitializationSymbols  LinSM Initialization Symbols (PRE_COMPILE)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_Config'", "value"="'NULL_PTR'", "comment"="'symbolic identifier which could be used to initialize ''LinSM'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCGeneral  LinSM General (PRE_COMPILE)
  \brief  General constant defines not associated with a group of defines.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LINSM_CHECK_INIT_POINTER'", "value"="'STD_OFF'", "comment"="'STD_ON if the init pointer shall not be used as NULL_PTR and a check shall validate this.'", "width"="100"!][!//
[!CALL "LinSM_Define", "name"="'LINSM_FINAL_MAGIC_NUMBER'", "value"="'0x8D1Eu'", "comment"="'the precompile constant to validate the size of the initialization structure at initialization time of LinSM'", "width"="100"!][!//
[!CALL "LinSM_Define", "name"="'LINSM_INDIVIDUAL_POSTBUILD'", "value"="'STD_OFF'", "comment"="'the precompile constant to check, that the module is individual postbuildable. The module ''LinSM'' is not configured to be postbuild capable.'", "width"="100"!][!//
[!CALL "LinSM_Define", "name"="'LINSM_INIT_DATA'", "value"="'LINSM_CONST'", "comment"="'CompilerMemClassDefine for the initialization data.'", "width"="100"!][!//
[!CALL "LinSM_Define", "name"="'LINSM_INIT_DATA_HASH_CODE'", "value"="'296892491'", "comment"="'the precompile constant to validate the initialization structure at initialization time of LinSM with a hashcode. The seed value is ''0x8D1Eu'''", "width"="100"!][!//
[!CALL "LinSM_Define", "name"="'LINSM_USE_ECUM_BSW_ERROR_HOOK'", "value"="'STD_OFF'", "comment"="'STD_ON if the EcuM_BswErrorHook shall be called in the ConfigPtr check.'", "width"="100"!][!//
[!CALL "LinSM_Define", "name"="'LINSM_USE_INIT_POINTER'", "value"="'STD_OFF'", "comment"="'STD_ON if the init pointer LinSM shall be used.'", "width"="100"!][!//
/** 
  \}
*/ 




#if (LINSM_ISDEF_MASTERNODETYPEOFCHANNELCONFIG == STD_ON)

#define LINSM_MASTER_SLAVE_MIX     STD_OFF

[!IF "$g_FirstChIsMaster = 'true'"!][!//
#  define LINSM_MASTERNODE_PURE     STD_ON
#  define LINSM_MASTERNODE_POSSIBLE STD_ON
#  define LINSM_SLAVENODE_PURE      STD_OFF
#  define LINSM_SLAVENODE_POSSIBLE  STD_OFF
[!ELSE!][!//
#  define LINSM_MASTERNODE_PURE     STD_OFF
#  define LINSM_MASTERNODE_POSSIBLE STD_OFF
#  define LINSM_SLAVENODE_PURE      STD_ON
#  define LINSM_SLAVENODE_POSSIBLE  STD_ON
[!ENDIF!][!//

#else /* Mix Master Slave */

#define LINSM_MASTER_SLAVE_MIX     STD_ON
#define LINSM_MASTERNODE_PURE      STD_OFF
#define LINSM_MASTERNODE_POSSIBLE  STD_ON
#define LINSM_SLAVENODE_PURE       STD_OFF
#define LINSM_SLAVENODE_POSSIBLE   STD_ON

#endif /* MASTERNODE  IS no DEFINE, i.e. Mix Master Slave */




#define LINSM_MAIN_FUNCTION_PERIOD  [!"num:i($g_MainPeriodMs)"!]u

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
  \defgroup  LinSMPCGetConstantDuplicatedRootDataMacros  LinSM Get Constant Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated by constance root data elements.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_GetChannelConfigOfPCConfig()'", "value"="'LinSM_ChannelConfig'", "comment"="'the pointer to LinSM_ChannelConfig'"!][!//
[!IF "$g_PbCfgOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetChannelPostBuildConfigOfPCConfig()'", "value"="'LinSM_ChannelPostBuildConfig'", "comment"="'the pointer to LinSM_ChannelPostBuildConfig'"!][!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetComMToLinSMChannelOfPCConfig()'", "value"="'LinSM_ComMToLinSMChannel'", "comment"="'the pointer to LinSM_ComMToLinSMChannel'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_GetComStateOfPCConfig()'", "value"="'LinSM_ComState.raw'", "comment"="'the pointer to LinSM_ComState'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetConfirmationTimerOfPCConfig()'", "value"="'LinSM_ConfirmationTimer.raw'", "comment"="'the pointer to LinSM_ConfirmationTimer'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetDesiredConfirmationOfPCConfig()'", "value"="'LinSM_DesiredConfirmation.raw'", "comment"="'the pointer to LinSM_DesiredConfirmation'"!][!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetInitializedOfPCConfig()'", "value"="'(&(LinSM_Initialized))'", "comment"="'the pointer to LinSM_Initialized'"!][!ENDIF!][!//
[!IF "$g_ModeReqRepMaxOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetModeRequestRepetitionMaxOfPCConfig()'", "value"="concat(num:i($g_ModeReqRepMax), 'u')"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetNegativeConfirmationOfPCConfig()'", "value"="'LinSM_NegativeConfirmation.raw'", "comment"="'the pointer to LinSM_NegativeConfirmation'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetRequestedComModeOfPCConfig()'", "value"="'LinSM_RequestedComMode.raw'", "comment"="'the pointer to LinSM_RequestedComMode'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSilenceAfterWakeupTimerOfPCConfig()'", "value"="'LinSM_SilenceAfterWakeupTimer.raw'", "comment"="'the pointer to LinSM_SilenceAfterWakeupTimer'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfChannelConfigOfPCConfig()'", "value"="concat(num:i($g_NumChannels), 'u')", "comment"="'the number of accomplishable value elements in LinSM_ChannelConfig'"!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfComMToLinSMChannelOfPCConfig()'", "value"="concat(num:i($g_ComMIdRange), 'u')", "comment"="'the number of accomplishable value elements in LinSM_ComMToLinSMChannel'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetWakeUpRetryCounterOfPCConfig()'", "value"="'LinSM_WakeUpRetryCounter.raw'", "comment"="'the pointer to LinSM_WakeUpRetryCounter'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCGetDuplicatedRootDataMacros  LinSM Get Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated root data elements.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfComStateOfPCConfig()'", "value"="'LinSM_GetSizeOfChannelConfigOfPCConfig()'", "comment"="'the number of accomplishable value elements in LinSM_ComState'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfConfirmationTimerOfPCConfig()'", "value"="'LinSM_GetSizeOfChannelConfigOfPCConfig()'", "comment"="'the number of accomplishable value elements in LinSM_ConfirmationTimer'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfDesiredConfirmationOfPCConfig()'", "value"="'LinSM_GetSizeOfChannelConfigOfPCConfig()'", "comment"="'the number of accomplishable value elements in LinSM_DesiredConfirmation'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfNegativeConfirmationOfPCConfig()'", "value"="'LinSM_GetSizeOfChannelConfigOfPCConfig()'", "comment"="'the number of accomplishable value elements in LinSM_NegativeConfirmation'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfRequestedComModeOfPCConfig()'", "value"="'LinSM_GetSizeOfChannelConfigOfPCConfig()'", "comment"="'the number of accomplishable value elements in LinSM_RequestedComMode'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfSilenceAfterWakeupTimerOfPCConfig()'", "value"="'LinSM_GetSizeOfChannelConfigOfPCConfig()'", "comment"="'the number of accomplishable value elements in LinSM_SilenceAfterWakeupTimer'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfWakeUpRetryCounterOfPCConfig()'", "value"="'LinSM_GetSizeOfChannelConfigOfPCConfig()'", "comment"="'the number of accomplishable value elements in LinSM_WakeUpRetryCounter'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCGetDataMacros  LinSM Get Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read CONST and VAR data.
  \{
*/ 
[!IF "$g_ComMChIsDef = 'false'"!][!CALL "LinSM_Define", "name"="'LinSM_GetComMChannelHandleOfChannelConfig(Index)'", "value"="'(LinSM_GetChannelConfigOfPCConfig()[(Index)].ComMChannelHandleOfChannelConfig)'"!][!ENDIF!][!//
[!IF "$g_ConfToOn = 'true' and $g_ConfToIsDef = 'false'"!][!CALL "LinSM_Define", "name"="'LinSM_GetConfirmationTimeoutOfChannelConfig(Index)'", "value"="'(LinSM_GetChannelConfigOfPCConfig()[(Index)].ConfirmationTimeoutOfChannelConfig)'"!][!ENDIF!][!//
[!IF "$g_MasterNodeIsDef = 'false'"!][!CALL "LinSM_Define", "name"="'LinSM_IsMasterNodeTypeOfChannelConfig(Index)'", "value"="'((LinSM_GetChannelConfigOfPCConfig()[(Index)].MasterNodeTypeOfChannelConfig) != FALSE)'"!][!ENDIF!][!//
[!IF "$g_SchedEndOn = 'true' and $g_SchedEndIsDef = 'false'"!][!CALL "LinSM_Define", "name"="'LinSM_IsScheduleEndNotificationOfChannelConfig(Index)'", "value"="'((LinSM_GetChannelConfigOfPCConfig()[(Index)].ScheduleEndNotificationOfChannelConfig) != FALSE)'"!][!ENDIF!][!//
[!IF "$g_SilToOn = 'true' and $g_SilToIsDef = 'false'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSilenceAfterWakeupTimeoutOfChannelConfig(Index)'", "value"="'(LinSM_GetChannelConfigOfPCConfig()[(Index)].SilenceAfterWakeupTimeoutOfChannelConfig)'"!][!ENDIF!][!//
[!IF "$g_SleepSupOn = 'true' and $g_SleepSupIsDef = 'false'"!][!CALL "LinSM_Define", "name"="'LinSM_IsSleepSupportOfChannelConfig(Index)'", "value"="'((LinSM_GetChannelConfigOfPCConfig()[(Index)].SleepSupportOfChannelConfig) != FALSE)'"!][!ENDIF!][!//
[!IF "$g_TrcvOn = 'true' and $g_TrcvIsDef = 'false'"!][!CALL "LinSM_Define", "name"="'LinSM_GetTransceiverHandlingOfChannelConfig(Index)'", "value"="'(LinSM_GetChannelConfigOfPCConfig()[(Index)].TransceiverHandlingOfChannelConfig)'"!][!ENDIF!][!//
[!IF "$g_SchedRangeOn = 'true' and $g_SchedRangeIsDef = 'false'"!][!CALL "LinSM_Define", "name"="'LinSM_GetScheduleTableIdRangeOfChannelPostBuildConfig(Index)'", "value"="'(LinSM_GetChannelPostBuildConfigOfPCConfig()[(Index)].ScheduleTableIdRangeOfChannelPostBuildConfig)'"!][!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetComMToLinSMChannel(Index)'", "value"="'(LinSM_GetComMToLinSMChannelOfPCConfig()[(Index)])'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_GetComState(Index)'", "value"="'(LinSM_GetComStateOfPCConfig()[(Index)])'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetConfirmationTimer(Index)'", "value"="'(LinSM_GetConfirmationTimerOfPCConfig()[(Index)])'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetDesiredConfirmation(Index)'", "value"="'(LinSM_GetDesiredConfirmationOfPCConfig()[(Index)])'"!][!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IsInitialized()'", "value"="'(((*(LinSM_GetInitializedOfPCConfig()))) != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IsNegativeConfirmation(Index)'", "value"="'((LinSM_GetNegativeConfirmationOfPCConfig()[(Index)]) != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetRequestedComMode(Index)'", "value"="'(LinSM_GetRequestedComModeOfPCConfig()[(Index)])'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSilenceAfterWakeupTimer(Index)'", "value"="'(LinSM_GetSilenceAfterWakeupTimerOfPCConfig()[(Index)])'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetWakeUpRetryCounter(Index)'", "value"="'(LinSM_GetWakeUpRetryCounterOfPCConfig()[(Index)])'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCGetDeduplicatedDataMacros  LinSM Get Deduplicated Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated data elements.
  \{
*/ 
[!IF "$g_ComMChIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetComMChannelHandleOfChannelConfig(Index)'", "value"="$g_ComMChEq2"!][!ENDIF!][!//
[!IF "$g_ConfToOn = 'true' and $g_ConfToIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetConfirmationTimeoutOfChannelConfig(Index)'", "value"="$g_ConfToEq2"!][!ENDIF!][!//
[!IF "$g_MasterNodeIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IsMasterNodeTypeOfChannelConfig(Index)'", "value"="concat('(((', $g_MasterNodeEq2, ')) != FALSE)')"!][!ENDIF!][!//
[!IF "$g_SchedEndOn = 'true' and $g_SchedEndIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IsScheduleEndNotificationOfChannelConfig(Index)'", "value"="concat('(((', $g_SchedEndEq2, ')) != FALSE)')"!][!ENDIF!][!//
[!IF "$g_SilToOn = 'true' and $g_SilToIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSilenceAfterWakeupTimeoutOfChannelConfig(Index)'", "value"="$g_SilToEq2"!][!ENDIF!][!//
[!IF "$g_SleepSupOn = 'true' and $g_SleepSupIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IsSleepSupportOfChannelConfig(Index)'", "value"="concat('(((', $g_SleepSupEq2, ')) != FALSE)')"!][!ENDIF!][!//
[!IF "$g_TrcvOn = 'true' and $g_TrcvIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetTransceiverHandlingOfChannelConfig(Index)'", "value"="$g_TrcvEq2"!][!ENDIF!][!//
[!IF "$g_SchedRangeOn = 'true' and $g_SchedRangeIsDef = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetScheduleTableIdRangeOfChannelPostBuildConfig(Index)'", "value"="$g_SchedRangeEq2"!][!ENDIF!][!//
[!IF "$g_ModeReqRepMaxOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetModeRequestRepetitionMax()'", "value"="'LinSM_GetModeRequestRepetitionMaxOfPCConfig()'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfChannelConfig()'", "value"="'LinSM_GetSizeOfChannelConfigOfPCConfig()'"!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfComMToLinSMChannel()'", "value"="'LinSM_GetSizeOfComMToLinSMChannelOfPCConfig()'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfComState()'", "value"="'LinSM_GetSizeOfComStateOfPCConfig()'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfConfirmationTimer()'", "value"="'LinSM_GetSizeOfConfirmationTimerOfPCConfig()'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfDesiredConfirmation()'", "value"="'LinSM_GetSizeOfDesiredConfirmationOfPCConfig()'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfNegativeConfirmation()'", "value"="'LinSM_GetSizeOfNegativeConfirmationOfPCConfig()'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfRequestedComMode()'", "value"="'LinSM_GetSizeOfRequestedComModeOfPCConfig()'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfSilenceAfterWakeupTimer()'", "value"="'LinSM_GetSizeOfSilenceAfterWakeupTimerOfPCConfig()'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_GetSizeOfWakeUpRetryCounter()'", "value"="'LinSM_GetSizeOfWakeUpRetryCounterOfPCConfig()'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCSetDataMacros  LinSM Set Data Macros (PRE_COMPILE)
  \brief  These macros can be used to write data.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_SetComState(Index, Value)'", "value"="'LinSM_GetComStateOfPCConfig()[(Index)] = (Value)'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SetConfirmationTimer(Index, Value)'", "value"="'LinSM_GetConfirmationTimerOfPCConfig()[(Index)] = (Value)'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SetDesiredConfirmation(Index, Value)'", "value"="'LinSM_GetDesiredConfirmationOfPCConfig()[(Index)] = (Value)'"!][!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SetInitialized(Value)'", "value"="'(*(LinSM_GetInitializedOfPCConfig())) = (Value)'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SetNegativeConfirmation(Index, Value)'", "value"="'LinSM_GetNegativeConfirmationOfPCConfig()[(Index)] = (Value)'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SetRequestedComMode(Index, Value)'", "value"="'LinSM_GetRequestedComModeOfPCConfig()[(Index)] = (Value)'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SetSilenceAfterWakeupTimer(Index, Value)'", "value"="'LinSM_GetSilenceAfterWakeupTimerOfPCConfig()[(Index)] = (Value)'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SetWakeUpRetryCounter(Index, Value)'", "value"="'LinSM_GetWakeUpRetryCounterOfPCConfig()[(Index)] = (Value)'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCGetAddressOfDataMacros  LinSM Get Address Of Data Macros (PRE_COMPILE)
  \brief  These macros can be used to get the data by the address operator.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_GetAddrComState(Index)'", "value"="'(&LinSM_GetComState(Index))'"!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCHasMacros  LinSM Has Macros (PRE_COMPILE)
  \brief  These macros can be used to detect at runtime a deactivated piece of information. TRUE in the CONFIGURATION_VARIANT PRE-COMPILE, TRUE or FALSE in the CONFIGURATION_VARIANT POST-BUILD.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_HasChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasComMChannelHandleOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_ConfToOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasConfirmationTimeoutOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasMasterNodeTypeOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_SchedEndOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasScheduleEndNotificationOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_SilToOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSilenceAfterWakeupTimeoutOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_SleepSupOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSleepSupportOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_TrcvOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasTransceiverHandlingOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_PbCfgOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasChannelPostBuildConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_SchedRangeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasScheduleTableIdRangeOfChannelPostBuildConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasComMToLinSMChannel()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasComState()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasConfirmationTimer()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasDesiredConfirmation()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasInitialized()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_ModeReqRepMaxOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasModeRequestRepetitionMax()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasNegativeConfirmation()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasRequestedComMode()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSilenceAfterWakeupTimer()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfChannelConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfComMToLinSMChannel()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfComState()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfConfirmationTimer()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfDesiredConfirmation()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfNegativeConfirmation()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfRequestedComMode()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfSilenceAfterWakeupTimer()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfWakeUpRetryCounter()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasWakeUpRetryCounter()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasChannelConfigOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_PbCfgOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasChannelPostBuildConfigOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasComMToLinSMChannelOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasComStateOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasConfirmationTimerOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasDesiredConfirmationOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasInitializedOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_ModeReqRepMaxOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasModeRequestRepetitionMaxOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasNegativeConfirmationOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasRequestedComModeOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSilenceAfterWakeupTimerOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfChannelConfigOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfComMToLinSMChannelOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfComStateOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfConfirmationTimerOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfDesiredConfirmationOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfNegativeConfirmationOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfRequestedComModeOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfSilenceAfterWakeupTimerOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasSizeOfWakeUpRetryCounterOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_HasWakeUpRetryCounterOfPCConfig()'", "value"="'(TRUE != FALSE)'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCIncrementDataMacros  LinSM Increment Data Macros (PRE_COMPILE)
  \brief  These macros can be used to increment VAR data with numerical nature.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_IncComState(Index)'", "value"="'LinSM_GetComState(Index)++'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IncConfirmationTimer(Index)'", "value"="'LinSM_GetConfirmationTimer(Index)++'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IncDesiredConfirmation(Index)'", "value"="'LinSM_GetDesiredConfirmation(Index)++'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IncRequestedComMode(Index)'", "value"="'LinSM_GetRequestedComMode(Index)++'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IncSilenceAfterWakeupTimer(Index)'", "value"="'LinSM_GetSilenceAfterWakeupTimer(Index)++'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_IncWakeUpRetryCounter(Index)'", "value"="'LinSM_GetWakeUpRetryCounter(Index)++'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCDecrementDataMacros  LinSM Decrement Data Macros (PRE_COMPILE)
  \brief  These macros can be used to decrement VAR data with numerical nature.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_DecComState(Index)'", "value"="'LinSM_GetComState(Index)--'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_DecConfirmationTimer(Index)'", "value"="'LinSM_GetConfirmationTimer(Index)--'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_DecDesiredConfirmation(Index)'", "value"="'LinSM_GetDesiredConfirmation(Index)--'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_DecRequestedComMode(Index)'", "value"="'LinSM_GetRequestedComMode(Index)--'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_DecSilenceAfterWakeupTimer(Index)'", "value"="'LinSM_GetSilenceAfterWakeupTimer(Index)--'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_DecWakeUpRetryCounter(Index)'", "value"="'LinSM_GetWakeUpRetryCounter(Index)--'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCAddDataMacros  LinSM Add Data Macros (PRE_COMPILE)
  \brief  These macros can be used to add VAR data with numerical nature.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_AddComState(Index, Value)'", "value"="'LinSM_SetComState(Index, (LinSM_GetComState(Index) + Value))'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_AddConfirmationTimer(Index, Value)'", "value"="'LinSM_SetConfirmationTimer(Index, (LinSM_GetConfirmationTimer(Index) + Value))'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_AddDesiredConfirmation(Index, Value)'", "value"="'LinSM_SetDesiredConfirmation(Index, (LinSM_GetDesiredConfirmation(Index) + Value))'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_AddRequestedComMode(Index, Value)'", "value"="'LinSM_SetRequestedComMode(Index, (LinSM_GetRequestedComMode(Index) + Value))'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_AddSilenceAfterWakeupTimer(Index, Value)'", "value"="'LinSM_SetSilenceAfterWakeupTimer(Index, (LinSM_GetSilenceAfterWakeupTimer(Index) + Value))'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_AddWakeUpRetryCounter(Index, Value)'", "value"="'LinSM_SetWakeUpRetryCounter(Index, (LinSM_GetWakeUpRetryCounter(Index) + Value))'"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCSubstractDataMacros  LinSM Substract Data Macros (PRE_COMPILE)
  \brief  These macros can be used to substract VAR data with numerical nature.
  \{
*/ 
[!CALL "LinSM_Define", "name"="'LinSM_SubComState(Index, Value)'", "value"="'LinSM_SetComState(Index, (LinSM_GetComState(Index) - Value))'"!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SubConfirmationTimer(Index, Value)'", "value"="'LinSM_SetConfirmationTimer(Index, (LinSM_GetConfirmationTimer(Index) - Value))'"!][!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SubDesiredConfirmation(Index, Value)'", "value"="'LinSM_SetDesiredConfirmation(Index, (LinSM_GetDesiredConfirmation(Index) - Value))'"!][!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SubRequestedComMode(Index, Value)'", "value"="'LinSM_SetRequestedComMode(Index, (LinSM_GetRequestedComMode(Index) - Value))'"!][!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SubSilenceAfterWakeupTimer(Index, Value)'", "value"="'LinSM_SetSilenceAfterWakeupTimer(Index, (LinSM_GetSilenceAfterWakeupTimer(Index) - Value))'"!][!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!CALL "LinSM_Define", "name"="'LinSM_SubWakeUpRetryCounter(Index, Value)'", "value"="'LinSM_SetWakeUpRetryCounter(Index, (LinSM_GetWakeUpRetryCounter(Index) - Value))'"!][!ENDIF!][!//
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
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  LinSMPCIterableTypes  LinSM Iterable Types (PRE_COMPILE)
  \brief  These type definitions are used to iterate over an array with least processor cycles for variable access as possible.
  \{
*/ 
/**   \brief  type used to iterate LinSM_ChannelConfig */
typedef uint8_least LinSM_ChannelConfigIterType;

[!IF "$g_PbCfgOn = 'true'"!][!//
/**   \brief  type used to iterate LinSM_ChannelPostBuildConfig */
typedef uint8_least LinSM_ChannelPostBuildConfigIterType;

[!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!//
/**   \brief  type used to iterate LinSM_ComMToLinSMChannel */
typedef uint8_least LinSM_ComMToLinSMChannelIterType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCIterableTypesWithSizeRelations  LinSM Iterable Types With Size Relations (PRE_COMPILE)
  \brief  These type definitions are used to iterate over a VAR based array with the same iterator as the related CONST array.
  \{
*/ 
/**   \brief  type used to iterate LinSM_ComState */
typedef LinSM_ChannelConfigIterType LinSM_ComStateIterType;

[!IF "$g_RamConfTimerOn = 'true'"!][!//
/**   \brief  type used to iterate LinSM_ConfirmationTimer */
typedef LinSM_ChannelConfigIterType LinSM_ConfirmationTimerIterType;

[!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!//
/**   \brief  type used to iterate LinSM_DesiredConfirmation */
typedef LinSM_ChannelConfigIterType LinSM_DesiredConfirmationIterType;

[!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!//
/**   \brief  type used to iterate LinSM_NegativeConfirmation */
typedef LinSM_ChannelConfigIterType LinSM_NegativeConfirmationIterType;

[!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!//
/**   \brief  type used to iterate LinSM_RequestedComMode */
typedef LinSM_ChannelConfigIterType LinSM_RequestedComModeIterType;

[!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!//
/**   \brief  type used to iterate LinSM_SilenceAfterWakeupTimer */
typedef LinSM_ChannelConfigIterType LinSM_SilenceAfterWakeupTimerIterType;

[!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!//
/**   \brief  type used to iterate LinSM_WakeUpRetryCounter */
typedef LinSM_ChannelConfigIterType LinSM_WakeUpRetryCounterIterType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCValueTypes  LinSM Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
/**   \brief  value based type definition for LinSM_ComMChannelHandleOfChannelConfig */
typedef uint8 LinSM_ComMChannelHandleOfChannelConfigType;

[!IF "$g_ConfToOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_ConfirmationTimeoutOfChannelConfig */
typedef [!"$g_ConfToType"!] LinSM_ConfirmationTimeoutOfChannelConfigType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinSM_MasterNodeTypeOfChannelConfig */
typedef boolean LinSM_MasterNodeTypeOfChannelConfigType;

[!IF "$g_SchedEndOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_ScheduleEndNotificationOfChannelConfig */
typedef boolean LinSM_ScheduleEndNotificationOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_SilToOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SilenceAfterWakeupTimeoutOfChannelConfig */
typedef [!"$g_SilToType"!] LinSM_SilenceAfterWakeupTimeoutOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_SleepSupOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SleepSupportOfChannelConfig */
typedef boolean LinSM_SleepSupportOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_TrcvOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_TransceiverHandlingOfChannelConfig */
typedef uint8 LinSM_TransceiverHandlingOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_SchedRangeOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_ScheduleTableIdRangeOfChannelPostBuildConfig */
typedef uint8 LinSM_ScheduleTableIdRangeOfChannelPostBuildConfigType;

[!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_ComMToLinSMChannel */
typedef uint8 LinSM_ComMToLinSMChannelType;

[!ENDIF!][!//
[!IF "$g_RamConfTimerOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_ConfirmationTimer */
typedef [!"$g_ConfToType"!] LinSM_ConfirmationTimerType;

[!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_DesiredConfirmation */
typedef uint8 LinSM_DesiredConfirmationType;

[!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_Initialized */
typedef boolean LinSM_InitializedType;

[!ENDIF!][!//
[!IF "$g_ModeReqRepMaxOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_ModeRequestRepetitionMax */
typedef uint8 LinSM_ModeRequestRepetitionMaxType;

[!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_NegativeConfirmation */
typedef boolean LinSM_NegativeConfirmationType;

[!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_RequestedComMode */
typedef uint8 LinSM_RequestedComModeType;

[!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SilenceAfterWakeupTimer */
typedef [!"$g_SilToType"!] LinSM_SilenceAfterWakeupTimerType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinSM_SizeOfChannelConfig */
typedef uint8 LinSM_SizeOfChannelConfigType;

[!IF "$g_ComMToLinSMOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SizeOfComMToLinSMChannel */
typedef uint8 LinSM_SizeOfComMToLinSMChannelType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinSM_SizeOfComState */
typedef uint8 LinSM_SizeOfComStateType;

[!IF "$g_RamConfTimerOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SizeOfConfirmationTimer */
typedef uint8 LinSM_SizeOfConfirmationTimerType;

[!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SizeOfDesiredConfirmation */
typedef uint8 LinSM_SizeOfDesiredConfirmationType;

[!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SizeOfNegativeConfirmation */
typedef uint8 LinSM_SizeOfNegativeConfirmationType;

[!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SizeOfRequestedComMode */
typedef uint8 LinSM_SizeOfRequestedComModeType;

[!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SizeOfSilenceAfterWakeupTimer */
typedef uint8 LinSM_SizeOfSilenceAfterWakeupTimerType;

[!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!//
/**   \brief  value based type definition for LinSM_SizeOfWakeUpRetryCounter */
typedef uint8 LinSM_SizeOfWakeUpRetryCounterType;

/**   \brief  value based type definition for LinSM_WakeUpRetryCounter */
typedef uint8 LinSM_WakeUpRetryCounterType;

[!ENDIF!][!//
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  LinSMPCStructTypes  LinSM Struct Types (PRE_COMPILE)
  \brief  These type definitions are used for structured data representations.
  \{
*/ 
/**   \brief  type used in LinSM_ChannelConfig */
typedef struct sLinSM_ChannelConfigType
{
[!IF "$g_ChCfgHasStructFields = 'true'"!][!//
[!IF "$g_ConfToOn = 'true' and $g_ConfToIsDef = 'false' and $g_ConfToType = 'uint32'"!]  LinSM_ConfirmationTimeoutOfChannelConfigType ConfirmationTimeoutOfChannelConfig;  /**< Confirmation timeout in main function ticks */
[!ENDIF!][!//
[!IF "$g_SilToOn = 'true' and $g_SilToIsDef = 'false' and $g_SilToType = 'uint32'"!]  LinSM_SilenceAfterWakeupTimeoutOfChannelConfigType SilenceAfterWakeupTimeoutOfChannelConfig;  /**< Silence after wakeup timeout in main function ticks */
[!ENDIF!][!//
[!IF "$g_ConfToOn = 'true' and $g_ConfToIsDef = 'false' and $g_ConfToType = 'uint16'"!]  LinSM_ConfirmationTimeoutOfChannelConfigType ConfirmationTimeoutOfChannelConfig;  /**< Confirmation timeout in main function ticks */
[!ENDIF!][!//
[!IF "$g_SilToOn = 'true' and $g_SilToIsDef = 'false' and $g_SilToType = 'uint16'"!]  LinSM_SilenceAfterWakeupTimeoutOfChannelConfigType SilenceAfterWakeupTimeoutOfChannelConfig;  /**< Silence after wakeup timeout in main function ticks */
[!ENDIF!][!//
[!IF "$g_ComMChIsDef = 'false'"!]  LinSM_ComMChannelHandleOfChannelConfigType ComMChannelHandleOfChannelConfig;  /**< ComM channel handle */
[!ENDIF!][!//
[!IF "$g_ConfToOn = 'true' and $g_ConfToIsDef = 'false' and $g_ConfToType = 'uint8'"!]  LinSM_ConfirmationTimeoutOfChannelConfigType ConfirmationTimeoutOfChannelConfig;  /**< Confirmation timeout in main function ticks */
[!ENDIF!][!//
[!IF "$g_SilToOn = 'true' and $g_SilToIsDef = 'false' and $g_SilToType = 'uint8'"!]  LinSM_SilenceAfterWakeupTimeoutOfChannelConfigType SilenceAfterWakeupTimeoutOfChannelConfig;  /**< Silence after wakeup timeout in main function ticks */
[!ENDIF!][!//
[!IF "$g_MasterNodeIsDef = 'false'"!]  LinSM_MasterNodeTypeOfChannelConfigType MasterNodeTypeOfChannelConfig;  /**< TRUE if channel is LIN master */
[!ENDIF!][!//
[!IF "$g_SchedEndOn = 'true' and $g_SchedEndIsDef = 'false'"!]  LinSM_ScheduleEndNotificationOfChannelConfigType ScheduleEndNotificationOfChannelConfig;  /**< TRUE if schedule end notification is enabled */
[!ENDIF!][!//
[!IF "$g_SleepSupOn = 'true' and $g_SleepSupIsDef = 'false'"!]  LinSM_SleepSupportOfChannelConfigType SleepSupportOfChannelConfig;  /**< TRUE if sleep support is enabled */
[!ENDIF!][!//
[!IF "$g_TrcvOn = 'true' and $g_TrcvIsDef = 'false'"!]  LinSM_TransceiverHandlingOfChannelConfigType TransceiverHandlingOfChannelConfig;  /**< Transceiver passive mode handling */
[!ENDIF!][!//
[!ELSE!][!//
  uint8 LinSM_ChannelConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
[!ENDIF!][!//
} LinSM_ChannelConfigType;

[!IF "$g_PbCfgOn = 'true'"!][!//
/**   \brief  type used in LinSM_ChannelPostBuildConfig */
typedef struct sLinSM_ChannelPostBuildConfigType
{
[!IF "$g_PbCfgHasStructFields = 'true'"!][!//
  LinSM_ScheduleTableIdRangeOfChannelPostBuildConfigType ScheduleTableIdRangeOfChannelPostBuildConfig;  /**< Max schedule table handle ID + 1 */
[!ELSE!][!//
  uint8 LinSM_ChannelPostBuildConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
[!ENDIF!][!//
} LinSM_ChannelPostBuildConfigType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCSymbolicStructTypes  LinSM Symbolic Struct Types (PRE_COMPILE)
  \brief  These structs are used in unions to have a symbol based data representation style.
  \{
*/ 
/**   \brief  type to be used as symbolic data element access to LinSM_ComState */
typedef struct LinSM_ComStateStructSTag
{
[!LOOP "text:split($g_ChRecords, ';')"!][!IF ". != ''"!][!//
  ComM_ModeType [!"text:split(., '~')[2]"!];
[!ENDIF!][!ENDLOOP!][!//
} LinSM_ComStateStructSType;

[!IF "$g_RamConfTimerOn = 'true'"!][!//
/**   \brief  type to be used as symbolic data element access to LinSM_ConfirmationTimer */
typedef struct LinSM_ConfirmationTimerStructSTag
{
[!LOOP "text:split($g_ChRecords, ';')"!][!IF ". != ''"!][!//
  LinSM_ConfirmationTimerType [!"text:split(., '~')[2]"!];
[!ENDIF!][!ENDLOOP!][!//
} LinSM_ConfirmationTimerStructSType;

[!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!//
/**   \brief  type to be used as symbolic data element access to LinSM_DesiredConfirmation */
typedef struct LinSM_DesiredConfirmationStructSTag
{
[!LOOP "text:split($g_ChRecords, ';')"!][!IF ". != ''"!][!//
  LinSM_DesiredConfirmationType [!"text:split(., '~')[2]"!];
[!ENDIF!][!ENDLOOP!][!//
} LinSM_DesiredConfirmationStructSType;

[!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!//
/**   \brief  type to be used as symbolic data element access to LinSM_NegativeConfirmation */
typedef struct LinSM_NegativeConfirmationStructSTag
{
[!LOOP "text:split($g_ChRecords, ';')"!][!IF ". != ''"!][!//
  LinSM_NegativeConfirmationType [!"text:split(., '~')[2]"!];
[!ENDIF!][!ENDLOOP!][!//
} LinSM_NegativeConfirmationStructSType;

[!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!//
/**   \brief  type to be used as symbolic data element access to LinSM_RequestedComMode */
typedef struct LinSM_RequestedComModeStructSTag
{
[!LOOP "text:split($g_ChRecords, ';')"!][!IF ". != ''"!][!//
  LinSM_RequestedComModeType [!"text:split(., '~')[2]"!];
[!ENDIF!][!ENDLOOP!][!//
} LinSM_RequestedComModeStructSType;

[!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!//
/**   \brief  type to be used as symbolic data element access to LinSM_SilenceAfterWakeupTimer */
typedef struct LinSM_SilenceAfterWakeupTimerStructSTag
{
[!LOOP "text:split($g_ChRecords, ';')"!][!IF ". != ''"!][!//
  LinSM_SilenceAfterWakeupTimerType [!"text:split(., '~')[2]"!];
[!ENDIF!][!ENDLOOP!][!//
} LinSM_SilenceAfterWakeupTimerStructSType;

[!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!//
/**   \brief  type to be used as symbolic data element access to LinSM_WakeUpRetryCounter */
typedef struct LinSM_WakeUpRetryCounterStructSTag
{
[!LOOP "text:split($g_ChRecords, ';')"!][!IF ". != ''"!][!//
  LinSM_WakeUpRetryCounterType [!"text:split(., '~')[2]"!];
[!ENDIF!][!ENDLOOP!][!//
} LinSM_WakeUpRetryCounterStructSType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCUnionIndexAndSymbolTypes  LinSM Union Index And Symbol Types (PRE_COMPILE)
  \brief  These unions are used to access arrays in an index and symbol based style.
  \{
*/ 
/**   \brief  type to access LinSM_ComState in an index and symbol based style. */
typedef union LinSM_ComStateUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  ComM_ModeType raw[[!"num:i($g_NumChannels)"!]];
  LinSM_ComStateStructSType str;
} LinSM_ComStateUType;

[!IF "$g_RamConfTimerOn = 'true'"!][!//
/**   \brief  type to access LinSM_ConfirmationTimer in an index and symbol based style. */
typedef union LinSM_ConfirmationTimerUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  LinSM_ConfirmationTimerType raw[[!"num:i($g_NumChannels)"!]];
  LinSM_ConfirmationTimerStructSType str;
} LinSM_ConfirmationTimerUType;

[!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!//
/**   \brief  type to access LinSM_DesiredConfirmation in an index and symbol based style. */
typedef union LinSM_DesiredConfirmationUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  LinSM_DesiredConfirmationType raw[[!"num:i($g_NumChannels)"!]];
  LinSM_DesiredConfirmationStructSType str;
} LinSM_DesiredConfirmationUType;

[!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!//
/**   \brief  type to access LinSM_NegativeConfirmation in an index and symbol based style. */
typedef union LinSM_NegativeConfirmationUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  LinSM_NegativeConfirmationType raw[[!"num:i($g_NumChannels)"!]];
  LinSM_NegativeConfirmationStructSType str;
} LinSM_NegativeConfirmationUType;

[!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!//
/**   \brief  type to access LinSM_RequestedComMode in an index and symbol based style. */
typedef union LinSM_RequestedComModeUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  LinSM_RequestedComModeType raw[[!"num:i($g_NumChannels)"!]];
  LinSM_RequestedComModeStructSType str;
} LinSM_RequestedComModeUType;

[!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!//
/**   \brief  type to access LinSM_SilenceAfterWakeupTimer in an index and symbol based style. */
typedef union LinSM_SilenceAfterWakeupTimerUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  LinSM_SilenceAfterWakeupTimerType raw[[!"num:i($g_NumChannels)"!]];
  LinSM_SilenceAfterWakeupTimerStructSType str;
} LinSM_SilenceAfterWakeupTimerUType;

[!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!//
/**   \brief  type to access LinSM_WakeUpRetryCounter in an index and symbol based style. */
typedef union LinSM_WakeUpRetryCounterUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  LinSM_WakeUpRetryCounterType raw[[!"num:i($g_NumChannels)"!]];
  LinSM_WakeUpRetryCounterStructSType str;
} LinSM_WakeUpRetryCounterUType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCRootPointerTypes  LinSM Root Pointer Types (PRE_COMPILE)
  \brief  These type definitions are used to point from the config root to symbol instances.
  \{
*/ 
/**   \brief  type used to point to LinSM_ChannelConfig */
typedef P2CONST(LinSM_ChannelConfigType, TYPEDEF, LINSM_CONST) LinSM_ChannelConfigPtrType;

[!IF "$g_PbCfgOn = 'true'"!][!//
/**   \brief  type used to point to LinSM_ChannelPostBuildConfig */
typedef P2CONST(LinSM_ChannelPostBuildConfigType, TYPEDEF, LINSM_CONST) LinSM_ChannelPostBuildConfigPtrType;

[!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!//
/**   \brief  type used to point to LinSM_ComMToLinSMChannel */
typedef P2CONST(LinSM_ComMToLinSMChannelType, TYPEDEF, LINSM_CONST) LinSM_ComMToLinSMChannelPtrType;

[!ENDIF!][!//
/**   \brief  type used to point to LinSM_ComState */
typedef P2VAR(ComM_ModeType, TYPEDEF, LINSM_VAR_NOINIT) LinSM_ComStatePtrType;

[!IF "$g_RamConfTimerOn = 'true'"!][!//
/**   \brief  type used to point to LinSM_ConfirmationTimer */
typedef P2VAR(LinSM_ConfirmationTimerType, TYPEDEF, LINSM_VAR_NOINIT) LinSM_ConfirmationTimerPtrType;

[!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!//
/**   \brief  type used to point to LinSM_DesiredConfirmation */
typedef P2VAR(LinSM_DesiredConfirmationType, TYPEDEF, LINSM_VAR_NOINIT) LinSM_DesiredConfirmationPtrType;

[!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!//
/**   \brief  type used to point to LinSM_Initialized */
typedef P2VAR(LinSM_InitializedType, TYPEDEF, LINSM_VAR_ZERO_INIT) LinSM_InitializedPtrType;

[!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!//
/**   \brief  type used to point to LinSM_NegativeConfirmation */
typedef P2VAR(LinSM_NegativeConfirmationType, TYPEDEF, LINSM_VAR_NOINIT) LinSM_NegativeConfirmationPtrType;

[!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!//
/**   \brief  type used to point to LinSM_RequestedComMode */
typedef P2VAR(LinSM_RequestedComModeType, TYPEDEF, LINSM_VAR_NOINIT) LinSM_RequestedComModePtrType;

[!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!//
/**   \brief  type used to point to LinSM_SilenceAfterWakeupTimer */
typedef P2VAR(LinSM_SilenceAfterWakeupTimerType, TYPEDEF, LINSM_VAR_NOINIT) LinSM_SilenceAfterWakeupTimerPtrType;

[!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!//
/**   \brief  type used to point to LinSM_WakeUpRetryCounter */
typedef P2VAR(LinSM_WakeUpRetryCounterType, TYPEDEF, LINSM_VAR_NOINIT) LinSM_WakeUpRetryCounterPtrType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinSMPCRootValueTypes  LinSM Root Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value representations in root arrays.
  \{
*/ 
/**   \brief  type used in LinSM_PCConfig */
typedef struct sLinSM_PCConfigType
{
  uint8 LinSM_PCConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
} LinSM_PCConfigType;

typedef LinSM_PCConfigType LinSM_ConfigType;  /**< A structure type is present for data in each configuration class. This typedef redefines the probably different name to the specified one. */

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
[!IF "$g_ChCfgHasStructFields = 'true'"!][!//
[!CALL "LinSM_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinSM_ChannelConfigType'", "sym"="'LinSM_ChannelConfig'", "size"="$g_NumChannels"!]
[!ENDIF!][!//
[!IF "$g_PbCfgHasStructFields = 'true'"!][!//
[!CALL "LinSM_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinSM_ChannelPostBuildConfigType'", "sym"="'LinSM_ChannelPostBuildConfig'", "size"="$g_NumChannels"!]
[!ENDIF!][!//
[!IF "$g_ComMToLinSMOn = 'true'"!][!//
[!CALL "LinSM_EmitExternConst", "sec"="'8BIT'", "cType"="'LinSM_ComMToLinSMChannelType'", "sym"="'LinSM_ComMToLinSMChannel'", "size"="$g_ComMIdRange"!]
[!ENDIF!][!//
[!CALL "LinSM_EmitExternVarUnion", "sec"="'UNSPECIFIED'", "cType"="'LinSM_ComStateUType'", "sym"="'LinSM_ComState'"!]
[!IF "$g_RamConfTimerOn = 'true'"!][!//
[!CALL "LinSM_EmitExternVarUnion", "sec"="$g_ConfToMemSec", "cType"="'LinSM_ConfirmationTimerUType'", "sym"="'LinSM_ConfirmationTimer'"!]
[!ENDIF!][!//
[!IF "$g_RamDesConfOn = 'true'"!][!//
[!CALL "LinSM_EmitExternVarUnion", "sec"="'8BIT'", "cType"="'LinSM_DesiredConfirmationUType'", "sym"="'LinSM_DesiredConfirmation'"!]
[!ENDIF!][!//
[!IF "$g_RamInitOn = 'true'"!][!//
/**********************************************************************************************************************
  LinSM_Initialized
**********************************************************************************************************************/
#define LINSM_START_SEC_VAR_ZERO_INIT_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern VAR(LinSM_InitializedType, LINSM_VAR_ZERO_INIT) LinSM_Initialized;
#define LINSM_STOP_SEC_VAR_ZERO_INIT_8BIT
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!ENDIF!][!//
[!IF "$g_RamNegConfOn = 'true'"!][!//
[!CALL "LinSM_EmitExternVarUnion", "sec"="'8BIT'", "cType"="'LinSM_NegativeConfirmationUType'", "sym"="'LinSM_NegativeConfirmation'"!]
[!ENDIF!][!//
[!IF "$g_RamReqModeOn = 'true'"!][!//
[!CALL "LinSM_EmitExternVarUnion", "sec"="'8BIT'", "cType"="'LinSM_RequestedComModeUType'", "sym"="'LinSM_RequestedComMode'"!]
[!ENDIF!][!//
[!IF "$g_RamSilTimerOn = 'true'"!][!//
[!CALL "LinSM_EmitExternVarUnion", "sec"="$g_SilToMemSec", "cType"="'LinSM_SilenceAfterWakeupTimerUType'", "sym"="'LinSM_SilenceAfterWakeupTimer'"!]
[!ENDIF!][!//
[!IF "$g_RamWuRetryOn = 'true'"!][!//
[!CALL "LinSM_EmitExternVarUnion", "sec"="'8BIT'", "cType"="'LinSM_WakeUpRetryCounterUType'", "sym"="'LinSM_WakeUpRetryCounter'"!]
[!ENDIF!][!//


#define LINSM_START_SEC_VAR_ZERO_INIT_UNSPECIFIED
#include "MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

#if ( LINSM_USE_INIT_POINTER == STD_ON )
extern P2CONST(LinSM_ConfigType, LINSM_VAR_ZERO_INIT, LINSM_INIT_DATA) LinSM_ConfigDataPtr;
#endif

#define LINSM_STOP_SEC_VAR_ZERO_INIT_UNSPECIFIED
#include "MemMap.h"  /* PRQA S 5087 */ /* MD_MSR_MemMap */

/**********************************************************************************************************************
  GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/


[!IF "$g_UserConfigFile != ''"!][!//
#include "[!"$g_UserConfigFile"!]"

[!ENDIF!][!//

#endif  /* LINSM_CFG_H */
/**********************************************************************************************************************
  END OF FILE: LinSM_Cfg.h
**********************************************************************************************************************/