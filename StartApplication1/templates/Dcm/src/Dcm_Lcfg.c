[!INCLUDE "Dcm_Tables.m"!][!//
[!INCLUDE "Dcm_Adapters.m"!][!//
[!INCLUDE "Dcm_Callouts.m"!][!//
/* Dcm link-time configuration and RTE data adapters. */
#define DCM_LCFG_SOURCE
[!CALL "Prqa"!][!//
#include "Dcm.h"
#include "Rte_Dcm.h"
[!IF "DcmConfigSet/DcmGeneral/DcmDevErrorDetect='true'"!][!//
#include "Det.h"
[!ENDIF!][!//
#include "Dcm_Uti.h"
#include "PduR_Dcm.h"
#include "Dcm_Net.h"
#include "ComM_Dcm.h"
#include "Dcm_PagedBuffer.h"
#include "Dcm_VarMgr.h"
#include "Dcm_Svc28.h"

#if (DCM_DIDMGR_NVM_READ_ENABLED == STD_ON) || \
    (DCM_DIDMGR_NVM_WRITE_ENABLED == STD_ON)
# if defined(NVM_VENDOR_ID)
#  if (NVM_VENDOR_ID == 30u)
#   define Dcm_GetDcmNvMBlockId(blockId) (uint16)(NvM_GetDcmBlockId(blockId))
#  endif
# endif
# if !defined(Dcm_GetDcmNvMBlockId)
#  define Dcm_GetDcmNvMBlockId(blockId) (uint16)(blockId)
# endif
#endif

[!VAR "emit" = "'decl'"!][!//
[!CALL "Callouts"!][!//

[!CALL "Section", "act"="'START'", "section"="'VAR_NO_INIT_8'"!][!//
[!LOOP "DcmConfigSet/DcmDsl/DcmDslBuffer/*"!][!//
[!VAR "bufferId" = "substring(concat('000',num:i(node:index(.))),string-length(string(num:i(node:index(.))))+1)"!][!//
DCM_LOCAL VAR(Dcm_MsgItemType, DCM_VAR_NOINIT) Dcm_CfgNetBuffer_[!"$bufferId"!][[!"DcmDslBufferSize"!]];
[!ENDLOOP!][!//
[!CALL "Section", "act"="'STOP'", "section"="'VAR_NO_INIT_8'"!][!//

[!VAR "emit" = "'impl'"!][!//
[!CALL "AllTables"!][!//
[!CALL "Callouts"!][!//
