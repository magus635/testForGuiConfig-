/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_ComM_Type.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Application types header file for SW-C 'ComM'
 *********************************************************************************************************************/

#ifndef RTE_COMM_TYPE_H
# define RTE_COMM_TYPE_H

# ifdef __cplusplus
extern "C" {
# endif

# include "Rte_Type.h"

# ifndef RTE_CORE
#  ifndef COMM_NO_COMMUNICATION
#   define COMM_NO_COMMUNICATION (0U)
#  endif
#  ifndef COMM_SILENT_COMMUNICATION
#   define COMM_SILENT_COMMUNICATION (1U)
#  endif
#  ifndef COMM_FULL_COMMUNICATION
#   define COMM_FULL_COMMUNICATION (2U)
#  endif
#  ifndef FALSE
#   define FALSE (0U)
#  endif
#  ifndef TRUE
#   define TRUE (1U)
#  endif
# endif /* RTE_CORE */

# ifndef RTE_MODETYPE_ComMMode
#  define RTE_MODETYPE_ComMMode
typedef ComMMode_ReferenceType Rte_ModeType_ComMMode;
# endif
# define RTE_MODE_ComM_ComMMode_COMM_NO_COMMUNICATION (0U)
# ifndef RTE_MODE_ComMMode_COMM_NO_COMMUNICATION
#  define RTE_MODE_ComMMode_COMM_NO_COMMUNICATION (0U)
# endif
# define RTE_MODE_ComM_ComMMode_COMM_SILENT_COMMUNICATION (1U)
# ifndef RTE_MODE_ComMMode_COMM_SILENT_COMMUNICATION
#  define RTE_MODE_ComMMode_COMM_SILENT_COMMUNICATION (1U)
# endif
# define RTE_MODE_ComM_ComMMode_COMM_FULL_COMMUNICATION (2U)
# ifndef RTE_MODE_ComMMode_COMM_FULL_COMMUNICATION
#  define RTE_MODE_ComMMode_COMM_FULL_COMMUNICATION (2U)
# endif
# define RTE_TRANSITION_ComM_ComMMode (3U)
# ifndef RTE_TRANSITION_ComMMode
#  define RTE_TRANSITION_ComMMode (3U)
# endif

# ifdef __cplusplus
} /* extern "C" */
# endif

#endif /* RTE_COMM_TYPE_H */
