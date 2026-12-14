[!NOCODE!][!//
[!MACRO "Processor", "name"=""!][!//
FUNC(Std_ReturnType, DCM_CALLOUT_CODE) [!"$name"!](
  Dcm_ThreadIdType threadId,
  Dcm_OpStatusType opStatus,
  Dcm_MsgContextPtrType pMsgContext,
  Dcm_NegativeResponseCodePtrType ErrorCode
  );
[!ENDMACRO!][!//

[!MACRO "ServiceApi"!][!//
# define DCM_START_SEC_CALLOUT_CODE
# include "Dcm_MemMap.h"
[!LOOP "$services"!][!//
[!VAR "sid" = "text:toupper(substring-after(num:inttohex(DcmDsdSidTabServiceId,2),'0x'))"!][!//
[!IF "contains($init,concat('Dcm_Service',$sid,'Init;'))"!][!//
FUNC(void, DCM_CODE) Dcm_Service[!"$sid"!]Init(void);
[!ENDIF!][!//
[!CALL "Processor", "name"="concat('Dcm_Service',$sid,'Processor')"!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($post,';')"!][!//
[!IF ".!='Dcm_ServiceNoPostProcessor'"!][!//
FUNC(void, DCM_CALLOUT_CODE) [!"."!](
  Dcm_ThreadIdType threadId,
  Dcm_ConfirmationStatusType status
  );
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($update,';')"!][!//
[!IF ".!='Dcm_ServiceNoUpdater' and .!='Dcm_PagedBufferDataPadding'"!][!//
FUNC(Std_ReturnType, DCM_CALLOUT_CODE) [!"."!](
  Dcm_ThreadIdType threadId,
  Dcm_OpStatusType opStatus,
  Dcm_DiagDataContextPtrType pDataContext,
  Dcm_NegativeResponseCodePtrType ErrorCode
  );
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($cancel,';')"!][!//
[!IF ".!='Dcm_ServiceNoCancel'"!][!//
FUNC(void, DCM_CALLOUT_CODE) [!"."!](
  Dcm_ThreadIdType threadId
  );
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Processor", "name"="'Dcm_RepeaterDeadEnd'"!][!//
[!LOOP "$services"!][!//
[!VAR "sid" = "text:toupper(substring-after(num:inttohex(DcmDsdSidTabServiceId,2),'0x'))"!][!//
[!IF "$sid='19' or $sid='11'"!][!//
[!LOOP "node:order(DcmDsdSubService/*,'DcmDsdSubServiceId')"!][!//
[!VAR "sub" = "text:toupper(substring-after(num:inttohex(DcmDsdSubServiceId,2),'0x'))"!][!//
[!CALL "Processor", "name"="concat('Dcm_Service',$sid,'_',$sub,'Processor')"!][!//
[!ENDLOOP!][!//
[!ELSEIF "$sid='28'"!][!//
[!CALL "Processor", "name"="'Dcm_Service28_XXProcessor'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
# define DCM_STOP_SEC_CALLOUT_CODE
# include "Dcm_MemMap.h"
[!ENDMACRO!][!//

[!MACRO "Wrap", "target"="", "address"="'yes'"!][!//
# define Dcm_CfgWrap[!"$target"!](index) ([!IF "$address='yes'"!]&[!ENDIF!]Dcm_Cfg[!"$target"!][(index)])
[!ENDMACRO!][!//

[!MACRO "Accessors"!][!//
[!IF "$svc28='true' and $channelCount=1"!][!//
[!VAR "modePort" = "concat('DcmCommunicationControl_',$primaryChannel)"!][!//
# define Dcm_ModeOnComControlModeChange(channelId, mode) ((void)(Rte_Switch_[!"$modePort"!]_[!"$modePort"!](mode)))
[!ENDIF!][!//
[!CALL "Wrap", "target"="'StatePreconditions'", "address"="'yes'"!][!//
[!CALL "Wrap", "target"="'StateSessionInfo'", "address"="'yes'"!][!//
[!IF "$secCount>0"!][!CALL "Wrap", "target"="'StateSecurityInfo'", "address"="'yes'"!][!ENDIF!][!//
[!IF "$didCount>0"!][!//
[!CALL "Wrap", "target"="'DidMgrDidLookUpTable'", "address"="'no'"!][!//
[!LOOP "text:split('DidMgrDidInfo DidMgrDidOpInfo DidMgrDidOpClassInfo DidMgrSignalOpClassInfo',' ')"!][!//
[!CALL "Wrap", "target"=".", "address"="'yes'"!][!//
[!ENDLOOP!][!//
[!IF "$ioCount>0"!][!//
[!CALL "Wrap", "target"="'DidMgrOpInfoIoControl'", "address"="'no'"!][!//
[!CALL "Wrap", "target"="'DidMgrOpInfoCombined'", "address"="'no'"!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$ridCount>0"!][!//
[!CALL "Wrap", "target"="'RidMgrRidLookUpTable'", "address"="'no'"!][!//
[!CALL "Wrap", "target"="'RidMgrRidInfo'", "address"="'no'"!][!//
[!CALL "Wrap", "target"="'RidMgrOpInfo'", "address"="'no'"!][!//
[!ENDIF!][!//
[!CALL "Wrap", "target"="'DiagServiceInfo'", "address"="'yes'"!][!//
[!CALL "Wrap", "target"="'DiagSvcIdExecPrecondTable'", "address"="'no'"!][!//
[!IF "$svc10='true'"!][!CALL "Wrap", "target"="'Svc10SubFuncLookUpTable'", "address"="'no'"!][!ENDIF!][!//
[!LOOP "text:split('10 11 19 28 85',' ')"!][!//
[!IF "contains($serviceKeys,concat('|',.,'|'))"!][!//
[!CALL "Wrap", "target"="concat('Svc',.,'SubFuncInfo')", "address"="'yes'"!][!//
[!IF ".='28'"!][!CALL "Wrap", "target"="'Svc28SubNetIdMap'", "address"="'no'"!][!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
