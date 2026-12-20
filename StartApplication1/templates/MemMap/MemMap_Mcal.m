[!NOCODE!][!//
[!/* Motor also ships stand-alone MCAL headers from its earlier THA6206
     integration. Those sections do not participate in the ECU's compatibility
     header. Resolve their SW-ADDR-METHODs through the normal allocation map. */!]
[!MACRO "McalSection", "symbol"="", "methodName"="", "alignment"="'UNSPECIFIED'"!][!//
[!CALL "Section", "dest"="concat($driver,'_MemMap.h')", "prefixName"="text:toupper($driver)", "symbolName"="$symbol", "methodRef"="concat('/MICROSAR_MemMap/SwAddrMethods/',$methodName)", "align"="$alignment", "sectionRef"="concat('/THA6_AS440/',$driver,'_Impl/ResourceConsumption/',text:toupper($driver),'_',$symbol)", "compatible"="'false'"!][!//
[!ENDMACRO!][!//

[!MACRO "McalHeaders"!][!//
[!LOOP "text:split($mcalDrivers,' ')"!][!//
[!VAR "driver" = "."!][!//
[!VAR "adcLayout" = "not(contains('|Can|Gpt|Pwm|Wdg|',concat('|',$driver,'|')))"!][!//
[!IF "$driver='Can' or $driver='Fls' or $driver='Spi'"!][!//
[!CALL "McalSection", "symbol"="'CODE'", "methodName"="'CODE'"!][!//
[!ENDIF!][!//
[!CALL "McalSection", "symbol"="'CODE_ASIL_D_GLOBAL'", "methodName"="'CODE'"!][!//
[!IF "$driver!='Fls'"!][!//
[!CALL "McalSection", "symbol"="'CONFIG_DATA_ASIL_D_GLOBAL_UNSPECIFIED'", "methodName"="'CONFIG_DATA'"!][!//
[!ELSE!][!//
[!CALL "McalSection", "symbol"="'CONST_UNSPECIFIED'", "methodName"="'CONST'"!][!//
[!ENDIF!][!//
[!CALL "McalSection", "symbol"="'CONST_ASIL_D_GLOBAL_UNSPECIFIED'", "methodName"="'CONST'"!][!//
[!LOOP "as:modconf('Os')/OsPublishedInformation/OsDerivativeInformation/*[1]/OsPhysicalCore/*"!][!//
[!VAR "cpu" = "num:i(OsPhysicalCoreId)"!][!//
[!VAR "locality" = "concat('_ASIL_D_CORE',$cpu,'_UNSPECIFIED')"!][!//
[!IF "$cpu=0 or ($cpu=1 and $driver!='Fls') or $driver='Wdg'"!][!//
[!CALL "McalSection", "symbol"="concat('CONFIG_DATA',$locality)", "methodName"="'CONFIG_DATA'"!][!//
[!ENDIF!][!//
[!IF "$adcLayout='true'"!][!//
[!CALL "McalSection", "symbol"="concat('CONST',$locality)", "methodName"="'CONST'"!][!//
[!ENDIF!][!//
[!CALL "McalSection", "symbol"="concat('VAR_CLEARED',$locality)", "methodName"="'VAR_CLEARED'"!][!//
[!IF "$driver='Can'"!][!//
[!CALL "McalSection", "symbol"="concat('VAR_INIT',$locality)", "methodName"="'VAR_INIT'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!CALL "McalSection", "symbol"="'VAR_CLEARED_ASIL_D_GLOBAL_UNSPECIFIED_NO_CACHEABLE'", "methodName"="'VAR_NOCACHE_CLEARED'"!][!//
[!IF "$adcLayout='true'"!][!//
[!CALL "McalSection", "symbol"="'VAR_INIT_ASIL_D_GLOBAL_UNSPECIFIED_NO_CACHEABLE'", "methodName"="'VAR_NOCACHE_INIT'"!][!//
[!ELSEIF "$driver='Can'"!][!//
[!CALL "McalSection", "symbol"="'VAR_CLEARED_ASIL_D_GLOBAL_UNSPECIFIED'", "methodName"="'VAR_CLEARED'"!][!//
[!ELSEIF "$driver='Gpt'"!][!//
[!CALL "McalSection", "symbol"="'VAR_CLEARED_ASIL_D_GLOBAL_32'", "methodName"="'VAR_CLEARED'", "alignment"="'32'"!][!//
[!ELSEIF "$driver='Wdg'"!][!//
[!CALL "McalSection", "symbol"="'VAR_INIT_ASIL_D_GLOBAL_UNSPECIFIED'", "methodName"="'VAR_INIT'"!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
