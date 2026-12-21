[!SELECT "as:modconf('IpBase')[1]"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: IpBase_Cfg.h
 *            Module: IpBase
 *         Generator: AUTOSAR BSW Configurator (EB Template - aligned with SysService_IpBase 4.02.00)
 *
 *********************************************************************************************************************/

#if !defined (IPBASE_CFG_H)
# define IPBASE_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define IPBASE_DEV_ERROR_REPORT                          [!IF "node:exists(IpBaseGeneral/IpBaseDevErrorReport)"!][!IF "IpBaseGeneral/IpBaseDevErrorReport = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define IPBASE_ENABLE_INLINE_FUNCTIONS                   [!IF "node:exists(IpBaseGeneral/IpBaseEnableInlineFunctions)"!][!IF "IpBaseGeneral/IpBaseEnableInlineFunctions = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_ON[!ENDIF!]
# define IPBASE_ENABLE_ONE_STEP_CHECKSUM_COPY             [!IF "node:exists(IpBaseGeneral/IpBaseOneStepChecksumCopy)"!][!IF "IpBaseGeneral/IpBaseOneStepChecksumCopy = 'true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ELSE!]STD_OFF[!ENDIF!]
# define IPBASE_CHECKSUM_DATA_POINTER_TYPE                [!IF "node:exists(IpBaseGeneral/IpBaseSizeOfRamPointer)"!][!"string(IpBaseGeneral/IpBaseSizeOfRamPointer)"!][!ELSE!]uint32[!ENDIF!]


# if !defined (IPBASE_LOCAL)
#  define IPBASE_LOCAL                                    static
# endif
# if !defined (IPBASE_LOCAL_INLINE)
#  if IPBASE_ENABLE_INLINE_FUNCTIONS == STD_ON
#   define IPBASE_LOCAL_INLINE                            LOCAL_INLINE
#  else
#   define IPBASE_LOCAL_INLINE
#  endif
# endif

#endif
  /* IPBASE_CFG_H */
/**********************************************************************************************************************
 *  END OF FILE: IpBase_Cfg.h
 *********************************************************************************************************************/
[!ENDSELECT!][!//
