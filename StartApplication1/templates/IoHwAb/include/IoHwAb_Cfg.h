[!INCLUDE "IoHwAb_Model.m"!][!//
[!CALL "IoHwAb_FileHeader", "fileName"="'IoHwAb_Cfg.h'"!][!//
#if (!defined IOHWAB_CFG_H)
#define IOHWAB_CFG_H

/**********************************************************************************************************************
 * INCLUDES
 **********************************************************************************************************************/

/* ===== MODULE INCLUDES ================================================== */
[!SELECT "as:modconf('IoHwAb')[1]"!][!//
[!LOOP "IoHwAbGeneral/IoHwAbCfgIncludeList/*"!][!//
[!VAR "_incFile" = "string(node:value(.))"!][!//
[!IF "$_incFile != ''"!][!//
#include "[!"$_incFile"!]"
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//

/* ===== SCHM INCLUDE ===================================================== */ 
#include "SchM_IoHwAb.h"

[!IF "$g_DevErrorReport = 'true'"!][!//
/* ===== DET INCLUDE ====================================================== */ 
#include "Det.h"
[!ENDIF!][!//

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 **********************************************************************************************************************/

/* ===== VERSION IDENTIFICATION =========================================== */
#define IOHWAB_CFG_MAJOR_VERSION  ([!"$g_CfgMajor"!]u)
#define IOHWAB_CFG_MINOR_VERSION  ([!"$g_CfgMinor"!]u)
#define IOHWAB_CFG_PATCH_VERSION  ([!"$g_CfgPatch"!]u)

/**********************************************************************************************************************
 *  GLOBAL FUNCTION MACROS
 **********************************************************************************************************************/

#define IOHWAB_DUMMY_STATEMENT(v)           (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */
#define IoHwAb_GlobalSuspend()              SchM_Enter_IoHwAb_IOHWAB_EXCLUSIVE_AREA_0()
#define IoHwAb_GlobalRestore()              SchM_Exit_IoHwAb_IOHWAB_EXCLUSIVE_AREA_0()

/* Mapping to the Det_ReportError() service */
#define IOHWAB_ERRORHOOK(ApiId, ErrorCode)  \
[!IF "$g_DevErrorReport = 'true'"!][!//
    (void)Det_ReportError((uint16)IOHWAB_MODULE_ID, (uint8)IOHWAB_INSTANCE_ID, (uint8)(ApiId), (uint8)(ErrorCode)) /* PRQA S 3453 */ /* MD_MSR_19.7 */
[!ELSE!][!//
    IOHWAB_DUMMY_STATEMENT(ApiId);          \
    IOHWAB_DUMMY_STATEMENT(ErrorCode);
[!ENDIF!][!//

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
#define IoHwAb_GetSizeOfConfigStruct()                                                              1u
#define IoHwAb_IsDevErrorDetectionOfConfigStruct(Index)                                             [!CALL "IoHwAb_CslBool", "cond"="$g_DevErrorDetect"!]
#define IoHwAb_IsDevErrorReportingOfConfigStruct(Index)                                             [!CALL "IoHwAb_CslBool", "cond"="$g_DevErrorReport"!]
#define IoHwAb_IsUseInitFunctionOfConfigStruct(Index)                                               [!CALL "IoHwAb_CslBool", "cond"="$g_UseInitFunction"!]
#define IoHwAb_IsUseVersionInfoApiOfConfigStruct(Index)                                             [!CALL "IoHwAb_CslBool", "cond"="$g_UseVersionInfoApi"!]
#define IoHwAb_HasConfigStruct()                                                                    (TRUE != FALSE)
#define IoHwAb_HasDevErrorDetectionOfConfigStruct()                                                 (TRUE != FALSE)
#define IoHwAb_HasDevErrorReportingOfConfigStruct()                                                 (TRUE != FALSE)
#define IoHwAb_HasUseInitFunctionOfConfigStruct()                                                   (TRUE != FALSE)
#define IoHwAb_HasUseVersionInfoApiOfConfigStruct()                                                 (TRUE != FALSE)
#define IoHwAb_HasSizeOfConfigStruct()                                                              (TRUE != FALSE)
#define IoHwAb_HasPCConfig()                                                                        (TRUE != FALSE)

/**********************************************************************************************************************
 *  GLOBAL FUNCTION PROTOTYPES
 **********************************************************************************************************************/

/* Prototypes of Sender/Receiver functions can be found in Rte_IoHwAb.h */

/* Prototypes of Client/Server functions can be found in Rte_IoHwAb.h */

/* Prototypes of Handler functions can be found in Rte_IoHwAb.h */


/**********************************************************************************************************************
  GLOBAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
typedef uint8 IoHwAb_ConfigStructIterType;
typedef uint8 IoHwAb_SizeOfConfigStructType;

typedef struct sIoHwAb_PCConfigType
{
  uint8 IoHwAb_PCConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
} IoHwAb_PCConfigType;

typedef IoHwAb_PCConfigType IoHwAb_ConfigType;

typedef P2CONST(IoHwAb_ConfigType, TYPEDEF, IOHWAB_CONST) IoHwAb_ConfigPtrType;

#endif /* (!defined IOHWAB_CFG_H) */
/**********************************************************************************************************************
 *  END OF FILE: IoHwAb_Cfg.h
 **********************************************************************************************************************/
