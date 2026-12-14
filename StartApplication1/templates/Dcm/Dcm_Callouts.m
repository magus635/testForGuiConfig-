[!NOCODE!][!//
[!/* The dispatcher uses callable defaults for empty slots. Keep prototypes
     and implementations in the same order as their function-pointer tables. */!]
[!MACRO "Defaults"!][!//
[!IF "$hasCounters='true' and contains($securityOps,'Dcm_Svc27_Dummy_')"!][!//
DCM_LOCAL FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_Svc27_Dummy_GetSecurityAttemptCounter(
  Dcm_OpStatusType OpStatus,
  P2VAR(uint8, AUTOMATIC, DCM_VAR_NOINIT) AttemptCounter
  )[!"$term"!]
[!IF "$emit='impl'"!][!//
{
  DCM_IGNORE_UNREF_PARAM(OpStatus);
  *AttemptCounter = 0u;
  return E_OK;
}
[!ENDIF!][!//
DCM_LOCAL FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_Svc27_Dummy_SetSecurityAttemptCounter(
  Dcm_OpStatusType OpStatus,
  uint8 AttemptCounter
  )[!"$term"!]
[!IF "$emit='impl'"!][!//
{
  DCM_IGNORE_UNREF_PARAM(OpStatus);
  DCM_IGNORE_UNREF_PARAM(AttemptCounter);
  return E_OK;
}
[!ENDIF!][!//
[!ENDIF!][!//
DCM_LOCAL FUNC(void, DCM_CALLOUT_CODE) Dcm_ServiceNoPostProcessor(
  Dcm_ThreadIdType threadId,
  Dcm_ConfirmationStatusType status
  )[!"$term"!]
[!IF "$emit='impl'"!][!//
{
  DCM_IGNORE_UNREF_PARAM(threadId);
  DCM_IGNORE_UNREF_PARAM(status);
}

[!ENDIF!][!//
[!IF "$paged='true'"!][!//
DCM_LOCAL FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_ServiceNoUpdater(
  Dcm_ThreadIdType threadId,
  Dcm_OpStatusType opStatus,
  Dcm_DiagDataContextPtrType pDataContext,
  Dcm_NegativeResponseCodePtrType ErrorCode
  )[!"$term"!]
[!IF "$emit='impl'"!][!//
{
  DCM_IGNORE_UNREF_PARAM(threadId);
  DCM_IGNORE_UNREF_PARAM(opStatus);
  DCM_IGNORE_UNREF_PARAM(pDataContext);
  DCM_IGNORE_UNREF_PARAM(ErrorCode);
  return E_NOT_OK;
}

[!ENDIF!][!//
[!ENDIF!][!//
DCM_LOCAL FUNC(void, DCM_CALLOUT_CODE) Dcm_ServiceNoCancel(
  Dcm_ThreadIdType threadId
  )[!"$term"!]
[!IF "$emit='impl'"!][!//
{
  DCM_IGNORE_UNREF_PARAM(threadId);
}

[!ENDIF!][!//
[!LOOP "text:split('Pre:RequestData Post:ResponseData',' ')"!][!//
[!VAR "data" = "substring-after(.,':')"!][!//
DCM_LOCAL FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_ServiceNo[!"substring-before(.,':')"!]Handler(
  Dcm_OpStatusType OpStatus,
  uint8 SID,
  P2CONST(uint8, AUTOMATIC, DCM_VAR_NOINIT) [!"$data"!],
  uint32 DataSize,
  Dcm_ProtocolType ProtocolType,
  uint16 SourceAddress,
  uint16 ConnectionId,
  uint8 ReqType,
  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_VAR_NOINIT) ErrorCode
  )[!"$term"!]
[!IF "$emit='impl'"!][!//
{
  DCM_IGNORE_UNREF_PARAM(OpStatus);
  DCM_IGNORE_UNREF_PARAM(SID);
  DCM_IGNORE_UNREF_PARAM([!"$data"!]);
  DCM_IGNORE_UNREF_PARAM(DataSize);
  DCM_IGNORE_UNREF_PARAM(ProtocolType);
  DCM_IGNORE_UNREF_PARAM(SourceAddress);
  DCM_IGNORE_UNREF_PARAM(ConnectionId);
  DCM_IGNORE_UNREF_PARAM(ReqType);
  DCM_IGNORE_UNREF_PARAM(ErrorCode);
  return E_OK;
}

[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!MACRO "Callouts"!][!//
[!VAR "term" = "''"!][!//
[!IF "$emit='decl'"!][!VAR "term" = "';'"!][!ENDIF!][!//
[!CALL "Section", "act"="'START'", "section"="'CALLOUT_CODE'"!][!//
[!CALL "DidAdapters"!][!//
[!CALL "RidAdapters"!][!//
[!CALL "Defaults"!][!//
[!CALL "Section", "act"="'STOP'", "section"="'CALLOUT_CODE'"!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
