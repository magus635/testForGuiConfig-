[!INCLUDE "Dem_Common.m"!][!//
[!CALL "Dem_FileHeader", "fileName"="'Dem_PBcfg.h'"!][!//

#if !defined (DEM_PBCFG_H)
# define DEM_PBCFG_H

/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  Dem_PBDataSwitches  Dem Data Switches  (POST_BUILD)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
#define DEM_PBCONFIG                                                                                STD_OFF  /**< Deactivateable: 'Dem_PBConfig' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define DEM_CFG_LTCONFIGIDXOFPBCONFIG                                                               STD_OFF  /**< Deactivateable: 'Dem_PBConfig.LTConfigIdx' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
#define DEM_CFG_PCCONFIGIDXOFPBCONFIG                                                               STD_OFF  /**< Deactivateable: 'Dem_PBConfig.PCConfigIdx' Reason: 'the module configuration is VARIANT_PRE_COMPILE.' */
/** 
  \}
*/ 

/** 
  \defgroup  Dem_PBIsReducedToDefineDefines  Dem Is Reduced To Define Defines (POST_BUILD)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/ 
#define DEM_CFG_ISDEF_LTCONFIGIDXOFPBCONFIG                                                         STD_OFF
#define DEM_CFG_ISDEF_PCCONFIGIDXOFPBCONFIG                                                         STD_OFF
/** 
  \}
*/ 

/** 
  \defgroup  Dem_PBEqualsAlwaysToDefines  Dem Equals Always To Defines (POST_BUILD)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is contained in the define and its value is available as define.
  \{
*/ 
#define DEM_CFG_EQ2_LTCONFIGIDXOFPBCONFIG                                                           
#define DEM_CFG_EQ2_PCCONFIGIDXOFPBCONFIG                                                           
/** 
  \}
*/ 

/** 
  \defgroup  Dem_PBSymbolicInitializationPointers  Dem Symbolic Initialization Pointers (POST_BUILD)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/ 
/** 
  \}
*/ 

/** 
  \defgroup  Dem_PBInitializationSymbols  Dem Initialization Symbols (POST_BUILD)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/ 
/** 
  \}
*/ 

/** 
  \defgroup  Dem_PBGeneral  Dem General (POST_BUILD)
  \brief  General constant defines not associated with a group of defines.
  \{
*/ 
/** 
  \}
*/ 



/**********************************************************************************************************************
  GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/** 
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to improve readability and simplicity.
  \{
*/ 
/** 
  \defgroup  Dem_PBGetDataMacros  Dem Get Data Macros (POST_BUILD)
  \brief  These macros can be used to read CONST and VAR data.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/** 
  \}
*/ 

/** 
  \defgroup  Dem_PBGetDeduplicatedDataMacros  Dem Get Deduplicated Data Macros (POST_BUILD)
  \brief  These macros can be used to read CONST data elements.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
#define Dem_Cfg_GetLTConfigIdxOfPBConfig()                                                          0u
#define Dem_Cfg_GetPCConfigIdxOfPBConfig()                                                          0u
/** 
  \}
*/ 

/** 
  \defgroup  Dem_PBHasMacros  Dem Has Macros (POST_BUILD)
  \brief  These macros can be used to detect at runtime a deactivated piece of information. TRUE in the configuration variant PRE_COMPILE, TRUE in the configuration variant POST_BUILD for variants which are not postbuild capable.
  \{
*/ 
#define Dem_HasPBConfig()                                                                           (FALSE != FALSE)
#define Dem_Cfg_HasLTConfigIdxOfPBConfig()                                                          (FALSE != FALSE)
#define Dem_Cfg_HasPCConfigIdxOfPBConfig()                                                          (FALSE != FALSE)
/** 
  \}
*/ 

  /* PRQA L:Macros_3453 */
/** 
  \}
*/ 

/**********************************************************************************************************************
  GLOBAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  Dem_PBValueTypes  Dem Value Types (POST_BUILD)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
/**   \brief  value based type definition for Dem_Cfg_LTConfigIdxOfPBConfig */
typedef uint8 Dem_Cfg_LTConfigIdxOfPBConfigType;
/**   \brief  value based type definition for Dem_Cfg_PCConfigIdxOfPBConfig */
typedef uint8 Dem_Cfg_PCConfigIdxOfPBConfigType;
/** 
  \}
*/ 

/** 
  \defgroup  Dem_PBRootValueTypes  Dem Root Value Types (POST_BUILD)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
/**   \brief  type used in Dem_PBConfig */
typedef struct sDem_PBConfigType
{
  uint8 Dem_PBConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
} Dem_PBConfigType;

/** 
  \}
*/ 



/**********************************************************************************************************************
  GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  MODULE GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: MODULE GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: POST_BUILD
  SECTION: GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/

#endif  /* DEM_PBCFG_H */

/**********************************************************************************************************************
  END OF FILE: Dem_PBcfg.h
**********************************************************************************************************************/
