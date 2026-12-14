[!/* RteH, AUTOSAR 4 contract. The ABI release is independent of the BSWMD schema. */!][!//
#ifndef RTE_H
# define RTE_H
# define RTE_SW_MAJOR_VERSION ([!"num:inttohex(meta/sw_major,2)"!]U)
# define RTE_SW_MINOR_VERSION ([!"num:inttohex(meta/sw_minor,2)"!]U)
# define RTE_SW_PATCH_VERSION ([!"num:inttohex(meta/sw_patch,2)"!]U)
# define RTE_VENDOR_ID (0x[!"text:toupper(substring-after(num:inttohex(meta/vendor_id,4),'0x'))"!]U)
# define RTE_MODULE_ID ([!"num:inttohex(meta/module_id,4)"!]U)
# define RTE_AR_RELEASE_MAJOR_VERSION (0x04U)
# define RTE_AR_RELEASE_MINOR_VERSION (0x02U)
# define RTE_AR_RELEASE_REVISION_VERSION (0x02U)

# include "Std_Types.h"
# include "Rte_UserTypes.h"
# include "Platform_Types.h"
[!IF "meta/dev_error_detect='true'"!][!//
# include "Det.h"
[!ENDIF!][!//
# if !defined (TYPEDEF) && defined (AUTOMATIC)
#  define TYPEDEF AUTOMATIC
# endif
# if !defined (FUNC_P2CONST)
#  define FUNC_P2CONST(rettype, ptrclass, memclass) FUNC(P2CONST(rettype, AUTOMATIC, ptrclass), memclass)
# endif
# if !defined (FUNC_P2VAR)
#  define FUNC_P2VAR(rettype, ptrclass, memclass) FUNC(P2VAR(rettype, AUTOMATIC, ptrclass), memclass)
# endif

# define RTE_E_OK (0U)
# define RTE_E_INVALID (1U)
# define RTE_E_LOST_DATA (64U)
# define RTE_E_MAX_AGE_EXCEEDED (64U)
# define Rte_HasOverlayedError(status) (((status) & 64U) != 0)
# define RTE_E_COM_STOPPED (128U)
# define RTE_E_TIMEOUT (129U)
# define RTE_E_LIMIT (130U)
# define RTE_E_NO_DATA (131U)
# define RTE_E_TRANSMIT_ACK (132U)
# define RTE_E_NEVER_RECEIVED (133U)
# define RTE_E_UNCONNECTED (134U)
# define RTE_E_IN_EXCLUSIVE_AREA (135U)
# define RTE_E_SEG_FAULT (136U)
# define RTE_E_OUT_OF_RANGE (137U)
# define RTE_E_SERIALIZATION_ERROR (138U)
# define RTE_E_HARD_TRANSFORMER_ERROR (138U)
# define RTE_E_SERIALIZATION_LIMIT (139U)
# define RTE_E_TRANSFORMER_LIMIT (139U)
# define RTE_E_SOFT_TRANSFORMER_ERROR (140U)
# define RTE_E_COM_BUSY (141U)
# define SCHM_E_OK (0U)
# define SCHM_E_TIMEOUT (129U)
# define SCHM_E_LIMIT (130U)
# define SCHM_E_NO_DATA (131U)
# define SCHM_E_TRANSMIT_ACK (132U)
# define SCHM_E_IN_EXCLUSIVE_AREA (135U)
# define Rte_IsInfrastructureError(status) (((status) & 128U) != 0U)
# define Rte_IsHardTransformerError Rte_IsInfrastructureError
# define Rte_ApplicationError(status) ((status) & 63U)

# define Rte_CheckDetErrorReturnVoid(CONDITION, API_ID, ERROR_CODE) { if(!(CONDITION)) { (void)Det_ReportError(RTE_MODULE_ID, 0, (API_ID), (ERROR_CODE)); return; } }
# define Rte_CheckDetErrorReturnValue(CONDITION, API_ID, ERROR_CODE, RET_VAL) { if(!(CONDITION)) { (void)Det_ReportError(RTE_MODULE_ID, 0, (API_ID), (ERROR_CODE)); return (RET_VAL); } }
# define Rte_CheckDetErrorContinue(CONDITION, API_ID, ERROR_CODE) { if(!(CONDITION)) { (void)Det_ReportError(RTE_MODULE_ID, 0, (API_ID), (ERROR_CODE)); } }
# define Rte_CallDetReportError(API_ID, ERROR_CODE) ((void)Det_ReportError(RTE_MODULE_ID, 0, (API_ID), (ERROR_CODE)))

/* Standard service identifiers */
[!LOOP "text:split('INIT:00 DEINIT:01 ENTER:03 EXIT:04 START:70 STARTTIMING:76',' ')"!][!//
# define SCHM_[!"substring-before(.,':')"!]_SERVICE_ID (0x[!"substring-after(.,':')"!]U)
[!ENDLOOP!][!//
[!LOOP "text:split('SEND:13 WRITE:14 SWITCH:15 INVALIDATE:16 FEEDBACK:17 SWITCHACK:18 READ:19 DREAD:1A RECEIVE:1B CALL:1C RESULT:1D CDATA:1F PRM:20 IRVREAD:28 IRVWRITE:29 ENTER:2A EXIT:2B MODE:2C TRIGGER:2D IRTRIGGER:2E ISUPDATED:30 START:70 STOP:71 PARTITIONTERMINATED:72 PARTITIONRESTARTING:73 RESTARTPARTITION:74 INIT:75 STARTTIMING:76 COMCBKTACK_SN:90 COMCBKTERR_SN:91 COMCBKINV_SN:92 COMCBKRXTOUT_SN:93 COMCBKTXTOUT_SN:94 COMCBK_SG:95 COMCBKTACK_SG:96 COMCBKTERR_SG:97 COMCBKINV_SG:98 COMCBKRXTOUT_SG:99 COMCBKTXTOUT_SG:9A SETMIRROR:9B GETMIRROR:9C NVMNOTIFYJOBFINISHED:9D NVMNOTIFYINITBLOCK:9E COMCBK_SN:9F LDCOMCBKRXINDICATION:A0 LDCOMCBKSTARTOFRECEPTION:A1 LDCOMCBKCOPYRXDATA:A2 LDCOMCBKTPRXINDICATION:A3 LDCOMCBKCOPYTXDATA:A4 LDCOMCBKTPTXCONFIRMATION:A5 LDCOMCBKTRIGGERTRANSMIT:A6 LDCOMCBKTXCONFIRMATION:A7 TASK:F0 INCDISABLEFLAGS:F1 DECDISABLEFLAGS:F2',' ')"!][!//
# define RTE_[!"substring-before(.,':')"!]_SERVICE_ID (0x[!"substring-after(.,':')"!]U)
[!ENDLOOP!][!//

/* Development error identifiers */
[!LOOP "text:split('ILLEGAL_SIGNAL_ID:01 ILLEGAL_VARIANT_CRITERION_VALUE:02 ILLEGAL_INVOCATION:03 ILLEGAL_NESTED_EXCLUSIVE_AREA:05 UNINIT:07 MODEARGUMENT:20 TRIGGERDISABLECOUNTER:21 TRANSITIONSTATE:22 BLOCKSIZECHECK:23 MULTICORE_STARTUP:24 MODESTATE:25 SCHM_STARTUP:26',' ')"!][!//
# define RTE_E_DET_[!"substring-before(.,':')"!] (0x[!"substring-after(.,':')"!]U)
[!ENDLOOP!][!//
#endif /* RTE_H */
