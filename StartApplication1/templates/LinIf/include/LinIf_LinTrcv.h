[!INCLUDE "LinIf_Csl.m"!][!//
[!CALL "LinIf_InitModel"!][!//
[!CALL "LinIf_FileHeader", "fileName"="'LinIf_LinTrcv.h'"!][!//

#if !defined(LINIF_LINTRCV_H)
#define LINIF_LINTRCV_H

[!IF "$g_TrcvSupported = 'true'"!][!//
[!LOOP "text:split($g_TrcvList, ';')"!][!//
[!IF ". != ''"!][!//
#include "[!"text:split(., ':')[2]"!].h"
[!ENDIF!][!//
[!ENDLOOP!][!//

[!ENDIF!][!//

#endif /* LINIF_LINTRCV_H */
