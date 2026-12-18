[!INCLUDE "Os_Common.m"!][!//
[!INCLUDE "Os_Owners.m"!][!//
[!INCLUDE "Os_XSignal.m"!][!//
#define OS_XSIGNAL_LCFG_SOURCE
#include "Std_Types.h"
#include "Os_XSignal_Lcfg.h"
#include "Os_XSignal.h"
#include "Os_Common.h"
#include "Os_Isr_Lcfg.h"
#include "Os_Lcfg.h"

[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
[!IF "$xsFrom=$core"!][!//
OS_LOCAL CONST(Os_XSigSendPortConfigType, OS_CONST) OsCfg_XSig_[!"$tx"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
[!IF "$xsTo=$core"!][!//
OS_LOCAL CONST(Os_XSigRecvPortConfigType, OS_CONST) OsCfg_XSig_[!"$rx"!];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_VAR_NOCACHE_NOINIT_UNSPECIFIED')"!][!//
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
[!IF "$xsFrom=$core"!][!//
OS_LOCAL VAR(Os_XSigChannelSendType, OS_VAR_NOINIT) OsCfg_XSig_[!"$xsName"!]_Send_Dyn;
OS_LOCAL VAR(Os_XSigSendDataType, OS_VAR_NOINIT)
  [!"$tx"!]_Data[[!"$xsBuffer"!]];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
[!IF "$xsTo=$core"!][!//
OS_LOCAL VAR(Os_XSigChannelRecvType, OS_VAR_NOINIT) OsCfg_XSig_[!"$xsName"!]_Recv_Dyn;
OS_LOCAL VAR(Os_XSigRecvDataType, OS_VAR_NOINIT)
  [!"$rx"!]_Data[[!"$xsBuffer"!]];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_VAR_NOCACHE_NOINIT_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
[!CALL "Section", "action"="'START'", "part"="'CONST_UNSPECIFIED'"!][!//
CONST(OSServiceIdType, OS_CONST) OsCfg_XSig_ServiceMap[OS_XSIGFUNCTIONIDX_COUNT + 1] =
{
[!LOOP "text:split(concat($apiList,$unusedApiList),' ')"!][!//
  OSServiceId_[!"."!],
[!ENDLOOP!][!//
  OSSERVICEID_COUNT
};
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
OS_LOCAL CONST(Os_XSigComDataConfigType, OS_CONST) OsCfg_XSig_[!"$xsName"!]_Buffer_Dyn[[!"$xsBuffer"!]] =
{
[!FOR "i"="0" TO "$xsSize - 1"!][!//
  {
    &([!"$tx"!]_Data[[!"$i"!]]),
    &([!"$rx"!]_Data[[!"$i"!]]),
    [!"$i"!]
  }[!IF "$i+1<$xsSize"!],[!ENDIF!]
[!ENDFOR!][!//
};
[!ENDLOOP!][!//
[!CALL "Section", "action"="'STOP'", "part"="'CONST_UNSPECIFIED'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!CALL "Section", "action"="'START'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!IF "$hasXSig='true'"!][!//
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
[!IF "$xsFrom=$core"!][!//
OS_LOCAL CONST(Os_XSigSendPortConfigType, OS_CONST) OsCfg_XSig_[!"$tx"!] =
{
  {
    &OsCfg_XSig_[!"$xsName"!]_Send_Dyn,
    &OsCfg_XSig_[!"$xsName"!]_Recv_Dyn,
    OsCfg_XSig_[!"$xsName"!]_Buffer_Dyn,
    (Os_XSigBufferIdxType)[!"$xsBuffer"!]
  },
  &OsCfg_Isr_[!"$xsIsr"!],
  &OsCfg_XSig_[!"$rx"!],
  &OsCfg_Core_[!"$core"!]
};
[!ENDIF!][!//
[!ENDLOOP!][!//
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
[!IF "$xsTo=$core"!][!//
OS_LOCAL CONST(Os_XSigRecvPortConfigType, OS_CONST) OsCfg_XSig_[!"$rx"!] =
{
  {
    &OsCfg_XSig_[!"$xsName"!]_Recv_Dyn,
    &OsCfg_XSig_[!"$xsName"!]_Send_Dyn,
    OsCfg_XSig_[!"$xsName"!]_Buffer_Dyn,
    (Os_XSigBufferIdxType)[!"$xsBuffer"!]
  },
  &OsCfg_XSig_[!"$tx"!]
};
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "XSReceivers"!][!//
[!LOOP "node:order(as:modconf('Os')/OsIsr/*)"!][!//
[!IF "contains($locations,concat('|',as:name(.),':',$core,'|'))"!][!//
[!IF "contains($xsReceivers,concat('|',as:name(.),'|'))"!][!//
[!VAR "rxIsr" = "as:name(.)"!][!//
[!VAR "provided" = "concat('|',text:join(OsIsrXSignalReceiver/OsIsrXSignalReceiverProvidedApis/*,'|'),'|')"!][!//
CONST(Os_XSigFunctionTableConfigType, OS_CONST) OsCfg_Isr_[!"$rxIsr"!]_FuncTable =
{
  {
[!LOOP "text:split($apiList,' ')"!][!//
    { [!IF "contains($provided,concat('|',.,'|'))"!]Os_XSigRecv_[!"."!][!ELSE!]NULL_PTR[!ENDIF!] },
[!ENDLOOP!][!//
    { NULL_PTR }
  }
};
CONST(Os_XSigRecvPortConfigRefType, OS_CONST) OsCfg_Isr_[!"$rxIsr"!]_PortRefs[OS_CFG_NUM_ISR_[!"text:toupper($rxIsr)"!]_PORTS + 1u] =
{
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
[!IF "$xsIsr=$rxIsr"!][!//
  &OsCfg_XSig_[!"$rx"!],
[!ENDIF!][!//
[!ENDLOOP!][!//
  NULL_PTR
};
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
OS_LOCAL CONST(Os_XSigIsrConfigRefType, OS_CONST) OsCfg_XSig_[!"$core"!]_IsrRefs[OS_CFG_NUM_XSIG_[!"$coreUpper"!]_ISRS + 1u] =
{
[!LOOP "text:split($isrNames,' ')"!][!//
  &OsCfg_Isr_[!"."!],
[!ENDLOOP!][!//
  NULL_PTR
};
CONST(Os_XSigConfigType, OS_CONST) OsCfg_XSig_[!"$core"!] =
{
  {
[!VAR "column" = "0"!][!//
[!LOOP "node:order(as:modconf('Os')/OsCore/*,'num:i(node:ref(OsCoreEcucCoreRef)/EcucCoreId)')"!][!//
[!VAR "target" = "as:name(.)"!][!//
[!VAR "ref" = "'NULL_PTR'"!][!//
[!LOOP "text:split($xsChannels,' ')"!][!//
[!CALL "XSChannel"!][!//
[!IF "$xsFrom=$core and $xsTo=$target"!][!//
[!VAR "ref" = "concat('&OsCfg_XSig_',$tx)"!][!//
[!BREAK!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!VAR "column" = "$column+1"!][!//
    [!"$ref"!][!IF "$column<$coreCount"!],[!ENDIF!]
[!ENDLOOP!][!//
  },
  OsCfg_XSig_[!"$core"!]_IsrRefs,
  (Os_ObjIdxType)OS_CFG_NUM_XSIG_[!"$coreUpper"!]_ISRS
};
[!ENDIF!][!//
[!CALL "Section", "action"="'STOP'", "part"="concat($tag,'_CONST_UNSPECIFIED')"!][!//
[!ENDLOOP!][!//
