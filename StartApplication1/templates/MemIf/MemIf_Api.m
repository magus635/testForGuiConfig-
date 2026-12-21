[!NOCODE!][!//
[!/* The optional MemIfMemHwAAPI container replaces the complete set
     of defaults. Write always goes through the MemIf wrapper. */!]
[!MACRO "Services"!][!NOCODE!][!//
[!CALL "Device"!][!//
[!IF "node:exists(MemIfMemHwAAPI)"!][!//
[!IF "count(MemIfMemHwAAPI/*)!=1"!][!//
[!ERROR!]At most one MemIfMemHwAAPI is allowed for [!"as:name(.)"!].[!ENDERROR!]
[!ENDIF!][!//
[!/* The BSWMD supplies Fee_* defaults even for an Ea target. Check
     actual ECUC presence before reading any explicit mapping. */!]
[!IF "not(node:exists(MemIfMemHwAAPI/MemIfMemHwAIncludeFile)) or not(node:exists(MemIfMemHwAAPI/MemIfMemHwARead)) or not(node:exists(MemIfMemHwAAPI/MemIfMemHwAWrite))"!][!//
[!ERROR!]Incomplete MemIfMemHwAAPI for [!"as:name(.)"!]. Check IncludeFile, Read and Write.[!ENDERROR!]
[!ENDIF!][!//
[!IF "not(node:exists(MemIfMemHwAAPI/MemIfMemHwAEraseImmediateBlock)) or not(node:exists(MemIfMemHwAAPI/MemIfMemHwAInvalidateBlock)) or not(node:exists(MemIfMemHwAAPI/MemIfMemHwACancel))"!][!//
[!ERROR!]Incomplete MemIfMemHwAAPI for [!"as:name(.)"!]. Check EraseImmediateBlock, InvalidateBlock and Cancel.[!ENDERROR!]
[!ENDIF!][!//
[!IF "not(node:exists(MemIfMemHwAAPI/MemIfMemHwAGetStatus)) or not(node:exists(MemIfMemHwAAPI/MemIfMemHwAGetJobResult)) or not(node:exists(MemIfMemHwAAPI/MemIfMemHwASetMode))"!][!//
[!ERROR!]Incomplete MemIfMemHwAAPI for [!"as:name(.)"!]. Check GetStatus, GetJobResult and SetMode.[!ENDERROR!]
[!ENDIF!][!//
[!VAR "driverHeader" = "normalize-space(MemIfMemHwAAPI/MemIfMemHwAIncludeFile)"!][!//
[!VAR "readService" = "normalize-space(MemIfMemHwAAPI/MemIfMemHwARead)"!][!//
[!VAR "writeService" = "normalize-space(MemIfMemHwAAPI/MemIfMemHwAWrite)"!][!//
[!VAR "eraseService" = "normalize-space(MemIfMemHwAAPI/MemIfMemHwAEraseImmediateBlock)"!][!//
[!VAR "invalidateService" = "normalize-space(MemIfMemHwAAPI/MemIfMemHwAInvalidateBlock)"!][!//
[!VAR "cancelService" = "normalize-space(MemIfMemHwAAPI/MemIfMemHwACancel)"!][!//
[!VAR "statusService" = "normalize-space(MemIfMemHwAAPI/MemIfMemHwAGetStatus)"!][!//
[!VAR "resultService" = "normalize-space(MemIfMemHwAAPI/MemIfMemHwAGetJobResult)"!][!//
[!VAR "modeService" = "normalize-space(MemIfMemHwAAPI/MemIfMemHwASetMode)"!][!//
[!ELSE!][!//
[!VAR "driverHeader" = "concat($api,'.h')"!][!//
[!VAR "readService" = "concat($api,'_Read')"!][!//
[!VAR "writeService" = "concat($api,'_Write')"!][!//
[!VAR "eraseService" = "concat($api,'_EraseImmediateBlock')"!][!//
[!VAR "invalidateService" = "concat($api,'_InvalidateBlock')"!][!//
[!VAR "cancelService" = "concat($api,'_Cancel')"!][!//
[!VAR "statusService" = "concat($api,'_GetStatus')"!][!//
[!VAR "resultService" = "concat($api,'_GetJobResult')"!][!//
[!VAR "modeService" = "concat($api,'_SetMode')"!][!//
[!ENDIF!][!//
[!ENDNOCODE!][!ENDMACRO!][!//
[!ENDNOCODE!][!//
