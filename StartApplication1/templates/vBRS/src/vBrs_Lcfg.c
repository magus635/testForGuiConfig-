[!SELECT "as:modconf('vBRS')[1]"!][!//
[!VAR "cores" = "num:i(count(as:modconf('EcuC')[1]/EcucHardware/EcucCoreDefinition/*))"!][!//
[!VAR "stackSize" = "node:value(as:modconf('vBaseEnv')[1]/vBaseEnvGeneral/vBaseEnvStartupStackSettings/vBaseEnvStackSize)"!][!//
[!IF "not(string:length($stackSize) > 0)"!][!VAR "stackSize" = "'1024'"!][!ENDIF!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: vBrs_Lcfg.c
 *            Module: vBRS
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#define VBRS_LCFG_SOURCE

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/

#include "vBrs_Lcfg.h"

#if (BRSHW_SOURCECODE_TEMPLATE_VERSION >= 0x0103u)
/*******************************************************************************
 Logical to phyiscal core assingment
*******************************************************************************/
[!LOOP "as:modconf('EcuC')[1]/EcucHardware/EcucCoreDefinition/*"!]extern Brs_AddressOfConstType BRSHW_DEFINE_STARTUP_STACK([!node:value(EcucCoreId)!]);
extern Brs_AddressOfConstType BRSHW_DEFINE_EXCVEC([!node:value(EcucCoreId)!]);
extern Brs_AddressOfConstType BRSHW_DEFINE_INTVEC([!node:value(EcucCoreId)!]);
[!ENDLOOP!]
const uint32 BrsMain_CoreConfig_Size = [!$cores!];

/* See BrsMain_Types.h for declaration of BrsMain_CoreConfig.
   Information is mainly used for StartupStack pointer initialization in StartupCode and
   call of BrsHw_ExceptionTable_Init() in main().
   For MultiCore setups, the information is mainly based on the actual OS configuration */

const brsMain_CoreType BrsMain_CoreConfig[[!$cores!]u] =
{
[!LOOP "as:modconf('EcuC')[1]/EcucHardware/EcucCoreDefinition/*"!]  {
    /* .LogicalCoreId        = */ [!node:value(EcucCoreId)!]u,
    /* .PhysicalCoreId       = */ [!node:value(EcucCoreId)!]u,
    /* .StartupStackEndLabel = */ (Brs_AddressOfConstType)(&BRSHW_DEFINE_STARTUP_STACK([!node:value(EcucCoreId)!])),
    /* .StartupStackSize     = */ [!$stackSize!]u,
    /* .CoreIsAsr            = */ ASR,
    /* .ExcVecLabel          = */ (Brs_AddressOfConstType)(&BRSHW_DEFINE_EXCVEC([!node:value(EcucCoreId)!])),
    /* .IntVecLabel          = */ (Brs_AddressOfConstType)(&BRSHW_DEFINE_INTVEC([!node:value(EcucCoreId)!]))
  }[!IF "num:i(EcucCoreId) = ($cores - 1)"!][!ELSE!],[!ENDIF!]
[!ENDLOOP!]};
#endif /*BRSHW_SOURCECODE_TEMPLATE_VERSION>=0x0103u*/
[!ENDSELECT!][!//
