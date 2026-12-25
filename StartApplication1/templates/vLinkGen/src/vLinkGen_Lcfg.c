[!SELECT "as:modconf('vLinkGen')[1]"!][!//
[!VAR "regionDb" = "''"!][!//
[!LOOP "as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenMemoryRegion/*"!][!VAR "ecc" = "node:value(node:ref(vLinkGenMemoryRegionHwRegion)/vBaseEnvHwRegionEccAlignment)"!][!VAR "regionDb" = "concat($regionDb, node:name(.), ';', $ecc, '|')"!][!ENDLOOP!][!//
[!VAR "db" = "''"!][!//
[!LOOP "as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*"!][!VAR "core" = "node:value(vLinkGenVarGroupInitCore)"!][!IF "not(string:length($core) > 0)"!][!VAR "core" = "'0'"!][!ENDIF!][!VAR "refPath" = "node:value(vLinkGenVarGroupRegion)"!][!VAR "prev" = "''"!][!VAR "last" = "''"!][!LOOP "string:split($refPath, '/')"!][!VAR "prev" = "$last"!][!VAR "last" = "."!][!ENDLOOP!][!VAR "ecc" = "''"!][!LOOP "string:split($regionDb, '|')"!][!IF "string:starts-with(., concat($prev, ';'))"!][!VAR "ecc" = "string:substring-after(., ';')"!][!ENDIF!][!ENDLOOP!][!IF "not(string:length($ecc) > 0)"!][!VAR "ecc" = "'4'"!][!ENDIF!][!LOOP "vLinkGenVarSectionGroup/*"!][!VAR "db" = "concat($db, node:name(.), ';', $core, ';', $ecc, ';', node:value(vLinkGenVarSectionGroupInit), ';', node:value(vLinkGenVarSectionGroupInitStage), '|')"!][!ENDLOOP!][!ENDLOOP!][!//
[!VAR "blockDb" = "''"!][!//
[!LOOP "as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenMemoryRegion/*"!][!VAR "recc" = "node:value(node:ref(vLinkGenMemoryRegionHwRegion)/vBaseEnvHwRegionEccAlignment)"!][!IF "not(string:length($recc) > 0)"!][!VAR "recc" = "'4'"!][!ENDIF!][!LOOP "vLinkGenMemoryRegionBlock/*"!][!VAR "bCore" = "node:value(vLinkGenMemoryRegionBlockCore)"!][!IF "not(string:length($bCore) > 0)"!][!VAR "bCore" = "'0'"!][!ENDIF!][!VAR "blockDb" = "concat($blockDb, node:name(.), ';', node:value(vLinkGenMemoryRegionBlockInitStage), ';', $bCore, ';', node:value(vLinkGenMemoryRegionBlockAddress), ';', node:value(vLinkGenMemoryRegionBlockSize), ';', $recc, ';|')"!][!ENDLOOP!][!ENDLOOP!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: vLinkGen_Lcfg.c
 *            Module: vLinkGen
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#define VLINKGEN_LCFG_SOURCE

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/

#include "vLinkGen_Lcfg.h"

/**********************************************************************************************************************
 *  LOCAL CONSTANT MACROS
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  LOCAL FUNCTION MACROS
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  LOCAL DATA TYPES AND STRUCTURES
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  LOCAL DATA PROTOTYPES
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  GLOBAL DATA
 *********************************************************************************************************************/

/* Memory region blocks to be initialized with zeros in stage Early */
const vLinkGen_MemArea vLinkGen_ZeroInit_Early_Blocks[VLINKGEN_CFG_NUM_ZERO_INIT_EARLY_BLOCKS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenMemoryRegion/*/vLinkGenMemoryRegionBlock/*)"!][!VAR "bStage" = "node:value(vLinkGenMemoryRegionBlockInitStage)"!][!IF "$bStage = 'EARLY'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "bMeta" = "''"!][!LOOP "string:split($blockDb, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "bMeta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "r1" = "string:substring-after($bMeta, ';')"!][!VAR "bCore" = "string:substring-before($r1, ';')"!][!VAR "r2" = "string:substring-after($r1, ';')"!][!VAR "bAddr" = "string:substring-before($r2, ';')"!][!VAR "r3" = "string:substring-after($r2, ';')"!][!VAR "bSize" = "string:substring-before($r3, ';')"!][!VAR "r4" = "string:substring-after($r3, ';')"!][!VAR "bEcc" = "string:substring-before($r4, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)[!$bAddr!], 
     /*  .End  */ (uint32)([!$bAddr!] + [!$bSize!]), 
     /*  .Core  */ [!$bCore!]u, 
     /*  .Alignment  */ [!$bEcc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Memory region blocks to be initialized with zeros in stage One */
const vLinkGen_MemArea vLinkGen_ZeroInit_One_Blocks[VLINKGEN_CFG_NUM_ZERO_INIT_ONE_BLOCKS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenMemoryRegion/*/vLinkGenMemoryRegionBlock/*)"!][!VAR "bStage" = "node:value(vLinkGenMemoryRegionBlockInitStage)"!][!IF "$bStage = 'ONE'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "bMeta" = "''"!][!LOOP "string:split($blockDb, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "bMeta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "r1" = "string:substring-after($bMeta, ';')"!][!VAR "bCore" = "string:substring-before($r1, ';')"!][!VAR "r2" = "string:substring-after($r1, ';')"!][!VAR "bAddr" = "string:substring-before($r2, ';')"!][!VAR "r3" = "string:substring-after($r2, ';')"!][!VAR "bSize" = "string:substring-before($r3, ';')"!][!VAR "r4" = "string:substring-after($r3, ';')"!][!VAR "bEcc" = "string:substring-before($r4, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)[!$bAddr!], 
     /*  .End  */ (uint32)([!$bAddr!] + [!$bSize!]), 
     /*  .Core  */ [!$bCore!]u, 
     /*  .Alignment  */ [!$bEcc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Memory region blocks to be initialized with zeros in stage HardReset */
const vLinkGen_MemArea vLinkGen_ZeroInit_HardReset_Blocks[VLINKGEN_CFG_NUM_ZERO_INIT_HARD_RESET_BLOCKS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenMemoryRegion/*/vLinkGenMemoryRegionBlock/*)"!][!VAR "bStage" = "node:value(vLinkGenMemoryRegionBlockInitStage)"!][!IF "$bStage = 'HARD_RESET'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "bMeta" = "''"!][!LOOP "string:split($blockDb, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "bMeta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "r1" = "string:substring-after($bMeta, ';')"!][!VAR "bCore" = "string:substring-before($r1, ';')"!][!VAR "r2" = "string:substring-after($r1, ';')"!][!VAR "bAddr" = "string:substring-before($r2, ';')"!][!VAR "r3" = "string:substring-after($r2, ';')"!][!VAR "bSize" = "string:substring-before($r3, ';')"!][!VAR "r4" = "string:substring-after($r3, ';')"!][!VAR "bEcc" = "string:substring-before($r4, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)[!$bAddr!], 
     /*  .End  */ (uint32)([!$bAddr!] + [!$bSize!]), 
     /*  .Core  */ [!$bCore!]u, 
     /*  .Alignment  */ [!$bEcc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with zeros in stage Early */
const vLinkGen_MemArea vLinkGen_ZeroInit_Early_Groups[VLINKGEN_CFG_NUM_ZERO_INIT_EARLY_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'ZERO_INIT' and $gSt = 'EARLY'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with zeros in stage Zero */
const vLinkGen_MemArea vLinkGen_ZeroInit_Zero_Groups[VLINKGEN_CFG_NUM_ZERO_INIT_ZERO_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'ZERO_INIT' and $gSt = 'ZERO'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with zeros in stage One */
const vLinkGen_MemArea vLinkGen_ZeroInit_One_Groups[VLINKGEN_CFG_NUM_ZERO_INIT_ONE_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'ZERO_INIT' and $gSt = 'ONE'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with zeros in stage Two */
const vLinkGen_MemArea vLinkGen_ZeroInit_Two_Groups[VLINKGEN_CFG_NUM_ZERO_INIT_TWO_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'ZERO_INIT' and $gSt = 'TWO'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with zeros in stage Three */
const vLinkGen_MemArea vLinkGen_ZeroInit_Three_Groups[VLINKGEN_CFG_NUM_ZERO_INIT_THREE_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'ZERO_INIT' and $gSt = 'THREE'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with zeros in stage HardReset */
const vLinkGen_MemArea vLinkGen_ZeroInit_HardReset_Groups[VLINKGEN_CFG_NUM_ZERO_INIT_HARD_RESET_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'ZERO_INIT' and $gSt = 'HARD_RESET'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with zeros in stage PowerOn */
const vLinkGen_MemArea vLinkGen_ZeroInit_PowerOn_Groups[VLINKGEN_CFG_NUM_ZERO_INIT_POWER_ON_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'ZERO_INIT' and $gSt = 'POWER_ON'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with concrete data in stage Zero */
const vLinkGen_RamMemArea vLinkGen_Init_Zero_Groups[VLINKGEN_CFG_NUM_INIT_ZERO_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'INIT' and $gSt = 'ZERO'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Romstart  */ (uint32)_[!$sgName!]_ROM_START, 
     /*  .Romend  */ (uint32)_[!$sgName!]_ROM_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with concrete data in stage One */
const vLinkGen_RamMemArea vLinkGen_Init_One_Groups[VLINKGEN_CFG_NUM_INIT_ONE_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'INIT' and $gSt = 'ONE'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Romstart  */ (uint32)_[!$sgName!]_ROM_START, 
     /*  .Romend  */ (uint32)_[!$sgName!]_ROM_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with concrete data in stage Two */
const vLinkGen_RamMemArea vLinkGen_Init_Two_Groups[VLINKGEN_CFG_NUM_INIT_TWO_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'INIT' and $gSt = 'TWO'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Romstart  */ (uint32)_[!$sgName!]_ROM_START, 
     /*  .Romend  */ (uint32)_[!$sgName!]_ROM_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with concrete data in stage Three */
const vLinkGen_RamMemArea vLinkGen_Init_Three_Groups[VLINKGEN_CFG_NUM_INIT_THREE_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'INIT' and $gSt = 'THREE'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Romstart  */ (uint32)_[!$sgName!]_ROM_START, 
     /*  .Romend  */ (uint32)_[!$sgName!]_ROM_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with concrete data in stage HardReset */
const vLinkGen_RamMemArea vLinkGen_Init_HardReset_Groups[VLINKGEN_CFG_NUM_INIT_HARD_RESET_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'INIT' and $gSt = 'HARD_RESET'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Romstart  */ (uint32)_[!$sgName!]_ROM_START, 
     /*  .Romend  */ (uint32)_[!$sgName!]_ROM_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Section groups to be initialized with concrete data in stage PowerOn */
const vLinkGen_RamMemArea vLinkGen_Init_PowerOn_Groups[VLINKGEN_CFG_NUM_INIT_POWER_ON_GROUPS] =
{
[!VAR "tblN" = "''"!][!LOOP "node:order(as:modconf('vLinkGen')[1]/vLinkGenMemLayout/vLinkGenLogicalVarGroup/*/vLinkGenVarSectionGroup/*)"!][!VAR "gIf" = "node:value(vLinkGenVarSectionGroupInit)"!][!VAR "gSt" = "node:value(vLinkGenVarSectionGroupInitStage)"!][!IF "$gIf = 'INIT' and $gSt = 'POWER_ON'"!][!VAR "tblN" = "concat($tblN, node:name(.), '|')"!][!ENDIF!][!ENDLOOP!][!//
[!LOOP "string:split($tblN, '|')"!][!IF "string:length(.) > 0"!][!VAR "sgName" = "."!][!VAR "meta" = "''"!][!LOOP "string:split($db, '|')"!][!IF "string:starts-with(., concat($sgName, ';'))"!][!VAR "meta" = "string:substring-after(., concat($sgName, ';'))"!][!ENDIF!][!ENDLOOP!][!VAR "core" = "string:substring-before($meta, ';')"!][!VAR "rest" = "string:substring-after($meta, ';')"!][!VAR "ecc" = "string:substring-before($rest, ';')"!]  { /*  [!$sgName!]  */ 
     /*  .Start  */ (uint32)_[!$sgName!]_START, 
     /*  .End  */ (uint32)_[!$sgName!]_LIMIT, 
     /*  .Romstart  */ (uint32)_[!$sgName!]_ROM_START, 
     /*  .Romend  */ (uint32)_[!$sgName!]_ROM_LIMIT, 
     /*  .Core  */ [!$core!]u, 
     /*  .Alignment  */ [!$ecc!]u
  }, 
[!ENDIF!][!ENDLOOP!]  {
    0u, 
    0u, 
    0u, 
    0u, 
    0u, 
    0u
  }
};

/* Memory region blocks to be initialized with zeros in stage Early */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_Early_BlocksSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_EARLY_BLOCKS, 
  vLinkGen_ZeroInit_Early_Blocks
};

/* Memory region blocks to be initialized with zeros in stage One */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_One_BlocksSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_ONE_BLOCKS, 
  vLinkGen_ZeroInit_One_Blocks
};

/* Memory region blocks to be initialized with zeros in stage HardReset */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_HardReset_BlocksSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_HARD_RESET_BLOCKS, 
  vLinkGen_ZeroInit_HardReset_Blocks
};

/* Section groups to be initialized with zeros in stage Early */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_Early_GroupsSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_EARLY_GROUPS, 
  vLinkGen_ZeroInit_Early_Groups
};

/* Section groups to be initialized with zeros in stage Zero */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_Zero_GroupsSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_ZERO_GROUPS, 
  vLinkGen_ZeroInit_Zero_Groups
};

/* Section groups to be initialized with zeros in stage One */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_One_GroupsSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_ONE_GROUPS, 
  vLinkGen_ZeroInit_One_Groups
};

/* Section groups to be initialized with zeros in stage Two */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_Two_GroupsSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_TWO_GROUPS, 
  vLinkGen_ZeroInit_Two_Groups
};

/* Section groups to be initialized with zeros in stage Three */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_Three_GroupsSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_THREE_GROUPS, 
  vLinkGen_ZeroInit_Three_Groups
};

/* Section groups to be initialized with zeros in stage HardReset */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_HardReset_GroupsSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_HARD_RESET_GROUPS, 
  vLinkGen_ZeroInit_HardReset_Groups
};

/* Section groups to be initialized with zeros in stage PowerOn */
const vLinkGen_MemAreaSet vLinkGen_ZeroInit_PowerOn_GroupsSet =
{
  VLINKGEN_CFG_NUM_ZERO_INIT_POWER_ON_GROUPS, 
  vLinkGen_ZeroInit_PowerOn_Groups
};

/* Section groups to be initialized with concrete data in stage Zero */
const vLinkGen_RamMemAreaSet vLinkGen_Init_Zero_GroupsSet =
{
  VLINKGEN_CFG_NUM_INIT_ZERO_GROUPS, 
  vLinkGen_Init_Zero_Groups
};

/* Section groups to be initialized with concrete data in stage One */
const vLinkGen_RamMemAreaSet vLinkGen_Init_One_GroupsSet =
{
  VLINKGEN_CFG_NUM_INIT_ONE_GROUPS, 
  vLinkGen_Init_One_Groups
};

/* Section groups to be initialized with concrete data in stage Two */
const vLinkGen_RamMemAreaSet vLinkGen_Init_Two_GroupsSet =
{
  VLINKGEN_CFG_NUM_INIT_TWO_GROUPS, 
  vLinkGen_Init_Two_Groups
};

/* Section groups to be initialized with concrete data in stage Three */
const vLinkGen_RamMemAreaSet vLinkGen_Init_Three_GroupsSet =
{
  VLINKGEN_CFG_NUM_INIT_THREE_GROUPS, 
  vLinkGen_Init_Three_Groups
};

/* Section groups to be initialized with concrete data in stage HardReset */
const vLinkGen_RamMemAreaSet vLinkGen_Init_HardReset_GroupsSet =
{
  VLINKGEN_CFG_NUM_INIT_HARD_RESET_GROUPS, 
  vLinkGen_Init_HardReset_Groups
};

/* Section groups to be initialized with concrete data in stage PowerOn */
const vLinkGen_RamMemAreaSet vLinkGen_Init_PowerOn_GroupsSet =
{
  VLINKGEN_CFG_NUM_INIT_POWER_ON_GROUPS, 
  vLinkGen_Init_PowerOn_Groups
};

/**********************************************************************************************************************
 *  LOCAL FUNCTION PROTOTYPES
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  LOCAL FUNCTIONS
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  GLOBAL FUNCTIONS
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *  END OF FILE: vLinkGen_Lcfg.c
 *********************************************************************************************************************/
[!ENDSELECT!][!//
