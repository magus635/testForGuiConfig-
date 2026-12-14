[!NOCODE!][!//
[!INCLUDE "Dcm_Abi.m"!][!//
[!/* Memory-optimized handles and the matching arithmetic types. */!][!//
[!MACRO "Handle", "suffix"="", "limit"="0"!][!//
[!VAR "width" = "num:i(8)"!][!//
[!IF "$limit>65535"!][!VAR "width" = "num:i(32)"!][!ELSEIF "$limit>255"!][!VAR "width" = "num:i(16)"!][!ENDIF!][!//
typedef uint[!"$width"!] Dcm_Cfg[!"$suffix"!]MemType;
typedef uint[!"$width"!]_least Dcm_Cfg[!"$suffix"!]OptType;
[!ENDMACRO!][!//

[!MACRO "Types"!][!//
[!CALL "AbiMode"!][!//
[!CALL "Handle", "suffix"="'NetBufferSize'", "limit"="$bufferMax"!][!//
[!CALL "Handle", "suffix"="'NetAuthInfoRef'"!][!//
[!CALL "AbiNetwork"!][!//
[!CALL "AbiConfigNetwork"!][!//

[!CALL "Handle", "suffix"="'ModeMgrRuleRef'"!][!//
[!VAR "stateWidth" = "1"!][!//
[!IF "$sessionWidth>4 or $securityWidth>4"!][!VAR "stateWidth" = "65536"!][!//
[!ELSEIF "$sessionWidth>2 or $securityWidth>2"!][!VAR "stateWidth" = "256"!][!ENDIF!][!//
[!CALL "Handle", "suffix"="'StateGroup'", "limit"="$stateWidth"!][!//
[!CALL "Handle", "suffix"="'StateProtocol'"!][!//
[!CALL "Handle", "suffix"="'StateRef'", "limit"="count(text:split($preRows,';'))"!][!//
[!CALL "Handle", "suffix"="'StateSecurityFixedByteRef'"!][!//
[!CALL "Handle", "suffix"="'StateVsgSecurityFixedByteInfoRef'"!][!//
[!CALL "AbiState"!][!//

[!CALL "Handle", "suffix"="'DidMgrOpHandle'", "limit"="$opIndex"!][!//
[!CALL "Handle", "suffix"="'DidMgrDidOpClassHandle'", "limit"="$classIndex"!][!//
typedef [!IF "$didCount>255"!]uint16[!ELSE!]uint8[!ENDIF!] Dcm_CfgDidMgrDidInfoRefType;
typedef [!IF "$opIndex>255"!]uint16[!ELSE!]uint8[!ENDIF!] Dcm_CfgDidMgrAbstractOpRefType;
typedef [!IF "$ioCount>255"!]uint16[!ELSE!]uint8[!ENDIF!] Dcm_CfgDidMgrCombinedOpRefType;
[!CALL "Handle", "suffix"="'DidMgrDynDidHandle'"!][!//
[!CALL "Handle", "suffix"="'DidMgrDynDidSrcItemIdx'"!][!//
[!CALL "Handle", "suffix"="'DidMgrIoDidHandle'", "limit"="$ioCount"!][!//
[!CALL "Handle", "suffix"="'DidMgrSignalOpClassRef'", "limit"="$signalIndex"!][!//
[!CALL "Handle", "suffix"="'DidMgrSignalIter'", "limit"="$signalIndex"!][!//
[!CALL "Handle", "suffix"="'DidMgrIoDidCemrLength'"!][!//
typedef uint8 Dcm_CfgDidMgrSupportedDIDRefType;
typedef uint16 Dcm_DidMgrDidLengthType;
typedef uint16 Dcm_CfgDidMgrSignalLengthType;
typedef Dcm_CfgNetBufferSizeMemType Dcm_CfgDidMgrOptimizedDidLengthType;
[!CALL "Handle", "suffix"="'DidMgrIoCtrlSRHandlersRef'"!][!//
# if (DCM_DIDMGR_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiDid"!][!//
# endif
[!CALL "Handle", "suffix"="'RidMgrOpHandle'", "limit"="$ridIndex"!][!//
typedef uint8 Dcm_CfgRidMgrRoutineInfoByteMemType;
[!CALL "Handle", "suffix"="'RidMgrInfoHandle'", "limit"="$ridCount"!][!//
# if (DCM_RIDMGR_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiRid"!][!//
# endif
typedef uint8 Dcm_CfgMemMgrMemAddrType;
typedef uint32 Dcm_CfgMemMgrReqAddrType;
typedef uint32 Dcm_CfgMemMgrReqSizeType;
typedef uint8 Dcm_CfgMemMgrStateRefType;
[!CALL "Handle", "suffix"="'MemMgrMemMapIdx'"!][!//
# if (DCM_MEMMGR_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiMemory"!][!//
# endif
# if (DCM_OBDUDSIDMGR_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiObd"!][!//
# endif
[!CALL "AbiDiag"!][!//
[!CALL "Handle", "suffix"="'DiagSvc2ProtMap'"!][!//
[!CALL "Handle", "suffix"="'VarMgrDiagVariantId'"!][!//
typedef uint8 Dcm_CfgVarMgrBitSetBaseType;
typedef Dcm_CfgVarMgrBitSetBaseType Dcm_CfgVarMgrBitSetType[1];
[!CALL "AbiVariant"!][!//
# if (DCM_AUTHMGR_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiAuth"!][!//
# endif
# if (DCM_SVC_01_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc01"!][!//
# endif
[!CALL "Handle", "suffix"="'Svc06Mid2TidRef'"!][!//
# if (DCM_SVC_06_SUPPORT_ENABLED == STD_ON) && (DCM_OBDIDMGR_OBDMID_SUPPORT_BY_DCM_ENABLED == STD_ON)
[!CALL "AbiSvc06"!][!//
# endif
# if (DCM_SVC_08_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc08"!][!//
# endif
# if (DCM_SVC_09_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc09"!][!//
# endif
[!CALL "AbiSvc10"!][!//
# if (DCM_SVC_11_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc11"!][!//
# endif
[!IF "$svc19='true'"!][!//
# if (DCM_SVC_19_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc19"!][!//
# endif
[!ENDIF!][!//
[!IF "$svc27='true'"!][!//
# if (DCM_SVC_27_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc27"!][!//
# endif
[!ENDIF!][!//
[!IF "$svc28='true'"!][!//
# if (DCM_SVC_28_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc28"!][!//
# endif
[!ENDIF!][!//
# if (DCM_SVC_2C_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc2C"!][!//
# endif
[!IF "$svc85='true'"!][!//
# if (DCM_SVC_85_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc85"!][!//
# endif
[!ENDIF!][!//

# define DCM_START_SEC_CODE
# include "Dcm_MemMap.h"
# if (DCM_DIDMGR_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiDidApi"!][!//
# endif
# if (DCM_RIDMGR_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiRidApi"!][!//
# endif
# if (DCM_OBDUDSIDMGR_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiObdApi"!][!//
# endif
# if (DCM_SVC_2C_SUPPORT_ENABLED == STD_ON)
[!CALL "AbiSvc2CApi"!][!//
# endif
# define DCM_STOP_SEC_CODE
# include "Dcm_MemMap.h"
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
