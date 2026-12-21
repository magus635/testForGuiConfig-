[!INCLUDE "IoHwAb_Model.m"!][!//
[!CALL "IoHwAb_FileHeader", "fileName"="'IoHwAb_30.c'"!][!//
/*!        \file  IoHwAb_30.c
 *        \brief  IoHwAb generated source file
 *      \details  Function prototypes for user implementation of IoHwAb.
 *         \unit  General
 **********************************************************************************************************************/

#define IOHWAB_SOURCE


/**********************************************************************************************************************
 *  INCLUDES
 **********************************************************************************************************************/
#include "Compiler_Cfg.h"

/* ===== MODULE INCLUDES ================================================== */
#include "IoHwAb.h" 
#include "IoHwAb_Cbk.h"
#include "IoHwAb_Cfg.h"


/* ===== RTE INCLUDE ====================================================== */
#include "Rte_IoHwAb.h"


/* ===== USER INCLUDES ==================================================== */
/* TODO: Add user includes here */


/**********************************************************************************************************************
 *  VERSION CHECK
 **********************************************************************************************************************/
#define IOHWAB_C_MAJOR_VERSION  ([!"$g_CfgMajor"!]u)
#define IOHWAB_C_MINOR_VERSION  ([!"$g_CfgMinor"!]u)
#define IOHWAB_C_PATCH_VERSION  ([!"$g_CfgPatch"!]u)

#if (  (IOHWAB_CFG_MAJOR_VERSION != IOHWAB_C_MAJOR_VERSION) \
    || (IOHWAB_CFG_MINOR_VERSION != IOHWAB_C_MINOR_VERSION) )
        #error "Version numbers of IoHwAb.c and IoHwAb_Cfg.h are inconsistent!"
#endif

#if(   (IOHWAB_SW_MAJOR_VERSION != ([!"$g_CfgMajor"!]u)) \
    || (IOHWAB_SW_MINOR_VERSION != ([!"$g_CfgMinor"!]u)) )
    #error "Version numbers of IoHwAb.c and IoHwAb.h are inconsistent!"
#endif

#if(   (IOHWAB_CBK_MAJOR_VERSION != IOHWAB_C_MAJOR_VERSION) \
    || (IOHWAB_CBK_MINOR_VERSION != IOHWAB_C_MINOR_VERSION) )
    #error "Version numbers of IoHwAb.c and IoHwAb_Cbk.h are inconsistent!"
#endif

/**********************************************************************************************************************
 * Function prototypes
 *********************************************************************************************************************/
/**********************************************************************************************************************
 *  CLIENT/SERVER PORTS
 **********************************************************************************************************************/
/* CS port prototypes are already declared in Rte_IoHwAb.h */

/**********************************************************************************************************************
 *  SENDER/RECEIVER PORTS
 **********************************************************************************************************************/
