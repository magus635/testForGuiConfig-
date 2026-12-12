/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *             File:  Rte_Dcm_Type.h
 *        Generator:  AUTOSAR BSW Configurator (Model-Driven RTE/SchM Phase 1)
 *      Description:  Application types header file for SW-C 'Dcm'
 *********************************************************************************************************************/

#ifndef RTE_DCM_TYPE_H
# define RTE_DCM_TYPE_H

# ifdef __cplusplus
extern "C" {
# endif

# include "Rte_Type.h"

# ifndef RTE_CORE
#  ifndef DCM_ENUM_DEFAULT_SESSION
#   define DCM_ENUM_DEFAULT_SESSION (1U)
#  endif
#  ifndef DCM_ENUM_EXTENDED_SESSION
#   define DCM_ENUM_EXTENDED_SESSION (3U)
#  endif
#  ifndef DCM_OBD_ON_CAN
#   define DCM_OBD_ON_CAN (0U)
#  endif
#  ifndef DCM_OBD_ON_FLEXRAY
#   define DCM_OBD_ON_FLEXRAY (1U)
#  endif
#  ifndef DCM_OBD_ON_IP
#   define DCM_OBD_ON_IP (2U)
#  endif
#  ifndef DCM_UDS_ON_CAN
#   define DCM_UDS_ON_CAN (3U)
#  endif
#  ifndef DCM_UDS_ON_FLEXRAY
#   define DCM_UDS_ON_FLEXRAY (4U)
#  endif
#  ifndef DCM_UDS_ON_IP
#   define DCM_UDS_ON_IP (5U)
#  endif
#  ifndef DCM_NO_ACTIVE_PROTOCOL
#   define DCM_NO_ACTIVE_PROTOCOL (12U)
#  endif
#  ifndef DCM_SUPPLIER_1
#   define DCM_SUPPLIER_1 (240U)
#  endif
#  ifndef DCM_SUPPLIER_2
#   define DCM_SUPPLIER_2 (241U)
#  endif
#  ifndef DCM_SUPPLIER_3
#   define DCM_SUPPLIER_3 (242U)
#  endif
#  ifndef DCM_SUPPLIER_4
#   define DCM_SUPPLIER_4 (243U)
#  endif
#  ifndef DCM_SUPPLIER_5
#   define DCM_SUPPLIER_5 (244U)
#  endif
#  ifndef DCM_SUPPLIER_6
#   define DCM_SUPPLIER_6 (245U)
#  endif
#  ifndef DCM_SUPPLIER_7
#   define DCM_SUPPLIER_7 (246U)
#  endif
#  ifndef DCM_SUPPLIER_8
#   define DCM_SUPPLIER_8 (247U)
#  endif
#  ifndef DCM_SUPPLIER_9
#   define DCM_SUPPLIER_9 (248U)
#  endif
#  ifndef DCM_SUPPLIER_10
#   define DCM_SUPPLIER_10 (249U)
#  endif
#  ifndef DCM_SUPPLIER_11
#   define DCM_SUPPLIER_11 (250U)
#  endif
#  ifndef DCM_SUPPLIER_12
#   define DCM_SUPPLIER_12 (251U)
#  endif
#  ifndef DCM_SUPPLIER_13
#   define DCM_SUPPLIER_13 (252U)
#  endif
#  ifndef DCM_SUPPLIER_14
#   define DCM_SUPPLIER_14 (253U)
#  endif
#  ifndef DCM_SUPPLIER_15
#   define DCM_SUPPLIER_15 (254U)
#  endif
#  ifndef DCM_DEFAULT_SESSION
#   define DCM_DEFAULT_SESSION (1U)
#  endif
#  ifndef DCM_EXTENDED_DIAGNOSTIC_SESSION
#   define DCM_EXTENDED_DIAGNOSTIC_SESSION (3U)
#  endif
#  ifndef FALSE
#   define FALSE (0U)
#  endif
#  ifndef TRUE
#   define TRUE (1U)
#  endif
#  ifndef DCM_REQ_KIND_NONE
#   define DCM_REQ_KIND_NONE (0U)
#  endif
#  ifndef DCM_REQ_KIND_EXTERNAL
#   define DCM_REQ_KIND_EXTERNAL (1U)
#  endif
#  ifndef DCM_REQ_KIND_ROE
#   define DCM_REQ_KIND_ROE (2U)
#  endif
# endif /* RTE_CORE */

# ifndef RTE_MODETYPE_DcmDiagnosticSessionControl
#  define RTE_MODETYPE_DcmDiagnosticSessionControl
typedef Dcm_DiagnosticSessionControlType Rte_ModeType_DcmDiagnosticSessionControl;
# endif
# define RTE_MODE_Dcm_DiagnosticSessionControlType_DEFAULT_SESSION (1U)
# ifndef RTE_MODE_DcmDiagnosticSessionControl_DEFAULT_SESSION
#  define RTE_MODE_DcmDiagnosticSessionControl_DEFAULT_SESSION (1U)
# endif
# define RTE_MODE_Dcm_DiagnosticSessionControlType_EXTENDED_SESSION (3U)
# ifndef RTE_MODE_DcmDiagnosticSessionControl_EXTENDED_SESSION
#  define RTE_MODE_DcmDiagnosticSessionControl_EXTENDED_SESSION (3U)
# endif
# define RTE_TRANSITION_Dcm_DiagnosticSessionControlType (255U)
# ifndef RTE_TRANSITION_DcmDiagnosticSessionControl
#  define RTE_TRANSITION_DcmDiagnosticSessionControl (255U)
# endif

# ifdef __cplusplus
} /* extern "C" */
# endif

#endif /* RTE_DCM_TYPE_H */
