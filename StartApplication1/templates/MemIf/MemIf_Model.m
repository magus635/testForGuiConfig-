[!NOCODE!][!//
[!/* CustomModelFactory: the configuration interface and the run-time
     implementation have independent compatibility versions. */!]
[!VAR "cfgMajor" = "num:i(6)"!][!//
[!VAR "cfgMinor" = "num:i(0)"!][!//
[!VAR "swMajor" = "num:i(4)"!][!//
[!VAR "swMinor" = "num:i(0)"!][!//
[!IF "count(MemIfGeneral/*)!=1 or not(node:exists(MemIfGeneral/MemIfDevErrorDetect)) or not(node:exists(MemIfGeneral/MemIfSafeBswChecks)) or not(node:exists(MemIfGeneral/MemIfVersionInfoApi))"!][!//
[!ERROR "MemIfGeneral requires exactly one instance with DevErrorDetect, SafeBswChecks and VersionInfoApi"!][!//
[!ENDIF!][!//
[!VAR "report" = "MemIfGeneral/MemIfDevErrorDetect='true'"!][!//
[!VAR "detect" = "$report='true' or MemIfGeneral/MemIfSafeBswChecks='true'"!][!//
[!VAR "devices" = "node:order(MemIfMemHwA/*,'MemIfMemHwAId')"!][!//
[!VAR "deviceCount" = "num:i(count($devices))"!][!//

[!MACRO "Std", "value"=""!][!IF "$value='true'"!]STD_ON[!ELSE!]STD_OFF[!ENDIF!][!ENDMACRO!]

[!/* Resolve the actual referenced general container. Its parent module
     definition may carry an API infix, e.g. /MICROSAR/Fee_30_FlexNor/Fee.
     MemIfMemHwA's own short name never determines the driver's API. */!]
[!MACRO "Device"!][!NOCODE!][!//
[!VAR "deviceId" = "num:i(MemIfMemHwAId)"!][!//
[!IF "not(node:refexists(MemIfMemHwARef))"!][!//
[!ERROR!]Unresolved MemIfMemHwARef in [!"as:name(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!VAR "general" = "node:ref(MemIfMemHwARef)/DEFINITION-NAME"!][!//
[!VAR "definition" = "node:ref(MemIfMemHwARef)/../DEFINITION-REF"!][!//
[!/* A renamed instance is grouped under a node with its container
     definition. Skip that grouping node to reach the module. */!]
[!IF "node:ref(MemIfMemHwARef)/../DEFINITION-NAME=$general"!][!//
[!VAR "definition" = "node:ref(MemIfMemHwARef)/../../DEFINITION-REF"!][!//
[!ENDIF!][!//
[!VAR "driver" = "text:split($definition,'/')[last()]"!][!//
[!IF "($general!='FeeGeneral' and $general!='EaGeneral') or $general!=concat($driver,'General')"!][!//
[!ERROR!]MemIf device [!"as:name(.)"!] must reference FeeGeneral or EaGeneral. Check [!"MemIfMemHwARef"!].[!ENDERROR!]
[!ENDIF!][!//
[!VAR "api" = "$driver"!][!//
[!VAR "infix" = "substring-before(substring-after($definition,concat('/',$driver,'_')),'/')"!][!//
[!IF "string-length($infix)>0"!][!VAR "api" = "concat($driver,'_',$infix)"!][!ENDIF!][!//
[!VAR "wrapper" = "concat('MemIf_',$api,'_WriteWrapper')"!][!//
[!ENDNOCODE!][!ENDMACRO!][!//

[!/* Each DeviceIndex is used directly as an array index by MemIf.c. */!][!//
[!IF "$deviceCount<1 or $deviceCount>16"!][!ERROR "MemIf requires between 1 and 16 MemIfMemHwA instances"!][!ENDIF!][!//
[!IF "node:exists(MemIfGeneral/MemIfNumberOfDevices)"!][!//
[!VAR "declaredCount" = "normalize-space(MemIfGeneral/MemIfNumberOfDevices)"!][!//
[!IF "not(text:match($declaredCount,'^([0-9]+|0[xX][0-9a-fA-F]+)$')) or num:i($declaredCount)!=$deviceCount"!][!//
[!ERROR!]MemIfNumberOfDevices must match the [!"$deviceCount"!] configured devices.[!ENDERROR!]
[!ENDIF!][!//
[!ENDIF!][!//
[!VAR "nextId" = "0"!][!//
[!VAR "used" = "'|'"!][!//
[!VAR "apis" = "'|'"!][!//
[!LOOP "$devices"!][!//
[!IF "not(node:exists(MemIfMemHwAId)) and not(node:exists(MemIfMemHwARef))"!][!//
[!ERROR "MemIf requires between 1 and 16 configured devices with an ID and a target"!][!//
[!ENDIF!][!//
[!IF "not(node:exists(MemIfMemHwAId)) or not(text:match(normalize-space(MemIfMemHwAId),'^([0-9]+|0[xX][0-9A-Fa-f]+)$')) or num:i(MemIfMemHwAId)!=$nextId"!][!//
[!ERROR!]MemIf device [!"as:name(.)"!] needs ID [!"num:i($nextId)"!]. Device IDs must be unique and contiguous from 0.[!ENDERROR!]
[!ENDIF!][!//
[!CALL "Device"!][!//
[!VAR "generalPath" = "node:path(node:ref(MemIfMemHwARef))"!][!//
[!IF "contains($used,concat('|',$generalPath,'|'))"!][!ERROR!]Duplicate MemIf target [!"$generalPath"!] on [!"as:name(.)"!].[!ENDERROR!][!ENDIF!]
[!IF "contains($apis,concat('|',$api,'|'))"!][!ERROR!]Duplicate MemIf API name [!"$api"!].[!ENDERROR!][!ENDIF!]
[!VAR "used" = "concat($used,$generalPath,'|')"!][!//
[!VAR "apis" = "concat($apis,$api,'|')"!][!//
[!VAR "nextId" = "$nextId+1"!][!//
[!ENDLOOP!][!//
[!/* Select the instances by definition. A general container can have
     a custom instance name or no children at all. */!]
[!LOOP "as:modconf('Fee')/*[DEFINITION-NAME='FeeGeneral'] | as:modconf('Ea')/*[DEFINITION-NAME='EaGeneral']"!][!//
[!IF "not(contains($used,concat('|',node:path(.),'|')))"!][!//
[!ERROR!]Missing MemIf device for [!"node:path(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDNOCODE!][!//