[!SELECT "as:modconf('IoHwAb')[1]"!][!//
[!LOOP "IoHwAbSRPortPrototype/*"!][!//
[!VAR "_srName" = "node:name(.)"!][!//
[!VAR "_srDir" = "'IOHWAB_RECEIVER'"!][!//
[!IF "node:exists(IoHwAbSRDirection)"!][!VAR "_srDir" = "string(node:value(IoHwAbSRDirection))"!][!ENDIF!][!//
[!IF "$_srDir = 'IOHWAB_RECEIVER'"!][!VAR "_srVerb" = "'Read'"!][!ELSE!][!VAR "_srVerb" = "'Write'"!][!ENDIF!][!//

FUNC(void, IOHWAB_CODE) IoHwAb_[!"$_srName"!]_[!"$_srVerb"!](void);
[!ENDLOOP!][!//
[!ENDSELECT!][!//


/**********************************************************************************************************************
 *  LOCAL CONSTANT MACROS
 **********************************************************************************************************************/
/* TODO: Add user macros here */


/**********************************************************************************************************************
 *  GLOBAL DATA
 **********************************************************************************************************************/
/* TODO: Add user variables here */


/**********************************************************************************************************************
 *  GLOBAL FUNCTIONS
 **********************************************************************************************************************/

#define IOHWAB_START_SEC_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_19.1 */

[!IF "$g_UseInitFunction = 'true'"!][!//
/**********************************************************************************************************************
 * IoHwAb_Init
 **********************************************************************************************************************/
/*! This method is the IoHwAb initialization function. If initialization is needed, add the code to this function. */
FUNC(void, IOHWAB_CODE) IoHwAb_Init (void)
{
  /* TODO: Add the implementation of the initialization code here */
  return;
} /* IoHwAb_Init() */
[!ELSE!][!//

/* Hint: IoHwAb_Init() has been removed from the code. Use the configuration switch 'IoHwAbUseInitFunction'
   to enable it. */
[!ENDIF!][!//


/**********************************************************************************************************************
 *  CLIENT/SERVER PORTS
 **********************************************************************************************************************/
[!SELECT "as:modconf('IoHwAb')[1]"!][!//
[!LOOP "IoHwAbCSPortPrototype/*"!][!//
[!VAR "_portName" = "node:name(.)"!][!//

/* ----- Operations Of Client/Server Port [!"$_portName"!] ----- */

[!IF "node:exists(IoHwAbCSPortInterfaceRef) and node:refvalid(IoHwAbCSPortInterfaceRef)"!][!//
[!SELECT "node:ref(IoHwAbCSPortInterfaceRef)"!][!//
[!LOOP "IoHwAbOperation/*"!][!//
[!VAR "_opName" = "node:name(.)"!][!//
[!VAR "_funcName" = "concat('IoHwAb_', $_portName, '_', $_opName)"!][!//
[!VAR "_argCnt" = "num:i(count(IoHwAbOperationArgument/*))"!][!//
[!VAR "_picked" = "'|'"!][!//
/**********************************************************************************************************************
 *  [!"$_funcName"!]
 **********************************************************************************************************************/
/*! \brief      The method [!"$_funcName"!] is an operation of the C/S port 
 *              [!"$_portName"!]
[!FOR "_k" = "1" TO "$_argCnt"!][!//
  [!VAR "_bestPos" = "num:i(999999)"!][!//
  [!VAR "_bestName" = "''"!][!//
  [!LOOP "IoHwAbOperationArgument/*"!][!//
    [!VAR "_an" = "node:name(.)"!][!//
    [!VAR "_ap" = "num:i(IoHwAbOperationArgumentPosition)"!][!//
    [!IF "not(contains($_picked, concat('|', $_an, '|'))) and $_ap < $_bestPos"!][!//
      [!VAR "_bestPos" = "$_ap"!][!//
      [!VAR "_bestName" = "$_an"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "_picked" = "concat($_picked, $_bestName, '|')"!][!//
  [!LOOP "IoHwAbOperationArgument/*"!][!//
    [!IF "node:name(.) = $_bestName"!][!//
      [!VAR "_d" = "'in'"!][!//
      [!IF "node:exists(IoHwAbArgDirection)"!][!//
        [!VAR "_dl" = "string(node:value(IoHwAbArgDirection))"!][!//
        [!IF "$_dl = 'IOHWAB_OUT'"!][!VAR "_d" = "'out'"!][!//
        [!ELSEIF "$_dl = 'IOHWAB_INOUT'"!][!VAR "_d" = "'inout'"!][!//
        [!ENDIF!][!//
      [!ENDIF!][!//
 *  \param[[!"$_d"!]] [!"$_bestName"!]   Parameter '[!"$_bestName"!]'   
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDFOR!][!//
 **********************************************************************************************************************/
[!VAR "_picked" = "'|'"!][!//
FUNC(Std_ReturnType, IOHWAB_CODE) [!"$_funcName"!](Rte_Instance self[!//
[!FOR "_k" = "1" TO "$_argCnt"!][!//
  [!VAR "_bestPos" = "num:i(999999)"!][!//
  [!VAR "_bestName" = "''"!][!//
  [!LOOP "IoHwAbOperationArgument/*"!][!//
    [!VAR "_an" = "node:name(.)"!][!//
    [!VAR "_ap" = "num:i(IoHwAbOperationArgumentPosition)"!][!//
    [!IF "not(contains($_picked, concat('|', $_an, '|'))) and $_ap < $_bestPos"!][!//
      [!VAR "_bestPos" = "$_ap"!][!//
      [!VAR "_bestName" = "$_an"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "_picked" = "concat($_picked, $_bestName, '|')"!][!//
  [!LOOP "IoHwAbOperationArgument/*"!][!//
    [!IF "node:name(.) = $_bestName"!][!//
, [!IF "$_k > 1"!]
  [!ENDIF!][!CALL "IoHwAb_ResolveArgType"!] [!"$_bestName"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
[!ENDFOR!][!//
) /* PRQA S 0624 */ /* MD_IoHwAb_0624 */
{
  Std_ReturnType ReturnValue = E_OK;
  
  /* TODO: Add client/server implementation here. */
  IOHWAB_DUMMY_STATEMENT(self);
[!VAR "_picked" = "'|'"!][!//
[!FOR "_k" = "1" TO "$_argCnt"!][!//
  [!VAR "_bestPos" = "num:i(999999)"!][!//
  [!VAR "_bestName" = "''"!][!//
  [!LOOP "IoHwAbOperationArgument/*"!][!//
    [!VAR "_an" = "node:name(.)"!][!//
    [!VAR "_ap" = "num:i(IoHwAbOperationArgumentPosition)"!][!//
    [!IF "not(contains($_picked, concat('|', $_an, '|'))) and $_ap < $_bestPos"!][!//
      [!VAR "_bestPos" = "$_ap"!][!//
      [!VAR "_bestName" = "$_an"!][!//
    [!ENDIF!][!//
  [!ENDLOOP!][!//
  [!VAR "_picked" = "concat($_picked, $_bestName, '|')"!][!//
  IOHWAB_DUMMY_STATEMENT([!"$_bestName"!]);
[!ENDFOR!][!//
  return ReturnValue;    
} /* [!"$_funcName"!]() */ /* PRQA S 2006 */ /* MD_MSR_14.7 */


[!ENDLOOP!][!//
[!ENDSELECT!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDSELECT!][!//

/**********************************************************************************************************************
 *  SENDER/RECEIVER PORTS
 **********************************************************************************************************************/
[!SELECT "as:modconf('IoHwAb')[1]"!][!//
[!LOOP "IoHwAbSRPortPrototype/*"!][!//
[!VAR "_srName" = "node:name(.)"!][!//
[!VAR "_srDir" = "'IOHWAB_RECEIVER'"!][!//
[!IF "node:exists(IoHwAbSRDirection)"!][!VAR "_srDir" = "string(node:value(IoHwAbSRDirection))"!][!ENDIF!][!//
[!IF "$_srDir = 'IOHWAB_RECEIVER'"!][!VAR "_srVerb" = "'Read'"!][!VAR "_srDirLong" = "'Receiver'"!][!ELSE!][!VAR "_srVerb" = "'Write'"!][!VAR "_srDirLong" = "'Sender'"!][!ENDIF!][!//
[!VAR "_tplName" = "'None'"!][!//
[!VAR "_mcalLast" = "''"!][!//
[!IF "node:exists(IoHwAbSRUsedMcalEntity) and string(node:value(IoHwAbSRUsedMcalEntity)) != ''"!][!//
  [!VAR "_mcalRefStr" = "string(node:value(IoHwAbSRUsedMcalEntity))"!][!//
  [!IF "node:refvalid(IoHwAbSRUsedMcalEntity)"!][!//
    [!VAR "_mcalLast" = "node:name(node:ref(IoHwAbSRUsedMcalEntity))"!][!//
  [!ELSE!][!//
    [!VAR "_mcalLast" = "$_mcalRefStr"!][!//
    [!FOR "_s" = "1" TO "20"!][!//
      [!IF "contains($_mcalLast, '/')"!][!//
        [!VAR "_mcalLast" = "substring-after($_mcalLast, '/')"!][!//
      [!ELSE!][!//
        [!BREAK!][!//
      [!ENDIF!][!//
    [!ENDFOR!][!//
  [!ENDIF!][!//
  [!IF "node:exists(IoHwAbSRPortInterfaceRef) and node:refvalid(IoHwAbSRPortInterfaceRef)"!][!//
    [!SELECT "node:ref(IoHwAbSRPortInterfaceRef)"!][!//
      [!IF "node:exists(IoHwAbTemplate) and string(node:value(IoHwAbTemplate)) != 'IoHwAb_Template_None'"!][!//
        [!VAR "_tplName" = "string(node:value(IoHwAbTemplate))"!][!//
      [!ENDIF!][!//
    [!ENDSELECT!][!//
  [!ENDIF!][!//
[!ENDIF!][!//

/**********************************************************************************************************************
 *  [!"$_srName"!]
 **********************************************************************************************************************/
/*! \brief      The method [!"$_srName"!] is a [!"$_srDirLong"!] function.
 *  \retval     E_OK - Successful execution
 *  \retval     E_NOT_OK - An error occured
 **********************************************************************************************************************/
FUNC(void, IOHWAB_CODE) IoHwAb_[!"$_srName"!]_[!"$_srVerb"!](void)
{
/* Used Template: [!"$_tplName"!] */
[!IF "$_tplName = 'IoHwAb_Template_ReadDioChannel'"!][!//
/* Example code:
  *<outParameter> = (IoHwAb_BoolType)Dio_ReadChannel(DioConf_DioPort_[!"$_mcalLast"!]);
*/
[!ELSEIF "$_tplName = 'IoHwAb_Template_WriteDioChannel'"!][!//
/* Example code:
  Dio_WriteChannel(DioConf_DioPort_[!"$_mcalLast"!], (Dio_LevelType)<myValue>);
*/
[!ELSEIF "$_tplName = 'IoHwAb_Template_ReadDioChannelGroup'"!][!//
/* Example code:
  *<outParameter> = (IoHwAb_DiscreteGroupType)Dio_ReadChannelGroup(&DioConf_DioPort_[!"$_mcalLast"!]);
*/
[!ELSEIF "$_tplName = 'IoHwAb_Template_WriteDioChannelGroup'"!][!//
/* Example code:
  Dio_WriteChannelGroup(&DioConf_DioPort_[!"$_mcalLast"!], (Dio_PortLevelType)<myValue>);
*/
[!ELSE!][!//
 /* TODO: Add sender/receiver implementation here. */
[!ENDIF!][!//
   
  return; 
} /* [!"$_srName"!]() */ /* PRQA S 2006 */ /* MD_MSR_14.7 */


[!ENDLOOP!][!//
[!ENDSELECT!][!//

/**********************************************************************************************************************
 *  RUNNABLES
 **********************************************************************************************************************/
[!SELECT "as:modconf('IoHwAb')[1]"!][!//
[!LOOP "IoHwAbRunnable/*"!][!//
[!VAR "_runName" = "node:name(.)"!][!//
[!VAR "_runPeriod" = "num:i(IoHwAbTriggerPeriod)"!][!//
[!VAR "_runTb" = "'msec'"!][!//
[!IF "node:exists(IoHwAbTimebase) and string(node:value(IoHwAbTimebase)) = 'IoHwAbSec'"!][!VAR "_runTb" = "'sec'"!][!ENDIF!][!//

/**********************************************************************************************************************
 *  IoHwAb_[!"$_runName"!]
 **********************************************************************************************************************/
/*! \brief      The method [!"$_runName"!] is a user defined runnable entity function that will be called
 *              every [!"$_runPeriod"!] [!"$_runTb"!] by the RTE.
 *  \retval     void
 **********************************************************************************************************************/
FUNC(void, IOHWAB_APPL_CODE) IoHwAb_[!"$_runName"!](Rte_Instance self) /* PRQA S 0624 */ /* MD_IoHwAb_0624 */
{
 /* TODO: Add runnable implementation here. */
 IOHWAB_DUMMY_STATEMENT(self);
  return;
} /* IoHwAb_[!"$_runName"!]() */ 


[!ENDLOOP!][!//
[!ENDSELECT!][!//

/**********************************************************************************************************************
 *  SCHEDULABLES
 **********************************************************************************************************************/
[!SELECT "as:modconf('IoHwAb')[1]"!][!//
[!LOOP "IoHwAbSchedulable/*"!][!//
[!VAR "_schName" = "node:name(.)"!][!//
[!VAR "_schPeriod" = "num:i(IoHwAbBswTriggerPeriod)"!][!//
[!VAR "_schTb" = "'msec'"!][!//
[!IF "node:exists(IoHwAbBswTimebase) and string(node:value(IoHwAbBswTimebase)) = 'IoHwAbSec'"!][!VAR "_schTb" = "'sec'"!][!ENDIF!][!//

/**********************************************************************************************************************
 *  IoHwAb_MainFunction_[!"$_schName"!]
 **********************************************************************************************************************/
/*! \brief      The method [!"$_schName"!] is a user defined schedulable entity function that will be called
 *              every [!"$_schPeriod"!] [!"$_schTb"!] by the SchM.
 *  \retval     void
 **********************************************************************************************************************/
FUNC(void, IOHWAB_APPL_CODE) IoHwAb_MainFunction_[!"$_schName"!](void)
{
 /* TODO: Add runnable implementation here. */
  return;
} /* IoHwAb_MainFunction_[!"$_schName"!]() */ 


[!ENDLOOP!][!//
[!ENDSELECT!][!//

[!IF "$g_UseVersionInfoApi = 'true'"!][!//
/**********************************************************************************************************************
 * IoHwAb_GetVersionInfo
 **********************************************************************************************************************/
/*! This service returns the version information of this module. */
FUNC(void, IOHWAB_CODE) IoHwAb_GetVersionInfo (P2VAR(Std_VersionInfoType, AUTOMATIC, IOHWAB_APPL_DATA) versionInfo)
{
  Std_ReturnType retVal = E_OK;
  uint8 errorCode = IOHWAB_E_NO_ERROR;
  /* ----- Development Error Checks ------------------------------------- */
  if (IoHwAb_IsDevErrorDetectionOfConfigStruct(IOHWAB_CONFIG_INDEX)) /* PRQA S 2741 2742 */ /* MD_MSR_14.3 */
  {
    /* Check the versionInfo pointer for being a NULL_PTR */
    if (versionInfo == NULL_PTR)
    {
      errorCode = IOHWAB_E_INV_POINTER;
      retVal = E_NOT_OK;
    }
  }
  
  if(retVal == E_OK)
  {
	  /* ----- Implementation ----------------------------------------------- */
	  versionInfo->vendorID         = (IOHWAB_VENDOR_ID);
	  versionInfo->moduleID         = (IOHWAB_MODULE_ID);
	  versionInfo->sw_major_version = (IOHWAB_SW_MAJOR_VERSION);
	  versionInfo->sw_minor_version = (IOHWAB_SW_MINOR_VERSION);
	  versionInfo->sw_patch_version = (IOHWAB_SW_PATCH_VERSION);
  }

  if ((IoHwAb_IsDevErrorReportingOfConfigStruct(IOHWAB_CONFIG_INDEX)) && (retVal != E_OK)) /* PRQA S 2741 2742 */ /* MD_MSR_14.3 */
  {
    IOHWAB_ERRORHOOK(IOHWAB_SID_GET_VERSION_INFO, errorCode);
  }

  return;
} /* IoHwAb_GetVersionInfo() */ /* PRQA S 2006 */ /* MD_MSR_14.7 */
[!ELSE!][!//

/* Hint: IoHwAb_GetVersionInfo() has been removed from the code. Use the configuration switch 'IoHwAbVersionInfoApi'
   to enable it. */
[!ENDIF!][!//


/* Section for deleted/unregonized user blocks: */


#define IOHWAB_STOP_SEC_CODE
#include "MemMap.h" /* PRQA S 5087 */ /* MD_MSR_19.1 */
/**********************************************************************************************************************
 *  END OF FILE: IoHwAb_30.c
 **********************************************************************************************************************/

/**********************************************************************************************************************
MISRA 2012 violations and justifications
*********************************************************************************************************************/

/* module specific MISRA deviations:
    MD_IoHwAb_0624: MISRA rule: Rule8.3
        Reason:     To provide compatibility to the RTE, this typedef has to be used. 
                    The type changes depending if this module in instantiated multiple times or not.
        Risk:       No functional risk.
        Prevention: Not required.
*/
