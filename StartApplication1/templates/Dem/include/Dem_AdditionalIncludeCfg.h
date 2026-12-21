[!INCLUDE "Dem_Common.m"!][!//
[!CALL "Dem_FileHeader", "fileName"="'Dem_AdditionalIncludeCfg.h'", "withBeta"="'false'"!][!//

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
#if !defined (DEM_ADDITIONALINCLUDECFG_H)
# define DEM_ADDITIONALINCLUDECFG_H

/* -----------------------------------------------------------------------------
  &&&~ Additional Include Files
 ----------------------------------------------------------------------------- */
[!IF "count(DemGeneral/DemHeaderFileInclusion/*) > 0"!][!//
[!LOOP "DemGeneral/DemHeaderFileInclusion/*"!][!//
[!VAR "_hdr" = "string(node:value(.))"!][!//
[!IF "$_hdr != ''"!][!//
#include "[!"$_hdr"!]"
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
/*  - nothing configured -  */
[!ENDIF!][!//

#endif /* DEM_ADDITIONALINCLUDECFG_H */
