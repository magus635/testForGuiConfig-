[!SELECT "as:modconf('vLinkGen')[1]"!][!//
[!VAR "cBE" = "'0'"!][!//
[!VAR "cBO" = "'0'"!][!//
[!VAR "cBHR" = "'0'"!][!//
[!VAR "cZE" = "'0'"!][!//
[!VAR "cZZ" = "'0'"!][!//
[!VAR "cZO" = "'0'"!][!//
[!VAR "cZT" = "'0'"!][!//
[!VAR "cZTH" = "'0'"!][!//
[!VAR "cZHR" = "'0'"!][!//
[!VAR "cZPO" = "'0'"!][!//
[!VAR "cIZ" = "'0'"!][!//
[!VAR "cIO" = "'0'"!][!//
[!VAR "cIT" = "'0'"!][!//
[!VAR "cITH" = "'0'"!][!//
[!VAR "cIHR" = "'0'"!][!//
[!VAR "cIPO" = "'0'"!][!//
[!LOOP "as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*"!][!VAR "gInit" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gStage" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gInit = 'ZERO_INIT' and $gStage = 'EARLY'"!][!VAR "cZE" = "num:i($cZE + 1)"!][!ENDIF!][!IF "$gInit = 'ZERO_INIT' and $gStage = 'ZERO'"!][!VAR "cZZ" = "num:i($cZZ + 1)"!][!ENDIF!][!IF "$gInit = 'ZERO_INIT' and $gStage = 'ONE'"!][!VAR "cZO" = "num:i($cZO + 1)"!][!ENDIF!][!IF "$gInit = 'ZERO_INIT' and $gStage = 'TWO'"!][!VAR "cZT" = "num:i($cZT + 1)"!][!ENDIF!][!IF "$gInit = 'ZERO_INIT' and $gStage = 'THREE'"!][!VAR "cZTH" = "num:i($cZTH + 1)"!][!ENDIF!][!IF "$gInit = 'ZERO_INIT' and $gStage = 'HARD_RESET'"!][!VAR "cZHR" = "num:i($cZHR + 1)"!][!ENDIF!][!IF "$gInit = 'ZERO_INIT' and $gStage = 'POWER_ON'"!][!VAR "cZPO" = "num:i($cZPO + 1)"!][!ENDIF!][!IF "$gInit = 'INIT' and $gStage = 'ZERO'"!][!VAR "cIZ" = "num:i($cIZ + 1)"!][!ENDIF!][!IF "$gInit = 'INIT' and $gStage = 'ONE'"!][!VAR "cIO" = "num:i($cIO + 1)"!][!ENDIF!][!IF "$gInit = 'INIT' and $gStage = 'TWO'"!][!VAR "cIT" = "num:i($cIT + 1)"!][!ENDIF!][!IF "$gInit = 'INIT' and $gStage = 'THREE'"!][!VAR "cITH" = "num:i($cITH + 1)"!][!ENDIF!][!IF "$gInit = 'INIT' and $gStage = 'HARD_RESET'"!][!VAR "cIHR" = "num:i($cIHR + 1)"!][!ENDIF!][!IF "$gInit = 'INIT' and $gStage = 'POWER_ON'"!][!VAR "cIPO" = "num:i($cIPO + 1)"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenMemoryRegion/*/vLinkGenMemoryRegionBlock/*"!][!VAR "bStage" = "node:value(vLinkGenMemoryRegionBlockInitStage)"!][!IF "$bStage = 'EARLY'"!][!VAR "cBE" = "num:i($cBE + 1)"!][!ENDIF!][!IF "$bStage = 'ONE'"!][!VAR "cBO" = "num:i($cBO + 1)"!][!ENDIF!][!IF "$bStage = 'HARD_RESET'"!][!VAR "cBHR" = "num:i($cBHR + 1)"!][!ENDIF!][!ENDLOOP!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: vLinkGen_Cfg.h
 *            Module: vLinkGen
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#ifndef VLINKGEN_CFG_H
# define VLINKGEN_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/

# include "vBrsCfg.h"

/**********************************************************************************************************************
 *  USER CONFIG FILE
 *********************************************************************************************************************/

/* User Config File Start */

/* User Config File End */


/**********************************************************************************************************************
 *  USER CONFIG HEADER FILE
 *********************************************************************************************************************/



/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/

/*! Configuration major version identification. */
# define VLINKGEN_CFG_MAJOR_VERSION                   2u
/*! Configuration minor version identification. */
# define VLINKGEN_CFG_MINOR_VERSION                   19u

[!IF "vLinkGenGeneral/vLinkGen64BitMemoryMode = 'true'"!]#define VLINKGEN_CFG_64BIT_MODE_ENABLED[!ELSE!]/* 64bit support is disabled (#define VLINKGEN_CFG_64BIT_MODE_ENABLED) */[!ENDIF!]

/* Number of entries for different initialization tables */
# define VLINKGEN_CFG_NUM_ZERO_INIT_EARLY_BLOCKS      [!num:i($cBE + 1)!]u 
# define VLINKGEN_CFG_NUM_ZERO_INIT_ONE_BLOCKS        [!num:i($cBO + 1)!]u 
# define VLINKGEN_CFG_NUM_ZERO_INIT_HARD_RESET_BLOCKS [!num:i($cBHR + 1)!]u 
# define VLINKGEN_CFG_NUM_ZERO_INIT_EARLY_GROUPS      [!num:i($cZE + 1)!]u 
# define VLINKGEN_CFG_NUM_ZERO_INIT_ZERO_GROUPS       [!num:i($cZZ + 1)!]u 
# define VLINKGEN_CFG_NUM_ZERO_INIT_ONE_GROUPS        [!num:i($cZO + 1)!]u 
# define VLINKGEN_CFG_NUM_ZERO_INIT_TWO_GROUPS        [!num:i($cZT + 1)!]u 
# define VLINKGEN_CFG_NUM_ZERO_INIT_THREE_GROUPS      [!num:i($cZTH + 1)!]u 
# define VLINKGEN_CFG_NUM_ZERO_INIT_HARD_RESET_GROUPS [!num:i($cZHR + 1)!]u 
# define VLINKGEN_CFG_NUM_ZERO_INIT_POWER_ON_GROUPS   [!num:i($cZPO + 1)!]u 
# define VLINKGEN_CFG_NUM_INIT_ZERO_GROUPS            [!num:i($cIZ + 1)!]u 
# define VLINKGEN_CFG_NUM_INIT_ONE_GROUPS             [!num:i($cIO + 1)!]u 
# define VLINKGEN_CFG_NUM_INIT_TWO_GROUPS             [!num:i($cIT + 1)!]u 
# define VLINKGEN_CFG_NUM_INIT_THREE_GROUPS           [!num:i($cITH + 1)!]u 
# define VLINKGEN_CFG_NUM_INIT_HARD_RESET_GROUPS      [!num:i($cIHR + 1)!]u 
# define VLINKGEN_CFG_NUM_INIT_POWER_ON_GROUPS        [!num:i($cIPO + 1)!]u 

/**********************************************************************************************************************
 *  GLOBAL FUNCTION MACROS
 *********************************************************************************************************************/

#endif /* VLINKGEN_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: vLinkGen_Cfg.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
