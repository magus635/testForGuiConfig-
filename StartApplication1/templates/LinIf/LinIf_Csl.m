[!/* LinIf_Csl.m - ComStackLib (CSL) emitter macros for LinIf (If_Asr4IfLin 14.00.00) */!][!//
[!IF "not(var:defined('LINIF_CSL_M'))"!][!//
[!VAR "LINIF_CSL_M" = "'1'"!][!//
[!INCLUDE "LinIf_Common.m"!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* Helper: emit a single CSL boolean switch macro (STD_ON / STD_OFF)     */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_CslSw", "name", "on", "reason" = "''"!][!//
[!IF "string($on) = 'true' or string($on) = 'STD_ON'"!][!//
#define [!CALL "LinIf_Pad", "name"="$name", "width"="100"!]STD_ON[!IF "$reason != ''"!]  /**< [!"$reason"!] */[!ENDIF!]
[!ELSE!][!//
#define [!CALL "LinIf_Pad", "name"="$name", "width"="100"!]STD_OFF[!IF "$reason != ''"!]  /**< [!"$reason"!] */[!ENDIF!]
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Helper: emit a single CSL Has macro                                   */!][!//
[!MACRO "LinIf_CslHas", "name"!][!//
#define [!CALL "LinIf_Pad", "name"="$name", "width"="100"!](TRUE != FALSE)
[!ENDMACRO!][!//
[!//
[!/* Helper: emit a single CSL Eq2 macro                                   */!][!//
[!MACRO "LinIf_CslEq2", "name", "val" = "''"!][!//
[!IF "$val != ''"!][!//
#define [!CALL "LinIf_Pad", "name"="$name", "width"="100"!][!"$val"!]
[!ELSE!][!//
#define [!CALL "LinIf_Pad", "name"="$name", "width"="100"!]
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* Helper: emit extern CONST array prototype with MemMap                 */!][!//
[!MACRO "LinIf_EmitExternConst", "sec", "cType", "sym", "size"!][!//
#define LINIF_START_SEC_CONST_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST([!"$cType"!], LINIF_CONST) [!"$sym"!][[!"num:i($size)"!]];
#define LINIF_STOP_SEC_CONST_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!ENDMACRO!][!//
[!//
[!/* Helper: emit extern CONST scalar prototype with MemMap                */!][!//
[!MACRO "LinIf_EmitExternConstScalar", "sec", "cType", "sym"!][!//
#define LINIF_START_SEC_CONST_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST([!"$cType"!], LINIF_CONST) [!"$sym"!];
#define LINIF_STOP_SEC_CONST_[!"$sec"!]
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* 1. PRE_COMPILE DATA SWITCHES (LinIfPCDataSwitches)                    */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_Emit_PCDataSwitches"!][!//
/** 
  \defgroup  LinIfPCDataSwitches  LinIf Data Switches  (PRE_COMPILE)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
[!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELCONFIG'", "on"="'true'"!]
[!IF "$g_J2602RespTol = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELENGTHDELAYLISTENDIDXOFCHANNELCONFIG'", "on"="$g_HasFldTable"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELENGTHDELAYLISTSTARTIDXOFCHANNELCONFIG'", "on"="$g_HasFldTable"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELENGTHDELAYLISTUSEDOFCHANNELCONFIG'", "on"="$g_HasFldTable"!]
[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_GOTOSLEEPCONFFCTLISTIDXOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_WAKEUPCONFFCTLISTIDXOFCHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LININSTFCTTABLEIDXOFCHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELISTENDIDXOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELISTSTARTIDXOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINDRIVERSTARTUPSTATEOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NODECHANNELCONFIGIDXOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NODECHANNELCONFIGOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NODECHANNELDATAIDXOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NODECHANNELDATAOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NODETYPEOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_STARTUPSTATEOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_TIMEBASEOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_WAKEUPDELAYEXTERNALOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_WAKEUPDELAYINTERNALOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELDATA'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELINDTABLE'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINCHANNELINDEXOFCHANNELINDTABLE'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SYSTEMCHANNELINDEXOFCHANNELINDTABLE'", "on"="'true'"!]
[!IF "$g_LinWakeupSup = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELTODRVWAKEUPINFO'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINWAKEUPSOURCEOFCHANNELTODRVWAKEUPINFO'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_LinTrcvWakeupSup = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELTOTRCVWAKEUPINFO'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINTRCVWAKEUPSOURCEOFCHANNELTOTRCVWAKEUPINFO'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_CfgPidCount > 0"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_CONFIGUREDPIDTABLE'", "on"="'true'"!]
[!ELSE!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_CONFIGUREDPIDTABLE'", "on"="'false'", "reason"="'Deactivateable: LinIf_ConfiguredPIDTable Reason: the array is deactivated because the size is 0 and the piece of data is in the configuration class: PRE_COMPILE'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_ENTRY'", "on"="$g_EntryCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_DELAYINTIMEBASETICKSOFENTRY'", "on"="$g_EntryCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELISTIDXOFENTRY'", "on"="$g_EntryCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTFRAMEINFO'", "on"="$g_EvtInfoCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_COLLRESOLVSCHEDHANDLEOFEVTFRAMEINFO'", "on"="$g_EvtInfoCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCONDITIONALFRAMEINFOENDIDXOFEVTFRAMEINFO'", "on"="$g_EvtInfoCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCONDITIONALFRAMEINFOSTARTIDXOFEVTFRAMEINFO'", "on"="$g_EvtInfoCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCFRAMEINFOSLAVE'", "on"="$g_SlvEvtCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELISTIDXOFEVTUNCFRAMEINFOSLAVE'", "on"="$g_SlvEvtCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_PIDEVTOFEVTUNCFRAMEINFOSLAVE'", "on"="$g_SlvEvtCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_TXPDUIDOFEVTUNCFRAMEINFOSLAVE'", "on"="$g_SlvEvtCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCONDITIONALFRAMEINFO'", "on"="$g_EvtUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELISTIDXOFEVTUNCONDITIONALFRAMEINFO'", "on"="$g_EvtUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_PIDOFEVTUNCONDITIONALFRAMEINFO'", "on"="$g_EvtUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FINALMAGICNUMBER'", "on"="$g_IsPostBuildLoadable"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FIXEDFRAMESDULIST'", "on"="$g_FixedSduCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SDUBYTEOFFIXEDFRAMESDULIST'", "on"="$g_FixedSduCount > 0"!]
[!IF "$g_J2602RespTol = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELENGTHDELAYLIST'", "on"="$g_HasFldTable"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELENGTHDELAYOFFRAMELENGTHDELAYLIST'", "on"="$g_HasFldTable"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CHECKSUMTYPEOFFRAMELIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_DIRECTIONOFFRAMELIST'", "on"="'true'"!]
[!IF "$g_J2602RespTol = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELENGTHDELAYINTICKSOFFRAMELIST'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_HasSlvEvtFrameInd = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCFRAMEINFOSLAVEIDXOFFRAMELIST'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_INDCONFFCTIDXOFFRAMELIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_INDCONFFCTOFFRAMELIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_TXTRIGGERFCTLISTTXTRIGGERFCTIDXOFFRAMELIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_TXTRIGGERFCTLISTTXTRIGGERFCTUSEDOFFRAMELIST'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FIXEDFRAMESDULISTIDXOFFRAMELIST'", "on"="$g_HasFixedFrameUnion"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FIXEDFRAMESDULISTOFFRAMELIST'", "on"="$g_HasFixedFrameUnion"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FIXEDFRAMESDULISTUSEDOFFRAMELIST'", "on"="$g_HasFixedFrameUnion"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMETYPEOFFRAMELIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LENGTHOFFRAMELIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_PDUIDOFFRAMELIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_PIDOFFRAMELIST'", "on"="'true'"!]
[!IF "$g_IsPostBuildLoadable = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_GENERATORCOMPATIBILITYVERSION'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_INITDATAHASHCODE'", "on"="$g_IsPostBuildLoadable"!]
[!IF "$g_HasSlave = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LINDRVCALLBACKINDEXTOLINIFCHANNEL'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINIFCHANNELINDEXOFLINDRVCALLBACKINDEXTOLINIFCHANNEL'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LINDRVTOLINIFCHANNEL'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINIFCHANNELINDEXOFLINDRVTOLINIFCHANNEL'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LINIFTOLINTRCVCHANNEL'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_TRCVCHANNELOFLINIFTOLINTRCVCHANNEL'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINIFTOLINTRCVNR'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_TRCVNROFLINIFTOLINTRCVNR'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LININSTFCTTABLE'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LIN_CHECKWAKEUPFCTOFLININSTFCTTABLE'", "on"="'true'"!]
[!IF "$g_IsSlaveOnly = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LIN_GETSTATUSFCTOFLININSTFCTTABLE'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LIN_GOTOSLEEPFCTOFLININSTFCTTABLE'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LIN_SENDFRAMEFCTOFLININSTFCTTABLE'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LIN_GOTOSLEEPINTERNALFCTOFLININSTFCTTABLE'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LIN_WAKEUPFCTOFLININSTFCTTABLE'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LIN_WAKEUPINTERNALFCTOFLININSTFCTTABLE'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_MASTERCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NUMBEROFSCHEDULESOFMASTERCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULECHANGEBEFORESLOTENDOFMASTERCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!IF "$g_LinSmOnlyUL = 'false' and $g_HasMaster = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULEREQCONFFCTLISTIDXOFMASTERCHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULETABLELISTINDENDIDXOFMASTERCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULETABLELISTINDSTARTIDXOFMASTERCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULETABLELISTINDUSEDOFMASTERCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_STATUSCALLAFTERWAKEUPTRANSMISSIONOFMASTERCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_STATUSCALLDELAYAFTERWAKEUPTXINTICKSOFMASTERCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!IF "$g_EvtMasterOn = 'true' and $g_HasMaster = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTFRAMEINFOENDIDXOFMASTERCHANNELCONFIG'", "on"="$g_EvtInfoCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTFRAMEINFOSTARTIDXOFMASTERCHANNELCONFIG'", "on"="$g_EvtInfoCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTFRAMEINFOUSEDOFMASTERCHANNELCONFIG'", "on"="$g_EvtInfoCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NUMBEROFEVTFRAMESOFMASTERCHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true' and $g_HasMaster = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_NUMBEROFSPORADICFRAMESOFMASTERCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NUMBEROFSPORADICUNCFRAMESOFMASTERCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRAMEBYHANDLELISTENDIDXOFMASTERCHANNELCONFIG'", "on"="$g_SporByHndCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRAMEBYHANDLELISTSTARTIDXOFMASTERCHANNELCONFIG'", "on"="$g_SporByHndCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRAMEBYHANDLELISTUSEDOFMASTERCHANNELCONFIG'", "on"="$g_SporByHndCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORADICFRAMEINFOENDIDXOFMASTERCHANNELCONFIG'", "on"="$g_SporSlotCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORADICFRAMEINFOSTARTIDXOFMASTERCHANNELCONFIG'", "on"="$g_SporSlotCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORADICFRAMEINFOUSEDOFMASTERCHANNELCONFIG'", "on"="$g_SporSlotCount > 0"!]
[!ENDIF!][!//
[!IF "$g_J2602RespTol = 'true' and $g_HasMaster = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SLEEPFRAMELENGTHDELAYINTICKSOFMASTERCHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_MASTERCHANNELDATA'", "on"="$g_HasMaster"!]
[!IF "$g_MsgIdCount > 0"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_MESSAGEIDLIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_MESSAGEIDOFMESSAGEIDLIST'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_RespErrCalloutOn = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSIGCHANGEDCALLOUTFCTPTR'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_MultiRespErrCount > 0"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSTATUSSIGNALLIST'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSIGHANDLEOFRESPERRSTATUSSIGNALLIST'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_SaveCfgCalloutOn = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SAVECONFIGURATIONCALLOUTFCTPTR'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULETABLELIST'", "on"="$g_SchedCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ENTRYENDIDXOFSCHEDULETABLELIST'", "on"="$g_SchedCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ENTRYSTARTIDXOFSCHEDULETABLELIST'", "on"="$g_SchedCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ENTRYUSEDOFSCHEDULETABLELIST'", "on"="$g_SchedCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_INVALIDHNDOFSCHEDULETABLELIST'", "on"="$g_SchedHasInvalid"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NUMBEROFSCHEDULEENTRIESOFSCHEDULETABLELIST'", "on"="$g_SchedCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_RESUMEPOSITIONOFSCHEDULETABLELIST'", "on"="$g_SchedCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_RUNMODEOFSCHEDULETABLELIST'", "on"="$g_SchedCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULETABLELISTIND'", "on"="$g_SchedIndCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFCHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFCHANNELDATA'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFCONFIGUREDPIDTABLE'", "on"="$g_CfgPidCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFEVTUNCFRAMEINFOSLAVE'", "on"="$g_SlvEvtCount > 0"!]
[!IF "$g_HasSlave = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFLINDRVCALLBACKINDEXTOLINIFCHANNEL'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFLINDRVTOLINIFCHANNEL'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFMASTERCHANNELDATA'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFSLAVECHANNELDATA'", "on"="$g_HasSlave"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFSLAVEEVTTRANSMITFLAGS'", "on"="$g_SlvEvtCount > 0"!]
[!IF "$g_SporadicSupported = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFSPORTRANSMITFLAGS'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORTRANSMITFLAGS'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRMTOTALNUMBER'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFSYSTEMTOLINIFCHANNEL'", "on"="'true'"!]
[!/* SlaveChannelConfig is ALWAYS STD_ON due to RUNTIME_CHECKING on ConfiguredNAD & RespErrTxFrameIdx */!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_BUSIDLETIMEOUTOFSLAVECHANNELCONFIG'", "on"="$g_HasSlave"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CONFIGUREDNADOFSLAVECHANNELCONFIG'", "on"="'true'", "reason"="'This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available.'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CONFIGUREDPIDTABLEENDIDXOFSLAVECHANNELCONFIG'", "on"="$g_CfgPidCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CONFIGUREDPIDTABLELENGTHOFSLAVECHANNELCONFIG'", "on"="$g_CfgPidCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CONFIGUREDPIDTABLESTARTIDXOFSLAVECHANNELCONFIG'", "on"="$g_CfgPidCount > 0"!]
[!IF "$g_HasSlave = 'true' and $g_NcGeneral = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FUNCTIONIDOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_INITIALNADOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NASTIMEOUTOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SUPPLIERIDOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_VARIANTIDOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!IF "$g_NcRbi3 = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_DATABASEMAJORVEROFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_DATABASEMINORVEROFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_DATABASESOURCEOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_DATABASESUBVEROFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_SlaveJ2602Sup = 'true' and $g_SlaveJ2602All = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_J2602CHANNELSUPPORTOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_HasSlave = 'true' and $g_EvtSlaveOn = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCFRAMEINFOSLAVEENDIDXOFSLAVECHANNELCONFIG'", "on"="$g_SlvEvtCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCFRAMEINFOSLAVESTARTIDXOFSLAVECHANNELCONFIG'", "on"="$g_SlvEvtCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCFRAMEINFOSLAVEUSEDOFSLAVECHANNELCONFIG'", "on"="$g_SlvEvtCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_NUMBEROFSLAVEEVTFRAMESOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_HasSlave = 'true' and $g_LinSmOnlyUL = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_GOTOSLEEPINDFCTLISTIDXOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_HasSlave = 'true' and $g_MsgIdCount > 0"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_MESSAGEIDLISTENDIDXOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_MESSAGEIDLISTLENGTHOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_MESSAGEIDLISTSTARTIDXOFSLAVECHANNELCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELISTRESPERRTXFRAMEIDXOFSLAVECHANNELCONFIG'", "on"="'true'", "reason"="'This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available.'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELISTRESPERRTXFRAMEUSEDOFSLAVECHANNELCONFIG'", "on"="'true'", "reason"="'This preprocessing switch is always STD_ON because the PrecompilePreprocessingStrategy is RUNTIME_CHECKING and feature deactivation conditions are not available.'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_PROTOCOLVERSIONOFSLAVECHANNELCONFIG'", "on"="$g_HasSlave"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSIGNALEXISTSOFSLAVECHANNELCONFIG'", "on"="$g_HasSlave"!]
[!IF "$g_MultiRespErr = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSIGNALHANDLEOFSLAVECHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSTATUSSIGNALLISTENDIDXOFSLAVECHANNELCONFIG'", "on"="$g_MultiRespErrCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSTATUSSIGNALLISTSTARTIDXOFSLAVECHANNELCONFIG'", "on"="$g_MultiRespErrCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSTATUSSIGNALLISTUSEDOFSLAVECHANNELCONFIG'", "on"="$g_MultiRespErrCount > 0"!]
[!ELSE!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSIGNALHANDLEOFSLAVECHANNELCONFIG'", "on"="$g_HasSlave"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_WAKEUPCONFTIMEOUTOFSLAVECHANNELCONFIG'", "on"="$g_HasSlave"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SLAVECHANNELDATA'", "on"="$g_HasSlave"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SLAVEEVTTRANSMITFLAGS'", "on"="$g_SlvEvtCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRAMEBYHANDLELIST'", "on"="$g_SporByHndCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCONDITIONALFRAMEIDXOFSPORUNCFRAMEBYHANDLELIST'", "on"="$g_SporByHndCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRAMEBYPRIORITYLIST'", "on"="$g_SporByPrioCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCONDITIONALFRAMEIDXOFSPORUNCFRAMEBYPRIORITYLIST'", "on"="$g_SporByPrioCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCONDITIONALFRAME'", "on"="$g_SporUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_BITMSKOFSPORUNCONDITIONALFRAME'", "on"="$g_SporUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_BYTEMSKOFSPORUNCONDITIONALFRAME'", "on"="$g_SporUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELISTIDXOFSPORUNCONDITIONALFRAME'", "on"="$g_SporUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORADICFRAMEINFO'", "on"="$g_SporSlotCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRAMEBYPRIORITYLISTENDIDXOFSPORADICFRAMEINFO'", "on"="$g_SporSlotCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRAMEBYPRIORITYLISTSTARTIDXOFSPORADICFRAMEINFO'", "on"="$g_SporSlotCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_UNCFRAMECOUNTOFSPORADICFRAMEINFO'", "on"="$g_SporSlotCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORADICFRAMELOOKUPTABLE'", "on"="$g_SporUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_BITMSKOFSPORADICFRAMELOOKUPTABLE'", "on"="$g_SporUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_BYTEMSKOFSPORADICFRAMELOOKUPTABLE'", "on"="$g_SporUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_TXPDUIDOFSPORADICFRAMELOOKUPTABLE'", "on"="$g_SporUncCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SYSTEMTOLINIFCHANNEL'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINIFCHANNELINDEXOFSYSTEMTOLINIFCHANNEL'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_UNCTXFRMTOTALNUMBER'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_PCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELCONFIGOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELDATAOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELINDTABLEOFPCCONFIG'", "on"="'true'"!]
[!IF "$g_LinWakeupSup = 'true'"!][!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELTODRVWAKEUPINFOOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_LinTrcvWakeupSup = 'true'"!][!CALL "LinIf_CslSw", "name"="'LINIF_CHANNELTOTRCVWAKEUPINFOOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_CfgPidCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_CONFIGUREDPIDTABLEOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_ENTRYOFPCCONFIG'", "on"="$g_EntryCount > 0"!]
[!IF "$g_EvtInfoCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_EVTFRAMEINFOOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCFRAMEINFOSLAVEOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_EvtUncCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_EVTUNCONDITIONALFRAMEINFOOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FINALMAGICNUMBEROFPCCONFIG'", "on"="$g_IsPostBuildLoadable"!]
[!IF "$g_FixedSduCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_FIXEDFRAMESDULISTOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_J2602RespTol = 'false'"!][!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELENGTHDELAYLISTOFPCCONFIG'", "on"="$g_HasFldTable"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_FRAMELISTOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_INITDATAHASHCODEOFPCCONFIG'", "on"="$g_IsPostBuildLoadable"!]
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_CslSw", "name"="'LINIF_LINDRVCALLBACKINDEXTOLINIFCHANNELOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!CALL "LinIf_CslSw", "name"="'LINIF_LINDRVTOLINIFCHANNELOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LINIFTOLINTRCVCHANNELOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINIFTOLINTRCVNROFPCCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!CALL "LinIf_CslSw", "name"="'LINIF_LININSTFCTTABLEOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_MASTERCHANNELCONFIGOFPCCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_MASTERCHANNELDATAOFPCCONFIG'", "on"="$g_HasMaster"!]
[!IF "$g_MsgIdCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_MESSAGEIDLISTOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_MultiRespErrCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_RESPERRSTATUSSIGNALLISTOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULETABLELISTINDOFPCCONFIG'", "on"="$g_SchedIndCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULETABLELISTOFPCCONFIG'", "on"="$g_SchedCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFCHANNELCONFIGOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFCHANNELDATAOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFCONFIGUREDPIDTABLEOFPCCONFIG'", "on"="$g_CfgPidCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFEVTUNCFRAMEINFOSLAVEOFPCCONFIG'", "on"="$g_SlvEvtCount > 0"!]
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFLINDRVCALLBACKINDEXTOLINIFCHANNELOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFLINDRVTOLINIFCHANNELOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFMASTERCHANNELDATAOFPCCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFSLAVECHANNELDATAOFPCCONFIG'", "on"="$g_HasSlave"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFSLAVEEVTTRANSMITFLAGSOFPCCONFIG'", "on"="$g_SlvEvtCount > 0"!]
[!IF "$g_SporadicSupported = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFSPORTRANSMITFLAGSOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORTRANSMITFLAGSOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRMTOTALNUMBEROFPCCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SIZEOFSYSTEMTOLINIFCHANNELOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SLAVECHANNELCONFIGOFPCCONFIG'", "on"="'true'"!]
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_CslSw", "name"="'LINIF_SLAVECHANNELDATAOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_SLAVEEVTTRANSMITFLAGSOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_SporByHndCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRAMEBYHANDLELISTOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_SporByPrioCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCFRAMEBYPRIORITYLISTOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_SPORUNCONDITIONALFRAMEOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_SPORADICFRAMEINFOOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_SPORADICFRAMELOOKUPTABLEOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_SYSTEMTOLINIFCHANNELOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_UNCTXFRMTOTALNUMBEROFPCCONFIG'", "on"="'true'"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCNoReferenceDefines  LinIf No Reference Defines (PRE_COMPILE)
  \brief  These defines are used to indicate unused indexes in data relations.
  \{
*/ 
[!IF "$g_HasFldTable = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_FRAMELENGTHDELAYLISTENDIDXOFCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_NO_FRAMELENGTHDELAYLISTSTARTIDXOFCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_INDCONFFCTIDXOFFRAMELIST'", "value"="'255u'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_NO_TXTRIGGERFCTLISTTXTRIGGERFCTIDXOFFRAMELIST'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_HasFixedFrameUnion = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_FIXEDFRAMESDULISTIDXOFFRAMELIST'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_HasSlvEvtFrameInd = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_EVTUNCFRAMEINFOSLAVEIDXOFFRAMELIST'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_SCHEDULETABLELISTINDENDIDXOFMASTERCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_NO_SCHEDULETABLELISTINDSTARTIDXOFMASTERCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!IF "$g_EvtInfoCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_EVTFRAMEINFOENDIDXOFMASTERCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_NO_EVTFRAMEINFOSTARTIDXOFMASTERCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_SporByHndCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_SPORUNCFRAMEBYHANDLELISTENDIDXOFMASTERCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_NO_SPORUNCFRAMEBYHANDLELISTSTARTIDXOFMASTERCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_SPORADICFRAMEINFOENDIDXOFMASTERCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_NO_SPORADICFRAMEINFOSTARTIDXOFMASTERCHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_ENTRYENDIDXOFSCHEDULETABLELIST'", "value"="'255u'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_NO_ENTRYSTARTIDXOFSCHEDULETABLELIST'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_HasSlave = 'true' and $g_SlvEvtCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_EVTUNCFRAMEINFOSLAVEENDIDXOFSLAVECHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_NO_EVTUNCFRAMEINFOSLAVESTARTIDXOFSLAVECHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_HasSlave = 'true' and $g_MultiRespErrCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_RESPERRSTATUSSIGNALLISTENDIDXOFSLAVECHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_NO_RESPERRSTATUSSIGNALLISTSTARTIDXOFSLAVECHANNELCONFIG'", "value"="'255u'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_FRAMELISTRESPERRTXFRAMEIDXOFSLAVECHANNELCONFIG'", "value"="'255u'", "width"="100"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCEnumExistsDefines  LinIf Enum Exists Defines (PRE_COMPILE)
  \brief  These defines can be used to deactivate enumeration based code sequences if the enumeration value does not exist in the configuration data.
  \{
*/ 
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_MASTERCHANNELCONFIG_NODECHANNELCONFIGOFCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_SLAVECHANNELCONFIG_NODECHANNELCONFIGOFCHANNELCONFIG'", "on"="$g_HasSlave"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_MASTERCHANNELDATA_NODECHANNELDATAOFCHANNELCONFIG'", "on"="$g_HasMaster"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_SLAVECHANNELDATA_NODECHANNELDATAOFCHANNELCONFIG'", "on"="$g_HasSlave"!]
[!IF "$g_PduROnlyUL = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_RXINDFCTLIST_INDCONFFCTOFFRAMELIST'", "on"="$g_NumRxIndFct > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_TXCONFFCTLIST_INDCONFFCTOFFRAMELIST'", "on"="$g_NumTxConfFct > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_NO_INDCONFFCTOFFRAMELIST'", "on"="'true'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_EVTFRAMEINFO_FIXEDFRAMESDULISTOFFRAMELIST'", "on"="$g_EvtInfoCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_FIXEDFRAMESDULIST_FIXEDFRAMESDULISTOFFRAMELIST'", "on"="$g_FixedSduCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_SPORADICFRAMEINFO_FIXEDFRAMESDULISTOFFRAMELIST'", "on"="$g_SporSlotCount > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_EXISTS_NO_FIXEDFRAMESDULISTOFFRAMELIST'", "on"="$g_HasFixedFrameUnion"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCEnumDefines  LinIf Enum Defines (PRE_COMPILE)
  \brief  These defines are the enumeration values of enumeration based CONST and VAR data.
  \{
*/ 
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LINIF_MASTERCHANNELCONFIG_NODECHANNELCONFIGOFCHANNELCONFIG'", "value"="'0x00u'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_Define", "name"="'LINIF_SLAVECHANNELCONFIG_NODECHANNELCONFIGOFCHANNELCONFIG'", "value"="'0x01u'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LINIF_MASTERCHANNELDATA_NODECHANNELDATAOFCHANNELCONFIG'", "value"="'0x00u'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_Define", "name"="'LINIF_SLAVECHANNELDATA_NODECHANNELDATAOFCHANNELCONFIG'", "value"="'0x01u'", "width"="100"!][!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
[!IF "$g_NumRxIndFct > 0"!][!CALL "LinIf_Define", "name"="'LINIF_RXINDFCTLIST_INDCONFFCTOFFRAMELIST'", "value"="'0x00u'", "width"="100"!][!ENDIF!][!//
[!IF "$g_NumTxConfFct > 0"!][!CALL "LinIf_Define", "name"="'LINIF_TXCONFFCTLIST_INDCONFFCTOFFRAMELIST'", "value"="'0x01u'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_INDCONFFCTOFFRAMELIST'", "value"="'0xFFu'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_HasFixedFrameUnion = 'true'"!][!//
[!IF "$g_EvtInfoCount > 0"!][!CALL "LinIf_Define", "name"="'LINIF_EVTFRAMEINFO_FIXEDFRAMESDULISTOFFRAMELIST'", "value"="'0x00u'", "width"="100"!][!ENDIF!][!//
[!IF "$g_FixedSduCount > 0"!][!CALL "LinIf_Define", "name"="'LINIF_FIXEDFRAMESDULIST_FIXEDFRAMESDULISTOFFRAMELIST'", "value"="'0x01u'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!CALL "LinIf_Define", "name"="'LINIF_SPORADICFRAMEINFO_FIXEDFRAMESDULISTOFFRAMELIST'", "value"="'0x02u'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LINIF_NO_FIXEDFRAMESDULISTOFFRAMELIST'", "value"="'0xFFu'", "width"="100"!]
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCIsReducedToDefineDefines  LinIf Is Reduced To Define Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/ 
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELENGTHDELAYLISTENDIDXOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELENGTHDELAYLISTSTARTIDXOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELENGTHDELAYLISTUSEDOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELISTENDIDXOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELISTSTARTIDXOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_LINDRIVERSTARTUPSTATEOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_NODECHANNELCONFIGIDXOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_NODECHANNELCONFIGOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_NODECHANNELDATAIDXOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_NODECHANNELDATAOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_NODETYPEOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_STARTUPSTATEOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_TIMEBASEOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_WAKEUPDELAYEXTERNALOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_WAKEUPDELAYINTERNALOFCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_LINCHANNELINDEXOFCHANNELINDTABLE'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SYSTEMCHANNELINDEXOFCHANNELINDTABLE'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_DELAYINTIMEBASETICKSOFENTRY'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELISTIDXOFENTRY'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELENGTHDELAYOFFRAMELENGTHDELAYLIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_CHECKSUMTYPEOFFRAMELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_DIRECTIONOFFRAMELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMETYPEOFFRAMELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_LENGTHOFFRAMELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_PDUIDOFFRAMELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_PIDOFFRAMELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_NUMBEROFSCHEDULESOFMASTERCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SCHEDULECHANGEBEFORESLOTENDOFMASTERCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SCHEDULETABLELISTINDENDIDXOFMASTERCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SCHEDULETABLELISTINDSTARTIDXOFMASTERCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SCHEDULETABLELISTINDUSEDOFMASTERCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_STATUSCALLAFTERWAKEUPTRANSMISSIONOFMASTERCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_STATUSCALLDELAYAFTERWAKEUPTXINTICKSOFMASTERCHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_ENTRYENDIDXOFSCHEDULETABLELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_ENTRYSTARTIDXOFSCHEDULETABLELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_ENTRYUSEDOFSCHEDULETABLELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_NUMBEROFSCHEDULEENTRIESOFSCHEDULETABLELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_RESUMEPOSITIONOFSCHEDULETABLELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_RUNMODEOFSCHEDULETABLELIST'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SCHEDULETABLELISTIND'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_CONFIGUREDNADOFSLAVECHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELISTRESPERRTXFRAMEIDXOFSLAVECHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELISTRESPERRTXFRAMEUSEDOFSLAVECHANNELCONFIG'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_LINIFCHANNELINDEXOFSYSTEMTOLINIFCHANNEL'", "on"="'false'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_CHANNELCONFIGOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_CHANNELDATAOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_CHANNELINDTABLEOFPCCONFIG'", "on"="'true'"!]
[!IF "$g_EntryCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_ENTRYOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELENGTHDELAYLISTOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_FRAMELISTOFPCCONFIG'", "on"="'true'"!]
[!IF "$g_HasMaster = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_MASTERCHANNELCONFIGOFPCCONFIG'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_MASTERCHANNELDATAOFPCCONFIG'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SCHEDULETABLELISTINDOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SCHEDULETABLELISTOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SLAVECHANNELCONFIGOFPCCONFIG'", "on"="'true'"!]
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SLAVECHANNELDATAOFPCCONFIG'", "on"="'true'"!][!ENDIF!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_ISDEF_SYSTEMTOLINIFCHANNELOFPCCONFIG'", "on"="'true'"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCEqualsAlwaysToDefines  LinIf Equals Always To Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define contains the always equals value.
  \{
*/ 
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELENGTHDELAYLISTENDIDXOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELENGTHDELAYLISTSTARTIDXOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELENGTHDELAYLISTUSEDOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELISTENDIDXOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELISTSTARTIDXOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_LINDRIVERSTARTUPSTATEOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_NODECHANNELCONFIGIDXOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_NODECHANNELCONFIGOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_NODECHANNELDATAIDXOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_NODECHANNELDATAOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_NODETYPEOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_STARTUPSTATEOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_TIMEBASEOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_WAKEUPDELAYEXTERNALOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_WAKEUPDELAYINTERNALOFCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_LINCHANNELINDEXOFCHANNELINDTABLE'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SYSTEMCHANNELINDEXOFCHANNELINDTABLE'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_DELAYINTIMEBASETICKSOFENTRY'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELISTIDXOFENTRY'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELENGTHDELAYOFFRAMELENGTHDELAYLIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_CHECKSUMTYPEOFFRAMELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_DIRECTIONOFFRAMELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMETYPEOFFRAMELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_LENGTHOFFRAMELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_PDUIDOFFRAMELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_PIDOFFRAMELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_NUMBEROFSCHEDULESOFMASTERCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SCHEDULECHANGEBEFORESLOTENDOFMASTERCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SCHEDULETABLELISTINDENDIDXOFMASTERCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SCHEDULETABLELISTINDSTARTIDXOFMASTERCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SCHEDULETABLELISTINDUSEDOFMASTERCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_STATUSCALLAFTERWAKEUPTRANSMISSIONOFMASTERCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_STATUSCALLDELAYAFTERWAKEUPTXINTICKSOFMASTERCHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_ENTRYENDIDXOFSCHEDULETABLELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_ENTRYSTARTIDXOFSCHEDULETABLELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_ENTRYUSEDOFSCHEDULETABLELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_NUMBEROFSCHEDULEENTRIESOFSCHEDULETABLELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_RESUMEPOSITIONOFSCHEDULETABLELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_RUNMODEOFSCHEDULETABLELIST'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SCHEDULETABLELISTIND'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_CONFIGUREDNADOFSLAVECHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELISTRESPERRTXFRAMEIDXOFSLAVECHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELISTRESPERRTXFRAMEUSEDOFSLAVECHANNELCONFIG'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_LINIFCHANNELINDEXOFSYSTEMTOLINIFCHANNEL'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_CHANNELCONFIGOFPCCONFIG'", "val"="'LinIf_ChannelConfig'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_CHANNELDATAOFPCCONFIG'", "val"="'LinIf_ChannelData'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_CHANNELINDTABLEOFPCCONFIG'", "val"="'LinIf_ChannelIndTable'"!]
[!IF "$g_EntryCount > 0"!][!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_ENTRYOFPCCONFIG'", "val"="'LinIf_Entry'"!][!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELENGTHDELAYLISTOFPCCONFIG'", "val"="'LinIf_FrameLengthDelayList'"!][!ENDIF!][!//
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_FRAMELISTOFPCCONFIG'", "val"="'LinIf_FrameList'"!]
[!IF "$g_HasMaster = 'true'"!][!//
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_MASTERCHANNELCONFIGOFPCCONFIG'", "val"="'LinIf_MasterChannelConfig'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_MASTERCHANNELDATAOFPCCONFIG'", "val"="'LinIf_MasterChannelData.raw'"!]
[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SCHEDULETABLELISTINDOFPCCONFIG'", "val"="'LinIf_ScheduleTableListInd'"!][!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SCHEDULETABLELISTOFPCCONFIG'", "val"="'LinIf_ScheduleTableList'"!][!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SLAVECHANNELCONFIGOFPCCONFIG'", "val"="'LinIf_SlaveChannelConfig'"!]
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SLAVECHANNELDATAOFPCCONFIG'", "val"="'LinIf_SlaveChannelData.raw'"!]
[!ELSE!][!//
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SLAVECHANNELCONFIGOFPCCONFIG'", "val"="'NULL_PTR'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslEq2", "name"="'LINIF_EQ2_SYSTEMTOLINIFCHANNELOFPCCONFIG'", "val"="'LinIf_SystemToLinIfChannel'"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCSymbolicInitializationPointers  LinIf Symbolic Initialization Pointers (PRE_COMPILE)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_Config_Ptr'", "value"="'NULL_PTR  /**< symbolic identifier which shall be used to initialize LinIf */'", "width"="100"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCInitializationSymbols  LinIf Initialization Symbols (PRE_COMPILE)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_Config'", "value"="'NULL_PTR  /**< symbolic identifier which could be used to initialize LinIf */'", "width"="100"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCGeneral  LinIf General (PRE_COMPILE)
  \brief  General constant defines not associated with a group of defines.
  \{
*/ 
[!CALL "LinIf_CslSw", "name"="'LINIF_CHECK_INIT_POINTER'", "on"="'false'", "reason"="'STD_ON if the init pointer shall not be used as NULL_PTR and a check shall validate this.'"!]
[!CALL "LinIf_Define", "name"="'LINIF_FINAL_MAGIC_NUMBER'", "value"="'0x3E1Eu  /**< the precompile constant to validate the size of the initialization structure at initialization time of LinIf */'", "width"="100"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_INDIVIDUAL_POSTBUILD'", "on"="'false'", "reason"="'the precompile constant to check, that the module is individual postbuildable. The module LinIf is not configured to be postbuild capable.'"!]
[!CALL "LinIf_Define", "name"="'LINIF_INIT_DATA'", "value"="'LINIF_CONST  /**< CompilerMemClassDefine for the initialization data. */'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LINIF_INIT_DATA_HASH_CODE'", "value"="'-84159238  /**< the precompile constant to validate the initialization structure at initialization time of LinIf with a hashcode. The seed value is 0x3E1Eu */'", "width"="100"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_USE_ECUM_BSW_ERROR_HOOK'", "on"="'false'", "reason"="'STD_ON if the EcuM_BswErrorHook shall be called in the ConfigPtr check.'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_USE_INIT_POINTER'", "on"="$g_IsPostBuildLoadable", "reason"="'STD_ON if the init pointer LinIf shall be used.'"!]
/** 
  \}
*/ 
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* 2. LINK / POST_BUILD CONSTANT MACROS                                  */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_Emit_LTDataSwitches"!][!//
/** 
  \defgroup  LinIfLTDataSwitches  LinIf Data Switches  (LINK)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
[!IF "$g_HasLinkData = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LTCONFIG'", "on"="'true'"!]
[!IF "$g_TrcvSupported = 'true'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LINTRCV_CHECKWAKEUPFCT'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINTRCV_GETBUSWUREASONFCT'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINTRCV_GETOPMODEFCT'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINTRCV_SETOPMODEFCT'", "on"="'true'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LINTRCV_SETWAKEUPMODEFCT'", "on"="'true'"!]
[!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_RXINDFCTLIST'", "on"="$g_NumRxIndFct > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_TXCONFFCTLIST'", "on"="$g_NumTxConfFct > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_TXTRIGGERFCTLIST'", "on"="$g_NumTxTrigFct > 0"!]
[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_GOTOSLEEPCONFFCTLIST'", "on"="$g_NumGotoSleepConfFct > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_GOTOSLEEPINDFCTLIST'", "on"="$g_NumGotoSleepIndFct > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_SCHEDULEREQCONFFCTLIST'", "on"="$g_NumSchedReqFct > 0"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_WAKEUPCONFFCTLIST'", "on"="$g_NumWakeupConfFct > 0"!]
[!ENDIF!][!//
[!ELSE!][!//
[!CALL "LinIf_CslSw", "name"="'LINIF_LTCONFIG'", "on"="'false'", "reason"="'the module configuration is VARIANT_PRE_COMPILE.'"!]
[!ENDIF!][!//
/** 
  \}
*/ 
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_Emit_PBDataSwitches"!][!//
/** 
  \defgroup  LinIfPBDataSwitches  LinIf Data Switches  (POST_BUILD)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
[!CALL "LinIf_CslSw", "name"="'LINIF_PBCONFIG'", "on"="'false'", "reason"="'the module configuration is VARIANT_PRE_COMPILE.'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_LTCONFIGIDXOFPBCONFIG'", "on"="'false'", "reason"="'the module configuration is VARIANT_PRE_COMPILE.'"!]
[!CALL "LinIf_CslSw", "name"="'LINIF_PCCONFIGIDXOFPBCONFIG'", "on"="'false'", "reason"="'the module configuration is VARIANT_PRE_COMPILE.'"!]
/** 
  \}
*/ 
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* 3. PRE_COMPILE FUNCTION MACROS                                        */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_Emit_PCFunctionMacros"!][!//
/** 
  \defgroup  LinIfPCGetConstantDuplicatedRootDataMacros  LinIf Get Constant Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated by constance root data elements.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_GetChannelConfigOfPCConfig()'", "value"="'LinIf_ChannelConfig  /**< the pointer to LinIf_ChannelConfig */'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetChannelDataOfPCConfig()'", "value"="'LinIf_ChannelData  /**< the pointer to LinIf_ChannelData */'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetChannelIndTableOfPCConfig()'", "value"="'LinIf_ChannelIndTable  /**< the pointer to LinIf_ChannelIndTable */'", "width"="100"!]
[!IF "$g_LinWakeupSup = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetChannelToDrvWakeupInfoOfPCConfig()'", "value"="'LinIf_ChannelToDrvWakeupInfo'", "width"="100"!][!ENDIF!][!//
[!IF "$g_LinTrcvWakeupSup = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetChannelToTrcvWakeupInfoOfPCConfig()'", "value"="'LinIf_ChannelToTrcvWakeupInfo'", "width"="100"!][!ENDIF!][!//
[!IF "$g_CfgPidCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetConfiguredPIDTableOfPCConfig()'", "value"="'LinIf_ConfiguredPIDTable'", "width"="100"!][!ENDIF!][!//
[!IF "$g_EntryCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetEntryOfPCConfig()'", "value"="'LinIf_Entry  /**< the pointer to LinIf_Entry */'", "width"="100"!][!ENDIF!][!//
[!IF "$g_EvtInfoCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetEvtFrameInfoOfPCConfig()'", "value"="'LinIf_EvtFrameInfo'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetEvtUncFrameInfoSlaveOfPCConfig()'", "value"="'LinIf_EvtUncFrameInfoSlave'", "width"="100"!][!ENDIF!][!//
[!IF "$g_EvtUncCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetEvtUnconditionalFrameInfoOfPCConfig()'", "value"="'LinIf_EvtUnconditionalFrameInfo'", "width"="100"!][!ENDIF!][!//
[!IF "$g_FixedSduCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetFixedFrameSduListOfPCConfig()'", "value"="'LinIf_FixedFrameSduList'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetFrameLengthDelayListOfPCConfig()'", "value"="'LinIf_FrameLengthDelayList  /**< the pointer to LinIf_FrameLengthDelayList */'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameListOfPCConfig()'", "value"="'LinIf_FrameList  /**< the pointer to LinIf_FrameList */'", "width"="100"!]
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetLinDrvCallbackIndexToLinIfChannelOfPCConfig()'", "value"="'LinIf_LinDrvCallbackIndexToLinIfChannel'", "width"="100"!][!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!CALL "LinIf_Define", "name"="'LinIf_GetLinDrvToLinIfChannelOfPCConfig()'", "value"="'LinIf_LinDrvToLinIfChannel'", "width"="100"!][!ENDIF!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetLinIfToLinTrcvChannelOfPCConfig()'", "value"="'LinIf_LinIfToLinTrcvChannel'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLinIfToLinTrcvNrOfPCConfig()'", "value"="'LinIf_LinIfToLinTrcvNr'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetLinInstFctTableOfPCConfig()'", "value"="'LinIf_LinInstFctTable'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetMasterChannelConfigOfPCConfig()'", "value"="'LinIf_MasterChannelConfig  /**< the pointer to LinIf_MasterChannelConfig */'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetMasterChannelDataOfPCConfig()'", "value"="'LinIf_MasterChannelData.raw  /**< the pointer to LinIf_MasterChannelData */'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetMessageIdListOfPCConfig()'", "value"="'LinIf_MessageIdList'", "width"="100"!][!ENDIF!][!//
[!IF "$g_MultiRespErrCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetRespErrStatusSignalListOfPCConfig()'", "value"="'LinIf_RespErrStatusSignalList'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetScheduleTableListIndOfPCConfig()'", "value"="'LinIf_ScheduleTableListInd  /**< the pointer to LinIf_ScheduleTableListInd */'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetScheduleTableListOfPCConfig()'", "value"="'LinIf_ScheduleTableList  /**< the pointer to LinIf_ScheduleTableList */'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfChannelConfigOfPCConfig()'", "value"="concat(num:i($g_NumChannels), 'u  /**< the number of accomplishable value elements in LinIf_ChannelConfig */')", "width"="100"!]
[!IF "$g_CfgPidCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfConfiguredPIDTableOfPCConfig()'", "value"="concat(num:i($g_CfgPidCount), 'u')", "width"="100"!][!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfEvtUncFrameInfoSlaveOfPCConfig()'", "value"="concat(num:i($g_SlvEvtCount), 'u')", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfLinDrvCallbackIndexToLinIfChannelOfPCConfig()'", "value"="concat(num:i($g_CbkIdxToLinIfSize), 'u')", "width"="100"!][!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfLinDrvToLinIfChannelOfPCConfig()'", "value"="concat(num:i($g_LinDrvToLinIfSize), 'u')", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfMasterChannelDataOfPCConfig()'", "value"="concat(num:i($g_NumMaster), 'u  /**< the number of accomplishable value elements in LinIf_MasterChannelData */')", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfSlaveChannelDataOfPCConfig()'", "value"="concat(num:i($g_NumSlave), 'u')", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfSporTransmitFlagsOfPCConfig()'", "value"="concat(num:i($g_SporMaxBytes), 'u')", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSporTransmitFlagsOfPCConfig()'", "value"="'LinIf_SporTransmitFlags'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSporUncFrmTotalNumberOfPCConfig()'", "value"="'LinIf_SporUncFrmTotalNumber'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfSystemToLinIfChannelOfPCConfig()'", "value"="concat(num:i($g_NumComMChannels), 'u  /**< the number of accomplishable value elements in LinIf_SystemToLinIfChannel */')", "width"="100"!]
[!IF "$g_HasSlave = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSlaveChannelConfigOfPCConfig()'", "value"="'LinIf_SlaveChannelConfig'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSlaveChannelDataOfPCConfig()'", "value"="'LinIf_SlaveChannelData.raw'", "width"="100"!]
[!ELSE!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSlaveChannelConfigOfPCConfig()'", "value"="'NULL_PTR  /**< the pointer to LinIf_SlaveChannelConfig */'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSlaveEvtTransmitFlagsOfPCConfig()'", "value"="'LinIf_SlaveEvtTransmitFlags'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporByHndCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSporUncFrameByHandleListOfPCConfig()'", "value"="'LinIf_SporUncFrameByHandleList'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporByPrioCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSporUncFrameByPriorityListOfPCConfig()'", "value"="'LinIf_SporUncFrameByPriorityList'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSporUnconditionalFrameOfPCConfig()'", "value"="'LinIf_SporUnconditionalFrame'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSporadicFrameInfoOfPCConfig()'", "value"="'LinIf_SporadicFrameInfo'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSporadicFrameLookupTableOfPCConfig()'", "value"="'LinIf_SporadicFrameLookupTable'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSystemToLinIfChannelOfPCConfig()'", "value"="'LinIf_SystemToLinIfChannel  /**< the pointer to LinIf_SystemToLinIfChannel */'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetUncTxFrmTotalNumberOfPCConfig()'", "value"="concat(num:i($g_UncTxFrmTotalNumber), 'u  /**< Number of unconditional Tx frames */')", "width"="100"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCGetDuplicatedRootDataMacros  LinIf Get Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated root data elements.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfChannelDataOfPCConfig()'", "value"="'LinIf_GetSizeOfChannelConfigOfPCConfig()  /**< the number of accomplishable value elements in LinIf_ChannelData */'", "width"="100"!]
[!IF "$g_SlvEvtCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfSlaveEvtTransmitFlagsOfPCConfig()'", "value"="'LinIf_GetSizeOfEvtUncFrameInfoSlaveOfPCConfig()'", "width"="100"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCGetDataMacros  LinIf Get Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read CONST and VAR data.
  \{
*/ 
[!IF "$g_HasFldTable = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameLengthDelayListEndIdxOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].FrameLengthDelayListEndIdxOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameLengthDelayListStartIdxOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].FrameLengthDelayListStartIdxOfChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetGotoSleepConfFctListIdxOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].GotoSleepConfFctListIdxOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetWakeupConfFctListIdxOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].WakeupConfFctListIdxOfChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetLinInstFctTableIdxOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].LinInstFctTableIdxOfChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameListEndIdxOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].FrameListEndIdxOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameListStartIdxOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].FrameListStartIdxOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLinDriverStartupStateOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].LinDriverStartupStateOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetNodeChannelConfigIdxOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].NodeChannelConfigIdxOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetNodeChannelConfigOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].NodeChannelConfigOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetNodeChannelDataIdxOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].NodeChannelDataIdxOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetNodeChannelDataOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].NodeChannelDataOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetNodeTypeOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].NodeTypeOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetStartupStateOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].StartupStateOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetTimeBaseOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].TimeBaseOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetWakeupDelayExternalOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].WakeupDelayExternalOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetWakeupDelayInternalOfChannelConfig(Index)'", "value"="'(LinIf_GetChannelConfigOfPCConfig()[(Index)].WakeupDelayInternalOfChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetChannelData(Index)'", "value"="'(LinIf_GetChannelDataOfPCConfig()[(Index)])'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLinChannelIndexOfChannelIndTable(Index)'", "value"="'(LinIf_GetChannelIndTableOfPCConfig()[(Index)].LinChannelIndexOfChannelIndTable)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSystemChannelIndexOfChannelIndTable(Index)'", "value"="'(LinIf_GetChannelIndTableOfPCConfig()[(Index)].SystemChannelIndexOfChannelIndTable)'", "width"="100"!]
[!IF "$g_LinWakeupSup = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetLinWakeupSourceOfChannelToDrvWakeupInfo(Index)'", "value"="'(LinIf_GetChannelToDrvWakeupInfoOfPCConfig()[(Index)].LinWakeupSourceOfChannelToDrvWakeupInfo)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_LinTrcvWakeupSup = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetLinTrcvWakeupSourceOfChannelToTrcvWakeupInfo(Index)'", "value"="'(LinIf_GetChannelToTrcvWakeupInfoOfPCConfig()[(Index)].LinTrcvWakeupSourceOfChannelToTrcvWakeupInfo)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_CfgPidCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetConfiguredPIDTable(Index)'", "value"="'(LinIf_GetConfiguredPIDTableOfPCConfig()[(Index)])'", "width"="100"!][!ENDIF!][!//
[!IF "$g_EntryCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetDelayInTimebaseTicksOfEntry(Index)'", "value"="'(LinIf_GetEntryOfPCConfig()[(Index)].DelayInTimebaseTicksOfEntry)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameListIdxOfEntry(Index)'", "value"="'(LinIf_GetEntryOfPCConfig()[(Index)].FrameListIdxOfEntry)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_EvtInfoCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetCollResolvSchedHandleOfEvtFrameInfo(Index)'", "value"="'(LinIf_GetEvtFrameInfoOfPCConfig()[(Index)].CollResolvSchedHandleOfEvtFrameInfo)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetEvtUnconditionalFrameInfoEndIdxOfEvtFrameInfo(Index)'", "value"="'(LinIf_GetEvtFrameInfoOfPCConfig()[(Index)].EvtUnconditionalFrameInfoEndIdxOfEvtFrameInfo)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetEvtUnconditionalFrameInfoStartIdxOfEvtFrameInfo(Index)'", "value"="'(LinIf_GetEvtFrameInfoOfPCConfig()[(Index)].EvtUnconditionalFrameInfoStartIdxOfEvtFrameInfo)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameListIdxOfEvtUncFrameInfoSlave(Index)'", "value"="'(LinIf_GetEvtUncFrameInfoSlaveOfPCConfig()[(Index)].FrameListIdxOfEvtUncFrameInfoSlave)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetPidEvtOfEvtUncFrameInfoSlave(Index)'", "value"="'(LinIf_GetEvtUncFrameInfoSlaveOfPCConfig()[(Index)].PidEvtOfEvtUncFrameInfoSlave)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetTxPduIdOfEvtUncFrameInfoSlave(Index)'", "value"="'(LinIf_GetEvtUncFrameInfoSlaveOfPCConfig()[(Index)].TxPduIdOfEvtUncFrameInfoSlave)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_EvtUncCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameListIdxOfEvtUnconditionalFrameInfo(Index)'", "value"="'(LinIf_GetEvtUnconditionalFrameInfoOfPCConfig()[(Index)].FrameListIdxOfEvtUnconditionalFrameInfo)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetPidOfEvtUnconditionalFrameInfo(Index)'", "value"="'(LinIf_GetEvtUnconditionalFrameInfoOfPCConfig()[(Index)].PidOfEvtUnconditionalFrameInfo)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_FixedSduCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSduByteOfFixedFrameSduList(Index)'", "value"="'(LinIf_GetFixedFrameSduListOfPCConfig()[(Index)].SduByteOfFixedFrameSduList)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetFrameLengthDelayOfFrameLengthDelayList(Index)'", "value"="'(LinIf_GetFrameLengthDelayListOfPCConfig()[(Index)].FrameLengthDelayOfFrameLengthDelayList)'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetChecksumTypeOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].ChecksumTypeOfFrameList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetDirectionOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].DirectionOfFrameList)'", "width"="100"!]
[!IF "$g_J2602RespTol = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetFrameLengthDelayInTicksOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].FrameLengthDelayInTicksOfFrameList)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasSlvEvtFrameInd = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetEvtUncFrameInfoSlaveIdxOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].EvtUncFrameInfoSlaveIdxOfFrameList)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetIndConfFctIdxOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].IndConfFctIdxOfFrameList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetIndConfFctOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].IndConfFctOfFrameList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetTxTriggerFctListTxTriggerFctIdxOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].TxTriggerFctListTxTriggerFctIdxOfFrameList)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_HasFixedFrameUnion = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetFixedFrameSduListIdxOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].FixedFrameSduListIdxOfFrameList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetFixedFrameSduListOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].FixedFrameSduListOfFrameList)'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameTypeOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].FrameTypeOfFrameList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLengthOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].LengthOfFrameList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetPduIdOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].PduIdOfFrameList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetPidOfFrameList(Index)'", "value"="'(LinIf_GetFrameListOfPCConfig()[(Index)].PidOfFrameList)'", "width"="100"!]
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetLinIfChannelIndexOfLinDrvCallbackIndexToLinIfChannel(Index)'", "value"="'(LinIf_GetLinDrvCallbackIndexToLinIfChannelOfPCConfig()[(Index)].LinIfChannelIndexOfLinDrvCallbackIndexToLinIfChannel)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!CALL "LinIf_Define", "name"="'LinIf_GetLinIfChannelIndexOfLinDrvToLinIfChannel(Index)'", "value"="'(LinIf_GetLinDrvToLinIfChannelOfPCConfig()[(Index)].LinIfChannelIndexOfLinDrvToLinIfChannel)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetTrcvChannelOfLinIfToLinTrcvChannel(Index)'", "value"="'(LinIf_GetLinIfToLinTrcvChannelOfPCConfig()[(Index)].TrcvChannelOfLinIfToLinTrcvChannel)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetTrcvNrOfLinIfToLinTrcvNr(Index)'", "value"="'(LinIf_GetLinIfToLinTrcvNrOfPCConfig()[(Index)].TrcvNrOfLinIfToLinTrcvNr)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetLin_CheckWakeupFctOfLinInstFctTable(Index)'", "value"="'(LinIf_GetLinInstFctTableOfPCConfig()[(Index)].Lin_CheckWakeupFctOfLinInstFctTable)'", "width"="100"!]
[!IF "$g_IsSlaveOnly = 'false'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetLin_GetStatusFctOfLinInstFctTable(Index)'", "value"="'(LinIf_GetLinInstFctTableOfPCConfig()[(Index)].Lin_GetStatusFctOfLinInstFctTable)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLin_GoToSleepFctOfLinInstFctTable(Index)'", "value"="'(LinIf_GetLinInstFctTableOfPCConfig()[(Index)].Lin_GoToSleepFctOfLinInstFctTable)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLin_SendFrameFctOfLinInstFctTable(Index)'", "value"="'(LinIf_GetLinInstFctTableOfPCConfig()[(Index)].Lin_SendFrameFctOfLinInstFctTable)'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetLin_GoToSleepInternalFctOfLinInstFctTable(Index)'", "value"="'(LinIf_GetLinInstFctTableOfPCConfig()[(Index)].Lin_GoToSleepInternalFctOfLinInstFctTable)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLin_WakeupFctOfLinInstFctTable(Index)'", "value"="'(LinIf_GetLinInstFctTableOfPCConfig()[(Index)].Lin_WakeupFctOfLinInstFctTable)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLin_WakeupInternalFctOfLinInstFctTable(Index)'", "value"="'(LinIf_GetLinInstFctTableOfPCConfig()[(Index)].Lin_WakeupInternalFctOfLinInstFctTable)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetNumberOfSchedulesOfMasterChannelConfig(Index)'", "value"="'((LinIf_SchHandleType)LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].NumberOfSchedulesOfMasterChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_IsScheduleChangeBeforeSlotEndOfMasterChannelConfig(Index)'", "value"="'((LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].ScheduleChangeBeforeSlotEndOfMasterChannelConfig) != FALSE)'", "width"="100"!]
[!IF "$g_LinSmOnlyUL = 'false'"!][!CALL "LinIf_Define", "name"="'LinIf_GetScheduleReqConfFctListIdxOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].ScheduleReqConfFctListIdxOfMasterChannelConfig)'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetScheduleTableListIndEndIdxOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].ScheduleTableListIndEndIdxOfMasterChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetScheduleTableListIndStartIdxOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].ScheduleTableListIndStartIdxOfMasterChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetStatusCallAfterWakeupTransmissionOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].StatusCallAfterWakeupTransmissionOfMasterChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetStatusCallDelayAfterWakeupTxInTicksOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].StatusCallDelayAfterWakeupTxInTicksOfMasterChannelConfig)'", "width"="100"!]
[!IF "$g_EvtMasterOn = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetNumberOfEvtFramesOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].NumberOfEvtFramesOfMasterChannelConfig)'", "width"="100"!]
[!IF "$g_EvtInfoCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetEvtFrameInfoEndIdxOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].EvtFrameInfoEndIdxOfMasterChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetEvtFrameInfoStartIdxOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].EvtFrameInfoStartIdxOfMasterChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetNumberOfSporadicFramesOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].NumberOfSporadicFramesOfMasterChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetNumberOfSporadicUncFramesOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].NumberOfSporadicUncFramesOfMasterChannelConfig)'", "width"="100"!]
[!IF "$g_SporByHndCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSporUncFrameByHandleListEndIdxOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].SporUncFrameByHandleListEndIdxOfMasterChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSporUncFrameByHandleListStartIdxOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].SporUncFrameByHandleListStartIdxOfMasterChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSporadicFrameInfoEndIdxOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].SporadicFrameInfoEndIdxOfMasterChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSporadicFrameInfoStartIdxOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].SporadicFrameInfoStartIdxOfMasterChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_J2602RespTol = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetSleepFrameLengthDelayInTicksOfMasterChannelConfig(Index)'", "value"="'(LinIf_GetMasterChannelConfigOfPCConfig()[(Index)].SleepFrameLengthDelayInTicksOfMasterChannelConfig)'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetMasterChannelData(Index)'", "value"="'(LinIf_GetMasterChannelDataOfPCConfig()[(Index)])'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetMessageIdOfMessageIdList(Index)'", "value"="'(LinIf_GetMessageIdListOfPCConfig()[(Index)].MessageIdOfMessageIdList)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_MultiRespErrCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetRespErrSigHandleOfRespErrStatusSignalList(Index)'", "value"="'(LinIf_GetRespErrStatusSignalListOfPCConfig()[(Index)].RespErrSigHandleOfRespErrStatusSignalList)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetEntryEndIdxOfScheduleTableList(Index)'", "value"="'(LinIf_GetScheduleTableListOfPCConfig()[(Index)].EntryEndIdxOfScheduleTableList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetEntryStartIdxOfScheduleTableList(Index)'", "value"="'(LinIf_GetScheduleTableListOfPCConfig()[(Index)].EntryStartIdxOfScheduleTableList)'", "width"="100"!]
[!IF "$g_SchedHasInvalid = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_IsInvalidHndOfScheduleTableList(Index)'", "value"="'((LinIf_GetScheduleTableListOfPCConfig()[(Index)].InvalidHndOfScheduleTableList) != FALSE)'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetNumberOfScheduleEntriesOfScheduleTableList(Index)'", "value"="'(LinIf_GetScheduleTableListOfPCConfig()[(Index)].NumberOfScheduleEntriesOfScheduleTableList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetResumePositionOfScheduleTableList(Index)'", "value"="'(LinIf_GetScheduleTableListOfPCConfig()[(Index)].ResumePositionOfScheduleTableList)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetRunModeOfScheduleTableList(Index)'", "value"="'(LinIf_GetScheduleTableListOfPCConfig()[(Index)].RunModeOfScheduleTableList)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetScheduleTableListInd(Index)'", "value"="'(LinIf_GetScheduleTableListIndOfPCConfig()[(Index)])'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetBusIdleTimeoutOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].BusIdleTimeoutOfSlaveChannelConfig)'", "width"="100"!]
[!IF "$g_CfgPidCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetConfiguredPIDTableEndIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].ConfiguredPIDTableEndIdxOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetConfiguredPIDTableLengthOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].ConfiguredPIDTableLengthOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetConfiguredPIDTableStartIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].ConfiguredPIDTableStartIdxOfSlaveChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_NcGeneral = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetFunctionIdOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].FunctionIdOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetInitialNADOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].InitialNADOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetNasTimeoutOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].NasTimeoutOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSupplierIdOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].SupplierIdOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetVariantIdOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].VariantIdOfSlaveChannelConfig)'", "width"="100"!]
[!IF "$g_NcRbi3 = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetDatabaseMajorVerOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].DatabaseMajorVerOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetDatabaseMinorVerOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].DatabaseMinorVerOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetDatabaseSourceOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].DatabaseSourceOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetDatabaseSubVerOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].DatabaseSubVerOfSlaveChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_SlaveJ2602Sup = 'true' and $g_SlaveJ2602All = 'false'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_IsJ2602ChannelSupportOfSlaveChannelConfig(Index)'", "value"="'((LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].J2602ChannelSupportOfSlaveChannelConfig) != FALSE)'", "width"="100"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_EvtSlaveOn = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetNumberOfSlaveEvtFramesOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].NumberOfSlaveEvtFramesOfSlaveChannelConfig)'", "width"="100"!]
[!IF "$g_SlvEvtCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetEvtUncFrameInfoSlaveEndIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].EvtUncFrameInfoSlaveEndIdxOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetEvtUncFrameInfoSlaveStartIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].EvtUncFrameInfoSlaveStartIdxOfSlaveChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!CALL "LinIf_Define", "name"="'LinIf_GetGotoSleepIndFctListIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].GotoSleepIndFctListIdxOfSlaveChannelConfig)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetMessageIdListEndIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].MessageIdListEndIdxOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetMessageIdListLengthOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].MessageIdListLengthOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetMessageIdListStartIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].MessageIdListStartIdxOfSlaveChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetProtocolVersionOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].ProtocolVersionOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_IsRespErrSignalExistsOfSlaveChannelConfig(Index)'", "value"="'((LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].RespErrSignalExistsOfSlaveChannelConfig) != FALSE)'", "width"="100"!]
[!IF "$g_MultiRespErr = 'true'"!][!//
[!IF "$g_MultiRespErrCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetRespErrStatusSignalListEndIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].RespErrStatusSignalListEndIdxOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetRespErrStatusSignalListStartIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].RespErrStatusSignalListStartIdxOfSlaveChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!ELSE!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetRespErrSignalHandleOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].RespErrSignalHandleOfSlaveChannelConfig)'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetWakeupConfTimeoutOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].WakeupConfTimeoutOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSlaveChannelData(Index)'", "value"="'(LinIf_GetSlaveChannelDataOfPCConfig()[(Index)])'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetConfiguredNADOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].ConfiguredNADOfSlaveChannelConfig)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameListRespErrTxFrameIdxOfSlaveChannelConfig(Index)'", "value"="'(LinIf_GetSlaveChannelConfigOfPCConfig()[(Index)].FrameListRespErrTxFrameIdxOfSlaveChannelConfig)'", "width"="100"!]
[!IF "$g_SlvEvtCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSlaveEvtTransmitFlags(Index)'", "value"="'(LinIf_GetSlaveEvtTransmitFlagsOfPCConfig()[(Index)])'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetSporTransmitFlags(Index)'", "value"="'(LinIf_GetSporTransmitFlagsOfPCConfig()[(Index)])'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporByHndCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSporUnconditionalFrameIdxOfSporUncFrameByHandleList(Index)'", "value"="'(LinIf_GetSporUncFrameByHandleListOfPCConfig()[(Index)].SporUnconditionalFrameIdxOfSporUncFrameByHandleList)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporByPrioCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSporUnconditionalFrameIdxOfSporUncFrameByPriorityList(Index)'", "value"="'(LinIf_GetSporUncFrameByPriorityListOfPCConfig()[(Index)].SporUnconditionalFrameIdxOfSporUncFrameByPriorityList)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetBitMskOfSporUnconditionalFrame(Index)'", "value"="'(LinIf_GetSporUnconditionalFrameOfPCConfig()[(Index)].BitMskOfSporUnconditionalFrame)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetByteMskOfSporUnconditionalFrame(Index)'", "value"="'(LinIf_GetSporUnconditionalFrameOfPCConfig()[(Index)].ByteMskOfSporUnconditionalFrame)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetFrameListIdxOfSporUnconditionalFrame(Index)'", "value"="'(LinIf_GetSporUnconditionalFrameOfPCConfig()[(Index)].FrameListIdxOfSporUnconditionalFrame)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetBitMskOfSporadicFrameLookupTable(Index)'", "value"="'(LinIf_GetSporadicFrameLookupTableOfPCConfig()[(Index)].BitMskOfSporadicFrameLookupTable)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetByteMskOfSporadicFrameLookupTable(Index)'", "value"="'(LinIf_GetSporadicFrameLookupTableOfPCConfig()[(Index)].ByteMskOfSporadicFrameLookupTable)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetTxPduIdOfSporadicFrameLookupTable(Index)'", "value"="'(LinIf_GetSporadicFrameLookupTableOfPCConfig()[(Index)].TxPduIdOfSporadicFrameLookupTable)'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSporUncFrameByPriorityListEndIdxOfSporadicFrameInfo(Index)'", "value"="'(LinIf_GetSporadicFrameInfoOfPCConfig()[(Index)].SporUncFrameByPriorityListEndIdxOfSporadicFrameInfo)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSporUncFrameByPriorityListStartIdxOfSporadicFrameInfo(Index)'", "value"="'(LinIf_GetSporadicFrameInfoOfPCConfig()[(Index)].SporUncFrameByPriorityListStartIdxOfSporadicFrameInfo)'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetUncFrameCountOfSporadicFrameInfo(Index)'", "value"="'(LinIf_GetSporadicFrameInfoOfPCConfig()[(Index)].UncFrameCountOfSporadicFrameInfo)'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetLinIfChannelIndexOfSystemToLinIfChannel(Index)'", "value"="'(LinIf_GetSystemToLinIfChannelOfPCConfig()[(Index)].LinIfChannelIndexOfSystemToLinIfChannel)'", "width"="100"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCGetDeduplicatedDataMacros  LinIf Get Deduplicated Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated data elements.
  \{
*/ 
[!IF "$g_HasFldTable = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_IsFrameLengthDelayListUsedOfChannelConfig(Index)'", "value"="'(((boolean)(LinIf_GetFrameLengthDelayListStartIdxOfChannelConfig(Index) != LINIF_NO_FRAMELENGTHDELAYLISTSTARTIDXOFCHANNELCONFIG)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to LinIf_FrameLengthDelayList */'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_IsScheduleTableListIndUsedOfMasterChannelConfig(Index)'", "value"="'(((boolean)(LinIf_GetScheduleTableListIndStartIdxOfMasterChannelConfig(Index) != LINIF_NO_SCHEDULETABLELISTINDSTARTIDXOFMASTERCHANNELCONFIG)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to LinIf_ScheduleTableListInd */'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_IsEntryUsedOfScheduleTableList(Index)'", "value"="'(((boolean)(LinIf_GetEntryStartIdxOfScheduleTableList(Index) != LINIF_NO_ENTRYSTARTIDXOFSCHEDULETABLELIST)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to LinIf_Entry */'", "width"="100"!][!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfChannelConfig()'", "value"="'LinIf_GetSizeOfChannelConfigOfPCConfig()'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfChannelData()'", "value"="'LinIf_GetSizeOfChannelDataOfPCConfig()'", "width"="100"!]
[!IF "$g_CfgPidCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfConfiguredPIDTable()'", "value"="'LinIf_GetSizeOfConfiguredPIDTableOfPCConfig()'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfEvtUncFrameInfoSlave()'", "value"="'LinIf_GetSizeOfEvtUncFrameInfoSlaveOfPCConfig()'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfSlaveEvtTransmitFlags()'", "value"="'LinIf_GetSizeOfSlaveEvtTransmitFlagsOfPCConfig()'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfLinDrvCallbackIndexToLinIfChannel()'", "value"="'LinIf_GetSizeOfLinDrvCallbackIndexToLinIfChannelOfPCConfig()'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfSlaveChannelData()'", "value"="'LinIf_GetSizeOfSlaveChannelDataOfPCConfig()'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfLinDrvToLinIfChannel()'", "value"="'LinIf_GetSizeOfLinDrvToLinIfChannelOfPCConfig()'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfMasterChannelData()'", "value"="'LinIf_GetSizeOfMasterChannelDataOfPCConfig()'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfSporTransmitFlags()'", "value"="'LinIf_GetSizeOfSporTransmitFlagsOfPCConfig()'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetSporUncFrmTotalNumber(Index)'", "value"="'(LinIf_GetSporUncFrmTotalNumberOfPCConfig()[(Index)])'", "width"="100"!]
[!ENDIF!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetSizeOfSystemToLinIfChannel()'", "value"="'LinIf_GetSizeOfSystemToLinIfChannelOfPCConfig()'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_IsFrameListRespErrTxFrameUsedOfSlaveChannelConfig(Index)'", "value"="'(((boolean)(LinIf_GetFrameListRespErrTxFrameIdxOfSlaveChannelConfig(Index) != LINIF_NO_FRAMELISTRESPERRTXFRAMEIDXOFSLAVECHANNELCONFIG)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to LinIf_FrameList */'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetUncTxFrmTotalNumber()'", "value"="'LinIf_GetUncTxFrmTotalNumberOfPCConfig()'", "width"="100"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCSetDataMacros  LinIf Set Data Macros (PRE_COMPILE)
  \brief  These macros can be used to write data.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_SetChannelData(Index, Value)'", "value"="'LinIf_GetChannelDataOfPCConfig()[(Index)] = (Value)'", "width"="100"!]
[!IF "$g_CfgPidCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_SetConfiguredPIDTable(Index, Value)'", "value"="'LinIf_GetConfiguredPIDTableOfPCConfig()[(Index)] = (Value)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_SetMasterChannelData(Index, Value)'", "value"="'LinIf_GetMasterChannelDataOfPCConfig()[(Index)] = (Value)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_SetSlaveChannelData(Index, Value)'", "value"="'LinIf_GetSlaveChannelDataOfPCConfig()[(Index)] = (Value)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_SetSlaveEvtTransmitFlags(Index, Value)'", "value"="'LinIf_GetSlaveEvtTransmitFlagsOfPCConfig()[(Index)] = (Value)'", "width"="100"!][!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_SetSporTransmitFlags(Index, Value)'", "value"="'LinIf_GetSporTransmitFlagsOfPCConfig()[(Index)] = (Value)'", "width"="100"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCGetAddressOfDataMacros  LinIf Get Address Of Data Macros (PRE_COMPILE)
  \brief  These macros can be used to get the data by the address operator.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_GetAddrChannelData(Index)'", "value"="'(&LinIf_GetChannelData(Index))'", "width"="100"!]
[!IF "$g_CfgPidCount > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetAddrConfiguredPIDTable(Index)'", "value"="'(&LinIf_GetConfiguredPIDTable(Index))'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetAddrMasterChannelData(Index)'", "value"="'(&LinIf_GetMasterChannelData(Index))'", "width"="100"!][!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_GetAddrSlaveChannelData(Index)'", "value"="'(&LinIf_GetSlaveChannelData(Index))'", "width"="100"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCHasMacros  LinIf Has Macros (PRE_COMPILE)
  \brief  These macros can be used to detect at runtime a deactivated piece of information. TRUE in the CONFIGURATION_VARIANT PRE-COMPILE, TRUE or FALSE in the CONFIGURATION_VARIANT POST-BUILD.
  \{
*/ 
[!CALL "LinIf_CslHas", "name"="'LinIf_HasChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameLengthDelayListEndIdxOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameLengthDelayListStartIdxOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameLengthDelayListUsedOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameListEndIdxOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameListStartIdxOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasLinDriverStartupStateOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasNodeChannelConfigIdxOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasNodeChannelConfigOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasNodeChannelDataIdxOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasNodeChannelDataOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasNodeTypeOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasStartupStateOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasTimeBaseOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasWakeupDelayExternalOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasWakeupDelayInternalOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasChannelData()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasChannelIndTable()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasLinChannelIndexOfChannelIndTable()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSystemChannelIndexOfChannelIndTable()'"!]
[!IF "$g_EntryCount > 0"!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasEntry()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasDelayInTimebaseTicksOfEntry()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameListIdxOfEntry()'"!]
[!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameLengthDelayList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameLengthDelayOfFrameLengthDelayList()'"!]
[!ENDIF!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasChecksumTypeOfFrameList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasDirectionOfFrameList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameTypeOfFrameList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasLengthOfFrameList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasPduIdOfFrameList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasPidOfFrameList()'"!]
[!IF "$g_HasMaster = 'true'"!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasMasterChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasNumberOfSchedulesOfMasterChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasScheduleChangeBeforeSlotEndOfMasterChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasScheduleTableListIndEndIdxOfMasterChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasScheduleTableListIndStartIdxOfMasterChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasScheduleTableListIndUsedOfMasterChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasStatusCallAfterWakeupTransmissionOfMasterChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasStatusCallDelayAfterWakeupTxInTicksOfMasterChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasMasterChannelData()'"!]
[!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasScheduleTableList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasEntryEndIdxOfScheduleTableList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasEntryStartIdxOfScheduleTableList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasEntryUsedOfScheduleTableList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasNumberOfScheduleEntriesOfScheduleTableList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasResumePositionOfScheduleTableList()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasRunModeOfScheduleTableList()'"!]
[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!CALL "LinIf_CslHas", "name"="'LinIf_HasScheduleTableListInd()'"!][!ENDIF!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSizeOfChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSizeOfChannelData()'"!]
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_CslHas", "name"="'LinIf_HasSizeOfMasterChannelData()'"!][!ENDIF!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSizeOfSystemToLinIfChannel()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSlaveChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasConfiguredNADOfSlaveChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameListRespErrTxFrameIdxOfSlaveChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameListRespErrTxFrameUsedOfSlaveChannelConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSystemToLinIfChannel()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasLinIfChannelIndexOfSystemToLinIfChannel()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasUncTxFrmTotalNumber()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasPCConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasChannelConfigOfPCConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasChannelDataOfPCConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasChannelIndTableOfPCConfig()'"!]
[!IF "$g_EntryCount > 0"!][!CALL "LinIf_CslHas", "name"="'LinIf_HasEntryOfPCConfig()'"!][!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameLengthDelayListOfPCConfig()'"!][!ENDIF!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasFrameListOfPCConfig()'"!]
[!IF "$g_HasMaster = 'true'"!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasMasterChannelConfigOfPCConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasMasterChannelDataOfPCConfig()'"!]
[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!CALL "LinIf_CslHas", "name"="'LinIf_HasScheduleTableListIndOfPCConfig()'"!][!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!CALL "LinIf_CslHas", "name"="'LinIf_HasScheduleTableListOfPCConfig()'"!][!ENDIF!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSizeOfChannelConfigOfPCConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSizeOfChannelDataOfPCConfig()'"!]
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_CslHas", "name"="'LinIf_HasSizeOfMasterChannelDataOfPCConfig()'"!][!ENDIF!][!//
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSizeOfSystemToLinIfChannelOfPCConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSlaveChannelConfigOfPCConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasSystemToLinIfChannelOfPCConfig()'"!]
[!CALL "LinIf_CslHas", "name"="'LinIf_HasUncTxFrmTotalNumberOfPCConfig()'"!]
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCIncrementDataMacros  LinIf Increment Data Macros (PRE_COMPILE)
  \brief  These macros can be used to increment VAR data with numerical nature.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_IncChannelData(Index)'", "value"="'LinIf_GetChannelData(Index)++'", "width"="100"!]
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_IncMasterChannelData(Index)'", "value"="'LinIf_GetMasterChannelData(Index)++'", "width"="100"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCDecrementDataMacros  LinIf Decrement Data Macros (PRE_COMPILE)
  \brief  These macros can be used to decrement VAR data with numerical nature.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_DecChannelData(Index)'", "value"="'LinIf_GetChannelData(Index)--'", "width"="100"!]
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_DecMasterChannelData(Index)'", "value"="'LinIf_GetMasterChannelData(Index)--'", "width"="100"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCAddDataMacros  LinIf Add Data Macros (PRE_COMPILE)
  \brief  These macros can be used to add VAR data with numerical nature.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_AddChannelData(Index, Value)'", "value"="'LinIf_SetChannelData(Index, (LinIf_GetChannelData(Index) + Value))'", "width"="100"!]
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_AddMasterChannelData(Index, Value)'", "value"="'LinIf_SetMasterChannelData(Index, (LinIf_GetMasterChannelData(Index) + Value))'", "width"="100"!][!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCSubstractDataMacros  LinIf Substract Data Macros (PRE_COMPILE)
  \brief  These macros can be used to substract VAR data with numerical nature.
  \{
*/ 
[!CALL "LinIf_Define", "name"="'LinIf_SubChannelData(Index, Value)'", "value"="'LinIf_SetChannelData(Index, (LinIf_GetChannelData(Index) - Value))'", "width"="100"!]
[!IF "$g_HasMaster = 'true'"!][!CALL "LinIf_Define", "name"="'LinIf_SubMasterChannelData(Index, Value)'", "value"="'LinIf_SetMasterChannelData(Index, (LinIf_GetMasterChannelData(Index) - Value))'", "width"="100"!][!ENDIF!][!//
/** 
  \}
*/ 
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* 3b. LINK FUNCTION MACROS                                              */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_Emit_LTFunctionMacros"!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
[!CALL "LinIf_Define", "name"="'LinIf_GetLinTrcv_CheckWakeupFct(Index)'", "value"="'(LinIf_LinTrcv_CheckWakeupFct[(Index)])'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLinTrcv_GetBusWuReasonFct(Index)'", "value"="'(LinIf_LinTrcv_GetBusWuReasonFct[(Index)])'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLinTrcv_GetOpModeFct(Index)'", "value"="'(LinIf_LinTrcv_GetOpModeFct[(Index)])'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLinTrcv_SetOpModeFct(Index)'", "value"="'(LinIf_LinTrcv_SetOpModeFct[(Index)])'", "width"="100"!]
[!CALL "LinIf_Define", "name"="'LinIf_GetLinTrcv_SetWakeupModeFct(Index)'", "value"="'(LinIf_LinTrcv_SetWakeupModeFct[(Index)])'", "width"="100"!]
[!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
[!IF "$g_NumRxIndFct > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetRxIndFctList(Index)'", "value"="'(LinIf_RxIndFctList[(Index)])'", "width"="100"!][!ENDIF!][!//
[!IF "$g_NumTxConfFct > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetTxConfFctList(Index)'", "value"="'(LinIf_TxConfFctList[(Index)])'", "width"="100"!][!ENDIF!][!//
[!IF "$g_NumTxTrigFct > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetTxTriggerFctList(Index)'", "value"="'(LinIf_TxTriggerFctList[(Index)])'", "width"="100"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
[!IF "$g_NumGotoSleepConfFct > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetGotoSleepConfFctList(Index)'", "value"="'(LinIf_GotoSleepConfFctList[(Index)])'", "width"="100"!][!ENDIF!][!//
[!IF "$g_NumGotoSleepIndFct > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetGotoSleepIndFctList(Index)'", "value"="'(LinIf_GotoSleepIndFctList[(Index)])'", "width"="100"!][!ENDIF!][!//
[!IF "$g_NumSchedReqFct > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetScheduleReqConfFctList(Index)'", "value"="'(LinIf_ScheduleReqConfFctList[(Index)])'", "width"="100"!][!ENDIF!][!//
[!IF "$g_NumWakeupConfFct > 0"!][!CALL "LinIf_Define", "name"="'LinIf_GetWakeupConfFctList(Index)'", "value"="'(LinIf_WakeupConfFctList[(Index)])'", "width"="100"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* 4. PRE_COMPILE DATA TYPES AND STRUCTURES                              */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_Emit_PCTypes"!][!//
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: SIZEOF DATA TYPES
**********************************************************************************************************************/
/** 
  \defgroup  LinIfPCSizeOfTypes  LinIf SizeOf Types (PRE_COMPILE)
  \brief  These type definitions are used for the SizeOf information.
  \{
*/ 
/**   \brief  value based type definition for LinIf_SizeOfChannelConfig */
typedef uint8 LinIf_SizeOfChannelConfigType;

/**   \brief  value based type definition for LinIf_SizeOfChannelData */
typedef uint8 LinIf_SizeOfChannelDataType;

[!IF "$g_CfgPidCount > 0"!][!//
/**   \brief  value based type definition for LinIf_SizeOfConfiguredPIDTable */
typedef uint8 LinIf_SizeOfConfiguredPIDTableType;

[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
/**   \brief  value based type definition for LinIf_SizeOfEvtUncFrameInfoSlave */
typedef uint8 LinIf_SizeOfEvtUncFrameInfoSlaveType;

/**   \brief  value based type definition for LinIf_SizeOfSlaveEvtTransmitFlags */
typedef uint8 LinIf_SizeOfSlaveEvtTransmitFlagsType;

[!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
/**   \brief  value based type definition for LinIf_SizeOfLinDrvCallbackIndexToLinIfChannel */
typedef uint8 LinIf_SizeOfLinDrvCallbackIndexToLinIfChannelType;

/**   \brief  value based type definition for LinIf_SizeOfSlaveChannelData */
typedef uint8 LinIf_SizeOfSlaveChannelDataType;

[!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!//
/**   \brief  value based type definition for LinIf_SizeOfLinDrvToLinIfChannel */
typedef uint8 LinIf_SizeOfLinDrvToLinIfChannelType;

[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
/**   \brief  value based type definition for LinIf_SizeOfMasterChannelData */
typedef uint8 LinIf_SizeOfMasterChannelDataType;

[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
/**   \brief  value based type definition for LinIf_SizeOfSporTransmitFlags */
typedef uint8 LinIf_SizeOfSporTransmitFlagsType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinIf_SizeOfSystemToLinIfChannel */
typedef uint8 LinIf_SizeOfSystemToLinIfChannelType;

/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  LinIfPCIterableTypes  LinIf Iterable Types (PRE_COMPILE)
  \brief  These type definitions are used to iterate over an array with least processor cycles for variable access as possible.
  \{
*/ 
/**   \brief  type used to iterate LinIf_ChannelConfig */
typedef uint8_least LinIf_ChannelConfigIterType;

/**   \brief  type used to iterate LinIf_ChannelIndTable */
typedef uint8_least LinIf_ChannelIndTableIterType;

[!IF "$g_LinWakeupSup = 'true'"!][!//
/**   \brief  type used to iterate LinIf_ChannelToDrvWakeupInfo */
typedef uint8_least LinIf_ChannelToDrvWakeupInfoIterType;

[!ENDIF!][!//
[!IF "$g_LinTrcvWakeupSup = 'true'"!][!//
/**   \brief  type used to iterate LinIf_ChannelToTrcvWakeupInfo */
typedef uint8_least LinIf_ChannelToTrcvWakeupInfoIterType;

[!ENDIF!][!//
[!IF "$g_CfgPidCount > 0"!][!//
/**   \brief  type used to iterate LinIf_ConfiguredPIDTable */
typedef uint8_least LinIf_ConfiguredPIDTableIterType;

[!ENDIF!][!//
[!IF "$g_EntryCount > 0"!][!//
/**   \brief  type used to iterate LinIf_Entry */
typedef uint8_least LinIf_EntryIterType;

[!ENDIF!][!//
[!IF "$g_EvtInfoCount > 0"!][!//
/**   \brief  type used to iterate LinIf_EvtFrameInfo */
typedef uint8_least LinIf_EvtFrameInfoIterType;

[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
/**   \brief  type used to iterate LinIf_EvtUncFrameInfoSlave */
typedef uint8_least LinIf_EvtUncFrameInfoSlaveIterType;

[!ENDIF!][!//
[!IF "$g_EvtUncCount > 0"!][!//
/**   \brief  type used to iterate LinIf_EvtUnconditionalFrameInfo */
typedef uint8_least LinIf_EvtUnconditionalFrameInfoIterType;

[!ENDIF!][!//
[!IF "$g_FixedSduCount > 0"!][!//
/**   \brief  type used to iterate LinIf_FixedFrameSduList */
typedef uint8_least LinIf_FixedFrameSduListIterType;

[!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!//
/**   \brief  type used to iterate LinIf_FrameLengthDelayList */
typedef uint8_least LinIf_FrameLengthDelayListIterType;

[!ENDIF!][!//
/**   \brief  type used to iterate LinIf_FrameList */
typedef uint8_least LinIf_FrameListIterType;

[!IF "$g_HasSlave = 'true'"!][!//
/**   \brief  type used to iterate LinIf_LinDrvCallbackIndexToLinIfChannel */
typedef uint8_least LinIf_LinDrvCallbackIndexToLinIfChannelIterType;

[!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!//
/**   \brief  type used to iterate LinIf_LinDrvToLinIfChannel */
typedef uint8_least LinIf_LinDrvToLinIfChannelIterType;

[!ENDIF!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
/**   \brief  type used to iterate LinIf_LinIfToLinTrcvChannel */
typedef uint8_least LinIf_LinIfToLinTrcvChannelIterType;

/**   \brief  type used to iterate LinIf_LinIfToLinTrcvNr */
typedef uint8_least LinIf_LinIfToLinTrcvNrIterType;

[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
/**   \brief  type used to iterate LinIf_LinInstFctTable */
typedef uint8_least LinIf_LinInstFctTableIterType;

[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
/**   \brief  type used to iterate LinIf_MasterChannelConfig */
typedef uint8_least LinIf_MasterChannelConfigIterType;

/**   \brief  type used to iterate LinIf_MasterChannelData */
typedef uint8_least LinIf_MasterChannelDataIterType;

[!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!//
/**   \brief  type used to iterate LinIf_MessageIdList */
typedef uint8_least LinIf_MessageIdListIterType;

[!ENDIF!][!//
[!IF "$g_MultiRespErrCount > 0"!][!//
/**   \brief  type used to iterate LinIf_RespErrStatusSignalList */
typedef uint8_least LinIf_RespErrStatusSignalListIterType;

[!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!//
/**   \brief  type used to iterate LinIf_ScheduleTableList */
typedef uint8_least LinIf_ScheduleTableListIterType;

[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!//
/**   \brief  type used to iterate LinIf_ScheduleTableListInd */
typedef uint8_least LinIf_ScheduleTableListIndIterType;

[!ENDIF!][!//
/**   \brief  type used to iterate LinIf_SlaveChannelConfig */
typedef uint8_least LinIf_SlaveChannelConfigIterType;

[!IF "$g_HasSlave = 'true'"!][!//
/**   \brief  type used to iterate LinIf_SlaveChannelData */
typedef uint8_least LinIf_SlaveChannelDataIterType;

[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
/**   \brief  type used to iterate LinIf_SporTransmitFlags */
typedef uint8_least LinIf_SporTransmitFlagsIterType;

/**   \brief  type used to iterate LinIf_SporUncFrmTotalNumber */
typedef uint8_least LinIf_SporUncFrmTotalNumberIterType;

[!ENDIF!][!//
[!IF "$g_SporByHndCount > 0"!][!//
/**   \brief  type used to iterate LinIf_SporUncFrameByHandleList */
typedef uint8_least LinIf_SporUncFrameByHandleListIterType;

[!ENDIF!][!//
[!IF "$g_SporByPrioCount > 0"!][!//
/**   \brief  type used to iterate LinIf_SporUncFrameByPriorityList */
typedef uint8_least LinIf_SporUncFrameByPriorityListIterType;

[!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!//
/**   \brief  type used to iterate LinIf_SporUnconditionalFrame */
typedef uint8_least LinIf_SporUnconditionalFrameIterType;

/**   \brief  type used to iterate LinIf_SporadicFrameLookupTable */
typedef uint8_least LinIf_SporadicFrameLookupTableIterType;

[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
/**   \brief  type used to iterate LinIf_SporadicFrameInfo */
typedef uint8_least LinIf_SporadicFrameInfoIterType;

[!ENDIF!][!//
/**   \brief  type used to iterate LinIf_SystemToLinIfChannel */
typedef uint8_least LinIf_SystemToLinIfChannelIterType;

/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCIterableTypesWithSizeRelations  LinIf Iterable Types With Size Relations (PRE_COMPILE)
  \brief  These type definitions are used to iterate over a VAR based array with the same iterator as the related CONST array.
  \{
*/ 
/**   \brief  type used to iterate LinIf_ChannelData */
typedef LinIf_ChannelConfigIterType LinIf_ChannelDataIterType;

[!IF "$g_SlvEvtCount > 0"!][!//
/**   \brief  type used to iterate LinIf_SlaveEvtTransmitFlags */
typedef LinIf_EvtUncFrameInfoSlaveIterType LinIf_SlaveEvtTransmitFlagsIterType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCValueTypes  LinIf Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
[!IF "$g_HasFldTable = 'true'"!][!//
/**   \brief  value based type definition for LinIf_FrameLengthDelayListEndIdxOfChannelConfig */
typedef uint8 LinIf_FrameLengthDelayListEndIdxOfChannelConfigType;

/**   \brief  value based type definition for LinIf_FrameLengthDelayListStartIdxOfChannelConfig */
typedef uint8 LinIf_FrameLengthDelayListStartIdxOfChannelConfigType;

/**   \brief  value based type definition for LinIf_FrameLengthDelayListUsedOfChannelConfig */
typedef boolean LinIf_FrameLengthDelayListUsedOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
/**   \brief  value based type definition for LinIf_GotoSleepConfFctListIdxOfChannelConfig */
typedef uint8 LinIf_GotoSleepConfFctListIdxOfChannelConfigType;

/**   \brief  value based type definition for LinIf_WakeupConfFctListIdxOfChannelConfig */
typedef uint8 LinIf_WakeupConfFctListIdxOfChannelConfigType;

[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
/**   \brief  value based type definition for LinIf_LinInstFctTableIdxOfChannelConfig */
typedef uint8 LinIf_LinInstFctTableIdxOfChannelConfigType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinIf_FrameListEndIdxOfChannelConfig */
typedef uint8 LinIf_FrameListEndIdxOfChannelConfigType;

/**   \brief  value based type definition for LinIf_FrameListStartIdxOfChannelConfig */
typedef uint8 LinIf_FrameListStartIdxOfChannelConfigType;

/**   \brief  value based type definition for LinIf_LinDriverStartupStateOfChannelConfig */
typedef uint8 LinIf_LinDriverStartupStateOfChannelConfigType;

/**   \brief  value based type definition for LinIf_NodeChannelConfigIdxOfChannelConfig */
typedef uint8 LinIf_NodeChannelConfigIdxOfChannelConfigType;

/**   \brief  value based type definition for LinIf_NodeChannelConfigOfChannelConfig */
typedef uint8 LinIf_NodeChannelConfigOfChannelConfigType;

/**   \brief  value based type definition for LinIf_NodeChannelDataIdxOfChannelConfig */
typedef uint8 LinIf_NodeChannelDataIdxOfChannelConfigType;

/**   \brief  value based type definition for LinIf_NodeChannelDataOfChannelConfig */
typedef uint8 LinIf_NodeChannelDataOfChannelConfigType;

/**   \brief  value based type definition for LinIf_NodeTypeOfChannelConfig */
typedef uint8 LinIf_NodeTypeOfChannelConfigType;

/**   \brief  value based type definition for LinIf_StartupStateOfChannelConfig */
typedef uint8 LinIf_StartupStateOfChannelConfigType;

/**   \brief  value based type definition for LinIf_TimeBaseOfChannelConfig */
typedef uint8 LinIf_TimeBaseOfChannelConfigType;

/**   \brief  value based type definition for LinIf_WakeupDelayExternalOfChannelConfig */
typedef uint8 LinIf_WakeupDelayExternalOfChannelConfigType;

/**   \brief  value based type definition for LinIf_WakeupDelayInternalOfChannelConfig */
typedef uint8 LinIf_WakeupDelayInternalOfChannelConfigType;

/**   \brief  value based type definition for LinIf_LinChannelIndexOfChannelIndTable */
typedef uint8 LinIf_LinChannelIndexOfChannelIndTableType;

/**   \brief  value based type definition for LinIf_SystemChannelIndexOfChannelIndTable */
typedef uint8 LinIf_SystemChannelIndexOfChannelIndTableType;

[!IF "$g_LinWakeupSup = 'true'"!][!//
/**   \brief  value based type definition for LinIf_LinWakeupSourceOfChannelToDrvWakeupInfo */
typedef uint32 LinIf_LinWakeupSourceOfChannelToDrvWakeupInfoType;

[!ENDIF!][!//
[!IF "$g_LinTrcvWakeupSup = 'true'"!][!//
/**   \brief  value based type definition for LinIf_LinTrcvWakeupSourceOfChannelToTrcvWakeupInfo */
typedef uint32 LinIf_LinTrcvWakeupSourceOfChannelToTrcvWakeupInfoType;

[!ENDIF!][!//
[!IF "$g_CfgPidCount > 0"!][!//
/**   \brief  value based type definition for LinIf_ConfiguredPIDTable */
typedef uint8 LinIf_ConfiguredPIDTableType;

[!ENDIF!][!//
[!IF "$g_EntryCount > 0"!][!//
/**   \brief  value based type definition for LinIf_DelayInTimebaseTicksOfEntry */
typedef uint8 LinIf_DelayInTimebaseTicksOfEntryType;

/**   \brief  value based type definition for LinIf_FrameListIdxOfEntry */
typedef uint8 LinIf_FrameListIdxOfEntryType;

[!ENDIF!][!//
[!IF "$g_EvtInfoCount > 0"!][!//
/**   \brief  value based type definition for LinIf_CollResolvSchedHandleOfEvtFrameInfo */
typedef uint8 LinIf_CollResolvSchedHandleOfEvtFrameInfoType;

/**   \brief  value based type definition for LinIf_EvtUnconditionalFrameInfoEndIdxOfEvtFrameInfo */
typedef uint8 LinIf_EvtUnconditionalFrameInfoEndIdxOfEvtFrameInfoType;

/**   \brief  value based type definition for LinIf_EvtUnconditionalFrameInfoStartIdxOfEvtFrameInfo */
typedef uint8 LinIf_EvtUnconditionalFrameInfoStartIdxOfEvtFrameInfoType;

[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
/**   \brief  value based type definition for LinIf_FrameListIdxOfEvtUncFrameInfoSlave */
typedef uint8 LinIf_FrameListIdxOfEvtUncFrameInfoSlaveType;

/**   \brief  value based type definition for LinIf_PidEvtOfEvtUncFrameInfoSlave */
typedef uint8 LinIf_PidEvtOfEvtUncFrameInfoSlaveType;

/**   \brief  value based type definition for LinIf_TxPduIdOfEvtUncFrameInfoSlave */
typedef PduIdType LinIf_TxPduIdOfEvtUncFrameInfoSlaveType;

/**   \brief  value based type definition for LinIf_SlaveEvtTransmitFlags */
typedef uint8 LinIf_SlaveEvtTransmitFlagsType;

[!ENDIF!][!//
[!IF "$g_EvtUncCount > 0"!][!//
/**   \brief  value based type definition for LinIf_FrameListIdxOfEvtUnconditionalFrameInfo */
typedef uint8 LinIf_FrameListIdxOfEvtUnconditionalFrameInfoType;

/**   \brief  value based type definition for LinIf_PidOfEvtUnconditionalFrameInfo */
typedef uint8 LinIf_PidOfEvtUnconditionalFrameInfoType;

[!ENDIF!][!//
[!IF "$g_FixedSduCount > 0"!][!//
/**   \brief  value based type definition for LinIf_SduByteOfFixedFrameSduList */
typedef uint8 LinIf_SduByteOfFixedFrameSduListType;

[!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!//
/**   \brief  value based type definition for LinIf_FrameLengthDelayOfFrameLengthDelayList */
typedef uint8 LinIf_FrameLengthDelayOfFrameLengthDelayListType;

[!ENDIF!][!//
[!IF "$g_J2602RespTol = 'true'"!][!//
/**   \brief  value based type definition for LinIf_FrameLengthDelayInTicksOfFrameList */
typedef uint8 LinIf_FrameLengthDelayInTicksOfFrameListType;

[!ENDIF!][!//
[!IF "$g_HasSlvEvtFrameInd = 'true'"!][!//
/**   \brief  value based type definition for LinIf_EvtUncFrameInfoSlaveIdxOfFrameList */
typedef uint8 LinIf_EvtUncFrameInfoSlaveIdxOfFrameListType;

[!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
/**   \brief  value based type definition for LinIf_IndConfFctIdxOfFrameList */
typedef uint8 LinIf_IndConfFctIdxOfFrameListType;

/**   \brief  value based type definition for LinIf_IndConfFctOfFrameList */
typedef uint8 LinIf_IndConfFctOfFrameListType;

/**   \brief  value based type definition for LinIf_TxTriggerFctListTxTriggerFctIdxOfFrameList */
typedef uint8 LinIf_TxTriggerFctListTxTriggerFctIdxOfFrameListType;

[!ENDIF!][!//
[!IF "$g_HasFixedFrameUnion = 'true'"!][!//
/**   \brief  value based type definition for LinIf_FixedFrameSduListIdxOfFrameList */
typedef uint8 LinIf_FixedFrameSduListIdxOfFrameListType;

/**   \brief  value based type definition for LinIf_FixedFrameSduListOfFrameList */
typedef uint8 LinIf_FixedFrameSduListOfFrameListType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinIf_FrameTypeOfFrameList */
typedef uint8 LinIf_FrameTypeOfFrameListType;

/**   \brief  value based type definition for LinIf_LengthOfFrameList */
typedef uint8 LinIf_LengthOfFrameListType;

/**   \brief  value based type definition for LinIf_PduIdOfFrameList */
typedef PduIdType LinIf_PduIdOfFrameListType;

/**   \brief  value based type definition for LinIf_PidOfFrameList */
typedef uint8 LinIf_PidOfFrameListType;

[!IF "$g_HasSlave = 'true'"!][!//
/**   \brief  value based type definition for LinIf_LinIfChannelIndexOfLinDrvCallbackIndexToLinIfChannel */
typedef uint8 LinIf_LinIfChannelIndexOfLinDrvCallbackIndexToLinIfChannelType;

[!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!//
/**   \brief  value based type definition for LinIf_LinIfChannelIndexOfLinDrvToLinIfChannel */
typedef uint8 LinIf_LinIfChannelIndexOfLinDrvToLinIfChannelType;

[!ENDIF!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
/**   \brief  value based type definition for LinIf_TrcvChannelOfLinIfToLinTrcvChannel */
typedef uint8 LinIf_TrcvChannelOfLinIfToLinTrcvChannelType;

/**   \brief  value based type definition for LinIf_TrcvNrOfLinIfToLinTrcvNr */
typedef uint8 LinIf_TrcvNrOfLinIfToLinTrcvNrType;

[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
/**   \brief  value based type definition for LinIf_NumberOfSchedulesOfMasterChannelConfig */
typedef uint8 LinIf_NumberOfSchedulesOfMasterChannelConfigType;

/**   \brief  value based type definition for LinIf_ScheduleChangeBeforeSlotEndOfMasterChannelConfig */
typedef boolean LinIf_ScheduleChangeBeforeSlotEndOfMasterChannelConfigType;

[!IF "$g_LinSmOnlyUL = 'false'"!][!//
/**   \brief  value based type definition for LinIf_ScheduleReqConfFctListIdxOfMasterChannelConfig */
typedef uint8 LinIf_ScheduleReqConfFctListIdxOfMasterChannelConfigType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinIf_ScheduleTableListIndEndIdxOfMasterChannelConfig */
typedef uint8 LinIf_ScheduleTableListIndEndIdxOfMasterChannelConfigType;

/**   \brief  value based type definition for LinIf_ScheduleTableListIndStartIdxOfMasterChannelConfig */
typedef uint8 LinIf_ScheduleTableListIndStartIdxOfMasterChannelConfigType;

/**   \brief  value based type definition for LinIf_ScheduleTableListIndUsedOfMasterChannelConfig */
typedef boolean LinIf_ScheduleTableListIndUsedOfMasterChannelConfigType;

/**   \brief  value based type definition for LinIf_StatusCallAfterWakeupTransmissionOfMasterChannelConfig */
typedef uint8 LinIf_StatusCallAfterWakeupTransmissionOfMasterChannelConfigType;

/**   \brief  value based type definition for LinIf_StatusCallDelayAfterWakeupTxInTicksOfMasterChannelConfig */
typedef uint8 LinIf_StatusCallDelayAfterWakeupTxInTicksOfMasterChannelConfigType;

[!IF "$g_EvtMasterOn = 'true'"!][!//
/**   \brief  value based type definition for LinIf_NumberOfEvtFramesOfMasterChannelConfig */
typedef uint8 LinIf_NumberOfEvtFramesOfMasterChannelConfigType;

[!IF "$g_EvtInfoCount > 0"!][!//
/**   \brief  value based type definition for LinIf_EvtFrameInfoEndIdxOfMasterChannelConfig */
typedef uint8 LinIf_EvtFrameInfoEndIdxOfMasterChannelConfigType;

/**   \brief  value based type definition for LinIf_EvtFrameInfoStartIdxOfMasterChannelConfig */
typedef uint8 LinIf_EvtFrameInfoStartIdxOfMasterChannelConfigType;

[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
/**   \brief  value based type definition for LinIf_NumberOfSporadicFramesOfMasterChannelConfig */
typedef uint8 LinIf_NumberOfSporadicFramesOfMasterChannelConfigType;

/**   \brief  value based type definition for LinIf_NumberOfSporadicUncFramesOfMasterChannelConfig */
typedef uint8 LinIf_NumberOfSporadicUncFramesOfMasterChannelConfigType;

[!IF "$g_SporByHndCount > 0"!][!//
/**   \brief  value based type definition for LinIf_SporUncFrameByHandleListEndIdxOfMasterChannelConfig */
typedef uint8 LinIf_SporUncFrameByHandleListEndIdxOfMasterChannelConfigType;

/**   \brief  value based type definition for LinIf_SporUncFrameByHandleListStartIdxOfMasterChannelConfig */
typedef uint8 LinIf_SporUncFrameByHandleListStartIdxOfMasterChannelConfigType;

[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
/**   \brief  value based type definition for LinIf_SporadicFrameInfoEndIdxOfMasterChannelConfig */
typedef uint8 LinIf_SporadicFrameInfoEndIdxOfMasterChannelConfigType;

/**   \brief  value based type definition for LinIf_SporadicFrameInfoStartIdxOfMasterChannelConfig */
typedef uint8 LinIf_SporadicFrameInfoStartIdxOfMasterChannelConfigType;

[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_J2602RespTol = 'true'"!][!//
/**   \brief  value based type definition for LinIf_SleepFrameLengthDelayInTicksOfMasterChannelConfig */
typedef uint8 LinIf_SleepFrameLengthDelayInTicksOfMasterChannelConfigType;

[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!//
/**   \brief  value based type definition for LinIf_MessageIdOfMessageIdList */
typedef uint16 LinIf_MessageIdOfMessageIdListType;

[!ENDIF!][!//
[!IF "$g_MultiRespErrCount > 0"!][!//
/**   \brief  value based type definition for LinIf_RespErrSigHandleOfRespErrStatusSignalList */
typedef Com_SignalIdType LinIf_RespErrSigHandleOfRespErrStatusSignalListType;

[!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!//
/**   \brief  value based type definition for LinIf_EntryEndIdxOfScheduleTableList */
typedef uint8 LinIf_EntryEndIdxOfScheduleTableListType;

/**   \brief  value based type definition for LinIf_EntryStartIdxOfScheduleTableList */
typedef uint8 LinIf_EntryStartIdxOfScheduleTableListType;

/**   \brief  value based type definition for LinIf_EntryUsedOfScheduleTableList */
typedef boolean LinIf_EntryUsedOfScheduleTableListType;

[!IF "$g_SchedHasInvalid = 'true'"!][!//
/**   \brief  value based type definition for LinIf_InvalidHndOfScheduleTableList */
typedef boolean LinIf_InvalidHndOfScheduleTableListType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinIf_NumberOfScheduleEntriesOfScheduleTableList */
typedef uint8 LinIf_NumberOfScheduleEntriesOfScheduleTableListType;

/**   \brief  value based type definition for LinIf_ResumePositionOfScheduleTableList */
typedef uint8 LinIf_ResumePositionOfScheduleTableListType;

/**   \brief  value based type definition for LinIf_RunModeOfScheduleTableList */
typedef uint8 LinIf_RunModeOfScheduleTableListType;

[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!//
/**   \brief  value based type definition for LinIf_ScheduleTableListInd */
typedef uint8 LinIf_ScheduleTableListIndType;

[!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
/**   \brief  value based type definition for LinIf_BusIdleTimeoutOfSlaveChannelConfig */
typedef uint16 LinIf_BusIdleTimeoutOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_WakeupConfTimeoutOfSlaveChannelConfig */
typedef uint16 LinIf_WakeupConfTimeoutOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_ProtocolVersionOfSlaveChannelConfig */
typedef uint8 LinIf_ProtocolVersionOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_RespErrSignalExistsOfSlaveChannelConfig */
typedef boolean LinIf_RespErrSignalExistsOfSlaveChannelConfigType;

[!IF "$g_MultiRespErr = 'false'"!][!//
/**   \brief  value based type definition for LinIf_RespErrSignalHandleOfSlaveChannelConfig */
typedef Com_SignalIdType LinIf_RespErrSignalHandleOfSlaveChannelConfigType;

[!ELSEIF "$g_MultiRespErrCount > 0"!][!//
/**   \brief  value based type definition for LinIf_RespErrStatusSignalListEndIdxOfSlaveChannelConfig */
typedef uint8 LinIf_RespErrStatusSignalListEndIdxOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_RespErrStatusSignalListStartIdxOfSlaveChannelConfig */
typedef uint8 LinIf_RespErrStatusSignalListStartIdxOfSlaveChannelConfigType;

[!ENDIF!][!//
[!IF "$g_CfgPidCount > 0"!][!//
/**   \brief  value based type definition for LinIf_ConfiguredPIDTableEndIdxOfSlaveChannelConfig */
typedef uint8 LinIf_ConfiguredPIDTableEndIdxOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_ConfiguredPIDTableLengthOfSlaveChannelConfig */
typedef uint8 LinIf_ConfiguredPIDTableLengthOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_ConfiguredPIDTableStartIdxOfSlaveChannelConfig */
typedef uint8 LinIf_ConfiguredPIDTableStartIdxOfSlaveChannelConfigType;

[!ENDIF!][!//
[!IF "$g_NcGeneral = 'true'"!][!//
/**   \brief  value based type definition for LinIf_InitialNADOfSlaveChannelConfig */
typedef uint8 LinIf_InitialNADOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_SupplierIdOfSlaveChannelConfig */
typedef uint16 LinIf_SupplierIdOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_FunctionIdOfSlaveChannelConfig */
typedef uint16 LinIf_FunctionIdOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_VariantIdOfSlaveChannelConfig */
typedef uint8 LinIf_VariantIdOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_NasTimeoutOfSlaveChannelConfig */
typedef uint16 LinIf_NasTimeoutOfSlaveChannelConfigType;

[!IF "$g_NcRbi3 = 'true'"!][!//
/**   \brief  value based type definition for LinIf_DatabaseSourceOfSlaveChannelConfig */
typedef uint8 LinIf_DatabaseSourceOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_DatabaseMajorVerOfSlaveChannelConfig */
typedef uint8 LinIf_DatabaseMajorVerOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_DatabaseMinorVerOfSlaveChannelConfig */
typedef uint8 LinIf_DatabaseMinorVerOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_DatabaseSubVerOfSlaveChannelConfig */
typedef uint8 LinIf_DatabaseSubVerOfSlaveChannelConfigType;

[!ENDIF!][!//
[!IF "$g_SlaveJ2602Sup = 'true' and $g_SlaveJ2602All = 'false'"!][!//
/**   \brief  value based type definition for LinIf_J2602ChannelSupportOfSlaveChannelConfig */
typedef boolean LinIf_J2602ChannelSupportOfSlaveChannelConfigType;

[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_EvtSlaveOn = 'true'"!][!//
/**   \brief  value based type definition for LinIf_NumberOfSlaveEvtFramesOfSlaveChannelConfig */
typedef uint8 LinIf_NumberOfSlaveEvtFramesOfSlaveChannelConfigType;

[!IF "$g_SlvEvtCount > 0"!][!//
/**   \brief  value based type definition for LinIf_EvtUncFrameInfoSlaveEndIdxOfSlaveChannelConfig */
typedef uint8 LinIf_EvtUncFrameInfoSlaveEndIdxOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_EvtUncFrameInfoSlaveStartIdxOfSlaveChannelConfig */
typedef uint8 LinIf_EvtUncFrameInfoSlaveStartIdxOfSlaveChannelConfigType;

[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
/**   \brief  value based type definition for LinIf_GotoSleepIndFctListIdxOfSlaveChannelConfig */
typedef uint8 LinIf_GotoSleepIndFctListIdxOfSlaveChannelConfigType;

[!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!//
/**   \brief  value based type definition for LinIf_MessageIdListEndIdxOfSlaveChannelConfig */
typedef uint8 LinIf_MessageIdListEndIdxOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_MessageIdListLengthOfSlaveChannelConfig */
typedef uint8 LinIf_MessageIdListLengthOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_MessageIdListStartIdxOfSlaveChannelConfig */
typedef uint8 LinIf_MessageIdListStartIdxOfSlaveChannelConfigType;

[!ENDIF!][!//
[!ENDIF!][!//
/**   \brief  value based type definition for LinIf_ConfiguredNADOfSlaveChannelConfig */
typedef uint8 LinIf_ConfiguredNADOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_FrameListRespErrTxFrameIdxOfSlaveChannelConfig */
typedef uint8 LinIf_FrameListRespErrTxFrameIdxOfSlaveChannelConfigType;

/**   \brief  value based type definition for LinIf_FrameListRespErrTxFrameUsedOfSlaveChannelConfig */
typedef boolean LinIf_FrameListRespErrTxFrameUsedOfSlaveChannelConfigType;

[!IF "$g_SporadicSupported = 'true'"!][!//
/**   \brief  value based type definition for LinIf_SporTransmitFlags */
typedef uint8 LinIf_SporTransmitFlagsType;

/**   \brief  value based type definition for LinIf_SporUncFrmTotalNumber */
typedef uint8 LinIf_SporUncFrmTotalNumberType;

[!ENDIF!][!//
[!IF "$g_SporByHndCount > 0"!][!//
/**   \brief  value based type definition for LinIf_SporUnconditionalFrameIdxOfSporUncFrameByHandleList */
typedef uint8 LinIf_SporUnconditionalFrameIdxOfSporUncFrameByHandleListType;

[!ENDIF!][!//
[!IF "$g_SporByPrioCount > 0"!][!//
/**   \brief  value based type definition for LinIf_SporUnconditionalFrameIdxOfSporUncFrameByPriorityList */
typedef uint8 LinIf_SporUnconditionalFrameIdxOfSporUncFrameByPriorityListType;

[!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!//
/**   \brief  value based type definition for LinIf_BitMskOfSporUnconditionalFrame */
typedef uint8 LinIf_BitMskOfSporUnconditionalFrameType;

/**   \brief  value based type definition for LinIf_ByteMskOfSporUnconditionalFrame */
typedef uint8 LinIf_ByteMskOfSporUnconditionalFrameType;

/**   \brief  value based type definition for LinIf_FrameListIdxOfSporUnconditionalFrame */
typedef uint8 LinIf_FrameListIdxOfSporUnconditionalFrameType;

/**   \brief  value based type definition for LinIf_BitMskOfSporadicFrameLookupTable */
typedef uint8 LinIf_BitMskOfSporadicFrameLookupTableType;

/**   \brief  value based type definition for LinIf_ByteMskOfSporadicFrameLookupTable */
typedef uint8 LinIf_ByteMskOfSporadicFrameLookupTableType;

/**   \brief  value based type definition for LinIf_TxPduIdOfSporadicFrameLookupTable */
typedef PduIdType LinIf_TxPduIdOfSporadicFrameLookupTableType;

[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
/**   \brief  value based type definition for LinIf_SporUncFrameByPriorityListEndIdxOfSporadicFrameInfo */
typedef uint8 LinIf_SporUncFrameByPriorityListEndIdxOfSporadicFrameInfoType;

/**   \brief  value based type definition for LinIf_SporUncFrameByPriorityListStartIdxOfSporadicFrameInfo */
typedef uint8 LinIf_SporUncFrameByPriorityListStartIdxOfSporadicFrameInfoType;

/**   \brief  value based type definition for LinIf_UncFrameCountOfSporadicFrameInfo */
typedef uint8 LinIf_UncFrameCountOfSporadicFrameInfoType;

[!ENDIF!][!//
/**   \brief  value based type definition for LinIf_LinIfChannelIndexOfSystemToLinIfChannel */
typedef uint8 LinIf_LinIfChannelIndexOfSystemToLinIfChannelType;

/**   \brief  value based type definition for LinIf_UncTxFrmTotalNumber */
typedef uint8 LinIf_UncTxFrmTotalNumberType;

/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  LinIfPCStructTypes  LinIf Struct Types (PRE_COMPILE)
  \brief  These type definitions are used for structured data representations.
  \{
*/ 
/**   \brief  type used in LinIf_ChannelConfig */
typedef struct sLinIf_ChannelConfigType
{
[!IF "$g_HasFldTable = 'true'"!][!//
  LinIf_FrameLengthDelayListEndIdxOfChannelConfigType FrameLengthDelayListEndIdxOfChannelConfig;  /**< the end index of the 0:n relation pointing to LinIf_FrameLengthDelayList */
  LinIf_FrameLengthDelayListStartIdxOfChannelConfigType FrameLengthDelayListStartIdxOfChannelConfig;  /**< the start index of the 0:n relation pointing to LinIf_FrameLengthDelayList */
[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
  LinIf_GotoSleepConfFctListIdxOfChannelConfigType GotoSleepConfFctListIdxOfChannelConfig;
  LinIf_WakeupConfFctListIdxOfChannelConfigType WakeupConfFctListIdxOfChannelConfig;
[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
  LinIf_LinInstFctTableIdxOfChannelConfigType LinInstFctTableIdxOfChannelConfig;
[!ENDIF!][!//
  LinIf_FrameListEndIdxOfChannelConfigType FrameListEndIdxOfChannelConfig;  /**< the end index of the 1:n relation pointing to LinIf_FrameList */
  LinIf_FrameListStartIdxOfChannelConfigType FrameListStartIdxOfChannelConfig;  /**< the start index of the 1:n relation pointing to LinIf_FrameList */
  LinIf_LinDriverStartupStateOfChannelConfigType LinDriverStartupStateOfChannelConfig;  /**< LIN driver startup state of channel */
  LinIf_NodeChannelConfigOfChannelConfigType NodeChannelConfigOfChannelConfig;  /**< the enum value of the according target of the 1:1 relation pointing to one of LinIf_MasterChannelConfig,LinIf_SlaveChannelConfig */
  LinIf_NodeChannelConfigIdxOfChannelConfigType NodeChannelConfigIdxOfChannelConfig;  /**< the index of the 1:1 relation pointing to one of LinIf_MasterChannelConfig,LinIf_SlaveChannelConfig */
  LinIf_NodeChannelDataOfChannelConfigType NodeChannelDataOfChannelConfig;  /**< the enum value of the according target of the 1:1 relation pointing to one of LinIf_MasterChannelData,LinIf_SlaveChannelData */
  LinIf_NodeChannelDataIdxOfChannelConfigType NodeChannelDataIdxOfChannelConfig;  /**< the index of the 1:1 relation pointing to one of LinIf_MasterChannelData,LinIf_SlaveChannelData */
  LinIf_NodeTypeOfChannelConfigType NodeTypeOfChannelConfig;  /**< LIN channel node type */
  LinIf_StartupStateOfChannelConfigType StartupStateOfChannelConfig;  /**< LinIf Startup state of channel */
  LinIf_TimeBaseOfChannelConfigType TimeBaseOfChannelConfig;  /**< Channel time base */
  LinIf_WakeupDelayExternalOfChannelConfigType WakeupDelayExternalOfChannelConfig;  /**< External wakeup delay in ticks */
  LinIf_WakeupDelayInternalOfChannelConfigType WakeupDelayInternalOfChannelConfig;  /**< Internal wakeup delay in ticks */
} LinIf_ChannelConfigType;

/**   \brief  type used in LinIf_ChannelIndTable */
typedef struct sLinIf_ChannelIndTableType
{
  LinIf_LinChannelIndexOfChannelIndTableType LinChannelIndexOfChannelIndTable;  /**< LIN Driver channel index */
  LinIf_SystemChannelIndexOfChannelIndTableType SystemChannelIndexOfChannelIndTable;  /**< ComM (System) channel index */
} LinIf_ChannelIndTableType;

[!IF "$g_LinWakeupSup = 'true'"!][!//
/**   \brief  type used in LinIf_ChannelToDrvWakeupInfo */
typedef struct sLinIf_ChannelToDrvWakeupInfoType
{
  LinIf_LinWakeupSourceOfChannelToDrvWakeupInfoType LinWakeupSourceOfChannelToDrvWakeupInfo;
} LinIf_ChannelToDrvWakeupInfoType;

[!ENDIF!][!//
[!IF "$g_LinTrcvWakeupSup = 'true'"!][!//
/**   \brief  type used in LinIf_ChannelToTrcvWakeupInfo */
typedef struct sLinIf_ChannelToTrcvWakeupInfoType
{
  LinIf_LinTrcvWakeupSourceOfChannelToTrcvWakeupInfoType LinTrcvWakeupSourceOfChannelToTrcvWakeupInfo;
} LinIf_ChannelToTrcvWakeupInfoType;

[!ENDIF!][!//
[!IF "$g_EntryCount > 0"!][!//
/**   \brief  type used in LinIf_Entry */
typedef struct sLinIf_EntryType
{
  LinIf_DelayInTimebaseTicksOfEntryType DelayInTimebaseTicksOfEntry;
  LinIf_FrameListIdxOfEntryType FrameListIdxOfEntry;  /**< the index of the 1:1 relation pointing to LinIf_FrameList */
} LinIf_EntryType;

[!ENDIF!][!//
[!IF "$g_EvtInfoCount > 0"!][!//
/**   \brief  type used in LinIf_EvtFrameInfo */
typedef struct sLinIf_EvtFrameInfoType
{
  LinIf_CollResolvSchedHandleOfEvtFrameInfoType CollResolvSchedHandleOfEvtFrameInfo;
  LinIf_EvtUnconditionalFrameInfoEndIdxOfEvtFrameInfoType EvtUnconditionalFrameInfoEndIdxOfEvtFrameInfo;
  LinIf_EvtUnconditionalFrameInfoStartIdxOfEvtFrameInfoType EvtUnconditionalFrameInfoStartIdxOfEvtFrameInfo;
} LinIf_EvtFrameInfoType;

[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
/**   \brief  type used in LinIf_EvtUncFrameInfoSlave */
typedef struct sLinIf_EvtUncFrameInfoSlaveType
{
  LinIf_TxPduIdOfEvtUncFrameInfoSlaveType TxPduIdOfEvtUncFrameInfoSlave;
  LinIf_FrameListIdxOfEvtUncFrameInfoSlaveType FrameListIdxOfEvtUncFrameInfoSlave;
  LinIf_PidEvtOfEvtUncFrameInfoSlaveType PidEvtOfEvtUncFrameInfoSlave;
} LinIf_EvtUncFrameInfoSlaveType;

[!ENDIF!][!//
[!IF "$g_EvtUncCount > 0"!][!//
/**   \brief  type used in LinIf_EvtUnconditionalFrameInfo */
typedef struct sLinIf_EvtUnconditionalFrameInfoType
{
  LinIf_FrameListIdxOfEvtUnconditionalFrameInfoType FrameListIdxOfEvtUnconditionalFrameInfo;
  LinIf_PidOfEvtUnconditionalFrameInfoType PidOfEvtUnconditionalFrameInfo;
} LinIf_EvtUnconditionalFrameInfoType;

[!ENDIF!][!//
[!IF "$g_FixedSduCount > 0"!][!//
/**   \brief  type used in LinIf_FixedFrameSduList */
typedef struct sLinIf_FixedFrameSduListType
{
  LinIf_SduByteOfFixedFrameSduListType SduByteOfFixedFrameSduList;
} LinIf_FixedFrameSduListType;

[!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!//
/**   \brief  type used in LinIf_FrameLengthDelayList */
typedef struct sLinIf_FrameLengthDelayListType
{
  LinIf_FrameLengthDelayOfFrameLengthDelayListType FrameLengthDelayOfFrameLengthDelayList;
} LinIf_FrameLengthDelayListType;

[!ENDIF!][!//
/**   \brief  type used in LinIf_FrameList */
typedef struct sLinIf_FrameListType
{
  LinIf_PduIdOfFrameListType PduIdOfFrameList;  /**< Upper layer PduId */
  LinIf_FrameTypeOfFrameListType FrameTypeOfFrameList;  /**< UNCONDITIONAL : 0 MRF : 1 SRF : 2 EVENT_TRIGGERED : 4 SPORADIC : 5 ASSIGN : 6 UNASSIGN : 7 ASSIGN_NAD : 8 FREE : 9 CONDITIONAL : 10 ASSIGN_FRAME_ID_RANGE : 11 SAVE_CONFIGURATION : 12 */
  LinIf_LengthOfFrameListType LengthOfFrameList;  /**< Frame length in bytes */
  LinIf_PidOfFrameListType PidOfFrameList;  /**< Protected Identifier */
[!IF "$g_J2602RespTol = 'true'"!][!//
  LinIf_FrameLengthDelayInTicksOfFrameListType FrameLengthDelayInTicksOfFrameList;
[!ENDIF!][!//
[!IF "$g_HasSlvEvtFrameInd = 'true'"!][!//
  LinIf_EvtUncFrameInfoSlaveIdxOfFrameListType EvtUncFrameInfoSlaveIdxOfFrameList;
[!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
  LinIf_IndConfFctOfFrameListType IndConfFctOfFrameList;
  LinIf_IndConfFctIdxOfFrameListType IndConfFctIdxOfFrameList;
  LinIf_TxTriggerFctListTxTriggerFctIdxOfFrameListType TxTriggerFctListTxTriggerFctIdxOfFrameList;
[!ENDIF!][!//
[!IF "$g_HasFixedFrameUnion = 'true'"!][!//
  LinIf_FixedFrameSduListOfFrameListType FixedFrameSduListOfFrameList;
  LinIf_FixedFrameSduListIdxOfFrameListType FixedFrameSduListIdxOfFrameList;
[!ENDIF!][!//
  Lin_FrameCsModelType ChecksumTypeOfFrameList;  /**< CLASSIC ENHANCED */
  Lin_FrameResponseType DirectionOfFrameList;  /**< TX RX S2S */
} LinIf_FrameListType;

[!IF "$g_HasSlave = 'true'"!][!//
/**   \brief  type used in LinIf_LinDrvCallbackIndexToLinIfChannel */
typedef struct sLinIf_LinDrvCallbackIndexToLinIfChannelType
{
  LinIf_LinIfChannelIndexOfLinDrvCallbackIndexToLinIfChannelType LinIfChannelIndexOfLinDrvCallbackIndexToLinIfChannel;
} LinIf_LinDrvCallbackIndexToLinIfChannelType;

[!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!//
/**   \brief  type used in LinIf_LinDrvToLinIfChannel */
typedef struct sLinIf_LinDrvToLinIfChannelType
{
  LinIf_LinIfChannelIndexOfLinDrvToLinIfChannelType LinIfChannelIndexOfLinDrvToLinIfChannel;
} LinIf_LinDrvToLinIfChannelType;

[!ENDIF!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
/**   \brief  type used in LinIf_LinIfToLinTrcvChannel */
typedef struct sLinIf_LinIfToLinTrcvChannelType
{
  LinIf_TrcvChannelOfLinIfToLinTrcvChannelType TrcvChannelOfLinIfToLinTrcvChannel;
} LinIf_LinIfToLinTrcvChannelType;

/**   \brief  type used in LinIf_LinIfToLinTrcvNr */
typedef struct sLinIf_LinIfToLinTrcvNrType
{
  LinIf_TrcvNrOfLinIfToLinTrcvNrType TrcvNrOfLinIfToLinTrcvNr;
} LinIf_LinIfToLinTrcvNrType;

[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
/**   \brief  type used in LinIf_LinInstFctTable */
typedef struct sLinIf_LinInstFctTableType
{
[!IF "$g_IsSlaveOnly = 'false'"!][!//
  LinIf_Lin_SendFrameType Lin_SendFrameFctOfLinInstFctTable;
  LinIf_Lin_GoToSleepType Lin_GoToSleepFctOfLinInstFctTable;
  LinIf_Lin_GetStatusType Lin_GetStatusFctOfLinInstFctTable;
[!ENDIF!][!//
  LinIf_Lin_GoToSleepInternalType Lin_GoToSleepInternalFctOfLinInstFctTable;
  LinIf_Lin_WakeupType Lin_WakeupFctOfLinInstFctTable;
  LinIf_Lin_WakeupInternalType Lin_WakeupInternalFctOfLinInstFctTable;
  LinIf_Lin_CheckWakeupType Lin_CheckWakeupFctOfLinInstFctTable;
} LinIf_LinInstFctTableType;

[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
/**   \brief  type used in LinIf_MasterChannelConfig */
typedef struct sLinIf_MasterChannelConfigType
{
  LinIf_ScheduleChangeBeforeSlotEndOfMasterChannelConfigType ScheduleChangeBeforeSlotEndOfMasterChannelConfig;  /**< Point of schedule table change. True = after maximum frame time, False = at end of schedule slot. */
  LinIf_NumberOfSchedulesOfMasterChannelConfigType NumberOfSchedulesOfMasterChannelConfig;  /**< Number of schedule tables */
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
  LinIf_ScheduleReqConfFctListIdxOfMasterChannelConfigType ScheduleReqConfFctListIdxOfMasterChannelConfig;
[!ENDIF!][!//
  LinIf_ScheduleTableListIndEndIdxOfMasterChannelConfigType ScheduleTableListIndEndIdxOfMasterChannelConfig;  /**< the end index of the 0:n relation pointing to LinIf_ScheduleTableListInd */
  LinIf_ScheduleTableListIndStartIdxOfMasterChannelConfigType ScheduleTableListIndStartIdxOfMasterChannelConfig;  /**< the start index of the 0:n relation pointing to LinIf_ScheduleTableListInd */
  LinIf_StatusCallAfterWakeupTransmissionOfMasterChannelConfigType StatusCallAfterWakeupTransmissionOfMasterChannelConfig;  /**< Determines if LIN driver status is called after transmission of a wakeup frame */
  LinIf_StatusCallDelayAfterWakeupTxInTicksOfMasterChannelConfigType StatusCallDelayAfterWakeupTxInTicksOfMasterChannelConfig;  /**< Delay of LIN driver status call after wakeup frame transmission is requested in ticks */
[!IF "$g_EvtMasterOn = 'true'"!][!//
  LinIf_NumberOfEvtFramesOfMasterChannelConfigType NumberOfEvtFramesOfMasterChannelConfig;
[!IF "$g_EvtInfoCount > 0"!][!//
  LinIf_EvtFrameInfoEndIdxOfMasterChannelConfigType EvtFrameInfoEndIdxOfMasterChannelConfig;
  LinIf_EvtFrameInfoStartIdxOfMasterChannelConfigType EvtFrameInfoStartIdxOfMasterChannelConfig;
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
  LinIf_NumberOfSporadicFramesOfMasterChannelConfigType NumberOfSporadicFramesOfMasterChannelConfig;
  LinIf_NumberOfSporadicUncFramesOfMasterChannelConfigType NumberOfSporadicUncFramesOfMasterChannelConfig;
[!IF "$g_SporByHndCount > 0"!][!//
  LinIf_SporUncFrameByHandleListEndIdxOfMasterChannelConfigType SporUncFrameByHandleListEndIdxOfMasterChannelConfig;
  LinIf_SporUncFrameByHandleListStartIdxOfMasterChannelConfigType SporUncFrameByHandleListStartIdxOfMasterChannelConfig;
[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
  LinIf_SporadicFrameInfoEndIdxOfMasterChannelConfigType SporadicFrameInfoEndIdxOfMasterChannelConfig;
  LinIf_SporadicFrameInfoStartIdxOfMasterChannelConfigType SporadicFrameInfoStartIdxOfMasterChannelConfig;
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_J2602RespTol = 'true'"!][!//
  LinIf_SleepFrameLengthDelayInTicksOfMasterChannelConfigType SleepFrameLengthDelayInTicksOfMasterChannelConfig;
[!ENDIF!][!//
} LinIf_MasterChannelConfigType;

[!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!//
/**   \brief  type used in LinIf_MessageIdList */
typedef struct sLinIf_MessageIdListType
{
  LinIf_MessageIdOfMessageIdListType MessageIdOfMessageIdList;
} LinIf_MessageIdListType;

[!ENDIF!][!//
[!IF "$g_MultiRespErrCount > 0"!][!//
/**   \brief  type used in LinIf_RespErrStatusSignalList */
typedef struct sLinIf_RespErrStatusSignalListType
{
  LinIf_RespErrSigHandleOfRespErrStatusSignalListType RespErrSigHandleOfRespErrStatusSignalList;
} LinIf_RespErrStatusSignalListType;

[!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!//
/**   \brief  type used in LinIf_ScheduleTableList */
typedef struct sLinIf_ScheduleTableListType
{
  LinIf_EntryEndIdxOfScheduleTableListType EntryEndIdxOfScheduleTableList;  /**< the end index of the 0:n relation pointing to LinIf_Entry */
  LinIf_EntryStartIdxOfScheduleTableListType EntryStartIdxOfScheduleTableList;  /**< the start index of the 0:n relation pointing to LinIf_Entry */
[!IF "$g_SchedHasInvalid = 'true'"!][!//
  LinIf_InvalidHndOfScheduleTableListType InvalidHndOfScheduleTableList;
[!ENDIF!][!//
  LinIf_NumberOfScheduleEntriesOfScheduleTableListType NumberOfScheduleEntriesOfScheduleTableList;  /**< number of entries */
  LinIf_ResumePositionOfScheduleTableListType ResumePositionOfScheduleTableList;  /**< CONTINUE_AT_IT_POINT : 0 START_FROM_BEGINNING : 1 */
  LinIf_RunModeOfScheduleTableListType RunModeOfScheduleTableList;  /**< RUN_CONTINUOUS : 0 RUN_ONCE : 1 */
} LinIf_ScheduleTableListType;

[!ENDIF!][!//
/**   \brief  type used in LinIf_SlaveChannelConfig */
typedef struct sLinIf_SlaveChannelConfigType
{
[!IF "$g_HasSlave = 'true'"!][!//
  LinIf_BusIdleTimeoutOfSlaveChannelConfigType BusIdleTimeoutOfSlaveChannelConfig;
  LinIf_WakeupConfTimeoutOfSlaveChannelConfigType WakeupConfTimeoutOfSlaveChannelConfig;
[!IF "$g_NcGeneral = 'true'"!][!//
  LinIf_SupplierIdOfSlaveChannelConfigType SupplierIdOfSlaveChannelConfig;
  LinIf_FunctionIdOfSlaveChannelConfigType FunctionIdOfSlaveChannelConfig;
  LinIf_NasTimeoutOfSlaveChannelConfigType NasTimeoutOfSlaveChannelConfig;
  LinIf_InitialNADOfSlaveChannelConfigType InitialNADOfSlaveChannelConfig;
  LinIf_VariantIdOfSlaveChannelConfigType VariantIdOfSlaveChannelConfig;
[!IF "$g_NcRbi3 = 'true'"!][!//
  LinIf_DatabaseSourceOfSlaveChannelConfigType DatabaseSourceOfSlaveChannelConfig;
  LinIf_DatabaseMajorVerOfSlaveChannelConfigType DatabaseMajorVerOfSlaveChannelConfig;
  LinIf_DatabaseMinorVerOfSlaveChannelConfigType DatabaseMinorVerOfSlaveChannelConfig;
  LinIf_DatabaseSubVerOfSlaveChannelConfigType DatabaseSubVerOfSlaveChannelConfig;
[!ENDIF!][!//
[!IF "$g_SlaveJ2602Sup = 'true' and $g_SlaveJ2602All = 'false'"!][!//
  LinIf_J2602ChannelSupportOfSlaveChannelConfigType J2602ChannelSupportOfSlaveChannelConfig;
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_CfgPidCount > 0"!][!//
  LinIf_ConfiguredPIDTableEndIdxOfSlaveChannelConfigType ConfiguredPIDTableEndIdxOfSlaveChannelConfig;
  LinIf_ConfiguredPIDTableLengthOfSlaveChannelConfigType ConfiguredPIDTableLengthOfSlaveChannelConfig;
  LinIf_ConfiguredPIDTableStartIdxOfSlaveChannelConfigType ConfiguredPIDTableStartIdxOfSlaveChannelConfig;
[!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!//
  LinIf_MessageIdListEndIdxOfSlaveChannelConfigType MessageIdListEndIdxOfSlaveChannelConfig;
  LinIf_MessageIdListLengthOfSlaveChannelConfigType MessageIdListLengthOfSlaveChannelConfig;
  LinIf_MessageIdListStartIdxOfSlaveChannelConfigType MessageIdListStartIdxOfSlaveChannelConfig;
[!ENDIF!][!//
[!IF "$g_EvtSlaveOn = 'true'"!][!//
  LinIf_NumberOfSlaveEvtFramesOfSlaveChannelConfigType NumberOfSlaveEvtFramesOfSlaveChannelConfig;
[!IF "$g_SlvEvtCount > 0"!][!//
  LinIf_EvtUncFrameInfoSlaveEndIdxOfSlaveChannelConfigType EvtUncFrameInfoSlaveEndIdxOfSlaveChannelConfig;
  LinIf_EvtUncFrameInfoSlaveStartIdxOfSlaveChannelConfigType EvtUncFrameInfoSlaveStartIdxOfSlaveChannelConfig;
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
  LinIf_GotoSleepIndFctListIdxOfSlaveChannelConfigType GotoSleepIndFctListIdxOfSlaveChannelConfig;
[!ENDIF!][!//
  LinIf_ProtocolVersionOfSlaveChannelConfigType ProtocolVersionOfSlaveChannelConfig;
  LinIf_RespErrSignalExistsOfSlaveChannelConfigType RespErrSignalExistsOfSlaveChannelConfig;
[!IF "$g_MultiRespErr = 'true'"!][!//
[!IF "$g_MultiRespErrCount > 0"!][!//
  LinIf_RespErrStatusSignalListEndIdxOfSlaveChannelConfigType RespErrStatusSignalListEndIdxOfSlaveChannelConfig;
  LinIf_RespErrStatusSignalListStartIdxOfSlaveChannelConfigType RespErrStatusSignalListStartIdxOfSlaveChannelConfig;
[!ENDIF!][!//
[!ELSE!][!//
  LinIf_RespErrSignalHandleOfSlaveChannelConfigType RespErrSignalHandleOfSlaveChannelConfig;
[!ENDIF!][!//
[!ENDIF!][!//
  LinIf_ConfiguredNADOfSlaveChannelConfigType ConfiguredNADOfSlaveChannelConfig;  /**< Configured NAD */
  LinIf_FrameListRespErrTxFrameIdxOfSlaveChannelConfigType FrameListRespErrTxFrameIdxOfSlaveChannelConfig;  /**< the index of the 0:1 relation pointing to LinIf_FrameList */
} LinIf_SlaveChannelConfigType;

[!IF "$g_SporByHndCount > 0"!][!//
/**   \brief  type used in LinIf_SporUncFrameByHandleList */
typedef struct sLinIf_SporUncFrameByHandleListType
{
  LinIf_SporUnconditionalFrameIdxOfSporUncFrameByHandleListType SporUnconditionalFrameIdxOfSporUncFrameByHandleList;
} LinIf_SporUncFrameByHandleListType;

[!ENDIF!][!//
[!IF "$g_SporByPrioCount > 0"!][!//
/**   \brief  type used in LinIf_SporUncFrameByPriorityList */
typedef struct sLinIf_SporUncFrameByPriorityListType
{
  LinIf_SporUnconditionalFrameIdxOfSporUncFrameByPriorityListType SporUnconditionalFrameIdxOfSporUncFrameByPriorityList;
} LinIf_SporUncFrameByPriorityListType;

[!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!//
/**   \brief  type used in LinIf_SporUnconditionalFrame */
typedef struct sLinIf_SporUnconditionalFrameType
{
  LinIf_BitMskOfSporUnconditionalFrameType BitMskOfSporUnconditionalFrame;
  LinIf_ByteMskOfSporUnconditionalFrameType ByteMskOfSporUnconditionalFrame;
  LinIf_FrameListIdxOfSporUnconditionalFrameType FrameListIdxOfSporUnconditionalFrame;
} LinIf_SporUnconditionalFrameType;

/**   \brief  type used in LinIf_SporadicFrameLookupTable */
typedef struct sLinIf_SporadicFrameLookupTableType
{
  LinIf_TxPduIdOfSporadicFrameLookupTableType TxPduIdOfSporadicFrameLookupTable;
  LinIf_BitMskOfSporadicFrameLookupTableType BitMskOfSporadicFrameLookupTable;
  LinIf_ByteMskOfSporadicFrameLookupTableType ByteMskOfSporadicFrameLookupTable;
} LinIf_SporadicFrameLookupTableType;

[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
/**   \brief  type used in LinIf_SporadicFrameInfo */
typedef struct sLinIf_SporadicFrameInfoType
{
  LinIf_SporUncFrameByPriorityListEndIdxOfSporadicFrameInfoType SporUncFrameByPriorityListEndIdxOfSporadicFrameInfo;
  LinIf_SporUncFrameByPriorityListStartIdxOfSporadicFrameInfoType SporUncFrameByPriorityListStartIdxOfSporadicFrameInfo;
  LinIf_UncFrameCountOfSporadicFrameInfoType UncFrameCountOfSporadicFrameInfo;
} LinIf_SporadicFrameInfoType;

[!ENDIF!][!//
/**   \brief  type used in LinIf_SystemToLinIfChannel */
typedef struct sLinIf_SystemToLinIfChannelType
{
  LinIf_LinIfChannelIndexOfSystemToLinIfChannelType LinIfChannelIndexOfSystemToLinIfChannel;
} LinIf_SystemToLinIfChannelType;

/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCSymbolicStructTypes  LinIf Symbolic Struct Types (PRE_COMPILE)
  \brief  These structs are used in unions to have a symbol based data representation style.
  \{
*/ 
[!IF "$g_HasMaster = 'true'"!][!//
/**   \brief  type to be used as symbolic data element access to LinIf_MasterChannelData */
typedef struct LinIf_MasterChannelDataStructSTag
{
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_IsMasterChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
  LinIf_MasterChannelDataType [!"node:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
} LinIf_MasterChannelDataStructSType;

[!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
/**   \brief  type to be used as symbolic data element access to LinIf_SlaveChannelData */
typedef struct LinIf_SlaveChannelDataStructSTag
{
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_IsSlaveChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
  LinIf_SlaveChannelDataType [!"node:name(.)"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
} LinIf_SlaveChannelDataStructSType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCUnionIndexAndSymbolTypes  LinIf Union Index And Symbol Types (PRE_COMPILE)
  \brief  These unions are used to access arrays in an index and symbol based style.
  \{
*/ 
[!IF "$g_HasMaster = 'true'"!][!//
/**   \brief  type to access LinIf_MasterChannelData in an index and symbol based style. */
typedef union LinIf_MasterChannelDataUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  LinIf_MasterChannelDataType raw[[!"num:i($g_NumMaster)"!]];
  LinIf_MasterChannelDataStructSType str;
} LinIf_MasterChannelDataUType;

[!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
/**   \brief  type to access LinIf_SlaveChannelData in an index and symbol based style. */
typedef union LinIf_SlaveChannelDataUTag
{  /* PRQA S 0750 */  /* MD_CSL_Union */
  LinIf_SlaveChannelDataType raw[[!"num:i($g_NumSlave)"!]];
  LinIf_SlaveChannelDataStructSType str;
} LinIf_SlaveChannelDataUType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCRootPointerTypes  LinIf Root Pointer Types (PRE_COMPILE)
  \brief  These type definitions are used to point from the config root to symbol instances.
  \{
*/ 
/**   \brief  type used to point to LinIf_ChannelConfig */
typedef P2CONST(LinIf_ChannelConfigType, TYPEDEF, LINIF_CONST) LinIf_ChannelConfigPtrType;

/**   \brief  type used to point to LinIf_ChannelData */
typedef P2VAR(LinIf_ChannelDataType, TYPEDEF, LINIF_VAR_NO_INIT) LinIf_ChannelDataPtrType;

/**   \brief  type used to point to LinIf_ChannelIndTable */
typedef P2CONST(LinIf_ChannelIndTableType, TYPEDEF, LINIF_CONST) LinIf_ChannelIndTablePtrType;

[!IF "$g_EntryCount > 0"!][!//
/**   \brief  type used to point to LinIf_Entry */
typedef P2CONST(LinIf_EntryType, TYPEDEF, LINIF_CONST) LinIf_EntryPtrType;

[!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!//
/**   \brief  type used to point to LinIf_FrameLengthDelayList */
typedef P2CONST(LinIf_FrameLengthDelayListType, TYPEDEF, LINIF_CONST) LinIf_FrameLengthDelayListPtrType;

[!ENDIF!][!//
/**   \brief  type used to point to LinIf_FrameList */
typedef P2CONST(LinIf_FrameListType, TYPEDEF, LINIF_CONST) LinIf_FrameListPtrType;

[!IF "$g_HasMaster = 'true'"!][!//
/**   \brief  type used to point to LinIf_MasterChannelConfig */
typedef P2CONST(LinIf_MasterChannelConfigType, TYPEDEF, LINIF_CONST) LinIf_MasterChannelConfigPtrType;

/**   \brief  type used to point to LinIf_MasterChannelData */
typedef P2VAR(LinIf_MasterChannelDataType, TYPEDEF, LINIF_VAR_NO_INIT) LinIf_MasterChannelDataPtrType;

[!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!//
/**   \brief  type used to point to LinIf_ScheduleTableList */
typedef P2CONST(LinIf_ScheduleTableListType, TYPEDEF, LINIF_CONST) LinIf_ScheduleTableListPtrType;

[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!//
/**   \brief  type used to point to LinIf_ScheduleTableListInd */
typedef P2CONST(LinIf_ScheduleTableListIndType, TYPEDEF, LINIF_CONST) LinIf_ScheduleTableListIndPtrType;

[!ENDIF!][!//
/**   \brief  type used to point to LinIf_SlaveChannelConfig */
typedef P2CONST(LinIf_SlaveChannelConfigType, TYPEDEF, LINIF_CONST) LinIf_SlaveChannelConfigPtrType;

[!IF "$g_HasSlave = 'true'"!][!//
/**   \brief  type used to point to LinIf_SlaveChannelData */
typedef P2VAR(LinIf_SlaveChannelDataType, TYPEDEF, LINIF_VAR_NO_INIT) LinIf_SlaveChannelDataPtrType;

[!ENDIF!][!//
/**   \brief  type used to point to LinIf_SystemToLinIfChannel */
typedef P2CONST(LinIf_SystemToLinIfChannelType, TYPEDEF, LINIF_CONST) LinIf_SystemToLinIfChannelPtrType;

/** 
  \}
*/ 

/** 
  \defgroup  LinIfPCRootValueTypes  LinIf Root Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value representations in root arrays.
  \{
*/ 
/**   \brief  type used in LinIf_PCConfig */
typedef struct sLinIf_PCConfigType
{
  uint8 LinIf_PCConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
} LinIf_PCConfigType;

typedef LinIf_PCConfigType LinIf_ConfigType;  /**< A structure type is present for data in each configuration class. This typedef redefines the probably different name to the specified one. */

/** 
  \}
*/ 
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* 5. PRE_COMPILE & LINK GLOBAL DATA PROTOTYPES                          */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_Emit_PCDataPrototypes"!][!//
/**********************************************************************************************************************
  LinIf_ChannelConfig
**********************************************************************************************************************/
/** 
  \var    LinIf_ChannelConfig
  \details
  Element                         Description
  FrameLengthDelayListEndIdx      the end index of the 0:n relation pointing to LinIf_FrameLengthDelayList
  FrameLengthDelayListStartIdx    the start index of the 0:n relation pointing to LinIf_FrameLengthDelayList
  FrameListEndIdx                 the end index of the 1:n relation pointing to LinIf_FrameList
  FrameListStartIdx               the start index of the 1:n relation pointing to LinIf_FrameList
  LinDriverStartupState           LIN driver startup state of channel
  NodeChannelConfig               the enum value of the according target of the 1:1 relation pointing to one of LinIf_MasterChannelConfig,LinIf_SlaveChannelConfig
  NodeChannelConfigIdx            the index of the 1:1 relation pointing to one of LinIf_MasterChannelConfig,LinIf_SlaveChannelConfig
  NodeChannelData                 the enum value of the according target of the 1:1 relation pointing to one of LinIf_MasterChannelData,LinIf_SlaveChannelData
  NodeChannelDataIdx              the index of the 1:1 relation pointing to one of LinIf_MasterChannelData,LinIf_SlaveChannelData
  NodeType                        LIN channel node type
  StartupState                    LinIf Startup state of channel
  TimeBase                        Channel time base
  WakeupDelayExternal             External wakeup delay in ticks
  WakeupDelayInternal             Internal wakeup delay in ticks
*/ 
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_ChannelConfigType'", "sym"="'LinIf_ChannelConfig'", "size"="$g_NumChannels"!]

/**********************************************************************************************************************
  LinIf_ChannelIndTable
**********************************************************************************************************************/
/** 
  \var    LinIf_ChannelIndTable
  \details
  Element               Description
  LinChannelIndex       LIN Driver channel index
  SystemChannelIndex    ComM (System) channel index
*/ 
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_ChannelIndTableType'", "sym"="'LinIf_ChannelIndTable'", "size"="$g_NumChannels"!]

[!IF "$g_LinWakeupSup = 'true'"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_ChannelToDrvWakeupInfoType'", "sym"="'LinIf_ChannelToDrvWakeupInfo'", "size"="$g_NumChannels"!]

[!ENDIF!][!//
[!IF "$g_LinTrcvWakeupSup = 'true'"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_ChannelToTrcvWakeupInfoType'", "sym"="'LinIf_ChannelToTrcvWakeupInfo'", "size"="$g_NumChannels"!]

[!ENDIF!][!//
[!IF "$g_EntryCount > 0"!][!//
/**********************************************************************************************************************
  LinIf_Entry
**********************************************************************************************************************/
/** 
  \var    LinIf_Entry
  \details
  Element                 Description
  DelayInTimebaseTicks
  FrameListIdx            the index of the 1:1 relation pointing to LinIf_FrameList
*/ 
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_EntryType'", "sym"="'LinIf_Entry'", "size"="$g_EntryCount"!]

[!ENDIF!][!//
[!IF "$g_EvtInfoCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_EvtFrameInfoType'", "sym"="'LinIf_EvtFrameInfo'", "size"="$g_EvtInfoCount"!]

[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_EvtUncFrameInfoSlaveType'", "sym"="'LinIf_EvtUncFrameInfoSlave'", "size"="$g_SlvEvtCount"!]

[!ENDIF!][!//
[!IF "$g_EvtUncCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_EvtUnconditionalFrameInfoType'", "sym"="'LinIf_EvtUnconditionalFrameInfo'", "size"="$g_EvtUncCount"!]

[!ENDIF!][!//
[!IF "$g_FixedSduCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_FixedFrameSduListType'", "sym"="'LinIf_FixedFrameSduList'", "size"="$g_FixedSduCount"!]

[!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!//
/**********************************************************************************************************************
  LinIf_FrameLengthDelayList
**********************************************************************************************************************/
/** 
  \var    LinIf_FrameLengthDelayList
  \details
  Element             Description
  FrameLengthDelay
*/ 
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_FrameLengthDelayListType'", "sym"="'LinIf_FrameLengthDelayList'", "size"="$g_FldCount"!]

[!ENDIF!][!//
/**********************************************************************************************************************
  LinIf_FrameList
**********************************************************************************************************************/
/** 
  \var    LinIf_FrameList
  \details
  Element         Description
  PduId           Upper layer PduId
  FrameType       UNCONDITIONAL : 0 MRF : 1 SRF : 2 EVENT_TRIGGERED : 4 SPORADIC : 5 ASSIGN : 6 UNASSIGN : 7 ASSIGN_NAD : 8 FREE : 9 CONDITIONAL : 10 ASSIGN_FRAME_ID_RANGE : 11 SAVE_CONFIGURATION : 12
  Length          Frame length in bytes
  Pid             Protected Identifier
  ChecksumType    CLASSIC ENHANCED
  Direction       TX RX S2S
*/ 
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_FrameListType'", "sym"="'LinIf_FrameList'", "size"="$g_FrameCount"!]

[!IF "$g_HasSlave = 'true'"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinDrvCallbackIndexToLinIfChannelType'", "sym"="'LinIf_LinDrvCallbackIndexToLinIfChannel'", "size"="$g_CbkIdxToLinIfSize"!]

[!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinDrvToLinIfChannelType'", "sym"="'LinIf_LinDrvToLinIfChannel'", "size"="$g_LinDrvToLinIfSize"!]

[!ENDIF!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinIfToLinTrcvChannelType'", "sym"="'LinIf_LinIfToLinTrcvChannel'", "size"="$g_NumChannels"!]

[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinIfToLinTrcvNrType'", "sym"="'LinIf_LinIfToLinTrcvNr'", "size"="$g_NumChannels"!]

[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinInstFctTableType'", "sym"="'LinIf_LinInstFctTable'", "size"="$g_NumDrvInst"!]

[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
/**********************************************************************************************************************
  LinIf_MasterChannelConfig
**********************************************************************************************************************/
/** 
  \var    LinIf_MasterChannelConfig
  \details
  Element                                Description
  ScheduleChangeBeforeSlotEnd            Point of schedule table change. True = after maximum frame time, False = at end of schedule slot.
  NumberOfSchedules                      Number of schedule tables
  ScheduleTableListIndEndIdx             the end index of the 0:n relation pointing to LinIf_ScheduleTableListInd
  ScheduleTableListIndStartIdx           the start index of the 0:n relation pointing to LinIf_ScheduleTableListInd
  StatusCallAfterWakeupTransmission      Determines if LIN driver status is called after transmission of a wakeup frame
  StatusCallDelayAfterWakeupTxInTicks    Delay of LIN driver status call after wakeup frame transmission is requested in ticks
*/ 
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_MasterChannelConfigType'", "sym"="'LinIf_MasterChannelConfig'", "size"="$g_NumMaster"!]

[!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_MessageIdListType'", "sym"="'LinIf_MessageIdList'", "size"="$g_MsgIdCount"!]

[!ENDIF!][!//
[!IF "$g_RespErrCalloutOn = 'true'"!][!//
[!CALL "LinIf_EmitExternConstScalar", "sec"="'UNSPECIFIED'", "cType"="'ResponseErrorSignalChangedCalloutType'", "sym"="'LinIf_RespErrSigChangedCalloutFctPtr'"!]

[!ENDIF!][!//
[!IF "$g_MultiRespErrCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_RespErrStatusSignalListType'", "sym"="'LinIf_RespErrStatusSignalList'", "size"="$g_MultiRespErrCount"!]

[!ENDIF!][!//
[!IF "$g_SaveCfgCalloutOn = 'true'"!][!//
[!CALL "LinIf_EmitExternConstScalar", "sec"="'UNSPECIFIED'", "cType"="'SaveConfigurationCalloutType'", "sym"="'LinIf_SaveConfigurationCalloutFctPtr'"!]

[!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!//
/**********************************************************************************************************************
  LinIf_ScheduleTableList
**********************************************************************************************************************/
/** 
  \var    LinIf_ScheduleTableList
  \details
  Element                    Description
  EntryEndIdx                the end index of the 0:n relation pointing to LinIf_Entry
  EntryStartIdx              the start index of the 0:n relation pointing to LinIf_Entry
  NumberOfScheduleEntries    number of entries
  ResumePosition             CONTINUE_AT_IT_POINT : 0 START_FROM_BEGINNING : 1
  RunMode                    RUN_CONTINUOUS : 0 RUN_ONCE : 1
*/ 
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_ScheduleTableListType'", "sym"="'LinIf_ScheduleTableList'", "size"="$g_SchedCount"!]

[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!//
/**********************************************************************************************************************
  LinIf_ScheduleTableListInd
**********************************************************************************************************************/
/** 
  \var    LinIf_ScheduleTableListInd
  \brief  the indexes of the 1:1 sorted relation pointing to LinIf_ScheduleTableList
*/ 
[!CALL "LinIf_EmitExternConst", "sec"="'8'", "cType"="'LinIf_ScheduleTableListIndType'", "sym"="'LinIf_ScheduleTableListInd'", "size"="$g_SchedIndCount"!]

[!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_SlaveChannelConfigType'", "sym"="'LinIf_SlaveChannelConfig'", "size"="$g_NumSlave"!]

[!ENDIF!][!//
[!IF "$g_SporByHndCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_SporUncFrameByHandleListType'", "sym"="'LinIf_SporUncFrameByHandleList'", "size"="$g_SporByHndCount"!]

[!ENDIF!][!//
[!IF "$g_SporByPrioCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_SporUncFrameByPriorityListType'", "sym"="'LinIf_SporUncFrameByPriorityList'", "size"="$g_SporByPrioCount"!]

[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'8'", "cType"="'LinIf_SporUncFrmTotalNumberType'", "sym"="'LinIf_SporUncFrmTotalNumber'", "size"="'1'"!]

[!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_SporUnconditionalFrameType'", "sym"="'LinIf_SporUnconditionalFrame'", "size"="$g_SporUncCount"!]

[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_SporadicFrameLookupTableType'", "sym"="'LinIf_SporadicFrameLookupTable'", "size"="$g_SporUncCount"!]

[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_SporadicFrameInfoType'", "sym"="'LinIf_SporadicFrameInfo'", "size"="$g_SporSlotCount"!]

[!ENDIF!][!//
/**********************************************************************************************************************
  LinIf_SystemToLinIfChannel
**********************************************************************************************************************/
/** 
  \var    LinIf_SystemToLinIfChannel
  \details
  Element              Description
  LinIfChannelIndex
*/ 
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_SystemToLinIfChannelType'", "sym"="'LinIf_SystemToLinIfChannel'", "size"="$g_NumComMChannels"!]

/**********************************************************************************************************************
  LinIf_ChannelData
**********************************************************************************************************************/
#define LINIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern VAR(LinIf_ChannelDataType, LINIF_VAR_NO_INIT) LinIf_ChannelData[[!"num:i($g_NumChannels)"!]];  /* Data structure per LinIf channel */
#define LINIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$g_CfgPidCount > 0"!][!//
#define LINIF_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern VAR(LinIf_ConfiguredPIDTableType, LINIF_VAR_NO_INIT) LinIf_ConfiguredPIDTable[[!"num:i($g_CfgPidCount)"!]];
#define LINIF_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
/**********************************************************************************************************************
  LinIf_MasterChannelData
**********************************************************************************************************************/
#define LINIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern VAR(LinIf_MasterChannelDataUType, LINIF_VAR_NO_INIT) LinIf_MasterChannelData;  /* PRQA S 0759 */  /* MD_CSL_Union */  /* Data structure per LinIf Master channel */
#define LINIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
#define LINIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern VAR(LinIf_SlaveChannelDataUType, LINIF_VAR_NO_INIT) LinIf_SlaveChannelData;  /* PRQA S 0759 */  /* MD_CSL_Union */  /* Data structure per LinIf Slave channel */
#define LINIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
#define LINIF_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern VAR(LinIf_SlaveEvtTransmitFlagsType, LINIF_VAR_NO_INIT) LinIf_SlaveEvtTransmitFlags[[!"num:i($g_SlvEvtCount)"!]];
#define LINIF_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
#define LINIF_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern VAR(LinIf_SporTransmitFlagsType, LINIF_VAR_NO_INIT) LinIf_SporTransmitFlags[[!"num:i($g_SporMaxBytes)"!]];
#define LINIF_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_Emit_LTDataPrototypes"!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinTrcv_CheckWakeupFctType'", "sym"="'LinIf_LinTrcv_CheckWakeupFct'", "size"="$g_NumTrcvInst"!]
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinTrcv_GetBusWuReasonFctType'", "sym"="'LinIf_LinTrcv_GetBusWuReasonFct'", "size"="$g_NumTrcvInst"!]
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinTrcv_GetOpModeFctType'", "sym"="'LinIf_LinTrcv_GetOpModeFct'", "size"="$g_NumTrcvInst"!]
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinTrcv_SetOpModeFctType'", "sym"="'LinIf_LinTrcv_SetOpModeFct'", "size"="$g_NumTrcvInst"!]
[!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_LinTrcv_SetWakeupModeFctType'", "sym"="'LinIf_LinTrcv_SetWakeupModeFct'", "size"="$g_NumTrcvInst"!]
[!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
[!IF "$g_NumRxIndFct > 0"!][!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_RxIndicationFctType'", "sym"="'LinIf_RxIndFctList'", "size"="$g_NumRxIndFct"!][!ENDIF!][!//
[!IF "$g_NumTxConfFct > 0"!][!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_TxConfFctType'", "sym"="'LinIf_TxConfFctList'", "size"="$g_NumTxConfFct"!][!ENDIF!][!//
[!IF "$g_NumTxTrigFct > 0"!][!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_TriggerTransmitFctType'", "sym"="'LinIf_TxTriggerFctList'", "size"="$g_NumTxTrigFct"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
[!IF "$g_NumGotoSleepConfFct > 0"!][!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_GotoSleepConfFctType'", "sym"="'LinIf_GotoSleepConfFctList'", "size"="$g_NumGotoSleepConfFct"!][!ENDIF!][!//
[!IF "$g_NumGotoSleepIndFct > 0"!][!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_GotoSleepIndFctType'", "sym"="'LinIf_GotoSleepIndFctList'", "size"="$g_NumGotoSleepIndFct"!][!ENDIF!][!//
[!IF "$g_NumSchedReqFct > 0"!][!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_SchedReqConfFctType'", "sym"="'LinIf_ScheduleReqConfFctList'", "size"="$g_NumSchedReqFct"!][!ENDIF!][!//
[!IF "$g_NumWakeupConfFct > 0"!][!CALL "LinIf_EmitExternConst", "sec"="'UNSPECIFIED'", "cType"="'LinIf_WakeupConfFctType'", "sym"="'LinIf_WakeupConfFctList'", "size"="$g_NumWakeupConfFct"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!/* ===================================================================== */!][!//
[!/* 6. Lcfg.c GLOBAL DATA DEFINITIONS (PRE_COMPILE + LINK)                */!][!//
[!/* ===================================================================== */!][!//
[!MACRO "LinIf_Emit_Lcfg_PCData"!][!//
/**********************************************************************************************************************
  LinIf_ChannelConfig
**********************************************************************************************************************/
/** 
  \var    LinIf_ChannelConfig
  \details
  Element                         Description
  FrameLengthDelayListEndIdx      the end index of the 0:n relation pointing to LinIf_FrameLengthDelayList
  FrameLengthDelayListStartIdx    the start index of the 0:n relation pointing to LinIf_FrameLengthDelayList
  FrameListEndIdx                 the end index of the 1:n relation pointing to LinIf_FrameList
  FrameListStartIdx               the start index of the 1:n relation pointing to LinIf_FrameList
  LinDriverStartupState           LIN driver startup state of channel
  NodeChannelConfig               the enum value of the according target of the 1:1 relation pointing to one of LinIf_MasterChannelConfig,LinIf_SlaveChannelConfig
  NodeChannelConfigIdx            the index of the 1:1 relation pointing to one of LinIf_MasterChannelConfig,LinIf_SlaveChannelConfig
  NodeChannelData                 the enum value of the according target of the 1:1 relation pointing to one of LinIf_MasterChannelData,LinIf_SlaveChannelData
  NodeChannelDataIdx              the index of the 1:1 relation pointing to one of LinIf_MasterChannelData,LinIf_SlaveChannelData
  NodeType                        LIN channel node type
  StartupState                    LinIf Startup state of channel
  TimeBase                        Channel time base
  WakeupDelayExternal             External wakeup delay in ticks
  WakeupDelayInternal             Internal wakeup delay in ticks
*/ 
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_ChannelConfigType, LINIF_CONST) LinIf_ChannelConfig[[!"num:i($g_NumChannels)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    [!IF "$g_HasFldTable = 'true'"!]FrameLengthDelayListEndIdx  FrameLengthDelayListStartIdx  [!ENDIF!][!IF "$g_LinSmOnlyUL = 'false'"!]GotoSleepConfFctListIdx  WakeupConfFctListIdx  [!ENDIF!][!IF "$g_MultipleDrivers = 'true'"!]LinInstFctTableIdx  [!ENDIF!]FrameListEndIdx  FrameListStartIdx  LinDriverStartupState           NodeChannelConfig                                           NodeChannelConfigIdx  NodeChannelData                                         NodeChannelDataIdx  NodeType                      StartupState              TimeBase  WakeupDelayExternal  WakeupDelayInternal */
[!VAR "_ccIdx" = "num:i(0)"!][!//
[!VAR "_mIdx" = "num:i(0)"!][!//
[!VAR "_sIdx" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_IsSlaveChannelVar"!][!VAR "_isSlv" = "$g_Ret"!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChFrameRanges", "chIdx"="$_ccIdx"!][!//
[!VAR "_frS" = "$g_RStart"!][!VAR "_frE" = "$g_REnd"!][!//
[!VAR "_fldS" = "'LINIF_NO_FRAMELENGTHDELAYLISTSTARTIDXOFCHANNELCONFIG'"!][!//
[!VAR "_fldE" = "'LINIF_NO_FRAMELENGTHDELAYLISTENDIDXOFCHANNELCONFIG'"!][!//
[!IF "$g_HasFldTable = 'true'"!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChFldRanges", "chIdx"="$_ccIdx"!][!//
[!IF "$g_RStart != 'NO'"!][!VAR "_fldS" = "concat($g_RStart, 'u')"!][!VAR "_fldE" = "concat($g_REnd, 'u')"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_tbMs" = "num:i(round(number(LinIfClusterTimeBase) * 1000.0))"!][!//
[!IF "$_tbMs < 1"!][!VAR "_tbMs" = "num:i(1)"!][!ENDIF!][!//
[!CALL "LinIf_CeilFloatVar", "val"="5.0 div number($_tbMs)"!][!//
[!VAR "_scDelay" = "num:i($g_Ret + 1)"!][!//
[!VAR "_scAfterWu" = "'true'"!][!//
[!IF "node:exists(LinIfLinDriverAutosarCompatibility/LinIfStatusCallAfterWakeupTx)"!][!//
[!CALL "LinIf_BoolVal", "val"="string(LinIfLinDriverAutosarCompatibility/LinIfStatusCallAfterWakeupTx)", "default"="'true'"!][!//
[!VAR "_scAfterWu" = "$g_Ret"!][!//
[!ENDIF!][!//
[!VAR "_wuIntSec" = "0.1"!][!IF "node:exists(LinIfWakeupDelay)"!][!VAR "_wuIntSec" = "number(LinIfWakeupDelay)"!][!ENDIF!][!//
[!VAR "_wuIntMs" = "num:i(floor($_wuIntSec * 1000.0))"!][!IF "$_wuIntMs < 6"!][!VAR "_wuIntMs" = "num:i(6)"!][!ENDIF!][!//
[!VAR "_wuIntTk" = "num:i(floor($_wuIntMs div $_tbMs))"!][!IF "$_wuIntTk < 1"!][!VAR "_wuIntTk" = "num:i(1)"!][!ENDIF!][!//
[!IF "$_scAfterWu = 'true' and $_wuIntTk < $_scDelay"!][!VAR "_wuIntTk" = "$_scDelay"!][!ENDIF!][!//
[!VAR "_wuExtSec" = "0.1"!][!IF "node:exists(LinIfWakeupDelayExternal)"!][!VAR "_wuExtSec" = "number(LinIfWakeupDelayExternal)"!][!ENDIF!][!//
[!VAR "_wuExtMs" = "num:i(floor($_wuExtSec * 1000.0))"!][!IF "$_wuExtMs < 6"!][!VAR "_wuExtMs" = "num:i(6)"!][!ENDIF!][!//
[!VAR "_wuExtTk" = "num:i(floor($_wuExtMs div $_tbMs))"!][!IF "$_wuExtTk < 1"!][!VAR "_wuExtTk" = "num:i(1)"!][!ENDIF!][!//
[!IF "$_scAfterWu = 'true' and $_wuExtTk < $_scDelay"!][!VAR "_wuExtTk" = "$_scDelay"!][!ENDIF!][!//
[!VAR "_linDrvSt" = "'LinIf_LinDrvStartupState_Normal'"!][!//
[!IF "node:exists(LinIfLinDriverAutosarCompatibility/LinIfLinDriverStartupState) and string(LinIfLinDriverAutosarCompatibility/LinIfLinDriverStartupState) = 'SLEEP'"!][!VAR "_linDrvSt" = "'LinIf_LinDrvStartupState_Sleep'"!][!ENDIF!][!//
[!VAR "_ifSt" = "'LinIf_StartupState_Sleep'"!][!//
[!IF "node:exists(LinIfStartupState) and string(LinIfStartupState) = 'NORMAL'"!][!VAR "_ifSt" = "'LinIf_StartupState_Normal'"!][!ENDIF!][!//
[!IF "$_isSlv = 'true'"!][!//
[!VAR "_nCfgEnum" = "'LINIF_SLAVECHANNELCONFIG_NODECHANNELCONFIGOFCHANNELCONFIG'"!][!//
[!VAR "_nCfgIdx" = "$_sIdx"!][!//
[!VAR "_nDatEnum" = "'LINIF_SLAVECHANNELDATA_NODECHANNELDATAOFCHANNELCONFIG'"!][!//
[!VAR "_nDatIdx" = "$_sIdx"!][!//
[!VAR "_nType" = "'LinIf_ChannelNodeType_Slave'"!][!//
[!VAR "_sIdx" = "num:i($_sIdx + 1)"!][!//
[!ELSE!][!//
[!VAR "_nCfgEnum" = "'LINIF_MASTERCHANNELCONFIG_NODECHANNELCONFIGOFCHANNELCONFIG'"!][!//
[!VAR "_nCfgIdx" = "$_mIdx"!][!//
[!VAR "_nDatEnum" = "'LINIF_MASTERCHANNELDATA_NODECHANNELDATAOFCHANNELCONFIG'"!][!//
[!VAR "_nDatIdx" = "$_mIdx"!][!//
[!VAR "_nType" = "'LinIf_ChannelNodeType_Master'"!][!//
[!VAR "_mIdx" = "num:i($_mIdx + 1)"!][!//
[!ENDIF!][!//
[!VAR "_gsFctIdx" = "num:i(0)"!][!VAR "_wuFctIdx" = "num:i(0)"!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
[!VAR "_gsFct" = "'LinSM_GotoSleepConfirmation'"!][!IF "node:exists(LinIfGotoSleepConfirmationUL) and string(LinIfGotoSleepConfirmationUL) != 'LIN_SM'"!][!IF "node:exists(LinIfGotoSleepConfirmationFctUL) and string(LinIfGotoSleepConfirmationFctUL) != ''"!][!VAR "_gsFct" = "string(LinIfGotoSleepConfirmationFctUL)"!][!ELSE!][!VAR "_gsFct" = "'CDD_GotoSleepConfirmation'"!][!ENDIF!][!ENDIF!][!//
[!VAR "_fi" = "num:i(0)"!][!LOOP "text:split($g_GotoSleepConfFctList, ';')"!][!IF ". = $_gsFct"!][!VAR "_gsFctIdx" = "$_fi"!][!ENDIF!][!VAR "_fi" = "num:i($_fi + 1)"!][!ENDLOOP!][!//
[!VAR "_wuFct" = "'LinSM_WakeupConfirmation'"!][!IF "node:exists(LinIfWakeupConfirmationUL) and string(LinIfWakeupConfirmationUL) != 'LIN_SM'"!][!IF "node:exists(LinIfWakeupConfirmationFctUL) and string(LinIfWakeupConfirmationFctUL) != ''"!][!VAR "_wuFct" = "string(LinIfWakeupConfirmationFctUL)"!][!ELSE!][!VAR "_wuFct" = "'CDD_WakeupConfirmation'"!][!ENDIF!][!ENDIF!][!//
[!VAR "_fi" = "num:i(0)"!][!LOOP "text:split($g_WakeupConfFctList, ';')"!][!IF ". = $_wuFct"!][!VAR "_wuFctIdx" = "$_fi"!][!ENDIF!][!VAR "_fi" = "num:i($_fi + 1)"!][!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "_drvIdx" = "num:i(0)"!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!VAR "_fi" = "num:i(0)"!][!LOOP "text:split($g_DrvNamesList, ';')"!][!IF ". = $g_LinChDrvName"!][!VAR "_drvIdx" = "$_fi"!][!ENDIF!][!VAR "_fi" = "num:i($_fi + 1)"!][!ENDLOOP!][!//
[!ENDIF!][!//
  { /* [!"$_ccIdx"!] */ [!IF "$g_HasFldTable = 'true'"!][!"$_fldE"!], [!"$_fldS"!], [!ENDIF!][!IF "$g_LinSmOnlyUL = 'false'"!][!"$_gsFctIdx"!]u, [!"$_wuFctIdx"!]u, [!ENDIF!][!IF "$g_MultipleDrivers = 'true'"!][!"$_drvIdx"!]u, [!ENDIF!][!"$_frE"!]u, [!"$_frS"!]u, [!"$_linDrvSt"!], [!"$_nCfgEnum"!], [!"$_nCfgIdx"!]u, [!"$_nDatEnum"!], [!"$_nDatIdx"!]u, [!"$_nType"!], [!"$_ifSt"!], [!"$_tbMs"!]u, [!"$_wuExtTk"!]u, [!"$_wuIntTk"!]u }[!IF "$_ccIdx < ($g_NumChannels - 1)"!],[!ENDIF!]
[!VAR "_ccIdx" = "num:i($_ccIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  LinIf_ChannelIndTable
**********************************************************************************************************************/
/** 
  \var    LinIf_ChannelIndTable
  \details
  Element               Description
  LinChannelIndex       LIN Driver channel index
  SystemChannelIndex    ComM (System) channel index
*/ 
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_ChannelIndTableType, LINIF_CONST) LinIf_ChannelIndTable[[!"num:i($g_NumChannels)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    LinChannelIndex  SystemChannelIndex */
[!VAR "_ci" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!CALL "LinIf_ResolveComMChannel", "refPath"="string(LinIfComMNetworkHandleRef)"!][!//
  { /* [!"$_ci"!] */ [!"$g_LinChId"!] /* LinConf_LinChannel_[!"$g_LinChName"!] */, [!"$g_ComMChId"!] /* ComMConf_ComMChannel_[!"$g_ComMChName"!] */ }[!IF "$_ci < ($g_NumChannels - 1)"!],[!ENDIF!]
[!VAR "_ci" = "num:i($_ci + 1)"!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$g_LinWakeupSup = 'true'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_ChannelToDrvWakeupInfoType, LINIF_CONST) LinIf_ChannelToDrvWakeupInfo[[!"num:i($g_NumChannels)"!]] = {
[!VAR "_wi" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!IF "$g_LinChWakeupSup = 'true' and $g_LinChWakeupSrcId > 0"!][!//
[!CALL "LinIf_BitShift1Var", "shift"="$g_LinChWakeupSrcId"!][!//
[!VAR "_wHex" = "concat('0x', text:toupper(substring(num:inttohex(num:i($g_Ret), 8), 3)), 'u')"!][!//
[!ELSE!][!VAR "_wHex" = "'0x00000000u'"!][!ENDIF!][!//
  { /* [!"$_wi"!] */ [!"$_wHex"!] }[!IF "$_wi < ($g_NumChannels - 1)"!],[!ENDIF!]
[!VAR "_wi" = "num:i($_wi + 1)"!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_LinTrcvWakeupSup = 'true'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_ChannelToTrcvWakeupInfoType, LINIF_CONST) LinIf_ChannelToTrcvWakeupInfo[[!"num:i($g_NumChannels)"!]] = {
[!VAR "_wi" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_wHex" = "'0x00000000u'"!][!//
[!IF "node:exists(LinIfTransceiverDrvConfig/LinIfTrcvIdRef) and string(LinIfTransceiverDrvConfig/LinIfTrcvIdRef) != ''"!][!//
[!CALL "LinIf_ResolveLinTrcvChannel", "refPath"="string(LinIfTransceiverDrvConfig/LinIfTrcvIdRef)"!][!//
[!IF "$g_TrcvWakeupSrcId > 0"!][!//
[!CALL "LinIf_BitShift1Var", "shift"="$g_TrcvWakeupSrcId"!][!//
[!VAR "_wHex" = "concat('0x', text:toupper(substring(num:inttohex(num:i($g_Ret), 8), 3)), 'u')"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
  { /* [!"$_wi"!] */ [!"$_wHex"!] }[!IF "$_wi < ($g_NumChannels - 1)"!],[!ENDIF!]
[!VAR "_wi" = "num:i($_wi + 1)"!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_EntryCount > 0"!][!//
/**********************************************************************************************************************
  LinIf_Entry
**********************************************************************************************************************/
/** 
  \var    LinIf_Entry
  \details
  Element                 Description
  DelayInTimebaseTicks
  FrameListIdx            the index of the 1:1 relation pointing to LinIf_FrameList
*/ 
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_EntryType, LINIF_CONST) LinIf_Entry[[!"num:i($g_EntryCount)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    DelayInTimebaseTicks  FrameListIdx        Comment  Referable Keys */
[!VAR "_ei" = "num:i(0)"!][!//
[!LOOP "text:split($g_EntryKeys, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_ec" = "text:split(., '~')[1]"!][!//
[!VAR "_es" = "text:split(., '~')[2]"!][!//
[!VAR "_ef" = "text:split(., '~')[3]"!][!//
[!VAR "_ed" = "text:split(., '~')[4]"!][!//
[!VAR "_efIdx" = "text:split(., '~')[5]"!][!//
  { /* [!"$_ei"!] */ [!"$_ed"!]u, [!"$_efIdx"!]u }[!IF "$_ei < ($g_EntryCount - 1)"!],[!ENDIF!]  /* [[!"$_ef"!]] */  /* [/ActiveEcuC/LinIf/LinIfGlobalConfig/[!"$_ec"!]/[!"$_es"!]] */
[!VAR "_ei" = "num:i($_ei + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_EvtInfoCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_EvtFrameInfoType, LINIF_CONST) LinIf_EvtFrameInfo[[!"num:i($g_EvtInfoCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_EvtInfoKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!"text:split(., '~')[4]"!]u, [!"text:split(., '~')[6]"!]u, [!"text:split(., '~')[5]"!]u }[!IF "$_i < ($g_EvtInfoCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_EvtUncFrameInfoSlaveType, LINIF_CONST) LinIf_EvtUncFrameInfoSlave[[!"num:i($g_SlvEvtCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_SlvEvtKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!"text:split(., '~')[5]"!]u, [!"text:split(., '~')[6]"!]u, [!CALL "LinIf_Hex", "val"="text:split(., '~')[4]", "width"="2"!] }[!IF "$_i < ($g_SlvEvtCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_EvtUncCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_EvtUnconditionalFrameInfoType, LINIF_CONST) LinIf_EvtUnconditionalFrameInfo[[!"num:i($g_EvtUncCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_EvtUncKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!"text:split(., '~')[4]"!]u, [!CALL "LinIf_Hex", "val"="text:split(., '~')[3]", "width"="2"!] }[!IF "$_i < ($g_EvtUncCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_FixedSduCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_FixedFrameSduListType, LINIF_CONST) LinIf_FixedFrameSduList[[!"num:i($g_FixedSduCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_FixedSduKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!CALL "LinIf_Hex", "val"="text:split(., '~')[4]", "width"="2"!] }[!IF "$_i < ($g_FixedSduCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_HasFldTable = 'true'"!][!//
/**********************************************************************************************************************
  LinIf_FrameLengthDelayList
**********************************************************************************************************************/
/** 
  \var    LinIf_FrameLengthDelayList
  \details
  Element             Description
  FrameLengthDelay
*/ 
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_FrameLengthDelayListType, LINIF_CONST) LinIf_FrameLengthDelayList[[!"num:i($g_FldCount)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    FrameLengthDelay        Comment  Referable Keys */
[!VAR "_fi" = "num:i(0)"!][!//
[!LOOP "text:split($g_FldKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_fi"!] */ [!"text:split(., '~')[2]"!]u }[!IF "$_fi < ($g_FldCount - 1)"!],[!ENDIF!]  /* [Bitrate: [!"text:split(., '~')[3]"!]] */  /* [/ActiveEcuC/LinIf/LinIfGlobalConfig/[!"text:split(., '~')[1]"!]] */
[!VAR "_fi" = "num:i($_fi + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  LinIf_FrameList
**********************************************************************************************************************/
/** 
  \var    LinIf_FrameList
  \details
  Element         Description
  PduId           Upper layer PduId
  FrameType       UNCONDITIONAL : 0 MRF : 1 SRF : 2 EVENT_TRIGGERED : 4 SPORADIC : 5 ASSIGN : 6 UNASSIGN : 7 ASSIGN_NAD : 8 FREE : 9 CONDITIONAL : 10 ASSIGN_FRAME_ID_RANGE : 11 SAVE_CONFIGURATION : 12
  Length          Frame length in bytes
  Pid             Protected Identifier
  ChecksumType    CLASSIC ENHANCED
  Direction       TX RX S2S
*/ 
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_FrameListType, LINIF_CONST) LinIf_FrameList[[!"num:i($g_FrameCount)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    PduId  FrameType  Length  Pid  ChecksumType  Direction  Referable Keys */
[!VAR "_fi" = "num:i(0)"!][!//
[!LOOP "text:split($g_AllFrameKeys, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_fCh" = "text:split(., '~')[2]"!][!//
[!VAR "_fNm" = "text:split(., '~')[3]"!][!//
[!VAR "_fGIdx" = "num:i(text:split(., '~')[4])"!][!//
[!VAR "_fFtNum" = "text:split(., '~')[6]"!][!//
[!VAR "_fPid" = "text:split(., '~')[7]"!][!//
[!VAR "_fLen" = "text:split(., '~')[8]"!][!//
[!VAR "_fCs" = "text:split(., '~')[9]"!][!//
[!VAR "_fDir" = "text:split(., '~')[10]"!][!//
[!VAR "_fPduId" = "text:split(., '~')[11]"!][!//
[!VAR "_fFtStr" = "text:split(., '~')[12]"!][!//
[!VAR "_fJ2602" = "text:split(., '~')[13]"!][!//
[!VAR "_fIndKind" = "text:split(., '~')[14]"!][!//
[!VAR "_fIndIdx" = "text:split(., '~')[15]"!][!//
[!VAR "_fTrigIdx" = "text:split(., '~')[16]"!][!//
[!VAR "_seIdx" = "'LINIF_NO_EVTUNCFRAMEINFOSLAVEIDXOFFRAMELIST'"!][!//
[!IF "$g_HasSlvEvtFrameInd = 'true'"!][!//
[!VAR "_si" = "num:i(0)"!][!//
[!LOOP "text:split($g_SlvEvtKeys, ';')"!][!//
[!IF ". != '' and text:split(., '~')[1] = $_fCh and text:split(., '~')[3] = $_fNm"!][!VAR "_seIdx" = "concat($_si, 'u')"!][!ENDIF!][!//
[!IF ". != ''"!][!VAR "_si" = "num:i($_si + 1)"!][!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "_fxEnum" = "'LINIF_NO_FIXEDFRAMESDULISTOFFRAMELIST'"!][!//
[!VAR "_fxIdx" = "'LINIF_NO_FIXEDFRAMESDULISTIDXOFFRAMELIST'"!][!//
[!IF "$g_HasFixedFrameUnion = 'true'"!][!//
[!IF "$_fFtStr = 'EVENT_TRIGGERED' and $g_EvtInfoCount > 0"!][!//
[!VAR "_xi" = "num:i(0)"!][!LOOP "text:split($g_EvtInfoKeys, ';')"!][!IF ". != '' and num:i(text:split(., '~')[3]) = $_fGIdx"!][!VAR "_fxEnum" = "'LINIF_EVTFRAMEINFO_FIXEDFRAMESDULISTOFFRAMELIST'"!][!VAR "_fxIdx" = "concat($_xi, 'u')"!][!ENDIF!][!IF ". != ''"!][!VAR "_xi" = "num:i($_xi + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!ELSEIF "$_fFtStr = 'SPORADIC' and $g_SporSlotCount > 0"!][!//
[!VAR "_xi" = "num:i(0)"!][!LOOP "text:split($g_SporSlotKeys, ';')"!][!IF ". != '' and num:i(text:split(., '~')[3]) = $_fGIdx"!][!VAR "_fxEnum" = "'LINIF_SPORADICFRAMEINFO_FIXEDFRAMESDULISTOFFRAMELIST'"!][!VAR "_fxIdx" = "concat($_xi, 'u')"!][!ENDIF!][!IF ". != ''"!][!VAR "_xi" = "num:i($_xi + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!ELSEIF "$g_FixedSduCount > 0"!][!//
[!VAR "_xi" = "num:i(0)"!][!LOOP "text:split($g_FixedSduKeys, ';')"!][!IF ". != '' and $_fxIdx = 'LINIF_NO_FIXEDFRAMESDULISTIDXOFFRAMELIST' and num:i(text:split(., '~')[1]) = $_fGIdx"!][!VAR "_fxEnum" = "'LINIF_FIXEDFRAMESDULIST_FIXEDFRAMESDULISTOFFRAMELIST'"!][!VAR "_fxIdx" = "concat($_xi, 'u')"!][!ENDIF!][!IF ". != ''"!][!VAR "_xi" = "num:i($_xi + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_icEnum" = "'LINIF_NO_INDCONFFCTOFFRAMELIST'"!][!VAR "_icIdx" = "'LINIF_NO_INDCONFFCTIDXOFFRAMELIST'"!][!VAR "_trIdx" = "'LINIF_NO_TXTRIGGERFCTLISTTXTRIGGERFCTIDXOFFRAMELIST'"!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
[!IF "$_fIndKind = 'RXIND'"!][!VAR "_icEnum" = "'LINIF_RXINDFCTLIST_INDCONFFCTOFFRAMELIST'"!][!VAR "_icIdx" = "concat($_fIndIdx, 'u')"!][!ENDIF!][!//
[!IF "$_fIndKind = 'TXCONF'"!][!VAR "_icEnum" = "'LINIF_TXCONFFCTLIST_INDCONFFCTOFFRAMELIST'"!][!VAR "_icIdx" = "concat($_fIndIdx, 'u')"!][!ENDIF!][!//
[!IF "$_fTrigIdx != '255'"!][!VAR "_trIdx" = "concat($_fTrigIdx, 'u')"!][!ENDIF!][!//
[!ENDIF!][!//
  { /* [!"$_fi"!] */ [!"$_fPduId"!], [!"$_fFtNum"!]u, [!"$_fLen"!]u, [!CALL "LinIf_Hex", "val"="$_fPid", "width"="2"!], [!IF "$g_J2602RespTol = 'true'"!][!"$_fJ2602"!]u, [!ENDIF!][!IF "$g_HasSlvEvtFrameInd = 'true'"!][!"$_seIdx"!], [!ENDIF!][!IF "$g_PduROnlyUL = 'false'"!][!"$_icEnum"!], [!"$_icIdx"!], [!"$_trIdx"!], [!ENDIF!][!IF "$g_HasFixedFrameUnion = 'true'"!][!"$_fxEnum"!], [!"$_fxIdx"!], [!ENDIF!][!"$_fCs"!], [!"$_fDir"!] }[!IF "$_fi < ($g_FrameCount - 1)"!],[!ENDIF!]  /* [/ActiveEcuC/LinIf/LinIfGlobalConfig/[!"$_fCh"!], /ActiveEcuC/LinIf/LinIfGlobalConfig/[!"$_fCh"!]/[!"$_fNm"!]] */
[!VAR "_fi" = "num:i($_fi + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$g_HasSlave = 'true'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_LinDrvCallbackIndexToLinIfChannelType, LINIF_CONST) LinIf_LinDrvCallbackIndexToLinIfChannel[[!"num:i($g_CbkIdxToLinIfSize)"!]] = {
[!FOR "_cbkI" = "0" TO "num:i($g_CbkIdxToLinIfSize - 1)"!][!//
[!VAR "_cbkVal" = "'255U'"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_IsSlaveChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
[!VAR "_cbkType" = "'CHANNEL_TYPE_LIN'"!][!//
[!IF "node:exists(LinIfLinDriverAutosarCompatibility/LinIfChannelHandleTypeInCallbacks)"!][!VAR "_cbkType" = "string(LinIfLinDriverAutosarCompatibility/LinIfChannelHandleTypeInCallbacks)"!][!ENDIF!][!//
[!IF "$_cbkType = 'CHANNEL_TYPE_LIN'"!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!IF "$g_LinChId = $_cbkI"!][!VAR "_cbkVal" = "concat(num:i(LinIfChannelId), 'U')"!][!ENDIF!][!//
[!ELSE!][!//
[!CALL "LinIf_ResolveComMChannel", "refPath"="string(LinIfComMNetworkHandleRef)"!][!//
[!IF "$g_ComMChId = $_cbkI"!][!VAR "_cbkVal" = "concat(num:i(LinIfChannelId), 'U')"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
  { /* [!"$_cbkI"!] */ [!"$_cbkVal"!] }[!IF "$_cbkI < ($g_CbkIdxToLinIfSize - 1)"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_IsMasterOnly = 'false'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_LinDrvToLinIfChannelType, LINIF_CONST) LinIf_LinDrvToLinIfChannel[[!"num:i($g_LinDrvToLinIfSize)"!]] = {
[!FOR "_ldI" = "0" TO "num:i($g_LinDrvToLinIfSize - 1)"!][!//
[!VAR "_ldVal" = "'255U'"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!IF "$g_LinChId = $_ldI"!][!VAR "_ldVal" = "concat(num:i(LinIfChannelId), 'U')"!][!ENDIF!][!//
[!ENDLOOP!][!//
  { /* [!"$_ldI"!] */ [!"$_ldVal"!] }[!IF "$_ldI < ($g_LinDrvToLinIfSize - 1)"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_TrcvSupported = 'true'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_LinIfToLinTrcvChannelType, LINIF_CONST) LinIf_LinIfToLinTrcvChannel[[!"num:i($g_NumChannels)"!]] = {
[!VAR "_ti" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_tcId" = "num:i(255)"!][!//
[!IF "node:exists(LinIfTransceiverDrvConfig/LinIfTrcvIdRef) and string(LinIfTransceiverDrvConfig/LinIfTrcvIdRef) != ''"!][!//
[!CALL "LinIf_ResolveLinTrcvChannel", "refPath"="string(LinIfTransceiverDrvConfig/LinIfTrcvIdRef)"!][!//
[!VAR "_tcId" = "$g_TrcvChId"!][!//
[!ENDIF!][!//
  { /* [!"$_ti"!] */ [!"$_tcId"!]u }[!IF "$_ti < ($g_NumChannels - 1)"!],[!ENDIF!]
[!VAR "_ti" = "num:i($_ti + 1)"!][!//
[!ENDLOOP!][!//
};
CONST(LinIf_LinIfToLinTrcvNrType, LINIF_CONST) LinIf_LinIfToLinTrcvNr[[!"num:i($g_NumChannels)"!]] = {
[!VAR "_ti" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!VAR "_tNr" = "num:i(255)"!][!//
[!IF "node:exists(LinIfTransceiverDrvConfig/LinIfTrcvIdRef) and string(LinIfTransceiverDrvConfig/LinIfTrcvIdRef) != ''"!][!//
[!CALL "LinIf_ResolveLinTrcvChannel", "refPath"="string(LinIfTransceiverDrvConfig/LinIfTrcvIdRef)"!][!//
[!VAR "_tNr" = "$g_TrcvId"!][!//
[!ENDIF!][!//
  { /* [!"$_ti"!] */ [!"$_tNr"!]u }[!IF "$_ti < ($g_NumChannels - 1)"!],[!ENDIF!]
[!VAR "_ti" = "num:i($_ti + 1)"!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_MultipleDrivers = 'true'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_LinInstFctTableType, LINIF_CONST) LinIf_LinInstFctTable[[!"num:i($g_NumDrvInst)"!]] = {
[!VAR "_di" = "num:i(0)"!][!//
[!LOOP "text:split($g_DrvNamesList, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_dn" = "string(.)"!][!//
[!VAR "_drvHasMaster" = "'false'"!][!//
[!LOOP "as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*"!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!IF "$g_LinChDrvName = $_dn"!][!//
[!CALL "LinIf_IsMasterChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "_drvHasMaster" = "'true'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$g_IsSlaveOnly = 'true'"!][!//
  { /* [!"$_di"!] */ [!"$_dn"!]_GoToSleepInternal, [!"$_dn"!]_Wakeup, [!"$_dn"!]_WakeupInternal, [!"$_dn"!]_CheckWakeup }[!IF "$_di < ($g_NumDrvInst - 1)"!],[!ENDIF!]
[!ELSEIF "$_drvHasMaster = 'false'"!][!//
  { /* [!"$_di"!] */ Lin_LinIfDummy_SendFrame, Lin_LinIfDummy_GoToSleep, Lin_LinIfDummy_GetStatus, [!"$_dn"!]_GoToSleepInternal, [!"$_dn"!]_Wakeup, [!"$_dn"!]_WakeupInternal, [!"$_dn"!]_CheckWakeup }[!IF "$_di < ($g_NumDrvInst - 1)"!],[!ENDIF!]
[!ELSE!][!//
  { /* [!"$_di"!] */ [!"$_dn"!]_SendFrame, [!"$_dn"!]_GoToSleep, [!"$_dn"!]_GetStatus, [!"$_dn"!]_GoToSleepInternal, [!"$_dn"!]_Wakeup, [!"$_dn"!]_WakeupInternal, [!"$_dn"!]_CheckWakeup }[!IF "$_di < ($g_NumDrvInst - 1)"!],[!ENDIF!]
[!ENDIF!][!//
[!VAR "_di" = "num:i($_di + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
/**********************************************************************************************************************
  LinIf_MasterChannelConfig
**********************************************************************************************************************/
/** 
  \var    LinIf_MasterChannelConfig
  \details
  Element                                Description
  ScheduleChangeBeforeSlotEnd            Point of schedule table change. True = after maximum frame time, False = at end of schedule slot.
  NumberOfSchedules                      Number of schedule tables
  ScheduleTableListIndEndIdx             the end index of the 0:n relation pointing to LinIf_ScheduleTableListInd
  ScheduleTableListIndStartIdx           the start index of the 0:n relation pointing to LinIf_ScheduleTableListInd
  StatusCallAfterWakeupTransmission      Determines if LIN driver status is called after transmission of a wakeup frame
  StatusCallDelayAfterWakeupTxInTicks    Delay of LIN driver status call after wakeup frame transmission is requested in ticks
*/ 
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_MasterChannelConfigType, LINIF_CONST) LinIf_MasterChannelConfig[[!"num:i($g_NumMaster)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    ScheduleChangeBeforeSlotEnd  NumberOfSchedules  ScheduleTableListIndEndIdx  ScheduleTableListIndStartIdx  StatusCallAfterWakeupTransmission  StatusCallDelayAfterWakeupTxInTicks  Referable Keys */
[!VAR "_ccIdx" = "num:i(0)"!][!//
[!VAR "_mIdx" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_IsMasterChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
[!VAR "_chSn" = "node:name(.)"!][!//
[!VAR "_scBefore" = "'FALSE'"!][!//
[!IF "node:exists(LinIfScheduleChangeNextTimeBase)"!][!CALL "LinIf_BoolVal", "val"="string(LinIfScheduleChangeNextTimeBase)"!][!IF "$g_Ret = 'true'"!][!VAR "_scBefore" = "'TRUE'"!][!ENDIF!][!ENDIF!][!//
[!VAR "_numSch" = "num:i(count(LinIfScheduleTable/*) - 1)"!][!IF "$_numSch < 0"!][!VAR "_numSch" = "num:i(0)"!][!ENDIF!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChSchedIndRanges", "chIdx"="$_ccIdx"!][!//
[!VAR "_siS" = "'LINIF_NO_SCHEDULETABLELISTINDSTARTIDXOFMASTERCHANNELCONFIG'"!][!VAR "_siE" = "'LINIF_NO_SCHEDULETABLELISTINDENDIDXOFMASTERCHANNELCONFIG'"!][!//
[!IF "$g_RStart != 'NO'"!][!VAR "_siS" = "concat($g_RStart, 'u')"!][!VAR "_siE" = "concat($g_REnd, 'u')"!][!ENDIF!][!//
[!VAR "_tbMs" = "num:i(round(number(LinIfClusterTimeBase) * 1000.0))"!][!IF "$_tbMs < 1"!][!VAR "_tbMs" = "num:i(1)"!][!ENDIF!][!//
[!CALL "LinIf_CeilFloatVar", "val"="5.0 div number($_tbMs)"!][!VAR "_scDelay" = "num:i($g_Ret + 1)"!][!//
[!VAR "_scAfter" = "'1'"!][!//
[!IF "node:exists(LinIfLinDriverAutosarCompatibility/LinIfStatusCallAfterWakeupTx)"!][!//
[!CALL "LinIf_BoolVal", "val"="string(LinIfLinDriverAutosarCompatibility/LinIfStatusCallAfterWakeupTx)", "default"="'true'"!][!//
[!IF "$g_Ret = 'true'"!][!VAR "_scAfter" = "'1'"!][!ELSE!][!VAR "_scAfter" = "'0'"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_srIdx" = "num:i(0)"!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
[!VAR "_srFct" = "'LinSM_ScheduleRequestConfirmation'"!][!//
[!IF "node:exists(LinIfScheduleRequestConfirmationUL) and string(LinIfScheduleRequestConfirmationUL) != '' and string(LinIfScheduleRequestConfirmationUL) != 'LIN_SM'"!][!//
[!IF "node:exists(LinIfScheduleRequestConfirmationFctUL) and string(LinIfScheduleRequestConfirmationFctUL) != ''"!][!VAR "_srFct" = "string(LinIfScheduleRequestConfirmationFctUL)"!][!ELSE!][!VAR "_srFct" = "'CDD_ScheduleRequestConfirmation'"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_fi" = "num:i(0)"!][!LOOP "text:split($g_SchedReqConfFctList, ';')"!][!IF ". = $_srFct"!][!VAR "_srIdx" = "$_fi"!][!ENDIF!][!VAR "_fi" = "num:i($_fi + 1)"!][!ENDLOOP!][!//
[!ENDIF!][!//
[!VAR "_nEvt" = "num:i(0)"!][!VAR "_eiS" = "'LINIF_NO_EVTFRAMEINFOSTARTIDXOFMASTERCHANNELCONFIG'"!][!VAR "_eiE" = "'LINIF_NO_EVTFRAMEINFOENDIDXOFMASTERCHANNELCONFIG'"!][!//
[!IF "$g_EvtMasterOn = 'true'"!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChEvtRanges", "chIdx"="$_ccIdx"!][!//
[!IF "$g_RStart != 'NO'"!][!VAR "_eiS" = "concat($g_RStart, 'u')"!][!VAR "_eiE" = "concat($g_REnd, 'u')"!][!VAR "_nEvt" = "num:i(number($g_REnd) - number($g_RStart))"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_nSpSlots" = "num:i(0)"!][!VAR "_nSpUnc" = "num:i(0)"!][!VAR "_spS" = "'LINIF_NO_SPORADICFRAMEINFOSTARTIDXOFMASTERCHANNELCONFIG'"!][!VAR "_spE" = "'LINIF_NO_SPORADICFRAMEINFOENDIDXOFMASTERCHANNELCONFIG'"!][!VAR "_shS" = "'LINIF_NO_SPORUNCFRAMEBYHANDLELISTSTARTIDXOFMASTERCHANNELCONFIG'"!][!VAR "_shE" = "'LINIF_NO_SPORUNCFRAMEBYHANDLELISTENDIDXOFMASTERCHANNELCONFIG'"!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChSporSlotRanges", "chIdx"="$_ccIdx"!][!//
[!IF "$g_RStart != 'NO'"!][!VAR "_spS" = "concat($g_RStart, 'u')"!][!VAR "_spE" = "concat($g_REnd, 'u')"!][!VAR "_nSpSlots" = "num:i(number($g_REnd) - number($g_RStart))"!][!ENDIF!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChSporHndRanges", "chIdx"="$_ccIdx"!][!//
[!IF "$g_RStart != 'NO'"!][!VAR "_shS" = "concat($g_RStart, 'u')"!][!VAR "_shE" = "concat($g_REnd, 'u')"!][!VAR "_nSpUnc" = "num:i(number($g_REnd) - number($g_RStart))"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_slpTicks" = "num:i(0)"!][!//
[!IF "$g_J2602RespTol = 'true'"!][!//
[!CALL "LinIf_ResolveLinChannel", "refPath"="string(LinIfChannelRef)"!][!//
[!VAR "_jitMs" = "0.0"!][!IF "node:exists(LinIfNodeType/LinIfMaster/LinIfJitter)"!][!VAR "_jitMs" = "number(LinIfNodeType/LinIfMaster/LinIfJitter) * 1000.0"!][!ENDIF!][!//
[!CALL "LinIf_CeilFloatVar", "val"="(((1.4 * 124.0 * 1000.0) div number($g_LinChBaud)) + $_jitMs) div number($_tbMs)"!][!//
[!VAR "_slpTicks" = "$g_Ret"!][!//
[!ENDIF!][!//
  { /* [!"$_mIdx"!] */ [!"$_scBefore"!], [!"$_numSch"!]u, [!IF "$g_LinSmOnlyUL = 'false'"!][!"$_srIdx"!]u, [!ENDIF!][!"$_siE"!], [!"$_siS"!], [!"$_scAfter"!]u, [!"$_scDelay"!]u[!IF "$g_EvtMasterOn = 'true'"!], [!"$_nEvt"!]u[!IF "$g_EvtInfoCount > 0"!], [!"$_eiE"!], [!"$_eiS"!][!ENDIF!][!ENDIF!][!IF "$g_SporadicSupported = 'true'"!], [!"$_nSpSlots"!]u, [!"$_nSpUnc"!]u[!IF "$g_SporByHndCount > 0"!], [!"$_shE"!], [!"$_shS"!][!ENDIF!][!IF "$g_SporSlotCount > 0"!], [!"$_spE"!], [!"$_spS"!][!ENDIF!][!ENDIF!][!IF "$g_J2602RespTol = 'true'"!], [!"$_slpTicks"!]u[!ENDIF!] }[!IF "$_mIdx < ($g_NumMaster - 1)"!],[!ENDIF!]  /* [/ActiveEcuC/LinIf/LinIfGlobalConfig/[!"$_chSn"!]] */
[!VAR "_mIdx" = "num:i($_mIdx + 1)"!][!//
[!ENDIF!][!//
[!VAR "_ccIdx" = "num:i($_ccIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_MsgIdCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_MessageIdListType, LINIF_CONST) LinIf_MessageIdList[[!"num:i($g_MsgIdCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_MsgIdKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!"text:split(., '~')[3]"!]u }[!IF "$_i < ($g_MsgIdCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_RespErrCalloutOn = 'true'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(ResponseErrorSignalChangedCalloutType, LINIF_CONST) LinIf_RespErrSigChangedCalloutFctPtr = [!"$g_RespErrCallout"!];
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_MultiRespErrCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_RespErrStatusSignalListType, LINIF_CONST) LinIf_RespErrStatusSignalList[[!"num:i($g_MultiRespErrCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_MultiRespErrKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!"text:split(., '~')[2]"!] }[!IF "$_i < ($g_MultiRespErrCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SaveCfgCalloutOn = 'true'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(SaveConfigurationCalloutType, LINIF_CONST) LinIf_SaveConfigurationCalloutFctPtr = [!"$g_SaveCfgCallout"!];
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SchedCount > 0"!][!//
/**********************************************************************************************************************
  LinIf_ScheduleTableList
**********************************************************************************************************************/
/** 
  \var    LinIf_ScheduleTableList
  \details
  Element                    Description
  EntryEndIdx                the end index of the 0:n relation pointing to LinIf_Entry
  EntryStartIdx              the start index of the 0:n relation pointing to LinIf_Entry
  NumberOfScheduleEntries    number of entries
  ResumePosition             CONTINUE_AT_IT_POINT : 0 START_FROM_BEGINNING : 1
  RunMode                    RUN_CONTINUOUS : 0 RUN_ONCE : 1
*/ 
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_ScheduleTableListType, LINIF_CONST) LinIf_ScheduleTableList[[!"num:i($g_SchedCount)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    EntryEndIdx  EntryStartIdx  NumberOfScheduleEntries  ResumePosition  RunMode  Comment  Referable Keys */
[!VAR "_si" = "num:i(0)"!][!//
[!LOOP "text:split($g_SchedKeys, ';')"!][!//
[!IF ". != ''"!][!//
[!VAR "_sCh" = "text:split(., '~')[1]"!][!//
[!VAR "_sNm" = "text:split(., '~')[2]"!][!//
[!VAR "_sNe" = "num:i(text:split(., '~')[3])"!][!//
[!VAR "_sRp" = "num:i(text:split(., '~')[4])"!][!//
[!VAR "_sRm" = "num:i(text:split(., '~')[5])"!][!//
[!VAR "_sEs" = "text:split(., '~')[6]"!][!//
[!VAR "_sEe" = "text:split(., '~')[7]"!][!//
[!VAR "_sInv" = "text:split(., '~')[8]"!][!//
[!IF "$_sEs = 'NO'"!][!VAR "_sEsC" = "'LINIF_NO_ENTRYSTARTIDXOFSCHEDULETABLELIST'"!][!VAR "_sEeC" = "'LINIF_NO_ENTRYENDIDXOFSCHEDULETABLELIST'"!][!ELSE!][!VAR "_sEsC" = "concat($_sEs, 'u')"!][!VAR "_sEeC" = "concat($_sEe, 'u')"!][!ENDIF!][!//
[!VAR "_sInvC" = "'FALSE'"!][!IF "$_sInv = 'true'"!][!VAR "_sInvC" = "'TRUE'"!][!ENDIF!][!//
  { /* [!"$_si"!] */ [!"$_sEeC"!], [!"$_sEsC"!], [!IF "$g_SchedHasInvalid = 'true'"!][!"$_sInvC"!], [!ENDIF!][!CALL "LinIf_Hex", "val"="$_sNe", "width"="2"!], [!CALL "LinIf_Hex", "val"="$_sRp", "width"="2"!], [!CALL "LinIf_Hex", "val"="$_sRm", "width"="2"!] }[!IF "$_si < ($g_SchedCount - 1)"!],[!ENDIF!]  /* [[!"$_sNm"!]] */  /* [/ActiveEcuC/LinIf/LinIfGlobalConfig/[!"$_sCh"!]] */
[!VAR "_si" = "num:i($_si + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SchedIndCount > 0"!][!//
/**********************************************************************************************************************
  LinIf_ScheduleTableListInd
**********************************************************************************************************************/
/** 
  \var    LinIf_ScheduleTableListInd
  \brief  the indexes of the 1:1 sorted relation pointing to LinIf_ScheduleTableList
*/ 
#define LINIF_START_SEC_CONST_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_ScheduleTableListIndType, LINIF_CONST) LinIf_ScheduleTableListInd[[!"num:i($g_SchedIndCount)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
  /* Index     ScheduleTableListInd      Referable Keys */
[!VAR "_si" = "num:i(0)"!][!//
[!LOOP "text:split($g_SchedIndKeys, ';')"!][!//
[!IF ". != ''"!][!//
  /* [!"$_si"!] */ [!"text:split(., '~')[2]"!]u[!IF "$_si < ($g_SchedIndCount - 1)"!],[!ENDIF!]  /* [/ActiveEcuC/LinIf/LinIfGlobalConfig/[!"text:split(., '~')[1]"!]] */
[!VAR "_si" = "num:i($_si + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_SlaveChannelConfigType, LINIF_CONST) LinIf_SlaveChannelConfig[[!"num:i($g_NumSlave)"!]] = {
[!VAR "_ccIdx" = "num:i(0)"!][!//
[!VAR "_sIdx" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_IsSlaveChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
[!VAR "_chSn" = "node:name(.)"!][!//
[!VAR "_pv" = "string(LinIfNodeType/LinIfSlave/LinIfLinProtocolVersion)"!][!//
[!CALL "LinIf_ProtocolVersionDefineVar", "pv"="$_pv"!][!VAR "_pvDef" = "$g_Ret"!][!//
[!VAR "_tbMs" = "num:i(round(number(LinIfClusterTimeBase) * 1000.0))"!][!IF "$_tbMs < 1"!][!VAR "_tbMs" = "num:i(1)"!][!ENDIF!][!//
[!VAR "_biSec" = "4.0"!][!IF "node:exists(LinIfBusIdleTimeoutPeriod)"!][!VAR "_biSec" = "number(LinIfBusIdleTimeoutPeriod)"!][!ENDIF!][!//
[!CALL "LinIf_CeilFloatVar", "val"="(floor($_biSec * 1000.0)) div number($_tbMs)"!][!VAR "_biTk" = "$g_Ret"!][!//
[!VAR "_wcSec" = "2.0"!][!IF "node:exists(LinIfWakeupConfirmationTimeoutPeriod)"!][!VAR "_wcSec" = "number(LinIfWakeupConfirmationTimeoutPeriod)"!][!ENDIF!][!//
[!CALL "LinIf_CeilFloatVar", "val"="(floor($_wcSec * 1000.0)) div number($_tbMs)"!][!VAR "_wcTk" = "$g_Ret"!][!//
[!VAR "_nasSec" = "1.0"!][!//
[!VAR "_inNad" = "num:i(0)"!][!VAR "_cfgNad" = "num:i(255)"!][!VAR "_supId" = "num:i(0)"!][!VAR "_funId" = "num:i(0)"!][!VAR "_varId" = "num:i(0)"!][!//
[!VAR "_dbSrcDef" = "'LinIf_DatabaseSource_UNUSED'"!][!VAR "_dbMaj" = "num:i(0)"!][!VAR "_dbMin" = "num:i(0)"!][!VAR "_dbSub" = "num:i(0)"!][!//
[!IF "$_pv != 'LIN13' and node:exists(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfConfiguredNAD)"!][!//
[!VAR "_inNad" = "num:i(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfInitialNAD)"!][!//
[!VAR "_cfgNad" = "num:i(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfConfiguredNAD)"!][!//
[!VAR "_supId" = "num:i(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfSupplierId)"!][!//
[!VAR "_funId" = "num:i(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfFunctionId)"!][!//
[!VAR "_varId" = "num:i(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfVariantId)"!][!//
[!IF "node:exists(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfNasTimeout)"!][!VAR "_nasSec" = "number(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfNasTimeout)"!][!ENDIF!][!//
[!IF "node:exists(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfDatabaseVersion/LinIfDatabaseSource)"!][!//
[!CALL "LinIf_DbSourceDefineVar", "ds"="string(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfDatabaseVersion/LinIfDatabaseSource)"!][!VAR "_dbSrcDef" = "$g_Ret"!][!//
[!IF "node:exists(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfDatabaseVersion/LinIfDatabaseMajorVersion)"!][!VAR "_dbMaj" = "num:i(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfDatabaseVersion/LinIfDatabaseMajorVersion)"!][!ENDIF!][!//
[!IF "node:exists(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfDatabaseVersion/LinIfDatabaseMinorVersion)"!][!VAR "_dbMin" = "num:i(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfDatabaseVersion/LinIfDatabaseMinorVersion)"!][!ENDIF!][!//
[!IF "node:exists(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfDatabaseVersion/LinIfDatabaseSubVersion)"!][!VAR "_dbSub" = "num:i(LinIfNodeType/LinIfSlave/LinIfNodeConfigurationIdentification/LinIfDatabaseVersion/LinIfDatabaseSubVersion)"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!CALL "LinIf_CeilFloatVar", "val"="(floor($_nasSec * 1000.0)) div number($_tbMs)"!][!VAR "_nasTk" = "$g_Ret"!][!//
[!VAR "_j2602Ch" = "'FALSE'"!][!IF "$_pv = 'SAE_J2602_2012'"!][!VAR "_j2602Ch" = "'TRUE'"!][!ENDIF!][!//
[!VAR "_cpS" = "num:i(0)"!][!VAR "_cpE" = "num:i(0)"!][!VAR "_cpL" = "num:i(0)"!][!//
[!IF "$g_CfgPidCount > 0"!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChCfgPidRanges", "chIdx"="$_ccIdx"!][!//
[!IF "$g_RStart != 'NO'"!][!VAR "_cpS" = "num:i($g_RStart)"!][!VAR "_cpE" = "num:i($g_REnd)"!][!VAR "_cpL" = "num:i($_cpE - $_cpS)"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_miS" = "num:i(0)"!][!VAR "_miE" = "num:i(0)"!][!VAR "_miL" = "num:i(0)"!][!//
[!IF "$g_MsgIdCount > 0"!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChMsgIdRanges", "chIdx"="$_ccIdx"!][!//
[!IF "$g_RStart != 'NO'"!][!VAR "_miS" = "num:i($g_RStart)"!][!VAR "_miE" = "num:i($g_REnd)"!][!VAR "_miL" = "num:i($_miE - $_miS)"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_seS" = "'LINIF_NO_EVTUNCFRAMEINFOSLAVESTARTIDXOFSLAVECHANNELCONFIG'"!][!VAR "_seE" = "'LINIF_NO_EVTUNCFRAMEINFOSLAVEENDIDXOFSLAVECHANNELCONFIG'"!][!VAR "_seN" = "num:i(0)"!][!//
[!IF "$g_EvtSlaveOn = 'true'"!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChSlvEvtRanges", "chIdx"="$_ccIdx"!][!//
[!IF "$g_RStart != 'NO'"!][!VAR "_seS" = "concat($g_RStart, 'u')"!][!VAR "_seE" = "concat($g_REnd, 'u')"!][!VAR "_seN" = "num:i(number($g_REnd) - number($g_RStart))"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_gsiIdx" = "num:i(0)"!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
[!VAR "_gsiFct" = "'LinSM_GotoSleepIndication'"!][!//
[!IF "node:exists(LinIfGotoSleepIndicationUL) and string(LinIfGotoSleepIndicationUL) != '' and string(LinIfGotoSleepIndicationUL) != 'LIN_SM'"!][!//
[!IF "node:exists(LinIfGotoSleepIndicationFctUL) and string(LinIfGotoSleepIndicationFctUL) != ''"!][!VAR "_gsiFct" = "string(LinIfGotoSleepIndicationFctUL)"!][!ELSE!][!VAR "_gsiFct" = "'CDD_GotoSleepIndication'"!][!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_fi" = "num:i(0)"!][!LOOP "text:split($g_GotoSleepIndFctList, ';')"!][!IF ". = $_gsiFct"!][!VAR "_gsiIdx" = "$_fi"!][!ENDIF!][!VAR "_fi" = "num:i($_fi + 1)"!][!ENDLOOP!][!//
[!ENDIF!][!//
[!/* RespErrSignal handling */!][!//
[!VAR "_reCnt" = "num:i(count(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal/*))"!][!//
[!IF "$_reCnt = 0 and node:exists(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal) and string(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal) != ''"!][!VAR "_reCnt" = "num:i(1)"!][!ENDIF!][!//
[!VAR "_reExists" = "'FALSE'"!][!VAR "_reSigSym" = "'0u'"!][!VAR "_reTxFrIdx" = "'LINIF_NO_FRAMELISTRESPERRTXFRAMEIDXOFSLAVECHANNELCONFIG'"!][!//
[!IF "$_pv != 'LIN13' and $_reCnt > 0"!][!//
[!VAR "_reExists" = "'TRUE'"!][!//
[!IF "$_reCnt = 1 and $g_MultiRespErr = 'false'"!][!//
[!VAR "_reRef" = "''"!][!//
[!IF "count(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal/*) = 1"!][!VAR "_reRef" = "string(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal/*[1])"!][!ELSE!][!VAR "_reRef" = "string(LinIfNodeType/LinIfSlave/LinIfResponseErrorSignal)"!][!ENDIF!][!//
[!CALL "LinIf_ResolveComSignal", "sigRefPath"="$_reRef"!][!//
[!VAR "_reSigSym" = "$g_ComSigSym"!][!//
[!CALL "LinIf_ResolveRespErrTxFrameIdx", "chName"="$_chSn", "sigRefPath"="$_reRef"!][!//
[!IF "$g_RespErrTxFrameIdx != 255"!][!VAR "_reTxFrIdx" = "concat($g_RespErrTxFrameIdx, 'u')"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "_mrS" = "'LINIF_NO_RESPERRSTATUSSIGNALLISTSTARTIDXOFSLAVECHANNELCONFIG'"!][!VAR "_mrE" = "'LINIF_NO_RESPERRSTATUSSIGNALLISTENDIDXOFSLAVECHANNELCONFIG'"!][!//
[!IF "$g_MultiRespErrCount > 0"!][!//
[!CALL "LinIf_LookupRange", "ranges"="$g_ChMultiRespErrRanges", "chIdx"="$_ccIdx"!][!//
[!IF "$g_RStart != 'NO'"!][!VAR "_mrS" = "concat($g_RStart, 'u')"!][!VAR "_mrE" = "concat($g_REnd, 'u')"!][!ENDIF!][!//
[!ENDIF!][!//
  { /* [!"$_sIdx"!] */ [!"$_biTk"!]u, [!"$_wcTk"!]u[!IF "$g_NcGeneral = 'true'"!], [!CALL "LinIf_Hex", "val"="$_supId", "width"="4"!], [!CALL "LinIf_Hex", "val"="$_funId", "width"="4"!], [!"$_nasTk"!]u, [!CALL "LinIf_Hex", "val"="$_inNad", "width"="2"!], [!CALL "LinIf_Hex", "val"="$_varId", "width"="2"!][!IF "$g_NcRbi3 = 'true'"!], [!"$_dbSrcDef"!], [!"$_dbMaj"!]u, [!"$_dbMin"!]u, [!"$_dbSub"!]u[!ENDIF!][!IF "$g_SlaveJ2602Sup = 'true' and $g_SlaveJ2602All = 'false'"!], [!"$_j2602Ch"!][!ENDIF!][!ENDIF!][!IF "$g_CfgPidCount > 0"!], [!"$_cpE"!]u, [!"$_cpL"!]u, [!"$_cpS"!]u[!ENDIF!][!IF "$g_MsgIdCount > 0"!], [!"$_miE"!]u, [!"$_miL"!]u, [!"$_miS"!]u[!ENDIF!][!IF "$g_EvtSlaveOn = 'true'"!], [!"$_seN"!]u[!IF "$g_SlvEvtCount > 0"!], [!"$_seE"!], [!"$_seS"!][!ENDIF!][!ENDIF!][!IF "$g_LinSmOnlyUL = 'false'"!], [!"$_gsiIdx"!]u[!ENDIF!], [!"$_pvDef"!], [!"$_reExists"!][!IF "$g_MultiRespErr = 'true'"!][!IF "$g_MultiRespErrCount > 0"!], [!"$_mrE"!], [!"$_mrS"!][!ENDIF!][!ELSE!], [!"$_reSigSym"!][!ENDIF!], [!CALL "LinIf_Hex", "val"="$_cfgNad", "width"="2"!], [!"$_reTxFrIdx"!] }[!IF "$_sIdx < ($g_NumSlave - 1)"!],[!ENDIF!]
[!VAR "_sIdx" = "num:i($_sIdx + 1)"!][!//
[!ENDIF!][!//
[!VAR "_ccIdx" = "num:i($_ccIdx + 1)"!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SporByHndCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_SporUncFrameByHandleListType, LINIF_CONST) LinIf_SporUncFrameByHandleList[[!"num:i($g_SporByHndCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_SporByHndKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!"text:split(., '~')[3]"!]u }[!IF "$_i < ($g_SporByHndCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SporByPrioCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_SporUncFrameByPriorityListType, LINIF_CONST) LinIf_SporUncFrameByPriorityList[[!"num:i($g_SporByPrioCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_SporByPrioKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!"text:split(., '~')[4]"!]u }[!IF "$_i < ($g_SporByPrioCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SporUncCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_SporUnconditionalFrameType, LINIF_CONST) LinIf_SporUnconditionalFrame[[!"num:i($g_SporUncCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_SporUncKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!CALL "LinIf_Hex", "val"="text:split(., '~')[5]", "width"="2"!], [!CALL "LinIf_Hex", "val"="text:split(., '~')[4]", "width"="2"!], [!"text:split(., '~')[3]"!]u }[!IF "$_i < ($g_SporUncCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
CONST(LinIf_SporadicFrameLookupTableType, LINIF_CONST) LinIf_SporadicFrameLookupTable[[!"num:i($g_SporUncCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_SporUncKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!"text:split(., '~')[6]"!]u, [!CALL "LinIf_Hex", "val"="text:split(., '~')[5]", "width"="2"!], [!CALL "LinIf_Hex", "val"="text:split(., '~')[4]", "width"="2"!] }[!IF "$_i < ($g_SporUncCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
#define LINIF_START_SEC_CONST_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_SporUncFrmTotalNumberType, LINIF_CONST) LinIf_SporUncFrmTotalNumber[1] = {
  /* [0] */ [!"num:i($g_SporUncCount)"!]u
};
#define LINIF_STOP_SEC_CONST_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SporSlotCount > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_SporadicFrameInfoType, LINIF_CONST) LinIf_SporadicFrameInfo[[!"num:i($g_SporSlotCount)"!]] = {
[!VAR "_i" = "num:i(0)"!][!//
[!LOOP "text:split($g_SporSlotKeys, ';')"!][!//
[!IF ". != ''"!][!//
  { /* [!"$_i"!] */ [!"text:split(., '~')[6]"!]u, [!"text:split(., '~')[5]"!]u, [!"text:split(., '~')[4]"!]u }[!IF "$_i < ($g_SporSlotCount - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  LinIf_SystemToLinIfChannel
**********************************************************************************************************************/
/** 
  \var    LinIf_SystemToLinIfChannel
  \details
  Element              Description
  LinIfChannelIndex
*/ 
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_SystemToLinIfChannelType, LINIF_CONST) LinIf_SystemToLinIfChannel[[!"num:i($g_NumComMChannels)"!]] = {  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */
    /* Index    LinIfChannelIndex */
[!FOR "_sysI" = "0" TO "num:i($g_NumComMChannels - 1)"!][!//
[!VAR "_mappedIdx" = "num:i(255)"!][!//
[!VAR "_mappedCm" = "'0xFF'"!][!//
[!VAR "_mappedLin" = "'No Lin channel'"!][!//
[!VAR "_ci" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_ResolveComMChannel", "refPath"="string(LinIfComMNetworkHandleRef)"!][!//
[!IF "$g_ComMChId = $_sysI"!][!//
[!VAR "_mappedIdx" = "$_ci"!][!//
[!VAR "_mappedCm" = "concat('ComMConf_ComMChannel_', $g_ComMChName)"!][!//
[!VAR "_mappedLin" = "concat('LinIfConf_LinIfChannel_', node:name(.))"!][!//
[!ENDIF!][!//
[!VAR "_ci" = "num:i($_ci + 1)"!][!//
[!ENDLOOP!][!//
  { /* [!"$_sysI"!] */ [!"$_mappedIdx"!]U /* [!"$_mappedCm"!] -> [!"$_mappedLin"!] */ }[!IF "$_sysI < ($g_NumComMChannels - 1)"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

/**********************************************************************************************************************
  LinIf_ChannelData
**********************************************************************************************************************/
#define LINIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(LinIf_ChannelDataType, LINIF_VAR_NO_INIT) LinIf_ChannelData[[!"num:i($g_NumChannels)"!]];  /* PRQA S 1514, 1533 */  /* MD_CSL_ObjectOnlyAccessedOnce */  /* Data structure per LinIf channel */
#define LINIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$g_CfgPidCount > 0"!][!//
#define LINIF_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(LinIf_ConfiguredPIDTableType, LINIF_VAR_NO_INIT) LinIf_ConfiguredPIDTable[[!"num:i($g_CfgPidCount)"!]];
#define LINIF_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_HasMaster = 'true'"!][!//
/**********************************************************************************************************************
  LinIf_MasterChannelData
**********************************************************************************************************************/
#define LINIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(LinIf_MasterChannelDataUType, LINIF_VAR_NO_INIT) LinIf_MasterChannelData;  /* PRQA S 0759, 1514, 1533 */  /* MD_CSL_Union, MD_CSL_ObjectOnlyAccessedOnce, MD_CSL_ObjectOnlyAccessedOnce */  /* Data structure per LinIf Master channel */
  /* Index        Referable Keys */
[!VAR "_mi" = "num:i(0)"!][!//
[!LOOP "node:order(as:modconf('LinIf')[1]/LinIfGlobalConfig/LinIfChannel/*, 'LinIfChannelId')"!][!//
[!CALL "LinIf_IsMasterChannelVar"!][!//
[!IF "$g_Ret = 'true'"!][!//
  /* [!"$_mi"!] */  /* [/ActiveEcuC/LinIf/LinIfGlobalConfig/[!"node:name(.)"!]] */
[!VAR "_mi" = "num:i($_mi + 1)"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//

#define LINIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_HasSlave = 'true'"!][!//
#define LINIF_START_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(LinIf_SlaveChannelDataUType, LINIF_VAR_NO_INIT) LinIf_SlaveChannelData;  /* PRQA S 0759, 1514, 1533 */  /* MD_CSL_Union, MD_CSL_ObjectOnlyAccessedOnce, MD_CSL_ObjectOnlyAccessedOnce */  /* Data structure per LinIf Slave channel */
#define LINIF_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SlvEvtCount > 0"!][!//
#define LINIF_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(LinIf_SlaveEvtTransmitFlagsType, LINIF_VAR_NO_INIT) LinIf_SlaveEvtTransmitFlags[[!"num:i($g_SlvEvtCount)"!]];
#define LINIF_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_SporadicSupported = 'true'"!][!//
#define LINIF_START_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
VAR(LinIf_SporTransmitFlagsType, LINIF_VAR_NO_INIT) LinIf_SporTransmitFlags[[!"num:i($g_SporMaxBytes)"!]];
#define LINIF_STOP_SEC_VAR_NO_INIT_8
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!MACRO "LinIf_Emit_Lcfg_LinkData"!][!//
[!IF "$g_TrcvSupported = 'true' and $g_NumTrcvInst > 0"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
CONST(LinIf_LinTrcv_SetOpModeFctType, LINIF_CONST) LinIf_LinTrcv_SetOpModeFct[[!"num:i($g_NumTrcvInst)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_TrcvList, ';')"!][!IF ". != ''"!][!VAR "_tn" = "text:split(., ':')[2]"!]  [!"$_tn"!]_SetOpMode[!IF "$_i < ($g_NumTrcvInst - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
CONST(LinIf_LinTrcv_GetOpModeFctType, LINIF_CONST) LinIf_LinTrcv_GetOpModeFct[[!"num:i($g_NumTrcvInst)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_TrcvList, ';')"!][!IF ". != ''"!][!VAR "_tn" = "text:split(., ':')[2]"!]  [!"$_tn"!]_GetOpMode[!IF "$_i < ($g_NumTrcvInst - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
CONST(LinIf_LinTrcv_GetBusWuReasonFctType, LINIF_CONST) LinIf_LinTrcv_GetBusWuReasonFct[[!"num:i($g_NumTrcvInst)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_TrcvList, ';')"!][!IF ". != ''"!][!VAR "_tn" = "text:split(., ':')[2]"!]  [!"$_tn"!]_GetBusWuReason[!IF "$_i < ($g_NumTrcvInst - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
CONST(LinIf_LinTrcv_SetWakeupModeFctType, LINIF_CONST) LinIf_LinTrcv_SetWakeupModeFct[[!"num:i($g_NumTrcvInst)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_TrcvList, ';')"!][!IF ". != ''"!][!VAR "_tn" = "text:split(., ':')[2]"!]  [!"$_tn"!]_SetWakeupMode[!IF "$_i < ($g_NumTrcvInst - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
CONST(LinIf_LinTrcv_CheckWakeupFctType, LINIF_CONST) LinIf_LinTrcv_CheckWakeupFct[[!"num:i($g_NumTrcvInst)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_TrcvList, ';')"!][!IF ". != ''"!][!VAR "_tn" = "text:split(., ':')[2]"!]  [!"$_tn"!]_CheckWakeup[!IF "$_i < ($g_NumTrcvInst - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_PduROnlyUL = 'false'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!IF "$g_NumRxIndFct > 0"!][!//
CONST(LinIf_RxIndicationFctType, LINIF_CONST) LinIf_RxIndFctList[[!"num:i($g_NumRxIndFct)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_RxIndFctList, ';')"!][!IF ". != ''"!][!WS "2"!][!"."!][!IF "$_i < ($g_NumRxIndFct - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
[!ENDIF!][!//
[!IF "$g_NumTxConfFct > 0"!][!//
CONST(LinIf_TxConfFctType, LINIF_CONST) LinIf_TxConfFctList[[!"num:i($g_NumTxConfFct)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_TxConfFctList, ';')"!][!IF ". != ''"!][!WS "2"!][!"."!][!IF "$_i < ($g_NumTxConfFct - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
[!ENDIF!][!//
[!IF "$g_NumTxTrigFct > 0"!][!//
CONST(LinIf_TriggerTransmitFctType, LINIF_CONST) LinIf_TxTriggerFctList[[!"num:i($g_NumTxTrigFct)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_TxTriggerFctList, ';')"!][!IF ". != ''"!][!WS "2"!][!"."!][!IF "$_i < ($g_NumTxTrigFct - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
[!ENDIF!][!//
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$g_LinSmOnlyUL = 'false'"!][!//
#define LINIF_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
[!IF "$g_NumSchedReqFct > 0"!][!//
CONST(LinIf_SchedReqConfFctType, LINIF_CONST) LinIf_ScheduleReqConfFctList[[!"num:i($g_NumSchedReqFct)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_SchedReqConfFctList, ';')"!][!IF ". != ''"!][!WS "2"!][!"."!][!IF "$_i < ($g_NumSchedReqFct - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
[!ENDIF!][!//
[!IF "$g_NumWakeupConfFct > 0"!][!//
CONST(LinIf_WakeupConfFctType, LINIF_CONST) LinIf_WakeupConfFctList[[!"num:i($g_NumWakeupConfFct)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_WakeupConfFctList, ';')"!][!IF ". != ''"!][!WS "2"!][!"."!][!IF "$_i < ($g_NumWakeupConfFct - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
[!ENDIF!][!//
[!IF "$g_NumGotoSleepConfFct > 0"!][!//
CONST(LinIf_GotoSleepConfFctType, LINIF_CONST) LinIf_GotoSleepConfFctList[[!"num:i($g_NumGotoSleepConfFct)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_GotoSleepConfFctList, ';')"!][!IF ". != ''"!][!WS "2"!][!"."!][!IF "$_i < ($g_NumGotoSleepConfFct - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
[!ENDIF!][!//
[!IF "$g_NumGotoSleepIndFct > 0"!][!//
CONST(LinIf_GotoSleepIndFctType, LINIF_CONST) LinIf_GotoSleepIndFctList[[!"num:i($g_NumGotoSleepIndFct)"!]] = {
[!VAR "_i" = "num:i(0)"!][!LOOP "text:split($g_GotoSleepIndFctList, ';')"!][!IF ". != ''"!][!WS "2"!][!"."!][!IF "$_i < ($g_NumGotoSleepIndFct - 1)"!],[!ENDIF!]
[!VAR "_i" = "num:i($_i + 1)"!][!ENDIF!][!ENDLOOP!][!//
};
[!ENDIF!][!//
#define LINIF_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "LinIf_MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!ENDMACRO!][!//
[!//
[!ENDIF!][!//
