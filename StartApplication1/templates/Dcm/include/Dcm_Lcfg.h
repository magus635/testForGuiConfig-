[!INCLUDE "Dcm_Tables.m"!][!//
[!INCLUDE "Dcm_Types.m"!][!//
[!INCLUDE "Dcm_Interfaces.m"!][!//
/* Dcm link-time type declarations, accessors and service entry points. */
#if !defined(DCM_LCFG_H)
# define DCM_LCFG_H
[!IF "$useDem='true'"!][!//
# include "Dem.h"
# include "Dem_Dcm.h"
[!ENDIF!][!//
[!CALL "DcmVersion", "part"="'LCFG'"!][!//
# if (DCM_AUTHMGR_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiAuthSwitches"!][!//
# endif

[!CALL "Accessors"!][!//
[!CALL "Types"!][!//
[!CALL "ServiceApi"!][!//
[!VAR "emit" = "'extern'"!][!//
[!CALL "AllTables"!][!//

#endif /* DCM_LCFG_H */
