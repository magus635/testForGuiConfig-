[!NOCODE!][!//
[!/* Resolve application ownership once. Object short names also serve as
     C identifiers and must be unique in the generated public interface. */!]
[!VAR "owners" = "'|'"!][!//
[!VAR "locations" = "'|'"!][!//
[!VAR "appCores" = "'|'"!][!//
[!LOOP "$cores"!][!//
[!CALL "Core"!][!//
[!LOOP "node:order(as:modconf('Os')/OsApplication/*[OsApplicationCoreRef=$coreRef])"!][!//
[!VAR "owner" = "as:name(.)"!][!//
[!VAR "appCores" = "concat($appCores,$owner,':',$core,'|')"!][!//
[!LOOP "OsAppTaskRef/* | OsAppIsrRef/* | OsAppAlarmRef/* | OsAppCounterRef/* | OsAppScheduleTableRef/*"!][!//
[!VAR "object" = "as:name(node:ref(.))"!][!//
[!IF "string-length($object)=0"!][!ERROR!]Unresolved OS object [!"."!] in [!"$owner"!].[!ENDERROR!][!ENDIF!]
[!IF "contains($owners,concat('|',$object,':'))"!][!ERROR!]Duplicate application ownership of [!"$object"!].[!ENDERROR!][!ENDIF!]
[!VAR "owners" = "concat($owners,$object,':',$owner,'|')"!][!//
[!VAR "locations" = "concat($locations,$object,':',$core,'|')"!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!ENDLOOP!][!//
[!LOOP "as:modconf('Os')/OsResource/*"!][!//
[!VAR "resCore" = "''"!][!//
[!LOOP "node:refs(OsResourceAccessingApplication/*)"!][!//
[!VAR "resCore" = "substring-before(substring-after($appCores,concat('|',as:name(.),':')),'|')"!][!//
[!BREAK!][!//
[!ENDLOOP!][!//
[!VAR "locations" = "concat($locations,as:name(.),':',$resCore,'|')"!][!//
[!ENDLOOP!][!//

[!MACRO "Object"!][!NOCODE!][!//
[!VAR "name" = "as:name(.)"!][!//
[!VAR "owner" = "substring-before(substring-after($owners,concat('|',$name,':')),'|')"!][!//
[!VAR "location" = "substring-before(substring-after($locations,concat('|',$name,':')),'|')"!][!//
[!IF "string-length($location)=0"!][!ERROR!]Missing owner of Os object [!"$name"!].[!ENDERROR!][!ENDIF!]
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
