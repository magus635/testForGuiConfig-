/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: EcuC_Cfg.h
 *            Module: EcuC
 *         Generator: AUTOSAR BSW Configurator (EB Template - audited via davinci-jar-to-eb-template)
 *********************************************************************************************************************/

#if !defined (ECUC_CFG_H)
# define ECUC_CFG_H

/**********************************************************************************************************************
 *  INCLUDES
 *********************************************************************************************************************/
# include "Std_Types.h"

/**********************************************************************************************************************
 *  GLOBAL CONSTANT MACROS
 *********************************************************************************************************************/
# define ECUC_CFG_MAJOR_VERSION                    (8u)
# define ECUC_CFG_MINOR_VERSION                    (0u)

# define ECUC_PDU_ID_TYPE_ENUM                            UINT8
# define ECUC_PDU_LENGTH_TYPE_ENUM                        UINT16
# define ECUC_CPU_TYPE                                    CPU32Bit
# define ECUC_BYTE_ORDER                                  LITTLE_ENDIAN
# define ECUC_BIT_ORDER                                   LSB_to_MSB
# define ECUC_ATOMIC_BIT_ACCESS_IN_BITFIELD               STD_OFF
# define ECUC_ATOMIC_VARIABLE_ACCESS                      Atomic32BitAccess
# define ECUC_SIZE_OF_ENUM                                Size32Bit
# define ECUC_SIZE_OF_INT                                 Size32Bit
# define ECUC_SIZE_OF_ROM_POINTER                         Size32Bit
# define ECUC_SIZE_OF_RAM_POINTER                         Size32Bit
# define ECUC_BIT_FIELD_DATA_TYPE                         INT
# define ECUC_STRUCT_ALIGNMENT                            Auto
# define ECUC_ARRAY_ALIGNMENT                             Auto
# define ECUC_STRUCT_IN_ARRAY_ALIGNMENT                   Auto
# define ECUC_DUMMY_FUNCTION                              STD_OFF
# define ECUC_DUMMY_STATEMENT                             STD_ON
# define ECUC_DUMMY_STATEMENT_KIND                        SelfAssignment
# define ECUC_CONDITIONAL_GENERATING                      STD_ON
# define ECUC_BSW_IMPLEMENTATION_CODE_TYPE                EcuCSourceCode
# define ECUC_USE_STD_RETURN_TYPE_FOR_RTE                 STD_OFF
# define ECUC_ALIGNMENT_FILL_PATTERN                      (0u)
# define ECUC_PBROM_START_ADDRESS                         (0u)
# define ECUC_PBRAM_START_ADDRESS                         (0u)
# define ECUC_PBROM_END_ADDRESS                           (0u)
# define ECUC_PBRAM_END_ADDRESS                           (0u)
# define ECUC_NUM_OF_META_DATA_TYPE                       (0u)
# define ECUC_NUM_OF_CORE_DEFINITION                      (2u)
# define ECUC_NUM_OF_PARTITION                            (2u)
# define ECUC_NUM_OF_PDU                                  (29u)
# define ECUC_NUM_OF_INDIVIDUAL_POST_BUILD_LOADABLE_MODULE (0u)
# define ECUC_NUM_OF_GLOBAL_INITIALIZATION_STRUCTURE      (0u)
# define ECUC_NUM_OF_INIT_FUNCTION                        (41u)

/* Symbolic Name Values */
# define EcuCConf_EcucCoreDefinition_EcucCore0 (0u)
# define EcuCConf_EcucCoreDefinition_EcucCore1 (1u)

#endif /* ECUC_CFG_H */

/**********************************************************************************************************************
 *  END OF FILE: EcuC_Cfg.h
 *********************************************************************************************************************/
