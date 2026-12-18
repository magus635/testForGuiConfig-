[!/* Callbacks refer to resolved Com notifications, not all receive signals. */!][!//
#ifndef RTE_CBK_H
# define RTE_CBK_H
[!IF "has_com = 'true'"!][!//
# include "Com.h"
[!ENDIF!][!//
[!IF "count(com_rx_callbacks/*) > 0"!][!//

# define RTE_START_SEC_CODE
# include "Rte_MemMap.h"
[!LOOP "com_rx_callbacks/*"!][!//
FUNC(void, RTE_CODE) [!"callback_name"!](void);
[!ENDLOOP!][!//
# define RTE_STOP_SEC_CODE
# include "Rte_MemMap.h"
[!ENDIF!][!//
#endif /* RTE_CBK_H */
