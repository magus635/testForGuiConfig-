[!INCLUDE "Dem_Common.m"!][!//
[!CALL "Dem_FileHeader", "fileName"="'Dem_Swc.h'"!][!//


/* configuration, interrupt handling and callback headers use different names
 * for the multiple inclusion protection define, shown in this example. The
 * appropriate names for these files can be taken from this list:
 *
 * Dem_Cfg.h:                   DEM_CFG_H
 * Dem_Lcfg.h:                  DEM_LCFG_H
 * Dem_PBcfg.h:                 DEM_PBFG_H
 * Dem_AdditionalIncludeCfg.h:  DEM_ADDITIONALINCLUDECFG_H
 * Dem_Swc.h:                   DEM_SWC_H
 * Dem_Swc_Types.h:             DEM_SWC_TYPES_H
 */
#if !defined (DEM_SWC_H)
# define DEM_SWC_H

[!VAR "_useRte" = "node:exists(DemGeneral/DemUseRte) and node:value(DemGeneral/DemUseRte) = 'true'"!][!//
[!VAR "_masterPart" = "'Invalid_OsApplication'"!][!//
[!IF "node:exists(DemGeneral/DemMasterOsApplicationRef) and node:refvalid(DemGeneral/DemMasterOsApplicationRef)"!][!//
[!VAR "_masterPart" = "node:name(node:ref(DemGeneral/DemMasterOsApplicationRef))"!][!//
[!ENDIF!][!//
[!IF "$_useRte"!][!//
# include "Rte_DemMaster_[!"$_masterPart"!].h"
[!ELSE!][!//
/* RTE is disabled (DEM_CFG_USE_RTE == STD_OFF) */
[!ENDIF!][!//

#endif /* DEM_SWC_H */
