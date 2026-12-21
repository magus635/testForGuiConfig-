[!INCLUDE "LinIf_Csl.m"!][!//
[!CALL "LinIf_InitModel"!][!//
[!CALL "LinIf_FileHeader", "fileName"="'LinIf_Lin.h'"!][!//

#if !defined(LINIF_LIN_H)
#define LINIF_LIN_H

[!LOOP "text:split($g_DrvNamesList, ';')"!][!//
[!IF ". != ''"!][!//
#include "[!"."!].h"
[!ENDIF!][!//
[!ENDLOOP!][!//

#endif /* LINIF_LIN_H */
