[!NOCODE!][!//
[!INCLUDE "Dcm_Model.m"!][!//
[!INCLUDE "Dcm_Network.m"!][!//
[!INCLUDE "Dcm_Services.m"!][!//
[!INCLUDE "Dcm_Did.m"!][!//
[!INCLUDE "Dcm_Routine.m"!][!//

[!/* The sections here are shared by Dcm_Cfg.h, Dcm_Lcfg.h and Dcm_Lcfg.c. */!][!//
[!MACRO "TablesNet8"!][!//
[!CALL "Table", "symbol"="'NetTxPduInfo'", "type"="'Dcm_NetConnRefMemType'", "rows"="$txRows"!][!//
[!CALL "Table", "symbol"="'NetConnComMChannelMap'", "type"="'Dcm_CfgNetNetIdRefMemType'", "rows"="$connHandles"!][!//
[!CALL "Table", "symbol"="'NetComCtrlChannelListAll'", "type"="'Dcm_CfgNetNetIdRefMemType'", "rows"="$allMap"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesFbl8"!][!//
[!CALL "Table", "symbol"="'FblMgrTransferAlfidLookUpTable'", "type"="'uint8'", "rows"="$alfid"!][!//
[!CALL "Table", "symbol"="'FblMgrTransferMidLookUpTable'", "type"="'uint8'", "rows"="$memoryIds"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesNetBuffer"!][!//
[!CALL "Table", "symbol"="'NetBufferInfo'", "type"="'Dcm_CfgNetBufferInfoType'", "rows"="$bufferRows"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesNetMain"!][!//
[!CALL "Table", "symbol"="'NetRxPduInfo'", "type"="'Dcm_CfgNetRxPduInfoType'", "rows"="$rxRows"!][!//
[!CALL "Table", "symbol"="'NetConnectionInfo'", "type"="'Dcm_CfgNetConnectionInfoType'", "rows"="$connRows"!][!//
[!CALL "Table", "symbol"="'NetProtocolInfo'", "type"="'Dcm_CfgNetProtocolInfoType'", "rows"="$protocolRows"!][!//
[!CALL "Table", "symbol"="'NetAllComMChannelMap'", "type"="'NetworkHandleType'", "rows"="$networkRows"!][!//
[!CALL "Table", "symbol"="'NetNetworkHandleLookUpTable'", "type"="'NetworkHandleType'", "rows"="$networkLookup"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesState"!][!//
[!CALL "Table", "symbol"="'StatePreconditions'", "type"="'Dcm_CfgStatePreconditionInfoType'", "rows"="$preRows"!][!//
[!CALL "Table", "symbol"="'StateSessionInfo'", "type"="'Dcm_CfgStateSessionInfoType'", "rows"="$sessionInfo"!][!//
[!CALL "Table", "symbol"="'StateSecurityInfo'", "type"="'Dcm_CfgStateSecurityInfoType'", "rows"="$securityInfo"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesDid16"!][!//
[!CALL "Table", "symbol"="'DidMgrDidLookUpTable'", "type"="'uint16'", "rows"="$didLookup"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesRid16"!][!//
[!CALL "Table", "symbol"="'RidMgrRidLookUpTable'", "type"="'uint16'", "rows"="$ridLookup"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesDidData"!][!//
[!CALL "Table", "symbol"="'DidMgrDidRanges'", "type"="'Dcm_CfgDidMgrDidRangeType'", "rows"="$didRanges"!][!//
[!CALL "Table", "symbol"="'DidMgrRangeDidInfoRefs'", "type"="'Dcm_CfgDidMgrDidInfoRefType'", "rows"="$didRangeRefs"!][!//
[!CALL "Table", "symbol"="'DidMgrDidInfo'", "type"="'Dcm_CfgDidMgrDidInfoType'", "rows"="$didRows"!][!//
[!CALL "Table", "symbol"="'DidMgrDidOpInfo'", "type"="'Dcm_CfgDidMgrDidOpInfoType'", "rows"="$opRows"!][!//
[!CALL "Table", "symbol"="'DidMgrDidOpClassInfo'", "type"="'Dcm_CfgDidMgrDidOpClassInfoType'", "rows"="$classRows"!][!//
[!CALL "Table", "symbol"="'DidMgrSignalOpClassInfo'", "type"="'Dcm_CfgDidMgrSignalOpClassInfoType'", "rows"="$signalRows"!][!//
[!CALL "Table", "symbol"="'DidMgrOpInfoIoControl'", "type"="'Dcm_CfgDidMgrOpInfoIoControlType'", "rows"="$ioRows"!][!//
[!CALL "Table", "symbol"="'DidMgrOpInfoCombined'", "type"="'Dcm_CfgDidMgrOpInfoCombinedType'", "rows"="$combinedRows"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesRidData"!][!//
[!CALL "Table", "symbol"="'RidMgrRidInfo'", "type"="'Dcm_CfgRidMgrRidInfoType'", "rows"="$ridRows"!][!//
[!CALL "Table", "symbol"="'RidMgrOpInfo'", "type"="'Dcm_CfgRidMgrOpInfoType'", "rows"="$ridOpRows"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesDiag8"!][!//
[!CALL "Table", "symbol"="'DiagSvcIdLookUpTable'", "type"="'uint8'", "rows"="$serviceIds"!][!//
[!ENDMACRO!][!//

[!MACRO "TablesDiag"!][!//
[!CALL "Table", "symbol"="'DiagSvcInitializers'", "type"="'Dcm_DiagSvcInitFuncType'", "rows"="$init"!][!//
[!CALL "Table", "symbol"="'DiagServiceInfo'", "type"="'Dcm_CfgDiagServiceInfoType'", "rows"="$serviceRows"!][!//
[!CALL "Table", "symbol"="'DiagSvcIdExecPrecondTable'", "type"="'Dcm_CfgStateRefMemType'", "rows"="$serviceConditions"!][!//
[!CALL "Table", "symbol"="'DiagSvcPostProcessors'", "type"="'Dcm_DiagSvcConfirmationFuncType'", "rows"="$post"!][!//
[!CALL "Table", "symbol"="'DiagSvcUpdaters'", "type"="'Dcm_DiagSvcUpdateFuncType'", "rows"="$update"!][!//
[!CALL "Table", "symbol"="'DiagSvcCancellers'", "type"="'Dcm_DiagSvcCancelFuncType'", "rows"="$cancel"!][!//
[!CALL "Table", "symbol"="'DiagSvcPreHandlers'", "type"="'Dcm_DiagSvcPreHandlerFuncType'", "rows"="$preHandler"!][!//
[!CALL "Table", "symbol"="'DiagSvcPostHandlers'", "type"="'Dcm_DiagSvcPostHandlerFuncType'", "rows"="$postHandler"!][!//
[!CALL "Table", "symbol"="'DiagSvcId2ProtMap'", "type"="'Dcm_CfgDiagSvc2ProtMapMemType'", "rows"="$protocolMasks"!][!//
[!ENDMACRO!][!//

[!MACRO "SubLookup"!][!//
[!CALL "Table", "symbol"="concat($subTable,'LookUpTable')", "type"="'uint8'", "rows"="$subLookup"!][!//
[!ENDMACRO!][!//

[!MACRO "SubInfo"!][!//
[!IF "$sid='27'"!][!//
[!CALL "Table", "symbol"="'Svc27SecLevelInfo'", "type"="'Dcm_CfgSvc27SecLevelInfoType'", "rows"="$securityOps"!][!//
[!ELSE!][!//
[!CALL "Table", "symbol"="concat($subTable,'Info')", "type"="concat('Dcm_Cfg',$subTable,'InfoType')", "rows"="$subInfo"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "SubDetails"!][!//
[!IF "$sid!='85'"!][!CALL "SubInfo"!][!ENDIF!][!//
[!CALL "Table", "symbol"="concat($subTable,'ExecPrecondTable')", "type"="'Dcm_CfgStateRefMemType'", "rows"="$subConditions"!][!//
[!IF "$sid='85'"!][!CALL "SubInfo"!][!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "ComCtrlLookup"!][!//
[!IF "$sid='28'"!][!//
[!CALL "Table", "symbol"="'Svc28MessageTypeLookUpTable'", "type"="'uint8'", "rows"="'3u;0x01u;0x02u;0x03u;'"!][!//
[!CALL "Table", "symbol"="'Svc28SubNetIdLookUp'", "type"="'uint8'", "rows"="'2u;0x00u;0x0Fu;'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//
[!MACRO "ComCtrlInfo"!][!//
[!IF "$sid='28'"!][!//
[!CALL "Table", "symbol"="'Svc28SubNetIdMap'", "type"="'NetworkHandleType'", "rows"="'DCM_SVC_28_NETWORK_ALL;DCM_SVC_28_NETWORK_CURRENT;'"!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "AllTables"!][!//
[!CALL "Section", "act"="'START'", "section"="'CONST_8'"!][!//
[!CALL "TablesNet8"!][!//
[!CALL "TablesFbl8"!][!//
[!CALL "TablesDiag8"!][!//
[!LOOP "$services"!][!//
[!CALL "SubFunctions"!][!//
[!CALL "SubLookup"!][!//
[!CALL "ComCtrlLookup"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "act"="'STOP'", "section"="'CONST_8'"!][!//
[!IF "$didCount>0 or $ridCount>0"!][!//
[!CALL "Section", "act"="'START'", "section"="'CONST_16'"!][!//
[!CALL "TablesDid16"!][!//
[!CALL "TablesRid16"!][!//
[!CALL "Section", "act"="'STOP'", "section"="'CONST_16'"!][!//
[!ENDIF!][!//
[!CALL "Section", "act"="'START'", "section"="'CONST_UNSPECIFIED'"!][!//
[!CALL "TablesNetBuffer"!][!//
[!CALL "TablesNetMain"!][!//
[!CALL "TablesState"!][!//
[!CALL "TablesDidData"!][!//
[!CALL "TablesRidData"!][!//
[!CALL "TablesDiag"!][!//
[!LOOP "$services"!][!//
[!CALL "SubFunctions"!][!//
[!CALL "SubDetails"!][!//
[!CALL "ComCtrlInfo"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "act"="'STOP'", "section"="'CONST_UNSPECIFIED'"!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
