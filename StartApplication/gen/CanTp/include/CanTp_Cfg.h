/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: CanTp_Cfg.h
 *            Module: CanTp
 *         Generator: AUTOSAR BSW Configurator (EB Template - aligned with GeneratorMsr .jar)
 *********************************************************************************************************************/

#if !defined (CANTP_CFG_H)
# define CANTP_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"
# include "ComStack_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define CANTP_CFG_MAJOR_VERSION                    (7u)
# define CANTP_CFG_MINOR_VERSION                    (0u)

# define CANTP_CHANGE_PARAMETER_API                    STD_OFF
# define CANTP_DEV_ERROR_DETECT                        STD_ON
# define CANTP_DEV_ERROR_REPORT                        STD_ON
# define CANTP_NUM_OF_CHANNELS                         (2u)
# define CANTP_PADDING_BYTE                            ((204u))
# define CANTP_READ_PARAMETER_API                      STD_OFF
# define CANTP_VERSION_INFO_API                        STD_OFF
# define CANTP_SUPPORT_MULTI_PARTITION                 STD_OFF
# define CANTP_PADDING_ACTIVE                          STD_ON
# define CANTP_HAVE_PADDING_BYTE                       STD_ON
# define CANTP_DYNAMIC_CHANNEL_ASSIGNMENT              STD_OFF
# define CANTP_ENABLE_SPLIT_MAIN_FUNCTION              STD_OFF
# define CANTP_OPTIMIZE_SINGLE_RX_BUFFER               STD_OFF
# define CANTP_SUPPORT_STANDARD_ADDRESSING             STD_ON
# define CANTP_SUPPORT_EXTENDED_ADDRESSING             STD_ON
# define CANTP_SUPPORT_MIXED11_ADDRESSING              STD_ON
# define CANTP_SUPPORT_MIXED29_ADDRESSING              STD_ON
# define CANTP_SUPPORT_NORMAL_FIXED_ADDRESSING         STD_ON
# define CANTP_SUPPORT_CUSTOM_ADDRESSING               STD_OFF
# define CANTP_ONLY_NOTIFY_INFORMED_APPL               STD_ON
# define CANTP_RC                                      STD_OFF
# define CANTP_TC                                      STD_OFF
# define CANTP_ENABLE_SYNCHRONOUS_TRANSMIT             STD_OFF
# define CANTP_ENABLE_CONSTANT_BS                      STD_ON
# define CANTP_USE_ONLY_FIRST_FC                       STD_ON
# define CANTP_ENABLE_TRANSMIT_QUEUE                   STD_OFF
# define CANTP_SUPPORT_LONG_FIRST_FRAMES               STD_OFF
# define CANTP_FLEXIBLE_DATA_RATE_SUPPORT              STD_OFF
# define CANTP_REJECT_FC_WITH_RESERVED_ST_MIN          STD_OFF
# define CANTP_ENABLE_DCM_REQUEST_DETECT               STD_OFF
# define CANTP_SAFE_BSW_CHECKS                         STD_ON
# define CANTP_SUPPORTED_LOWER_LAYERS                  CANTP_LOWER_LAYER_CANIF
# define CANTP_GENERIC_CONNECTION_SUPPORT              STD_OFF
# define CANTP_DYN_ID_SUPPORT                          STD_OFF
# define CANTP_ENABLE_NON_STRICT_LENGTH_CHECK          STD_OFF

#endif /* CANTP_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: CanTp_Cfg.h
 *********************************************************************************************************************/
