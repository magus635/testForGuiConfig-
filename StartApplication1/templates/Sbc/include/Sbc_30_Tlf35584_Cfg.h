[!SELECT "as:modconf('Sbc')[1]"!][!//
[!INCLUDE "Sbc_30_Tlf35584_Common.m"!][!//
/**********************************************************************************************************************
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------
 *              File: Sbc_30_Tlf35584_Cfg.h
 *            Module: Sbc
 *         Generator: AUTOSAR BSW Configurator (EB Template)
 *********************************************************************************************************************/

#if !defined (SBC_30_TLF35584_CFG_H)
# define SBC_30_TLF35584_CFG_H
/**********************************************************************************************************************
  INCLUDES
**********************************************************************************************************************/
#include "Sbc_30_Tlf35584_Types.h"
[!IF "$useSpi = 'true'"!][!//
#include "Spi.h"
[!ENDIF!][!//
[!IF "$useDio = 'true'"!][!//
#include "Dio.h"
[!ENDIF!][!//
[!IF "$useI2c = 'true'"!][!//
#include "I2c.h"
[!ENDIF!][!//

/**********************************************************************************************************************
  GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
#ifndef SBC_30_TLF35584_USE_DUMMY_STATEMENT
#define SBC_30_TLF35584_USE_DUMMY_STATEMENT [!IF "$dummyKind = 'None'"!]STD_OFF[!ELSE!]STD_ON[!ENDIF!] /* [!"$dummyKindOrigin"!] */
#endif
#ifndef SBC_30_TLF35584_DUMMY_STATEMENT
[!IF "$dummyKind = 'SelfAssignment'"!][!//
#define SBC_30_TLF35584_DUMMY_STATEMENT(v) (v)=(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* [!"$dummyKindOrigin"!] */
[!ELSEIF "$dummyKind = 'CastToVoid'"!][!//
#define SBC_30_TLF35584_DUMMY_STATEMENT(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* [!"$dummyKindOrigin"!] */
[!ELSE!][!//
#define SBC_30_TLF35584_DUMMY_STATEMENT(v) /* [!"$dummyKindOrigin"!] */
[!ENDIF!][!//
#endif
#ifndef SBC_30_TLF35584_DUMMY_STATEMENT_CONST
[!IF "$dummyKind = 'None'"!][!//
#define SBC_30_TLF35584_DUMMY_STATEMENT_CONST(v) /* [!"$dummyKindOrigin"!] */
[!ELSE!][!//
#define SBC_30_TLF35584_DUMMY_STATEMENT_CONST(v) (void)(v) /* PRQA S 3453 */ /* MD_MSR_FctLikeMacro */  /* [!"$dummyKindOrigin"!] */
[!ENDIF!][!//
#endif
#ifndef SBC_30_TLF35584_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define SBC_30_TLF35584_ATOMIC_BIT_ACCESS_IN_BITFIELD [!"$atomicBitAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicBitAccessInBitfield */
#endif
#ifndef SBC_30_TLF35584_ATOMIC_VARIABLE_ACCESS
#define SBC_30_TLF35584_ATOMIC_VARIABLE_ACCESS [!"$atomicVarAccess"!] /* /MICROSAR/EcuC/EcucGeneral/AtomicVariableAccess */
#endif
#ifndef SBC_30_TLF35584_PROCESSOR_TONGXIN_THA6206
#define SBC_30_TLF35584_PROCESSOR_TONGXIN_THA6206
#endif
#ifndef SBC_30_TLF35584_COMP_LLVMHIGHTEC
#define SBC_30_TLF35584_COMP_LLVMHIGHTEC
#endif
#ifndef SBC_30_TLF35584_GEN_GENERATOR_MSR
#define SBC_30_TLF35584_GEN_GENERATOR_MSR
#endif
#ifndef SBC_30_TLF35584_CPUTYPE_BITORDER_LSB2MSB
[!IF "$bitOrder = 'MSB_to_LSB'"!][!//
#define SBC_30_TLF35584_CPUTYPE_BITORDER_MSB2LSB /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
[!ELSE!][!//
#define SBC_30_TLF35584_CPUTYPE_BITORDER_LSB2MSB /* /MICROSAR/vSet/vSetPlatform/vSetBitOrder */
[!ENDIF!][!//
#endif
#ifndef SBC_30_TLF35584_CONFIGURATION_VARIANT_PRECOMPILE
#define SBC_30_TLF35584_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef SBC_30_TLF35584_CONFIGURATION_VARIANT_LINKTIME
#define SBC_30_TLF35584_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef SBC_30_TLF35584_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define SBC_30_TLF35584_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef SBC_30_TLF35584_CONFIGURATION_VARIANT
#define SBC_30_TLF35584_CONFIGURATION_VARIANT SBC_30_TLF35584_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef SBC_30_TLF35584_POSTBUILD_VARIANT_SUPPORT
#define SBC_30_TLF35584_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif


/*! \brief Version defines that are used to check the compatibility of the generated data */
#define SBC_30_TLF35584_CFG_BASE_COMPAT_VERSION   0x0102u
#define SBC_30_TLF35584_CFG_HW_COMPAT_VERSION     0x0153u



/*! \brief Enables / disables development error detection */
#define SBC_30_TLF35584_DEV_ERROR_DETECT          [!"$devErrorDetect"!]

/*! \brief Enables / disables development error reporting: enabled whenever error detection is configured */
#define SBC_30_TLF35584_DEV_ERROR_REPORT          [!"$devErrorReport"!]

/* ! \brief Enables / disables get version info API */
#define SBC_30_TLF35584_VERSION_INFO_API          [!"$versionInfoApi"!]

/*! \brief Specifies whether to use the single instance API */
#define SBC_30_TLF35584_SINGLE_INSTANCE_API       [!"$singleInstanceApi"!]

/*! \brief Specifies the number of SBC instances */
#define SBC_30_TLF35584_NUMBER_OF_DEVICES         [!"$numDevices"!]u

/*! \brief Specifies the maximum number of used CanTrcv devices */
#define SBC_30_TLF35584_MAX_NUMBER_OF_CANTRCV     [!"$maxCanTrcv"!]u

/*! \brief Specifies the maximum number of used LinTrcv devices */
#define SBC_30_TLF35584_MAX_NUMBER_OF_LINTRCV     [!"$maxLinTrcv"!]u

/*! \brief Specifies the maximum number of used Wdg devices */
#define SBC_30_TLF35584_MAX_NUMBER_OF_WDG         [!"$maxWdg"!]u

/*! \brief Specifies whether the POR Wakeup Src is configured */
#define SBC_30_TLF35584_POR_NOTIFICATION          [!"$swPorNotification"!]

/*! \brief Specifies whether the watchdog supports Off Mode */
#define SBC_30_TLF35584_WDG_OFF_MODE_ALLOWED      STD_ON

/*! \brief Specifies whether the watchdog supports Slow Mode */
#define SBC_30_TLF35584_WDG_SLOW_MODE_ALLOWED     STD_ON

/*! \brief Specifies whether the watchdog sets mode after trigger */
#define SBC_30_TLF35584_WDG_MODE_CHANGE_ASYNC     STD_OFF

/*! \brief Specifies whether the SBC driver needs an initial trigger from watchdog driver: e.g. when SBC needs a watchdog trigger to leave init mode or to set watchdog default mode. */
#define SBC_30_TLF35584_WDG_INITIAL_TRIGGER       STD_OFF

/*! \brief Specifies whether the SBC driver needs a trigger from watchdog driver: e.g. when SBC needs a watchdog trigger after mode change. */
#define SBC_30_TLF35584_WDG_MODE_CHANGE_TRIGGER   STD_ON

/*! \brief Specifies whether the partial networking configuration is verified after write */
#define SBC_30_TLF35584_VERIFY_PN_DATA   		   STD_OFF

/*! \brief Specifies whether the SBC driver controls the device via SPI or I2C. */
#define SBC_30_TLF35584_INTERFACE_[!"$connIf"!]

[!LOOP "SbcDevice/*"!][!//
#define SbcConf_SbcDevice_[!"@name"!] ([!"num:i(SbcDeviceId)"!]u)
[!ENDLOOP!][!//
[!LOOP "SbcDevice/*"!][!//
[!LOOP "SbcWatchdogPeripheral/*"!][!//
#define SbcConf_SbcWatchdogPeripheral_[!"@name"!] ([!"num:i(SbcWatchdogPeripheralId)"!]u)
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!LOOP "SbcDevice/*"!][!//
[!LOOP "SbcCanTrcvPeripheral/*"!][!//
#define SbcConf_SbcCanTrcvPeripheral_[!"@name"!] ([!"num:i(SbcCanTrcvPeripheralId)"!]u)
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!LOOP "SbcDevice/*"!][!//
[!LOOP "SbcLinTrcvPeripheral/*"!][!//
#define SbcConf_SbcLinTrcvPeripheral_[!"@name"!] ([!"num:i(SbcLinTrcvPeripheralId)"!]u)
[!ENDLOOP!][!//
[!ENDLOOP!][!//

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL CONSTANT MACROS
**********************************************************************************************************************/
/** 
  \defgroup  Sbc_30_Tlf35584PCDataSwitches  Sbc_30_Tlf35584 Data Switches  (PRE_COMPILE)
  \brief  These defines are used to deactivate data and their processing.
  \{
*/ 
#define SBC_30_TLF35584_CANTRCVCONFIG                                                               [!"$swCanTrcv"!]
#define SBC_30_TLF35584_CANTRCVACTIVEMODEVALOFCANTRCVCONFIG                                         [!"$swCanTrcv"!]
#define SBC_30_TLF35584_CANTRCVPNCONFIGIDXOFCANTRCVCONFIG                                           [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_CANTRCVPNCONFIGUSEDOFCANTRCVCONFIG                                          [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_CANTRCVPNCONFIG                                                             [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_BAUDRATEOFCANTRCVPNCONFIG                                                   [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_CANTRCVPNCONFIGDATAENDIDXOFCANTRCVPNCONFIG                                  [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_CANTRCVPNCONFIGDATALENGTHOFCANTRCVPNCONFIG                                  [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_CANTRCVPNCONFIGDATASTARTIDXOFCANTRCVPNCONFIG                                [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_ISEXTIDOFCANTRCVPNCONFIG                                                    [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_PNENABLEDOFCANTRCVPNCONFIG                                                  [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_PNFRAMECANDLCOFCANTRCVPNCONFIG                                              [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_PNFRAMECANIDMASKOFCANTRCVPNCONFIG                                           [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_PNFRAMECANIDOFCANTRCVPNCONFIG                                               [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_CANTRCVPNCONFIGDATA                                                         [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_DATAOFCANTRCVPNCONFIGDATA                                                   [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_CANTRCVPNLLCONFIG                                                           [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_DATARATEREGOFCANTRCVPNLLCONFIG                                              [!"$swCanTrcvPn"!]
#define SBC_30_TLF35584_DEVICECONFIGURATION                                                         STD_ON
#define SBC_30_TLF35584_CANTRCVCONFIGENDIDXOFDEVICECONFIGURATION                                    [!"$swCanTrcv"!]
#define SBC_30_TLF35584_CANTRCVCONFIGSTARTIDXOFDEVICECONFIGURATION                                  [!"$swCanTrcv"!]
#define SBC_30_TLF35584_CANTRCVCONFIGUSEDOFDEVICECONFIGURATION                                      [!"$swCanTrcv"!]
#define SBC_30_TLF35584_CTRLLOOPMAXCYCLESOFDEVICECONFIGURATION                                      STD_ON
#define SBC_30_TLF35584_NUMBEROFCANTRCVOFDEVICECONFIGURATION                                        STD_ON
#define SBC_30_TLF35584_NUMBEROFLINTRCVOFDEVICECONFIGURATION                                        STD_ON
#define SBC_30_TLF35584_NUMBEROFWDGOFDEVICECONFIGURATION                                            STD_ON
#define SBC_30_TLF35584_WAITLOOPCYCLESOFDEVICECONFIGURATION                                         [!"$swWaitLoop"!]
#define SBC_30_TLF35584_WDGCONFIGENDIDXOFDEVICECONFIGURATION                                        [!"$swWdg"!]
#define SBC_30_TLF35584_WDGCONFIGSTARTIDXOFDEVICECONFIGURATION                                      [!"$swWdg"!]
#define SBC_30_TLF35584_WDGCONFIGUSEDOFDEVICECONFIGURATION                                          [!"$swWdg"!]
#define SBC_30_TLF35584_WUSRCPOROFDEVICECONFIGURATION                                               STD_ON
[!IF "$hasDioChl = 'true'"!][!//
#define SBC_30_TLF35584_DIOCHANNEL                                                                  STD_ON
[!LOOP "text:split($dioChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define SBC_30_TLF35584_SBCDIOCHL_[!"text:toupper(.)"!]OFDIOCHANNEL                                 STD_ON
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define SBC_30_TLF35584_FINALMAGICNUMBER                                                            STD_OFF  /**< Deactivateable: 'Sbc_30_Tlf35584_FinalMagicNumber' Reason: 'the module configuration does not support flashing of data.' */
#define SBC_30_TLF35584_INITCONFIG                                                                  STD_ON
#define SBC_30_TLF35584_SYSPCFG1OFINITCONFIG                                                        STD_ON
#define SBC_30_TLF35584_INITDATAHASHCODE                                                            STD_OFF  /**< Deactivateable: 'Sbc_30_Tlf35584_InitDataHashCode' Reason: 'the module configuration does not support flashing of data.' */
[!IF "$hasSpiChl = 'true'"!][!//
#define SBC_30_TLF35584_SPICHANNEL                                                                  STD_ON
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define SBC_30_TLF35584_SBCSPICHL_[!"text:toupper(.)"!]OFSPICHANNEL                                 STD_ON
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
#define SBC_30_TLF35584_SPISEQUENCE                                                                 STD_ON
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define SBC_30_TLF35584_SBCSPISEQ_[!"text:toupper(.)"!]OFSPISEQUENCE                                STD_ON
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define SBC_30_TLF35584_SUPPLYCONFIG                                                                STD_ON
#define SBC_30_TLF35584_DEVCTRLNORMALOFSUPPLYCONFIG                                                 STD_ON
#define SBC_30_TLF35584_DEVCTRLSTANDBYOFSUPPLYCONFIG                                                STD_ON
#define SBC_30_TLF35584_SYSPCFG0NORMALOFSUPPLYCONFIG                                                STD_ON
#define SBC_30_TLF35584_SYSPCFG0SLEEPOFSUPPLYCONFIG                                                 STD_ON
#define SBC_30_TLF35584_SYSPCFG0STANDBYOFSUPPLYCONFIG                                               STD_ON
#define SBC_30_TLF35584_WDGCONFIG                                                                   [!"$swWdg"!]
#define SBC_30_TLF35584_FWDCFGFASTOFWDGCONFIG                                                       [!"$swFwdWdg"!]
#define SBC_30_TLF35584_FWDCFGSLOWOFWDGCONFIG                                                       [!"$swFwdWdg"!]
#define SBC_30_TLF35584_WDCFG0OFWDGCONFIG                                                           [!"$swWdg"!]
#define SBC_30_TLF35584_WDCFG1OFWDGCONFIG                                                           [!"$swWdg"!]
#define SBC_30_TLF35584_WDGINITMODEOFWDGCONFIG                                                      [!"$swWdg"!]
#define SBC_30_TLF35584_WWDCFG0FASTOFWDGCONFIG                                                      [!"$swWwdWdg"!]
#define SBC_30_TLF35584_WWDCFG0SLOWOFWDGCONFIG                                                      [!"$swWwdWdg"!]
#define SBC_30_TLF35584_WWDCFG1FASTOFWDGCONFIG                                                      [!"$swWwdWdg"!]
#define SBC_30_TLF35584_WWDCFG1SLOWOFWDGCONFIG                                                      [!"$swWwdWdg"!]
#define SBC_30_TLF35584_PCCONFIG                                                                    STD_ON
[!IF "$hasCanTrcv = 'true'"!][!//
#define SBC_30_TLF35584_CANTRCVCONFIGOFPCCONFIG                                                     STD_ON
[!ENDIF!][!//
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define SBC_30_TLF35584_CANTRCVPNCONFIGOFPCCONFIG                                                   STD_ON
#define SBC_30_TLF35584_CANTRCVPNCONFIGDATAOFPCCONFIG                                               STD_ON
#define SBC_30_TLF35584_CANTRCVPNLLCONFIGOFPCCONFIG                                                 STD_ON
[!ENDIF!][!//
#define SBC_30_TLF35584_DEVICECONFIGURATIONOFPCCONFIG                                               STD_ON
[!IF "$hasDioChl = 'true'"!][!//
#define SBC_30_TLF35584_DIOCHANNELOFPCCONFIG                                                        STD_ON
[!ENDIF!][!//
#define SBC_30_TLF35584_FINALMAGICNUMBEROFPCCONFIG                                                  STD_OFF
#define SBC_30_TLF35584_INITCONFIGOFPCCONFIG                                                        STD_ON
#define SBC_30_TLF35584_INITDATAHASHCODEOFPCCONFIG                                                  STD_OFF
[!IF "$hasSpiChl = 'true'"!][!//
#define SBC_30_TLF35584_SPICHANNELOFPCCONFIG                                                        STD_ON
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
#define SBC_30_TLF35584_SPISEQUENCEOFPCCONFIG                                                       STD_ON
[!ENDIF!][!//
#define SBC_30_TLF35584_SUPPLYCONFIGOFPCCONFIG                                                      STD_ON
#define SBC_30_TLF35584_WDGCONFIGOFPCCONFIG                                                         [!"$swWdg"!]
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCNoReferenceDefines  Sbc_30_Tlf35584 No Reference Defines (PRE_COMPILE)
  \brief  These defines are used to indicate unused indexes in data relations.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
#define SBC_30_TLF35584_NO_CANTRCVCONFIGENDIDXOFDEVICECONFIGURATION                                 255u
#define SBC_30_TLF35584_NO_CANTRCVCONFIGSTARTIDXOFDEVICECONFIGURATION                               255u
[!ENDIF!][!//
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define SBC_30_TLF35584_NO_CANTRCVPNCONFIGIDXOFCANTRCVCONFIG                                        255u
[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
#define SBC_30_TLF35584_NO_WDGCONFIGENDIDXOFDEVICECONFIGURATION                                     255u
#define SBC_30_TLF35584_NO_WDGCONFIGSTARTIDXOFDEVICECONFIGURATION                                   255u
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCIsReducedToDefineDefines  Sbc_30_Tlf35584 Is Reduced To Define Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define is STD_ON else STD_OFF.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_CANTRCVACTIVEMODEVALOFCANTRCVCONFIG                                   STD_OFF
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_CANTRCVPNCONFIGIDXOFCANTRCVCONFIG                                     STD_OFF
#define SBC_30_TLF35584_ISDEF_CANTRCVPNCONFIGUSEDOFCANTRCVCONFIG                                    STD_OFF
#define SBC_30_TLF35584_ISDEF_BAUDRATEOFCANTRCVPNCONFIG                                             STD_OFF
#define SBC_30_TLF35584_ISDEF_CANTRCVPNCONFIGDATAENDIDXOFCANTRCVPNCONFIG                            STD_OFF
#define SBC_30_TLF35584_ISDEF_CANTRCVPNCONFIGDATALENGTHOFCANTRCVPNCONFIG                            STD_OFF
#define SBC_30_TLF35584_ISDEF_CANTRCVPNCONFIGDATASTARTIDXOFCANTRCVPNCONFIG                          STD_OFF
#define SBC_30_TLF35584_ISDEF_ISEXTIDOFCANTRCVPNCONFIG                                              STD_OFF
#define SBC_30_TLF35584_ISDEF_PNENABLEDOFCANTRCVPNCONFIG                                            STD_OFF
#define SBC_30_TLF35584_ISDEF_PNFRAMECANDLCOFCANTRCVPNCONFIG                                        STD_OFF
#define SBC_30_TLF35584_ISDEF_PNFRAMECANIDMASKOFCANTRCVPNCONFIG                                     STD_OFF
#define SBC_30_TLF35584_ISDEF_PNFRAMECANIDOFCANTRCVPNCONFIG                                         STD_OFF
#define SBC_30_TLF35584_ISDEF_DATAOFCANTRCVPNCONFIGDATA                                             STD_OFF
#define SBC_30_TLF35584_ISDEF_DATARATEREGOFCANTRCVPNLLCONFIG                                        STD_OFF
[!ENDIF!][!//
#define SBC_30_TLF35584_ISDEF_CANTRCVCONFIGENDIDXOFDEVICECONFIGURATION                              STD_OFF
#define SBC_30_TLF35584_ISDEF_CANTRCVCONFIGSTARTIDXOFDEVICECONFIGURATION                            STD_OFF
#define SBC_30_TLF35584_ISDEF_CANTRCVCONFIGUSEDOFDEVICECONFIGURATION                                STD_OFF
[!ENDIF!][!//
#define SBC_30_TLF35584_ISDEF_CTRLLOOPMAXCYCLESOFDEVICECONFIGURATION                                STD_OFF
#define SBC_30_TLF35584_ISDEF_NUMBEROFCANTRCVOFDEVICECONFIGURATION                                  STD_OFF
#define SBC_30_TLF35584_ISDEF_NUMBEROFLINTRCVOFDEVICECONFIGURATION                                  STD_OFF
#define SBC_30_TLF35584_ISDEF_NUMBEROFWDGOFDEVICECONFIGURATION                                      STD_OFF
[!IF "$useDio = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_WAITLOOPCYCLESOFDEVICECONFIGURATION                                   STD_OFF
[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_WDGCONFIGENDIDXOFDEVICECONFIGURATION                                  STD_OFF
#define SBC_30_TLF35584_ISDEF_WDGCONFIGSTARTIDXOFDEVICECONFIGURATION                                STD_OFF
#define SBC_30_TLF35584_ISDEF_WDGCONFIGUSEDOFDEVICECONFIGURATION                                    STD_OFF
[!ENDIF!][!//
#define SBC_30_TLF35584_ISDEF_WUSRCPOROFDEVICECONFIGURATION                                         STD_OFF
[!IF "$hasDioChl = 'true'"!][!//
[!LOOP "text:split($dioChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define SBC_30_TLF35584_ISDEF_SBCDIOCHL_[!"text:toupper(.)"!]OFDIOCHANNEL                           STD_OFF
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define SBC_30_TLF35584_ISDEF_SYSPCFG1OFINITCONFIG                                                  STD_OFF
[!IF "$hasSpiChl = 'true'"!][!//
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define SBC_30_TLF35584_ISDEF_SBCSPICHL_[!"text:toupper(.)"!]OFSPICHANNEL                           STD_OFF
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define SBC_30_TLF35584_ISDEF_SBCSPISEQ_[!"text:toupper(.)"!]OFSPISEQUENCE                          STD_OFF
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define SBC_30_TLF35584_ISDEF_DEVCTRLNORMALOFSUPPLYCONFIG                                           STD_OFF
#define SBC_30_TLF35584_ISDEF_DEVCTRLSTANDBYOFSUPPLYCONFIG                                          STD_OFF
#define SBC_30_TLF35584_ISDEF_SYSPCFG0NORMALOFSUPPLYCONFIG                                          STD_OFF
#define SBC_30_TLF35584_ISDEF_SYSPCFG0SLEEPOFSUPPLYCONFIG                                           STD_OFF
#define SBC_30_TLF35584_ISDEF_SYSPCFG0STANDBYOFSUPPLYCONFIG                                         STD_OFF
[!IF "$hasWdg = 'true'"!][!//
[!IF "$hasFwdWdg = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_FWDCFGFASTOFWDGCONFIG                                                 STD_OFF
#define SBC_30_TLF35584_ISDEF_FWDCFGSLOWOFWDGCONFIG                                                 STD_OFF
[!ENDIF!][!//
#define SBC_30_TLF35584_ISDEF_WDCFG0OFWDGCONFIG                                                     STD_OFF
#define SBC_30_TLF35584_ISDEF_WDCFG1OFWDGCONFIG                                                     STD_OFF
#define SBC_30_TLF35584_ISDEF_WDGINITMODEOFWDGCONFIG                                                STD_OFF
[!IF "$hasWwdWdg = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_WWDCFG0FASTOFWDGCONFIG                                                STD_OFF
#define SBC_30_TLF35584_ISDEF_WWDCFG0SLOWOFWDGCONFIG                                                STD_OFF
#define SBC_30_TLF35584_ISDEF_WWDCFG1FASTOFWDGCONFIG                                                STD_OFF
#define SBC_30_TLF35584_ISDEF_WWDCFG1SLOWOFWDGCONFIG                                                STD_OFF
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$hasCanTrcv = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_CANTRCVCONFIGOFPCCONFIG                                               STD_ON
[!ENDIF!][!//
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_CANTRCVPNCONFIGOFPCCONFIG                                             STD_ON
#define SBC_30_TLF35584_ISDEF_CANTRCVPNCONFIGDATAOFPCCONFIG                                         STD_ON
#define SBC_30_TLF35584_ISDEF_CANTRCVPNLLCONFIGOFPCCONFIG                                           STD_ON
[!ENDIF!][!//
#define SBC_30_TLF35584_ISDEF_DEVICECONFIGURATIONOFPCCONFIG                                         STD_ON
[!IF "$hasDioChl = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_DIOCHANNELOFPCCONFIG                                                  STD_ON
[!ENDIF!][!//
#define SBC_30_TLF35584_ISDEF_INITCONFIGOFPCCONFIG                                                  STD_ON
[!IF "$hasSpiChl = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_SPICHANNELOFPCCONFIG                                                  STD_ON
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_SPISEQUENCEOFPCCONFIG                                                 STD_ON
[!ENDIF!][!//
#define SBC_30_TLF35584_ISDEF_SUPPLYCONFIGOFPCCONFIG                                                STD_ON
[!IF "$hasWdg = 'true'"!][!//
#define SBC_30_TLF35584_ISDEF_WDGCONFIGOFPCCONFIG                                                   STD_ON
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCEqualsAlwaysToDefines  Sbc_30_Tlf35584 Equals Always To Defines (PRE_COMPILE)
  \brief  If all values in a CONST array or an element in a CONST array of structs are equal, the define contains the always equals value.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_CANTRCVACTIVEMODEVALOFCANTRCVCONFIG                                     
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_CANTRCVPNCONFIGIDXOFCANTRCVCONFIG                                       
#define SBC_30_TLF35584_EQ2_CANTRCVPNCONFIGUSEDOFCANTRCVCONFIG                                      
#define SBC_30_TLF35584_EQ2_BAUDRATEOFCANTRCVPNCONFIG                                               
#define SBC_30_TLF35584_EQ2_CANTRCVPNCONFIGDATAENDIDXOFCANTRCVPNCONFIG                              
#define SBC_30_TLF35584_EQ2_CANTRCVPNCONFIGDATALENGTHOFCANTRCVPNCONFIG                              
#define SBC_30_TLF35584_EQ2_CANTRCVPNCONFIGDATASTARTIDXOFCANTRCVPNCONFIG                            
#define SBC_30_TLF35584_EQ2_ISEXTIDOFCANTRCVPNCONFIG                                                
#define SBC_30_TLF35584_EQ2_PNENABLEDOFCANTRCVPNCONFIG                                              
#define SBC_30_TLF35584_EQ2_PNFRAMECANDLCOFCANTRCVPNCONFIG                                          
#define SBC_30_TLF35584_EQ2_PNFRAMECANIDMASKOFCANTRCVPNCONFIG                                       
#define SBC_30_TLF35584_EQ2_PNFRAMECANIDOFCANTRCVPNCONFIG                                           
#define SBC_30_TLF35584_EQ2_DATAOFCANTRCVPNCONFIGDATA                                               
#define SBC_30_TLF35584_EQ2_DATARATEREGOFCANTRCVPNLLCONFIG                                          
[!ENDIF!][!//
#define SBC_30_TLF35584_EQ2_CANTRCVCONFIGENDIDXOFDEVICECONFIGURATION                                
#define SBC_30_TLF35584_EQ2_CANTRCVCONFIGSTARTIDXOFDEVICECONFIGURATION                              
#define SBC_30_TLF35584_EQ2_CANTRCVCONFIGUSEDOFDEVICECONFIGURATION                                  
[!ENDIF!][!//
#define SBC_30_TLF35584_EQ2_CTRLLOOPMAXCYCLESOFDEVICECONFIGURATION                                  
#define SBC_30_TLF35584_EQ2_NUMBEROFCANTRCVOFDEVICECONFIGURATION                                    
#define SBC_30_TLF35584_EQ2_NUMBEROFLINTRCVOFDEVICECONFIGURATION                                    
#define SBC_30_TLF35584_EQ2_NUMBEROFWDGOFDEVICECONFIGURATION                                        
[!IF "$useDio = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_WAITLOOPCYCLESOFDEVICECONFIGURATION                                     
[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_WDGCONFIGENDIDXOFDEVICECONFIGURATION                                    
#define SBC_30_TLF35584_EQ2_WDGCONFIGSTARTIDXOFDEVICECONFIGURATION                                  
#define SBC_30_TLF35584_EQ2_WDGCONFIGUSEDOFDEVICECONFIGURATION                                      
[!ENDIF!][!//
#define SBC_30_TLF35584_EQ2_WUSRCPOROFDEVICECONFIGURATION                                           
[!IF "$hasDioChl = 'true'"!][!//
[!LOOP "text:split($dioChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define SBC_30_TLF35584_EQ2_SBCDIOCHL_[!"text:toupper(.)"!]OFDIOCHANNEL                             
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define SBC_30_TLF35584_EQ2_SYSPCFG1OFINITCONFIG                                                    
[!IF "$hasSpiChl = 'true'"!][!//
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define SBC_30_TLF35584_EQ2_SBCSPICHL_[!"text:toupper(.)"!]OFSPICHANNEL                             
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define SBC_30_TLF35584_EQ2_SBCSPISEQ_[!"text:toupper(.)"!]OFSPISEQUENCE                            
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define SBC_30_TLF35584_EQ2_DEVCTRLNORMALOFSUPPLYCONFIG                                             
#define SBC_30_TLF35584_EQ2_DEVCTRLSTANDBYOFSUPPLYCONFIG                                            
#define SBC_30_TLF35584_EQ2_SYSPCFG0NORMALOFSUPPLYCONFIG                                            
#define SBC_30_TLF35584_EQ2_SYSPCFG0SLEEPOFSUPPLYCONFIG                                             
#define SBC_30_TLF35584_EQ2_SYSPCFG0STANDBYOFSUPPLYCONFIG                                           
[!IF "$hasWdg = 'true'"!][!//
[!IF "$hasFwdWdg = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_FWDCFGFASTOFWDGCONFIG                                                   
#define SBC_30_TLF35584_EQ2_FWDCFGSLOWOFWDGCONFIG                                                   
[!ENDIF!][!//
#define SBC_30_TLF35584_EQ2_WDCFG0OFWDGCONFIG                                                       
#define SBC_30_TLF35584_EQ2_WDCFG1OFWDGCONFIG                                                       
#define SBC_30_TLF35584_EQ2_WDGINITMODEOFWDGCONFIG                                                  
[!IF "$hasWwdWdg = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_WWDCFG0FASTOFWDGCONFIG                                                  
#define SBC_30_TLF35584_EQ2_WWDCFG0SLOWOFWDGCONFIG                                                  
#define SBC_30_TLF35584_EQ2_WWDCFG1FASTOFWDGCONFIG                                                  
#define SBC_30_TLF35584_EQ2_WWDCFG1SLOWOFWDGCONFIG                                                  
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$hasCanTrcv = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_CANTRCVCONFIGOFPCCONFIG                                                 Sbc_30_Tlf35584_CanTrcvConfig
[!ENDIF!][!//
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_CANTRCVPNCONFIGOFPCCONFIG                                               Sbc_30_Tlf35584_CanTrcvPnConfig
#define SBC_30_TLF35584_EQ2_CANTRCVPNCONFIGDATAOFPCCONFIG                                           Sbc_30_Tlf35584_CanTrcvPnConfigData
#define SBC_30_TLF35584_EQ2_CANTRCVPNLLCONFIGOFPCCONFIG                                             Sbc_30_Tlf35584_CanTrcvPnLlConfig
[!ENDIF!][!//
#define SBC_30_TLF35584_EQ2_DEVICECONFIGURATIONOFPCCONFIG                                           Sbc_30_Tlf35584_DeviceConfiguration
[!IF "$hasDioChl = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_DIOCHANNELOFPCCONFIG                                                    Sbc_30_Tlf35584_DioChannel
[!ENDIF!][!//
#define SBC_30_TLF35584_EQ2_INITCONFIGOFPCCONFIG                                                    Sbc_30_Tlf35584_InitConfig
[!IF "$hasSpiChl = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_SPICHANNELOFPCCONFIG                                                    Sbc_30_Tlf35584_SpiChannel
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_SPISEQUENCEOFPCCONFIG                                                   Sbc_30_Tlf35584_SpiSequence
[!ENDIF!][!//
#define SBC_30_TLF35584_EQ2_SUPPLYCONFIGOFPCCONFIG                                                  Sbc_30_Tlf35584_SupplyConfig
[!IF "$hasWdg = 'true'"!][!//
#define SBC_30_TLF35584_EQ2_WDGCONFIGOFPCCONFIG                                                     Sbc_30_Tlf35584_WdgConfig
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCSymbolicInitializationPointers  Sbc_30_Tlf35584 Symbolic Initialization Pointers (PRE_COMPILE)
  \brief  Symbolic initialization pointers to be used in the call of a preinit or init function.
  \{
*/ 
#define Sbc_30_Tlf35584_Config_Ptr                                                                  NULL_PTR  /**< symbolic identifier which shall be used to initialize 'Sbc_30_Tlf35584' */
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCInitializationSymbols  Sbc_30_Tlf35584 Initialization Symbols (PRE_COMPILE)
  \brief  Symbolic initialization pointers which may be used in the call of a preinit or init function. Please note, that the defined value can be a 'NULL_PTR' and the address operator is not usable.
  \{
*/ 
#define Sbc_30_Tlf35584_Config                                                                      NULL_PTR  /**< symbolic identifier which could be used to initialize 'Sbc_30_Tlf35584 */
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCGeneral  Sbc_30_Tlf35584 General (PRE_COMPILE)
  \brief  General constant defines not associated with a group of defines.
  \{
*/ 
#define SBC_30_TLF35584_CHECK_INIT_POINTER                                                          STD_OFF  /**< STD_ON if the init pointer shall not be used as NULL_PTR and a check shall validate this. */
#define SBC_30_TLF35584_FINAL_MAGIC_NUMBER                                                          0xFF1Eu  /**< the precompile constant to validate the size of the initialization structure at initialization time of Sbc_30_Tlf35584 */
#define SBC_30_TLF35584_INDIVIDUAL_POSTBUILD                                                        STD_OFF  /**< the precompile constant to check, that the module is individual postbuildable. The module 'Sbc_30_Tlf35584' is not configured to be postbuild capable. */
#define SBC_30_TLF35584_INIT_DATA                                                                   SBC_30_TLF35584_CONST  /**< CompilerMemClassDefine for the initialization data. */
#define SBC_30_TLF35584_INIT_DATA_HASH_CODE                                                         -1443657596  /**< the precompile constant to validate the initialization structure at initialization time of Sbc_30_Tlf35584 with a hashcode. The seed value is '0xFF1Eu' */
#define SBC_30_TLF35584_USE_ECUM_BSW_ERROR_HOOK                                                     STD_OFF  /**< STD_ON if the EcuM_BswErrorHook shall be called in the ConfigPtr check. */
#define SBC_30_TLF35584_USE_INIT_POINTER                                                            STD_OFF  /**< STD_ON if the init pointer Sbc_30_Tlf35584 shall be used. */
/** 
  \}
*/ 



/**********************************************************************************************************************
  GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/** 
  \defgroup  DataAccessMacros  Data Access Macros
  \brief  generated data access macros to abstract the generated data from the code to read and write CONST or VAR data.
  \{
*/ 
  /* PRQA S 3453 Macros_3453 */  /* MD_MSR_FctLikeMacro */
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION MACROS
**********************************************************************************************************************/
/** 
  \defgroup  Sbc_30_Tlf35584PCGetConstantDuplicatedRootDataMacros  Sbc_30_Tlf35584 Get Constant Duplicated Root Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated by constance root data elements.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
#define Sbc_30_Tlf35584_GetCanTrcvConfigOfPCConfig()                                                Sbc_30_Tlf35584_CanTrcvConfig  /**< the pointer to Sbc_30_Tlf35584_CanTrcvConfig */
[!ENDIF!][!//
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()                                              Sbc_30_Tlf35584_CanTrcvPnConfig  /**< the pointer to Sbc_30_Tlf35584_CanTrcvPnConfig */
#define Sbc_30_Tlf35584_GetCanTrcvPnConfigDataOfPCConfig()                                          Sbc_30_Tlf35584_CanTrcvPnConfigData  /**< the pointer to Sbc_30_Tlf35584_CanTrcvPnConfigData */
#define Sbc_30_Tlf35584_GetCanTrcvPnLlConfigOfPCConfig()                                            Sbc_30_Tlf35584_CanTrcvPnLlConfig  /**< the pointer to Sbc_30_Tlf35584_CanTrcvPnLlConfig */
[!ENDIF!][!//
#define Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()                                          Sbc_30_Tlf35584_DeviceConfiguration  /**< the pointer to Sbc_30_Tlf35584_DeviceConfiguration */
[!IF "$hasDioChl = 'true'"!][!//
#define Sbc_30_Tlf35584_GetDioChannelOfPCConfig()                                                   Sbc_30_Tlf35584_DioChannel  /**< the pointer to Sbc_30_Tlf35584_DioChannel */
[!ENDIF!][!//
#define Sbc_30_Tlf35584_GetInitConfigOfPCConfig()                                                   Sbc_30_Tlf35584_InitConfig  /**< the pointer to Sbc_30_Tlf35584_InitConfig */
[!IF "$hasSpiChl = 'true'"!][!//
#define Sbc_30_Tlf35584_GetSpiChannelOfPCConfig()                                                   Sbc_30_Tlf35584_SpiChannel  /**< the pointer to Sbc_30_Tlf35584_SpiChannel */
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
#define Sbc_30_Tlf35584_GetSpiSequenceOfPCConfig()                                                  Sbc_30_Tlf35584_SpiSequence  /**< the pointer to Sbc_30_Tlf35584_SpiSequence */
[!ENDIF!][!//
#define Sbc_30_Tlf35584_GetSupplyConfigOfPCConfig()                                                 Sbc_30_Tlf35584_SupplyConfig  /**< the pointer to Sbc_30_Tlf35584_SupplyConfig */
[!IF "$hasWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()                                                    Sbc_30_Tlf35584_WdgConfig  /**< the pointer to Sbc_30_Tlf35584_WdgConfig */
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCGetDataMacros  Sbc_30_Tlf35584 Get Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read CONST and VAR data.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
#define Sbc_30_Tlf35584_GetCanTrcvActiveModeValOfCanTrcvConfig(Index)                               (Sbc_30_Tlf35584_GetCanTrcvConfigOfPCConfig()[(Index)].CanTrcvActiveModeValOfCanTrcvConfig)
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define Sbc_30_Tlf35584_GetCanTrcvPnConfigIdxOfCanTrcvConfig(Index)                                 (Sbc_30_Tlf35584_GetCanTrcvConfigOfPCConfig()[(Index)].CanTrcvPnConfigIdxOfCanTrcvConfig)
#define Sbc_30_Tlf35584_GetBaudRateOfCanTrcvPnConfig(Index)                                         (Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()[(Index)].BaudRateOfCanTrcvPnConfig)
#define Sbc_30_Tlf35584_GetCanTrcvPnConfigDataEndIdxOfCanTrcvPnConfig(Index)                        (Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()[(Index)].CanTrcvPnConfigDataEndIdxOfCanTrcvPnConfig)
#define Sbc_30_Tlf35584_GetCanTrcvPnConfigDataLengthOfCanTrcvPnConfig(Index)                        (Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()[(Index)].CanTrcvPnConfigDataLengthOfCanTrcvPnConfig)
#define Sbc_30_Tlf35584_GetCanTrcvPnConfigDataStartIdxOfCanTrcvPnConfig(Index)                      (Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()[(Index)].CanTrcvPnConfigDataStartIdxOfCanTrcvPnConfig)
#define Sbc_30_Tlf35584_IsIsExtIdOfCanTrcvPnConfig(Index)                                           ((Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()[(Index)].IsExtIdOfCanTrcvPnConfig) != FALSE)
#define Sbc_30_Tlf35584_IsPnEnabledOfCanTrcvPnConfig(Index)                                         ((Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()[(Index)].PnEnabledOfCanTrcvPnConfig) != FALSE)
#define Sbc_30_Tlf35584_GetPnFrameCanDlcOfCanTrcvPnConfig(Index)                                    (Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()[(Index)].PnFrameCanDlcOfCanTrcvPnConfig)
#define Sbc_30_Tlf35584_GetPnFrameCanIdMaskOfCanTrcvPnConfig(Index)                                 (Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()[(Index)].PnFrameCanIdMaskOfCanTrcvPnConfig)
#define Sbc_30_Tlf35584_GetPnFrameCanIdOfCanTrcvPnConfig(Index)                                     (Sbc_30_Tlf35584_GetCanTrcvPnConfigOfPCConfig()[(Index)].PnFrameCanIdOfCanTrcvPnConfig)
#define Sbc_30_Tlf35584_GetDataOfCanTrcvPnConfigData(Index)                                         (Sbc_30_Tlf35584_GetCanTrcvPnConfigDataOfPCConfig()[(Index)].DataOfCanTrcvPnConfigData)
#define Sbc_30_Tlf35584_GetDataRateRegOfCanTrcvPnLlConfig(Index)                                    (Sbc_30_Tlf35584_GetCanTrcvPnLlConfigOfPCConfig()[(Index)].DataRateRegOfCanTrcvPnLlConfig)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_GetCanTrcvConfigEndIdxOfDeviceConfiguration(Index)                          (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].CanTrcvConfigEndIdxOfDeviceConfiguration)
#define Sbc_30_Tlf35584_GetCanTrcvConfigStartIdxOfDeviceConfiguration(Index)                        (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].CanTrcvConfigStartIdxOfDeviceConfiguration)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_GetCtrlLoopMaxCyclesOfDeviceConfiguration(Index)                            (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].CtrlLoopMaxCyclesOfDeviceConfiguration)
#define Sbc_30_Tlf35584_GetNumberOfCanTrcvOfDeviceConfiguration(Index)                              (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].NumberOfCanTrcvOfDeviceConfiguration)
#define Sbc_30_Tlf35584_GetNumberOfLinTrcvOfDeviceConfiguration(Index)                              (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].NumberOfLinTrcvOfDeviceConfiguration)
#define Sbc_30_Tlf35584_GetNumberOfWdgOfDeviceConfiguration(Index)                                  (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].NumberOfWdgOfDeviceConfiguration)
[!IF "$useDio = 'true'"!][!//
#define Sbc_30_Tlf35584_GetWaitLoopCyclesOfDeviceConfiguration(Index)                               (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].WaitLoopCyclesOfDeviceConfiguration)
[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_GetWdgConfigEndIdxOfDeviceConfiguration(Index)                              (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].WdgConfigEndIdxOfDeviceConfiguration)
#define Sbc_30_Tlf35584_GetWdgConfigStartIdxOfDeviceConfiguration(Index)                            (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].WdgConfigStartIdxOfDeviceConfiguration)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_GetWuSrcPorOfDeviceConfiguration(Index)                                     (Sbc_30_Tlf35584_GetDeviceConfigurationOfPCConfig()[(Index)].WuSrcPorOfDeviceConfiguration)
[!IF "$hasDioChl = 'true'"!][!//
[!LOOP "text:split($dioChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define Sbc_30_Tlf35584_GetSbcDioChl_[!"."!]OfDioChannel(Index)                                     (Sbc_30_Tlf35584_GetDioChannelOfPCConfig()[(Index)].SbcDioChl_[!"."!]OfDioChannel)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define Sbc_30_Tlf35584_GetSYSPCFG1OfInitConfig(Index)                                              (Sbc_30_Tlf35584_GetInitConfigOfPCConfig()[(Index)].SYSPCFG1OfInitConfig)
[!IF "$hasSpiChl = 'true'"!][!//
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define Sbc_30_Tlf35584_GetSbcSpiChl_[!"."!]OfSpiChannel(Index)                               (Sbc_30_Tlf35584_GetSpiChannelOfPCConfig()[(Index)].SbcSpiChl_[!"."!]OfSpiChannel)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define Sbc_30_Tlf35584_GetSbcSpiSeq_[!"."!]OfSpiSequence(Index)                             (Sbc_30_Tlf35584_GetSpiSequenceOfPCConfig()[(Index)].SbcSpiSeq_[!"."!]OfSpiSequence)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define Sbc_30_Tlf35584_GetDEVCTRLnormalOfSupplyConfig(Index)                                       (Sbc_30_Tlf35584_GetSupplyConfigOfPCConfig()[(Index)].DEVCTRLnormalOfSupplyConfig)
#define Sbc_30_Tlf35584_GetDEVCTRLstandbyOfSupplyConfig(Index)                                      (Sbc_30_Tlf35584_GetSupplyConfigOfPCConfig()[(Index)].DEVCTRLstandbyOfSupplyConfig)
#define Sbc_30_Tlf35584_GetSYSPCFG0normalOfSupplyConfig(Index)                                      (Sbc_30_Tlf35584_GetSupplyConfigOfPCConfig()[(Index)].SYSPCFG0normalOfSupplyConfig)
#define Sbc_30_Tlf35584_GetSYSPCFG0sleepOfSupplyConfig(Index)                                       (Sbc_30_Tlf35584_GetSupplyConfigOfPCConfig()[(Index)].SYSPCFG0sleepOfSupplyConfig)
#define Sbc_30_Tlf35584_GetSYSPCFG0standbyOfSupplyConfig(Index)                                     (Sbc_30_Tlf35584_GetSupplyConfigOfPCConfig()[(Index)].SYSPCFG0standbyOfSupplyConfig)
[!IF "$hasWdg = 'true'"!][!//
[!IF "$hasFwdWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_GetFWDCFGfastOfWdgConfig(Index)                                             (Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()[(Index)].FWDCFGfastOfWdgConfig)
#define Sbc_30_Tlf35584_GetFWDCFGslowOfWdgConfig(Index)                                             (Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()[(Index)].FWDCFGslowOfWdgConfig)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_GetWDCFG0OfWdgConfig(Index)                                                 (Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()[(Index)].WDCFG0OfWdgConfig)
#define Sbc_30_Tlf35584_GetWDCFG1OfWdgConfig(Index)                                                 (Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()[(Index)].WDCFG1OfWdgConfig)
#define Sbc_30_Tlf35584_GetWdgInitModeOfWdgConfig(Index)                                            (Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()[(Index)].WdgInitModeOfWdgConfig)
[!IF "$hasWwdWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_GetWwdCfg0FastOfWdgConfig(Index)                                            (Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()[(Index)].WwdCfg0FastOfWdgConfig)
#define Sbc_30_Tlf35584_GetWwdCfg0SlowOfWdgConfig(Index)                                            (Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()[(Index)].WwdCfg0SlowOfWdgConfig)
#define Sbc_30_Tlf35584_GetWwdCfg1FastOfWdgConfig(Index)                                            (Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()[(Index)].WwdCfg1FastOfWdgConfig)
#define Sbc_30_Tlf35584_GetWwdCfg1SlowOfWdgConfig(Index)                                            (Sbc_30_Tlf35584_GetWdgConfigOfPCConfig()[(Index)].WwdCfg1SlowOfWdgConfig)
[!ENDIF!][!//
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCGetDeduplicatedDataMacros  Sbc_30_Tlf35584 Get Deduplicated Data Macros (PRE_COMPILE)
  \brief  These macros can be used to read deduplicated data elements.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
#define Sbc_30_Tlf35584_IsCanTrcvConfigUsedOfDeviceConfiguration(Index)                             (((boolean)(Sbc_30_Tlf35584_GetCanTrcvConfigStartIdxOfDeviceConfiguration(Index) != SBC_30_TLF35584_NO_CANTRCVCONFIGSTARTIDXOFDEVICECONFIGURATION)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to Sbc_30_Tlf35584_CanTrcvConfig */
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define Sbc_30_Tlf35584_IsCanTrcvPnConfigUsedOfCanTrcvConfig(Index)                                 (((boolean)(Sbc_30_Tlf35584_GetCanTrcvPnConfigIdxOfCanTrcvConfig(Index) != SBC_30_TLF35584_NO_CANTRCVPNCONFIGIDXOFCANTRCVCONFIG)) != FALSE)  /**< TRUE, if the 0:1 relation has minimum 1 relation pointing to Sbc_30_Tlf35584_CanTrcvPnConfig */
[!ENDIF!][!//
[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_IsWdgConfigUsedOfDeviceConfiguration(Index)                                 (((boolean)(Sbc_30_Tlf35584_GetWdgConfigStartIdxOfDeviceConfiguration(Index) != SBC_30_TLF35584_NO_WDGCONFIGSTARTIDXOFDEVICECONFIGURATION)) != FALSE)  /**< TRUE, if the 0:n relation has 1 relation pointing to Sbc_30_Tlf35584_WdgConfig */
[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCHasMacros  Sbc_30_Tlf35584 Has Macros (PRE_COMPILE)
  \brief  These macros can be used to detect at runtime a deactivated piece of information. TRUE in the CONFIGURATION_VARIANT PRE-COMPILE, TRUE or FALSE in the CONFIGURATION_VARIANT POST-BUILD.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
#define Sbc_30_Tlf35584_HasCanTrcvConfig()                                                          (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvActiveModeValOfCanTrcvConfig()                                    (TRUE != FALSE)
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define Sbc_30_Tlf35584_HasCanTrcvPnConfigIdxOfCanTrcvConfig()                                      (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvPnConfigUsedOfCanTrcvConfig()                                     (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvPnConfig()                                                        (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasBaudRateOfCanTrcvPnConfig()                                              (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvPnConfigDataEndIdxOfCanTrcvPnConfig()                             (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvPnConfigDataLengthOfCanTrcvPnConfig()                             (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvPnConfigDataStartIdxOfCanTrcvPnConfig()                           (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasIsExtIdOfCanTrcvPnConfig()                                               (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasPnEnabledOfCanTrcvPnConfig()                                             (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasPnFrameCanDlcOfCanTrcvPnConfig()                                         (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasPnFrameCanIdMaskOfCanTrcvPnConfig()                                      (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasPnFrameCanIdOfCanTrcvPnConfig()                                          (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvPnConfigData()                                                    (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasDataOfCanTrcvPnConfigData()                                              (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvPnLlConfig()                                                      (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasDataRateRegOfCanTrcvPnLlConfig()                                         (TRUE != FALSE)
[!ENDIF!][!//
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasDeviceConfiguration()                                                    (TRUE != FALSE)
[!IF "$hasCanTrcv = 'true'"!][!//
#define Sbc_30_Tlf35584_HasCanTrcvConfigEndIdxOfDeviceConfiguration()                               (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvConfigStartIdxOfDeviceConfiguration()                             (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvConfigUsedOfDeviceConfiguration()                                 (TRUE != FALSE)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasCtrlLoopMaxCyclesOfDeviceConfiguration()                                 (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasNumberOfCanTrcvOfDeviceConfiguration()                                   (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasNumberOfLinTrcvOfDeviceConfiguration()                                   (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasNumberOfWdgOfDeviceConfiguration()                                       (TRUE != FALSE)
[!IF "$useDio = 'true'"!][!//
#define Sbc_30_Tlf35584_HasWaitLoopCyclesOfDeviceConfiguration()                                    (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_HasWdgConfigEndIdxOfDeviceConfiguration()                                   (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasWdgConfigStartIdxOfDeviceConfiguration()                                 (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasWdgConfigUsedOfDeviceConfiguration()                                     (TRUE != FALSE)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasWuSrcPorOfDeviceConfiguration()                                          (TRUE != FALSE)
[!IF "$hasDioChl = 'true'"!][!//
#define Sbc_30_Tlf35584_HasDioChannel()                                                             (TRUE != FALSE)
[!LOOP "text:split($dioChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define Sbc_30_Tlf35584_HasSbcDioChl_[!"."!]OfDioChannel()                                          (TRUE != FALSE)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasInitConfig()                                                             (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasSYSPCFG1OfInitConfig()                                                   (TRUE != FALSE)
[!IF "$hasSpiChl = 'true'"!][!//
#define Sbc_30_Tlf35584_HasSpiChannel()                                                             (TRUE != FALSE)
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define Sbc_30_Tlf35584_HasSbcSpiChl_[!"."!]OfSpiChannel()                                    (TRUE != FALSE)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
#define Sbc_30_Tlf35584_HasSpiSequence()                                                            (TRUE != FALSE)
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
#define Sbc_30_Tlf35584_HasSbcSpiSeq_[!"."!]OfSpiSequence()                                  (TRUE != FALSE)
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasSupplyConfig()                                                           (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasDEVCTRLnormalOfSupplyConfig()                                            (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasDEVCTRLstandbyOfSupplyConfig()                                           (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasSYSPCFG0normalOfSupplyConfig()                                           (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasSYSPCFG0sleepOfSupplyConfig()                                            (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasSYSPCFG0standbyOfSupplyConfig()                                          (TRUE != FALSE)
[!IF "$hasWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_HasWdgConfig()                                                              (TRUE != FALSE)
[!IF "$hasFwdWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_HasFWDCFGfastOfWdgConfig()                                                  (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasFWDCFGslowOfWdgConfig()                                                  (TRUE != FALSE)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasWDCFG0OfWdgConfig()                                                      (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasWDCFG1OfWdgConfig()                                                      (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasWdgInitModeOfWdgConfig()                                                 (TRUE != FALSE)
[!IF "$hasWwdWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_HasWwdCfg0FastOfWdgConfig()                                                 (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasWwdCfg0SlowOfWdgConfig()                                                 (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasWwdCfg1FastOfWdgConfig()                                                 (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasWwdCfg1SlowOfWdgConfig()                                                 (TRUE != FALSE)
[!ENDIF!][!//
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasPCConfig()                                                               (TRUE != FALSE)
[!IF "$hasCanTrcv = 'true'"!][!//
#define Sbc_30_Tlf35584_HasCanTrcvConfigOfPCConfig()                                                (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$hasCanTrcvPn = 'true'"!][!//
#define Sbc_30_Tlf35584_HasCanTrcvPnConfigOfPCConfig()                                              (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvPnConfigDataOfPCConfig()                                          (TRUE != FALSE)
#define Sbc_30_Tlf35584_HasCanTrcvPnLlConfigOfPCConfig()                                            (TRUE != FALSE)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasDeviceConfigurationOfPCConfig()                                          (TRUE != FALSE)
[!IF "$hasDioChl = 'true'"!][!//
#define Sbc_30_Tlf35584_HasDioChannelOfPCConfig()                                                   (TRUE != FALSE)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasInitConfigOfPCConfig()                                                   (TRUE != FALSE)
[!IF "$hasSpiChl = 'true'"!][!//
#define Sbc_30_Tlf35584_HasSpiChannelOfPCConfig()                                                   (TRUE != FALSE)
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
#define Sbc_30_Tlf35584_HasSpiSequenceOfPCConfig()                                                  (TRUE != FALSE)
[!ENDIF!][!//
#define Sbc_30_Tlf35584_HasSupplyConfigOfPCConfig()                                                 (TRUE != FALSE)
[!IF "$hasWdg = 'true'"!][!//
#define Sbc_30_Tlf35584_HasWdgConfigOfPCConfig()                                                    (TRUE != FALSE)
[!ENDIF!][!//
/** 
  \}
*/ 

  /* PRQA L:Macros_3453 */
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL ACCESS FUNCTION MACROS
**********************************************************************************************************************/


/**********************************************************************************************************************
  GLOBAL DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL SIMPLE DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  Sbc_30_Tlf35584PCIterableTypes  Sbc_30_Tlf35584 Iterable Types (PRE_COMPILE)
  \brief  These type definitions are used to iterate over an array with least processor cycles for variable access as possible.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
/**   \brief  type used to iterate Sbc_30_Tlf35584_CanTrcvConfig */
typedef uint8_least Sbc_30_Tlf35584_CanTrcvConfigIterType;

[!ENDIF!][!//
[!IF "$hasCanTrcvPn = 'true'"!][!//
/**   \brief  type used to iterate Sbc_30_Tlf35584_CanTrcvPnConfig */
typedef uint8_least Sbc_30_Tlf35584_CanTrcvPnConfigIterType;

/**   \brief  type used to iterate Sbc_30_Tlf35584_CanTrcvPnConfigData */
typedef uint8_least Sbc_30_Tlf35584_CanTrcvPnConfigDataIterType;

/**   \brief  type used to iterate Sbc_30_Tlf35584_CanTrcvPnLlConfig */
typedef uint8_least Sbc_30_Tlf35584_CanTrcvPnLlConfigIterType;

[!ENDIF!][!//
/**   \brief  type used to iterate Sbc_30_Tlf35584_DeviceConfiguration */
typedef uint8_least Sbc_30_Tlf35584_DeviceConfigurationIterType;

[!IF "$hasDioChl = 'true'"!][!//
/**   \brief  type used to iterate Sbc_30_Tlf35584_DioChannel */
typedef uint8_least Sbc_30_Tlf35584_DioChannelIterType;

[!ENDIF!][!//
/**   \brief  type used to iterate Sbc_30_Tlf35584_InitConfig */
typedef uint8_least Sbc_30_Tlf35584_InitConfigIterType;

[!IF "$hasSpiChl = 'true'"!][!//
/**   \brief  type used to iterate Sbc_30_Tlf35584_SpiChannel */
typedef uint8_least Sbc_30_Tlf35584_SpiChannelIterType;

[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
/**   \brief  type used to iterate Sbc_30_Tlf35584_SpiSequence */
typedef uint8_least Sbc_30_Tlf35584_SpiSequenceIterType;

[!ENDIF!][!//
/**   \brief  type used to iterate Sbc_30_Tlf35584_SupplyConfig */
typedef uint8_least Sbc_30_Tlf35584_SupplyConfigIterType;

[!IF "$hasWdg = 'true'"!][!//
/**   \brief  type used to iterate Sbc_30_Tlf35584_WdgConfig */
typedef uint8_least Sbc_30_Tlf35584_WdgConfigIterType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCValueTypes  Sbc_30_Tlf35584 Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value based data representations.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_CanTrcvActiveModeValOfCanTrcvConfig */
typedef uint8 Sbc_30_Tlf35584_CanTrcvActiveModeValOfCanTrcvConfigType;

[!IF "$hasCanTrcvPn = 'true'"!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_CanTrcvPnConfigIdxOfCanTrcvConfig */
typedef uint8 Sbc_30_Tlf35584_CanTrcvPnConfigIdxOfCanTrcvConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_CanTrcvPnConfigUsedOfCanTrcvConfig */
typedef boolean Sbc_30_Tlf35584_CanTrcvPnConfigUsedOfCanTrcvConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_BaudRateOfCanTrcvPnConfig */
typedef [!"$pnBaudType"!] Sbc_30_Tlf35584_BaudRateOfCanTrcvPnConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_CanTrcvPnConfigDataEndIdxOfCanTrcvPnConfig */
typedef uint8 Sbc_30_Tlf35584_CanTrcvPnConfigDataEndIdxOfCanTrcvPnConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_CanTrcvPnConfigDataLengthOfCanTrcvPnConfig */
typedef uint8 Sbc_30_Tlf35584_CanTrcvPnConfigDataLengthOfCanTrcvPnConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_CanTrcvPnConfigDataStartIdxOfCanTrcvPnConfig */
typedef uint8 Sbc_30_Tlf35584_CanTrcvPnConfigDataStartIdxOfCanTrcvPnConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_IsExtIdOfCanTrcvPnConfig */
typedef boolean Sbc_30_Tlf35584_IsExtIdOfCanTrcvPnConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_PnEnabledOfCanTrcvPnConfig */
typedef boolean Sbc_30_Tlf35584_PnEnabledOfCanTrcvPnConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_PnFrameCanDlcOfCanTrcvPnConfig */
typedef [!"$pnDlcType"!] Sbc_30_Tlf35584_PnFrameCanDlcOfCanTrcvPnConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_PnFrameCanIdMaskOfCanTrcvPnConfig */
typedef [!"$pnMaskType"!] Sbc_30_Tlf35584_PnFrameCanIdMaskOfCanTrcvPnConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_PnFrameCanIdOfCanTrcvPnConfig */
typedef [!"$pnIdType"!] Sbc_30_Tlf35584_PnFrameCanIdOfCanTrcvPnConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_DataOfCanTrcvPnConfigData */
typedef uint8 Sbc_30_Tlf35584_DataOfCanTrcvPnConfigDataType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_DataRateRegOfCanTrcvPnLlConfig */
typedef uint8 Sbc_30_Tlf35584_DataRateRegOfCanTrcvPnLlConfigType;

[!ENDIF!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_CanTrcvConfigEndIdxOfDeviceConfiguration */
typedef uint8 Sbc_30_Tlf35584_CanTrcvConfigEndIdxOfDeviceConfigurationType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_CanTrcvConfigStartIdxOfDeviceConfiguration */
typedef uint8 Sbc_30_Tlf35584_CanTrcvConfigStartIdxOfDeviceConfigurationType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_CanTrcvConfigUsedOfDeviceConfiguration */
typedef boolean Sbc_30_Tlf35584_CanTrcvConfigUsedOfDeviceConfigurationType;

[!ENDIF!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_CtrlLoopMaxCyclesOfDeviceConfiguration */
typedef [!"$ctrlLoopType"!] Sbc_30_Tlf35584_CtrlLoopMaxCyclesOfDeviceConfigurationType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_NumberOfCanTrcvOfDeviceConfiguration */
typedef uint8 Sbc_30_Tlf35584_NumberOfCanTrcvOfDeviceConfigurationType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_NumberOfLinTrcvOfDeviceConfiguration */
typedef uint8 Sbc_30_Tlf35584_NumberOfLinTrcvOfDeviceConfigurationType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_NumberOfWdgOfDeviceConfiguration */
typedef uint8 Sbc_30_Tlf35584_NumberOfWdgOfDeviceConfigurationType;

[!IF "$useDio = 'true'"!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_WaitLoopCyclesOfDeviceConfiguration */
typedef [!"$waitLoopType"!] Sbc_30_Tlf35584_WaitLoopCyclesOfDeviceConfigurationType;

[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_WdgConfigEndIdxOfDeviceConfiguration */
typedef uint8 Sbc_30_Tlf35584_WdgConfigEndIdxOfDeviceConfigurationType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_WdgConfigStartIdxOfDeviceConfiguration */
typedef uint8 Sbc_30_Tlf35584_WdgConfigStartIdxOfDeviceConfigurationType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_WdgConfigUsedOfDeviceConfiguration */
typedef boolean Sbc_30_Tlf35584_WdgConfigUsedOfDeviceConfigurationType;

[!ENDIF!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_WuSrcPorOfDeviceConfiguration */
typedef [!"$wuSrcPorType"!] Sbc_30_Tlf35584_WuSrcPorOfDeviceConfigurationType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_SYSPCFG1OfInitConfig */
typedef uint8 Sbc_30_Tlf35584_SYSPCFG1OfInitConfigType;

[!IF "$hasSpiChl = 'true'"!][!//
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_SbcSpiChl_[!"."!]OfSpiChannel */
typedef [!"$spiChlType"!] Sbc_30_Tlf35584_SbcSpiChl_[!"."!]OfSpiChannelType;

[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_SbcSpiSeq_[!"."!]OfSpiSequence */
typedef [!"$spiSeqType"!] Sbc_30_Tlf35584_SbcSpiSeq_[!"."!]OfSpiSequenceType;

[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDIF!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_DEVCTRLnormalOfSupplyConfig */
typedef uint8 Sbc_30_Tlf35584_DEVCTRLnormalOfSupplyConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_DEVCTRLstandbyOfSupplyConfig */
typedef uint8 Sbc_30_Tlf35584_DEVCTRLstandbyOfSupplyConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_SYSPCFG0normalOfSupplyConfig */
typedef uint8 Sbc_30_Tlf35584_SYSPCFG0normalOfSupplyConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_SYSPCFG0sleepOfSupplyConfig */
typedef uint8 Sbc_30_Tlf35584_SYSPCFG0sleepOfSupplyConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_SYSPCFG0standbyOfSupplyConfig */
typedef uint8 Sbc_30_Tlf35584_SYSPCFG0standbyOfSupplyConfigType;

[!IF "$hasWdg = 'true'"!][!//
[!IF "$hasFwdWdg = 'true'"!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_FWDCFGfastOfWdgConfig */
typedef uint8 Sbc_30_Tlf35584_FWDCFGfastOfWdgConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_FWDCFGslowOfWdgConfig */
typedef uint8 Sbc_30_Tlf35584_FWDCFGslowOfWdgConfigType;

[!ENDIF!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_WDCFG0OfWdgConfig */
typedef uint8 Sbc_30_Tlf35584_WDCFG0OfWdgConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_WDCFG1OfWdgConfig */
typedef uint8 Sbc_30_Tlf35584_WDCFG1OfWdgConfigType;

[!IF "$hasWwdWdg = 'true'"!][!//
/**   \brief  value based type definition for Sbc_30_Tlf35584_WwdCfg0FastOfWdgConfig */
typedef uint8 Sbc_30_Tlf35584_WwdCfg0FastOfWdgConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_WwdCfg0SlowOfWdgConfig */
typedef uint8 Sbc_30_Tlf35584_WwdCfg0SlowOfWdgConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_WwdCfg1FastOfWdgConfig */
typedef uint8 Sbc_30_Tlf35584_WwdCfg1FastOfWdgConfigType;

/**   \brief  value based type definition for Sbc_30_Tlf35584_WwdCfg1SlowOfWdgConfig */
typedef uint8 Sbc_30_Tlf35584_WwdCfg1SlowOfWdgConfigType;

[!ENDIF!][!//
[!ENDIF!][!//
/** 
  \}
*/ 

/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL COMPLEX DATA TYPES AND STRUCTURES
**********************************************************************************************************************/
/** 
  \defgroup  Sbc_30_Tlf35584PCStructTypes  Sbc_30_Tlf35584 Struct Types (PRE_COMPILE)
  \brief  These type definitions are used for structured data representations.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
/**   \brief  type used in Sbc_30_Tlf35584_CanTrcvConfig */
typedef struct sSbc_30_Tlf35584_CanTrcvConfigType
{
  Sbc_30_Tlf35584_CanTrcvActiveModeValOfCanTrcvConfigType CanTrcvActiveModeValOfCanTrcvConfig;
[!IF "$hasCanTrcvPn = 'true'"!][!//
  Sbc_30_Tlf35584_CanTrcvPnConfigIdxOfCanTrcvConfigType CanTrcvPnConfigIdxOfCanTrcvConfig;
[!ENDIF!][!//
} Sbc_30_Tlf35584_CanTrcvConfigType;

[!IF "$hasCanTrcvPn = 'true'"!][!//
/**   \brief  type used in Sbc_30_Tlf35584_CanTrcvPnConfig */
typedef struct sSbc_30_Tlf35584_CanTrcvPnConfigType
{
  Sbc_30_Tlf35584_BaudRateOfCanTrcvPnConfigType BaudRateOfCanTrcvPnConfig;
  Sbc_30_Tlf35584_CanTrcvPnConfigDataEndIdxOfCanTrcvPnConfigType CanTrcvPnConfigDataEndIdxOfCanTrcvPnConfig;
  Sbc_30_Tlf35584_CanTrcvPnConfigDataLengthOfCanTrcvPnConfigType CanTrcvPnConfigDataLengthOfCanTrcvPnConfig;
  Sbc_30_Tlf35584_CanTrcvPnConfigDataStartIdxOfCanTrcvPnConfigType CanTrcvPnConfigDataStartIdxOfCanTrcvPnConfig;
  Sbc_30_Tlf35584_IsExtIdOfCanTrcvPnConfigType IsExtIdOfCanTrcvPnConfig;
  Sbc_30_Tlf35584_PnEnabledOfCanTrcvPnConfigType PnEnabledOfCanTrcvPnConfig;
  Sbc_30_Tlf35584_PnFrameCanDlcOfCanTrcvPnConfigType PnFrameCanDlcOfCanTrcvPnConfig;
  Sbc_30_Tlf35584_PnFrameCanIdMaskOfCanTrcvPnConfigType PnFrameCanIdMaskOfCanTrcvPnConfig;
  Sbc_30_Tlf35584_PnFrameCanIdOfCanTrcvPnConfigType PnFrameCanIdOfCanTrcvPnConfig;
} Sbc_30_Tlf35584_CanTrcvPnConfigType;

/**   \brief  type used in Sbc_30_Tlf35584_CanTrcvPnConfigData */
typedef struct sSbc_30_Tlf35584_CanTrcvPnConfigDataType
{
  Sbc_30_Tlf35584_DataOfCanTrcvPnConfigDataType DataOfCanTrcvPnConfigData;
} Sbc_30_Tlf35584_CanTrcvPnConfigDataType;

/**   \brief  type used in Sbc_30_Tlf35584_CanTrcvPnLlConfig */
typedef struct sSbc_30_Tlf35584_CanTrcvPnLlConfigType
{
  Sbc_30_Tlf35584_DataRateRegOfCanTrcvPnLlConfigType DataRateRegOfCanTrcvPnLlConfig;
} Sbc_30_Tlf35584_CanTrcvPnLlConfigType;

[!ENDIF!][!//
[!ENDIF!][!//
/**   \brief  type used in Sbc_30_Tlf35584_DeviceConfiguration */
typedef struct sSbc_30_Tlf35584_DeviceConfigurationType
{
[!IF "$hasCanTrcv = 'true'"!][!//
  Sbc_30_Tlf35584_CanTrcvConfigEndIdxOfDeviceConfigurationType CanTrcvConfigEndIdxOfDeviceConfiguration;  /**< the end index of the 0:n relation pointing to Sbc_30_Tlf35584_CanTrcvConfig */
  Sbc_30_Tlf35584_CanTrcvConfigStartIdxOfDeviceConfigurationType CanTrcvConfigStartIdxOfDeviceConfiguration;  /**< the start index of the 0:n relation pointing to Sbc_30_Tlf35584_CanTrcvConfig */
[!ENDIF!][!//
  Sbc_30_Tlf35584_CtrlLoopMaxCyclesOfDeviceConfigurationType CtrlLoopMaxCyclesOfDeviceConfiguration;  /**< Number of cycles after hardware-dependent loop timeout occurs. */
  Sbc_30_Tlf35584_NumberOfCanTrcvOfDeviceConfigurationType NumberOfCanTrcvOfDeviceConfiguration;  /**< Specifies the number of CAN Transceivers that are used on this device */
  Sbc_30_Tlf35584_NumberOfLinTrcvOfDeviceConfigurationType NumberOfLinTrcvOfDeviceConfiguration;  /**< Specifies the number of LIN Transceivers that are used on this device */
  Sbc_30_Tlf35584_NumberOfWdgOfDeviceConfigurationType NumberOfWdgOfDeviceConfiguration;  /**< Specifies the number of Watchdogs that are used on this device */
[!IF "$useDio = 'true'"!][!//
  Sbc_30_Tlf35584_WaitLoopCyclesOfDeviceConfigurationType WaitLoopCyclesOfDeviceConfiguration;  /**< Number of cycles to wait until the WDI high level is sampled by the device. */
[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
  Sbc_30_Tlf35584_WdgConfigEndIdxOfDeviceConfigurationType WdgConfigEndIdxOfDeviceConfiguration;  /**< the end index of the 0:n relation pointing to Sbc_30_Tlf35584_WdgConfig */
  Sbc_30_Tlf35584_WdgConfigStartIdxOfDeviceConfigurationType WdgConfigStartIdxOfDeviceConfiguration;  /**< the start index of the 0:n relation pointing to Sbc_30_Tlf35584_WdgConfig */
[!ENDIF!][!//
  Sbc_30_Tlf35584_WuSrcPorOfDeviceConfigurationType WuSrcPorOfDeviceConfiguration;  /**< The wakeup source that is used to notify power-on wakeup events */
} Sbc_30_Tlf35584_DeviceConfigurationType;

[!IF "$hasDioChl = 'true'"!][!//
/**   \brief  type used in Sbc_30_Tlf35584_DioChannel */
typedef struct sSbc_30_Tlf35584_DioChannelType
{
[!LOOP "text:split($dioChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
  Dio_ChannelType SbcDioChl_[!"."!]OfDioChannel;
[!ENDIF!][!//
[!ENDLOOP!][!//
} Sbc_30_Tlf35584_DioChannelType;

[!ENDIF!][!//
/**   \brief  type used in Sbc_30_Tlf35584_InitConfig */
typedef struct sSbc_30_Tlf35584_InitConfigType
{
  Sbc_30_Tlf35584_SYSPCFG1OfInitConfigType SYSPCFG1OfInitConfig;  /**< A byte value that is used by the driver to configure the SYSPCFG1 register in Sbc initialization sequence. */
} Sbc_30_Tlf35584_InitConfigType;

[!IF "$hasSpiChl = 'true'"!][!//
/**   \brief  type used in Sbc_30_Tlf35584_SpiChannel */
typedef struct sSbc_30_Tlf35584_SpiChannelType
{
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
  Sbc_30_Tlf35584_SbcSpiChl_[!"."!]OfSpiChannelType SbcSpiChl_[!"."!]OfSpiChannel;  /**< Spi Channel to access SbcDevice 0 */
[!ENDIF!][!//
[!ENDLOOP!][!//
} Sbc_30_Tlf35584_SpiChannelType;

[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
/**   \brief  type used in Sbc_30_Tlf35584_SpiSequence */
typedef struct sSbc_30_Tlf35584_SpiSequenceType
{
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
  Sbc_30_Tlf35584_SbcSpiSeq_[!"."!]OfSpiSequenceType SbcSpiSeq_[!"."!]OfSpiSequence;  /**< Spi Sequence to access SbcDevice 0 */
[!ENDIF!][!//
[!ENDLOOP!][!//
} Sbc_30_Tlf35584_SpiSequenceType;

[!ENDIF!][!//
/**   \brief  type used in Sbc_30_Tlf35584_SupplyConfig */
typedef struct sSbc_30_Tlf35584_SupplyConfigType
{
  Sbc_30_Tlf35584_DEVCTRLnormalOfSupplyConfigType DEVCTRLnormalOfSupplyConfig;  /**< A byte value that is used by the driver to configure the DEVCTRL register for SBC_SYS_NORMAL. */
  Sbc_30_Tlf35584_DEVCTRLstandbyOfSupplyConfigType DEVCTRLstandbyOfSupplyConfig;  /**< A byte value that is used by the driver to configure the DEVCTRL register for SBC_SYS_STANDBY. */
  Sbc_30_Tlf35584_SYSPCFG0normalOfSupplyConfigType SYSPCFG0normalOfSupplyConfig;  /**< A byte value that is used by the driver to configure the SYSPCFG0 register for SBC_SYS_NORMAL. */
  Sbc_30_Tlf35584_SYSPCFG0sleepOfSupplyConfigType SYSPCFG0sleepOfSupplyConfig;  /**< A byte value that is used by the driver to configure the SYSPCFG0 register for SBC_SYS_SLEEP. */
  Sbc_30_Tlf35584_SYSPCFG0standbyOfSupplyConfigType SYSPCFG0standbyOfSupplyConfig;  /**< A byte value that is used by the driver to configure the SYSPCFG0 register for SBC_SYS_STANDBY. */
} Sbc_30_Tlf35584_SupplyConfigType;

[!IF "$hasWdg = 'true'"!][!//
/**   \brief  type used in Sbc_30_Tlf35584_WdgConfig */
typedef struct sSbc_30_Tlf35584_WdgConfigType
{
[!IF "$hasFwdWdg = 'true'"!][!//
  Sbc_30_Tlf35584_FWDCFGfastOfWdgConfigType FWDCFGfastOfWdgConfig;  /**< A byte value that is used by the driver to configure the register FWDCFG for SBC_WDG_MODE_FAST. */
  Sbc_30_Tlf35584_FWDCFGslowOfWdgConfigType FWDCFGslowOfWdgConfig;  /**< A byte value that is used by the driver to configure the register FWDCFG for SBC_WDG_MODE_SLOW. */
[!ENDIF!][!//
  Sbc_30_Tlf35584_WDCFG0OfWdgConfigType WDCFG0OfWdgConfig;  /**< A byte value that is used by the driver to configure the register WDCFG0. */
  Sbc_30_Tlf35584_WDCFG1OfWdgConfigType WDCFG1OfWdgConfig;  /**< A byte value that is used by the driver to configure the register WDCFG1. */
[!IF "$hasWwdWdg = 'true'"!][!//
  Sbc_30_Tlf35584_WwdCfg0FastOfWdgConfigType WwdCfg0FastOfWdgConfig;  /**< A byte value that is used by the driver to configure the register WWDCFG0 for SBC_WDG_MODE_FAST. */
  Sbc_30_Tlf35584_WwdCfg0SlowOfWdgConfigType WwdCfg0SlowOfWdgConfig;  /**< A byte value that is used by the driver to configure the register WWDCFG0 for SBC_WDG_MODE_SLOW. */
  Sbc_30_Tlf35584_WwdCfg1FastOfWdgConfigType WwdCfg1FastOfWdgConfig;  /**< A byte value that is used by the driver to configure the register WWDCFG1 for SBC_WDG_MODE_FAST. */
  Sbc_30_Tlf35584_WwdCfg1SlowOfWdgConfigType WwdCfg1SlowOfWdgConfig;  /**< A byte value that is used by the driver to configure the register WWDCFG1 for SBC_WDG_MODE_SLOW. */
[!ENDIF!][!//
  Sbc_WdgModeType WdgInitModeOfWdgConfig;  /**< Stores the mode of the watchdog that is set during the initialization. */
} Sbc_30_Tlf35584_WdgConfigType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCRootPointerTypes  Sbc_30_Tlf35584 Root Pointer Types (PRE_COMPILE)
  \brief  These type definitions are used to point from the config root to symbol instances.
  \{
*/ 
[!IF "$hasCanTrcv = 'true'"!][!//
/**   \brief  type used to point to Sbc_30_Tlf35584_CanTrcvConfig */
typedef P2CONST(Sbc_30_Tlf35584_CanTrcvConfigType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvConfigPtrType;

[!IF "$hasCanTrcvPn = 'true'"!][!//
/**   \brief  type used to point to Sbc_30_Tlf35584_CanTrcvPnConfig */
typedef P2CONST(Sbc_30_Tlf35584_CanTrcvPnConfigType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvPnConfigPtrType;

/**   \brief  type used to point to Sbc_30_Tlf35584_CanTrcvPnConfigData */
typedef P2CONST(Sbc_30_Tlf35584_CanTrcvPnConfigDataType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvPnConfigDataPtrType;

/**   \brief  type used to point to Sbc_30_Tlf35584_CanTrcvPnLlConfig */
typedef P2CONST(Sbc_30_Tlf35584_CanTrcvPnLlConfigType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvPnLlConfigPtrType;

[!ENDIF!][!//
[!ENDIF!][!//
/**   \brief  type used to point to Sbc_30_Tlf35584_DeviceConfiguration */
typedef P2CONST(Sbc_30_Tlf35584_DeviceConfigurationType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_DeviceConfigurationPtrType;

[!IF "$hasDioChl = 'true'"!][!//
/**   \brief  type used to point to Sbc_30_Tlf35584_DioChannel */
typedef P2CONST(Sbc_30_Tlf35584_DioChannelType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_DioChannelPtrType;

[!ENDIF!][!//
/**   \brief  type used to point to Sbc_30_Tlf35584_InitConfig */
typedef P2CONST(Sbc_30_Tlf35584_InitConfigType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_InitConfigPtrType;

[!IF "$hasSpiChl = 'true'"!][!//
/**   \brief  type used to point to Sbc_30_Tlf35584_SpiChannel */
typedef P2CONST(Sbc_30_Tlf35584_SpiChannelType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_SpiChannelPtrType;

[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
/**   \brief  type used to point to Sbc_30_Tlf35584_SpiSequence */
typedef P2CONST(Sbc_30_Tlf35584_SpiSequenceType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_SpiSequencePtrType;

[!ENDIF!][!//
/**   \brief  type used to point to Sbc_30_Tlf35584_SupplyConfig */
typedef P2CONST(Sbc_30_Tlf35584_SupplyConfigType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_SupplyConfigPtrType;

[!IF "$hasWdg = 'true'"!][!//
/**   \brief  type used to point to Sbc_30_Tlf35584_WdgConfig */
typedef P2CONST(Sbc_30_Tlf35584_WdgConfigType, TYPEDEF, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_WdgConfigPtrType;

[!ENDIF!][!//
/** 
  \}
*/ 

/** 
  \defgroup  Sbc_30_Tlf35584PCRootValueTypes  Sbc_30_Tlf35584 Root Value Types (PRE_COMPILE)
  \brief  These type definitions are used for value representations in root arrays.
  \{
*/ 
/**   \brief  type used in Sbc_30_Tlf35584_PCConfig */
typedef struct sSbc_30_Tlf35584_PCConfigType
{
  uint8 Sbc_30_Tlf35584_PCConfigNeverUsed;  /**< dummy entry for the structure in the configuration variant precompile which is not used by the code. */
} Sbc_30_Tlf35584_PCConfigType;

typedef Sbc_30_Tlf35584_PCConfigType Sbc_30_Tlf35584_ConfigType;  /**< A structure type is present for data in each configuration class. This typedef redefines the probably different name to the specified one. */

/** 
  \}
*/ 



/**********************************************************************************************************************
  GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL DATA PROTOTYPES
**********************************************************************************************************************/
[!IF "$hasCanTrcv = 'true'"!][!//
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_CanTrcvConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvConfig[[!"$totalCanTrcv"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$hasCanTrcvPn = 'true'"!][!//
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_CanTrcvPnConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvPnConfig[[!"$totalCanTrcvPn"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_CanTrcvPnConfigDataType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvPnConfigData[[!"$totalCanTrcvPnData"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_CanTrcvPnLlConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_CanTrcvPnLlConfig[[!"$totalCanTrcvPn"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!ENDIF!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_DeviceConfiguration
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_DeviceConfiguration
  \brief  Stores general information about one device.
  \details
  Element              Description
  CtrlLoopMaxCycles    Number of cycles after hardware-dependent loop timeout occurs.
  NumberOfCanTrcv      Specifies the number of CAN Transceivers that are used on this device
  NumberOfLinTrcv      Specifies the number of LIN Transceivers that are used on this device
  NumberOfWdg          Specifies the number of Watchdogs that are used on this device
[!IF "$useDio = 'true'"!][!//
  WaitLoopCycles       Number of cycles to wait until the WDI high level is sampled by the device.
[!ENDIF!][!//
[!IF "$hasWdg = 'true'"!][!//
  WdgConfigEndIdx      the end index of the 0:n relation pointing to Sbc_30_Tlf35584_WdgConfig
  WdgConfigStartIdx    the start index of the 0:n relation pointing to Sbc_30_Tlf35584_WdgConfig
[!ENDIF!][!//
  WuSrcPor             The wakeup source that is used to notify power-on wakeup events
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_DeviceConfigurationType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_DeviceConfiguration[[!"$numDevices"!]];  /* PRQA S 0777 */  /* MD_MSR_Rule5.1 */
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$hasDioChl = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_DioChannel
**********************************************************************************************************************/
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_DioChannelType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_DioChannel[[!"$numDevices"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_InitConfig
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_InitConfig
  \details
  Element     Description
  SYSPCFG1    A byte value that is used by the driver to configure the SYSPCFG1 register in Sbc initialization sequence.
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_InitConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_InitConfig[[!"$numDevices"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$hasSpiChl = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_SpiChannel
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_SpiChannel
  \details
  Element                    Description
[!LOOP "text:split($spiChlNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
  SbcSpiChl_[!"."!]    Spi Channel to access SbcDevice 0
[!ENDIF!][!//
[!ENDLOOP!][!//
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_SpiChannelType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_SpiChannel[[!"$numDevices"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
[!IF "$hasSpiSeq = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_SpiSequence
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_SpiSequence
  \details
  Element                     Description
[!LOOP "text:split($spiSeqNames, '|')"!][!//
[!IF "string-length(.) > 0"!][!//
  SbcSpiSeq_[!"."!]    Spi Sequence to access SbcDevice 0
[!ENDIF!][!//
[!ENDLOOP!][!//
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_SpiSequenceType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_SpiSequence[[!"$numDevices"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_SupplyConfig
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_SupplyConfig
  \details
  Element            Description
  DEVCTRLnormal      A byte value that is used by the driver to configure the DEVCTRL register for SBC_SYS_NORMAL.
  DEVCTRLstandby     A byte value that is used by the driver to configure the DEVCTRL register for SBC_SYS_STANDBY.
  SYSPCFG0normal     A byte value that is used by the driver to configure the SYSPCFG0 register for SBC_SYS_NORMAL.
  SYSPCFG0sleep      A byte value that is used by the driver to configure the SYSPCFG0 register for SBC_SYS_SLEEP.
  SYSPCFG0standby    A byte value that is used by the driver to configure the SYSPCFG0 register for SBC_SYS_STANDBY.
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_SupplyConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_SupplyConfig[[!"$numDevices"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!IF "$hasWdg = 'true'"!][!//
/**********************************************************************************************************************
  Sbc_30_Tlf35584_WdgConfig
**********************************************************************************************************************/
/** 
  \var    Sbc_30_Tlf35584_WdgConfig
  \brief  Stores information about the watchdog.
  \details
  Element        Description
[!IF "$hasFwdWdg = 'true'"!][!//
  FWDCFGfast     A byte value that is used by the driver to configure the register FWDCFG for SBC_WDG_MODE_FAST.
  FWDCFGslow     A byte value that is used by the driver to configure the register FWDCFG for SBC_WDG_MODE_SLOW.
[!ENDIF!][!//
  WDCFG0         A byte value that is used by the driver to configure the register WDCFG0.
  WDCFG1         A byte value that is used by the driver to configure the register WDCFG1.
[!IF "$hasWwdWdg = 'true'"!][!//
  WwdCfg0Fast    A byte value that is used by the driver to configure the register WWDCFG0 for SBC_WDG_MODE_FAST.
  WwdCfg0Slow    A byte value that is used by the driver to configure the register WWDCFG0 for SBC_WDG_MODE_SLOW.
  WwdCfg1Fast    A byte value that is used by the driver to configure the register WWDCFG1 for SBC_WDG_MODE_FAST.
  WwdCfg1Slow    A byte value that is used by the driver to configure the register WWDCFG1 for SBC_WDG_MODE_SLOW.
[!ENDIF!][!//
  WdgInitMode    Stores the mode of the watchdog that is set during the initialization.
*/ 
#define SBC_30_TLF35584_START_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */
extern CONST(Sbc_30_Tlf35584_WdgConfigType, SBC_30_TLF35584_CONST) Sbc_30_Tlf35584_WdgConfig[[!"$totalWdg"!]];
#define SBC_30_TLF35584_STOP_SEC_CONST_UNSPECIFIED
/*lint -save -esym(961, 19.1) */
#include "MemMap.h"  /* PRQA S 5087 */  /* MD_MSR_MemMap */
/*lint -restore */

[!ENDIF!][!//


/**********************************************************************************************************************
  GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/
/**********************************************************************************************************************
  CONFIGURATION CLASS: PRE_COMPILE
  SECTION: GLOBAL FUNCTION PROTOTYPES
**********************************************************************************************************************/


/**********************************************************************************************************************
  SWITCHES (HW SPECIFIC)
**********************************************************************************************************************/


/*! \brief Enables / disables parity bit calculation */
#define SBC_30_TLF35584_PARITY_BIT_CALCULATION [!"$parityBitCalc"!] 



[!IF "string-length($userConfigFile) > 0"!][!//
/**********************************************************************************************************************
  USER CONFIG FILE
**********************************************************************************************************************/
/* User config file: [!"$userConfigFile"!] */
[!ENDIF!][!//

#endif  /* SBC_30_TLF35584_CFG_H */
/**********************************************************************************************************************
  END OF FILE: Sbc_30_Tlf35584_Cfg.h ; Generated with Version 1.06.00
**********************************************************************************************************************/
[!ENDSELECT!][!//
