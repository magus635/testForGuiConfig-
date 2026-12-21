[!INCLUDE "Dlt_Model.m"!][!//
[!INCLUDE "Dlt_Layout.m"!][!//
[!INCLUDE "Dlt_Tables.m"!][!//
[!VAR "defaultLevel" = "$level"!][!//
[!VAR "localChannels" = "$channelCount"!][!//
[!VAR "localSwcs" = "$swcCount"!][!//
[!VAR "partRef" = "''"!][!//
#define DLT_LCFG_SOURCE
#include "Dlt_Lcfg.h"
[!IF "$pdur='true'"!][!//
#include "Dlt.h"
[!IF "$nv='true'"!][!//
#include "NvM.h"
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
[!FOR "rev"="0" TO "$partitionCount - 1"!][!//
#include "Dlt_Lcfg_[!"text:split($partitions,'|')[num:i($partitionCount - $rev)]"!].h"
[!ENDFOR!][!//
[!ELSE!][!//
#include "Rte_Dlt.h"
[!ENDIF!][!//
[!IF "$multi='true'"!][!//
[!CALL "OwnerIndex","path"="string(DltGeneral/DltBufOvflwHandlingEcucPartitionRef)"!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_BufOvflwHdlgType, DLT_CONST) Dlt_BufOvflwHdlg[1] = {
  { [!"num:i($partIndex)"!]u }
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!CALL "OwnerIndex","path"="string(DltGeneral/DltDemMasterEcucPartitionRef)"!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_DemType, DLT_CONST) Dlt_Dem[1] = {
  { [!"num:i($partIndex)"!]u }
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_ExtCoreIdType, DLT_CONST) Dlt_ExtCoreId[[!"num:i($externalCores)"!]] = {
[!FOR "external"="0" TO "$externalCores - 1"!][!//
[!VAR "mappedApp" = "-1"!][!//
[!VAR "osRow" = "0"!][!//
[!LOOP "$osApps"!][!//
[!IF "$mappedApp<0 and contains($partitions,concat('|',as:name(.),'|')) and num:i(node:ref(OsApplicationCoreRef)/EcucCoreId)=$external"!][!//
[!VAR "mappedApp" = "$osRow"!][!//
[!ENDIF!][!//
[!VAR "osRow" = "$osRow+1"!][!//
[!ENDLOOP!][!//
  { [!IF "$mappedApp<0"!]DLT_NO_OSAPPLICATIONIDXOFEXTCOREID[!ELSE!][!"num:i($mappedApp)"!]u[!ENDIF!] }[!IF "$external+1<$externalCores"!],[!ENDIF!]
[!ENDFOR!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ELSE!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_LogChanInfoRomType, DLT_CONST) Dlt_LogChanInfoRom[[!"num:i($channelCount)"!]] = {
[!CALL "LogInfoRows"!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//

#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_LogChannelType, DLT_CONST) Dlt_LogChannel[[!"num:i($channelCount)"!]] = {
[!VAR "row"="0"!][!//
[!LOOP "$channels"!][!//
[!CALL "ChannelRow"!][!IF "$row+1<$channelCount"!],[!ENDIF!]
[!VAR "row"="$row+1"!][!//
[!ENDLOOP!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!IF "$hasContexts='true'"!][!//
#define DLT_START_SEC_CONST_8
#include "Dlt_MemMap.h"
CONST(Dlt_LogChannelIndType, DLT_CONST) Dlt_LogChannelInd[[!"num:i($mapSize)"!]] = {
[!CALL "ContextRows","indices"="'true'"!][!//
};
#define DLT_STOP_SEC_CONST_8
#include "Dlt_MemMap.h"
[!ENDIF!][!//

[!IF "$multi='true'"!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_OsAppId2PartIdxType, DLT_CONST) Dlt_OsAppId2PartIdx[[!"num:i($partitionCount)"!]] = {
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
[!CALL "PartInfo"!][!//
  { 0u, [!"num:i($partIndex)"!]u }[!IF "$partIndex+1<$partitionCount"!],[!ENDIF!]
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_OsApplicationType, DLT_CONST) Dlt_OsApplication[[!"num:i($osRows)"!]] = {
[!IF "$multi='true'"!][!//
[!VAR "osRow" = "0"!][!//
[!LOOP "$osApps"!][!//
[!VAR "external" = "num:i(node:ref(OsApplicationCoreRef)/EcucCoreId)"!][!//
[!CALL "InternalCore","ext"="$external"!][!//
  { [!CALL "Hex","v"="$external","w"="2"!], [!CALL "Hex","v"="$internal","w"="2"!], [!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!CALL "PartInfo"!][!"num:i($partIndex)"!]u[!ELSE!]DLT_NO_OSAPPID2PARTIDXIDXOFOSAPPLICATION[!ENDIF!] }[!IF "$osRow+1<$osRows"!],[!ENDIF!]
[!VAR "osRow" = "$osRow+1"!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
[!FOR "row"="0" TO "$osRows - 1"!][!//
  { [!CALL "Hex","v"="$osRows - $row - 1","w"="2"!], [!CALL "Hex","v"="$externalCores","w"="2"!] }[!IF "$row+1<$osRows"!],[!ENDIF!]
[!ENDFOR!][!//
[!ENDIF!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//

#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_PartitionIdentifiersType, DLT_CONST) Dlt_PartitionIdentifiers[[!"num:i($partitionCount)"!]] = {
[!IF "$multi='true'"!][!//
[!VAR "row" = "0"!][!//
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
  { [!"as:name(.)"!], [!"num:i($row)"!]u }[!IF "$row+1<$partitionCount"!],[!ENDIF!]
[!VAR "row" = "$row+1"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ELSE!][!//
  { DLT_COMMON_SHARED_MEMORY, 0u }
[!ENDIF!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"

[!IF "$pdur='true'"!][!//
[!IF "$rxEnabled='true'"!][!//
[!IF "$multi='false'"!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_RxPduType, DLT_CONST) Dlt_RxPdu[[!"num:i($rxCount)"!]] = {
[!LOOP "$rxPdus"!][!//
  { [!CALL "SizedHex","v"="$rxLength","max"="$rxLength"!], DltConf_DltRxPdu_[!"as:name(.)"!] }
[!ENDLOOP!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_RxSnv2RxPduType, DLT_CONST) Dlt_RxSnv2RxPdu[[!"num:i($rxCount)"!]] = {
[!LOOP "$rxPdus"!][!//
[!CALL "OwnerIndex","path"="string(DltEcucPartitionRef)"!][!//
  { 0u, [!"num:i($partIndex)"!]u }
[!ENDLOOP!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
[!IF "$multi='false'"!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_SessionType, DLT_CONST) Dlt_Session[[!"num:i($swcCount)"!]] = {
[!CALL "SwcRows","which"="'session'"!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_SwcType, DLT_CONST) Dlt_Swc[[!"num:i($swcCount)"!]] = {
[!CALL "SwcRows","which"="'swc'"!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!IF "$multi='false'"!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_SwcCallbackType, DLT_CONST) Dlt_SwcCallback[[!"num:i($swcCount)"!]] = {
[!CALL "SwcRows","which"="'callback'"!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
[!IF "$hasContexts='true'"!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_SwcContextType, DLT_CONST) Dlt_SwcContext[[!"num:i($contextCount)"!]] = {
[!CALL "ContextRows","indices"="'false'"!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//

[!IF "$multi='true'"!][!//
#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(Dlt_PCPartitionConfigType, DLT_CONST) Dlt_PCPartitionConfig[[!"num:i($partitionCount)"!]] = {
[!LOOP "$osApps"!][!//
[!IF "contains($partitions,concat('|',as:name(.),'|'))"!][!//
[!CALL "PartInfo"!][!//
  {
    Dlt_ContextRam[!"$suffix"!].raw
    , Dlt_Initialized[!"$suffix"!].raw
    , Dlt_LogChanInfoRam[!"$suffix"!].raw
    , Dlt_LogChanInfoRom[!"$suffix"!]
[!IF "$rxEnabled='true'"!][!//
    , [!IF "$localRx>0"!]Dlt_RxPdu[!ELSE!]NULL_PTR[!ENDIF!]
[!ENDIF!][!//
    , Dlt_Session[!"$suffix"!]
    , Dlt_SwcCallback[!"$suffix"!]
[!IF "$partitionCount>1 and $rxEnabled='true'"!][!//
    , [!"num:i($localRx)"!]u
[!ENDIF!][!//
  }[!IF "$partIndex+1<$partitionCount"!],[!ENDIF!]
[!ENDIF!][!//
[!ENDLOOP!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ELSE!][!//
#define DLT_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
VAR(Dlt_ContextRamUType, DLT_VAR_NO_INIT) Dlt_ContextRam;
#define DLT_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
VAR(Dlt_LogChanInfoRamUType, DLT_VAR_NO_INIT) Dlt_LogChanInfoRam;
#define DLT_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//

#define DLT_START_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
CONST(uint8, DLT_CONST) Dlt_LogChannelNames[[!"num:i(4*$channelCount+1)"!]] =
"[!LOOP "$channels"!][!"DltLogChannelId"!][!ENDLOOP!]";
CONST(Dlt_LogChannelNameType, DLT_CONST) Dlt_LogChannelNamesArray[[!"$channelCount"!]] =
{[!VAR "row"="0"!][!LOOP "$channels"!][!IF "$row>0"!], [!ENDIF!]{[!FOR "pos"="1" TO "4"!][!IF "$pos>1"!],[!ENDIF!]'[!"substring(DltLogChannelId,$pos,1)"!]'[!ENDFOR!]}[!VAR "row"="$row+1"!][!ENDLOOP!]};
[!INCLUDE "Dlt_DiagnosticIds.m"!][!//
CONST(uint8, DLT_CONST) Dlt_CoreMapping_ExtToInt[DLT_NUMBER_OF_EXTERNAL_CORES] =
{
[!IF "$multi='true'"!][!//
[!FOR "external"="0" TO "$externalCores - 1"!][!//
[!CALL "InternalCore","ext"="$external"!][!//
  [!IF "$external>0"!], [!ENDIF!][!"num:i($internal)"!]u
[!ENDFOR!][!//
[!ELSE!][!//
  0
[!ENDIF!][!//
};
CONST(uint8, DLT_CONST) Dlt_CoreMapping_IntToExt[DLT_NUMBER_OF_INTERNAL_CORES] =
{
[!IF "$multi='true'"!][!//
[!VAR "row"="0"!][!//
[!FOR "external"="0" TO "$externalCores - 1"!][!//
[!IF "contains($usedCores,concat('|',num:i($external),'|'))"!][!//
  [!IF "$row>0"!], [!ENDIF!][!"num:i($external)"!]u
[!VAR "row"="$row+1"!][!//
[!ENDIF!][!//
[!ENDFOR!][!//
[!ELSE!][!//
  0
[!ENDIF!][!//
};
#define DLT_STOP_SEC_CONST_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_VAR_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Dlt_MemMap.h"
[!ENDIF!][!//
#define DLT_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Dlt_MemMap.h"
VAR(boolean, DLT_VAR_CLEARED) Dlt_PreInitialized = FALSE;
#define DLT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Dlt_MemMap.h"
#define DLT_START_SEC_CODE
#include "Dlt_MemMap.h"
[!IF "$multi='false'"!][!//
[!CALL "InjectionFunctions"!][!//
[!ENDIF!][!//
#define DLT_STOP_SEC_CODE
#include "Dlt_MemMap.h"
