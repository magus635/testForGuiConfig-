[!INCLUDE "NvM_Common.m"!][!//
[!NOCODE!][!//
[!MACRO "DemReport", "suffix"="", "reference"=""!][!//
#define NvM_DemReportError[!"$suffix"!]()[!IF "string-length($reference)>0 and $reference!='NULL_PTR'"!] Dem_ReportErrorStatus(DemConf_DemEventParameter_[!"text:split($reference,'/')[last()]"!],DEM_EVENT_STATUS_FAILED)[!ENDIF!]
[!ENDMACRO!][!//
[!VAR "events" = "count(NvmDemEventParameterRefs/NVM_E_REQ_FAILED | NvmDemEventParameterRefs/NVM_E_INTEGRITY_FAILED | NvmDemEventParameterRefs/NVM_E_LOSS_OF_REDUNDANCY | NvmDemEventParameterRefs/NVM_E_QUEUE_OVERFLOW | NvmDemEventParameterRefs/NVM_E_WRITE_PROTECTED)>0"!][!//
[!VAR "multiCbk" = "normalize-space(NvMCommon/NvMMultiBlockCallback)"!][!//
[!VAR "lossCbk" = "normalize-space(NvMCommon/NvMDetectedLossOfRedundancyCallback)"!][!//
[!ENDNOCODE!][!//
#if (!defined NVM_PRIVATE_CKB_H)
# define NVM_PRIVATE_CKB_H
[!CALL "BswMInclude"!][!//
[!IF "$events='true'"!][!//
#include "Dem.h"
[!ENDIF!][!//
[!CALL "DemReport", "suffix"="'ReqFailed'", "reference"="node:fallback(NvmDemEventParameterRefs/NVM_E_REQ_FAILED,'')"!][!//
[!CALL "DemReport", "suffix"="'IntegrityFailed'", "reference"="node:fallback(NvmDemEventParameterRefs/NVM_E_INTEGRITY_FAILED,'')"!][!//
[!CALL "DemReport", "suffix"="'LossOfRedundancy'", "reference"="node:fallback(NvmDemEventParameterRefs/NVM_E_LOSS_OF_REDUNDANCY,'')"!][!//
[!CALL "DemReport", "suffix"="'QueueOverflow'", "reference"="node:fallback(NvmDemEventParameterRefs/NVM_E_QUEUE_OVERFLOW,'')"!][!//
[!CALL "DemReport", "suffix"="'WriteProtected'", "reference"="node:fallback(NvmDemEventParameterRefs/NVM_E_WRITE_PROTECTED,'')"!][!//
[!CALL "CallbackIncludes"!][!//

[!IF "$detReport='true'"!][!//
#if (!defined NVM_CFG_SOURCE)
# include "Det.h"
# define NvM_Errorhook(ServiceId, ErrorCode) ((void)Det_ReportError((NVM_MODULE_ID), (0u), (ServiceId), (ErrorCode)))
#endif
[!ENDIF!][!//
[!IF "$blockNotify='true'"!][!//
#define NvM_invokeCurrentBlockMode(id, res) BswM_NvM_CurrentBlockMode((id),(res))
[!ELSE!][!//
#define NvM_invokeCurrentBlockMode(id, res) NVM_DUMMY_STATEMENT(id); NVM_DUMMY_STATEMENT(res)
[!ENDIF!][!//
[!IF "$multiNotify='true'"!][!//
#define NvM_invokeCurrentJobMode(req, res) BswM_NvM_CurrentJobMode((req),(res))
[!ELSE!][!//
#define NvM_invokeCurrentJobMode(req, res) NVM_DUMMY_STATEMENT(req); NVM_DUMMY_STATEMENT(res)
[!ENDIF!][!//
[!IF "string-length($multiCbk)>0 and $multiCbk!='NULL_PTR'"!][!//
#define NvM_invokeMultiCbk(req, res) [!"$multiCbk"!]((req), (res))
[!ELSE!][!//
#define NvM_invokeMultiCbk(req, res) NVM_DUMMY_STATEMENT(req); NVM_DUMMY_STATEMENT(res)
[!ENDIF!][!//
[!IF "string-length($lossCbk)=0 or $lossCbk='NULL_PTR'"!][!VAR "lossCbk" = "'NVM_DUMMY_STATEMENT'"!][!ENDIF!][!//
#define NvM_invokeDetectedLossOfRedundancyCallback(blockId) [!"$lossCbk"!]((blockId))
#endif /* NVM_PRIVATE_CKB_H */
