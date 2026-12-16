[!NOCODE!][!//
[!MACRO "DriverPragma", "opening"=""!][!//
[!IF "$kind='opt'"!][!//
# ifdef __ARMCC_VERSION
#  pragma clang optimize [!IF "$opening='true'"!]off[!ELSE!]on[!ENDIF!]
# elif defined __ghs__
#  pragma ghs [!IF "$opening='true'"!]Onone[!ELSE!]Odefault[!ENDIF!]
# elif defined __ICCARM__
#  pragma optimize=[!IF "$opening='true'"!]none[!ELSE!]default[!ENDIF!]
# elif defined __HIGHTEC__
#  pragma clang optimize [!IF "$opening='true'"!]off[!ELSE!]on[!ENDIF!]
# elif defined __TASKING__
#  pragma optimize=[!IF "$opening='true'"!]0[!ELSE!]1[!ENDIF!]
# endif
[!ELSE!][!//
[!VAR "attribute" = "'variable'"!][!//
[!IF "$kind='text' and $suffix!='SEC_EXCEPTION_HANDLER'"!][!VAR "attribute" = "'function'"!][!ENDIF!][!//
[!VAR "guard" = "true()"!][!//
[!IF "contains($suffix,'_CORE2') or contains($suffix,'_CORE3')"!][!//
# if defined(THA6_THA6412)
[!ELSEIF "contains($suffix,'_LMU2_') and $opening='true'"!][!//
# if defined(THA6_THA6206) || defined(THA6_THA6206D) || defined(THA6_THA6412) || defined(THA6_THA6104)
[!ELSEIF "contains($suffix,'_CORE1') or contains($suffix,'_LMU1_') or contains($suffix,'_LMU3_')"!][!//
# if defined(THA6_THA6206) || defined(THA6_THA6206D) || defined(THA6_THA6412)
[!ELSE!][!//
[!VAR "guard" = "false()"!][!//
[!ENDIF!][!//
[!IF "$opening='true'"!][!//
# ifdef __ARMCC_VERSION
#  pragma clang section [!"$kind"!]=".[!"$label"!]"
# elif defined __ghs__
#  pragma ghs section [!"$kind"!]=".[!"$label"!]"
# elif defined __ICCARM__
#  pragma default_[!"$attribute"!]_attributes = @ ".[!"$label"!]"
# elif defined __HIGHTEC__
#  pragma clang section [!"$kind"!]=".[!"$label"!]"
# elif defined __TASKING__
#  pragma section .[!"$kind"!]=[!"$label"!]
# endif
[!ELSE!][!//
# ifdef __ARMCC_VERSION
#  pragma clang section bss="" data="" text=""[!IF "$kind='rodata'"!] rodata=""[!ENDIF!]
# elif defined __ghs__
[!IF "$kind='rodata'"!][!//
#  pragma ghs section bss="" data="" text="" rodata=""
[!ELSE!][!//
#  pragma ghs section [!"$kind"!] = default
[!ENDIF!][!//
# elif defined __ICCARM__
#  pragma default_[!"$attribute"!]_attributes =
# elif defined __HIGHTEC__
#  pragma clang section bss="" data="" text=""[!IF "$kind='rodata'"!] rodata=""[!ENDIF!]
[!IF "$suffix!='SEC_VAR_INIT_GLOBAL_NO_CACHEABLE'"!][!//
# elif defined __TASKING__
#  pragma section restore
[!ENDIF!][!//
# endif
[!ENDIF!][!//
[!IF "$guard='true'"!][!//
# endif
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDMACRO!][!//

[!MACRO "PrivateAreas", "scope"="", "name"=""!][!//
[!CALL "DriverPair", "suffix"="concat('SEC_VAR_CLEARED_',$scope)", "kind"="'bss'", "label"="concat('private_',$name,'_bss')"!][!//
[!CALL "DriverPair", "suffix"="concat('SEC_VAR_INIT_',$scope)", "kind"="'data'", "label"="concat('private_',$name,'_data')"!][!//
[!CALL "DriverPair", "suffix"="concat('SEC_CODE_',$scope)", "kind"="'text'", "label"="concat('private_',$name,'_code')"!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
[!CALL "DriverPair", "suffix"="'SEC_VAR_INIT_GLOBAL_NO_CACHEABLE'", "kind"="'data'", "label"="'uncached_data'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_INIT_VAR_IRQ_VECTOR'", "kind"="'data'", "label"="'IRQ_init_vector'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_INIT_VAR_EXCEPTION_REG_INFO'", "kind"="'data'", "label"="'exceptionRegInfo'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_EXCEPTION_HANDLER'", "kind"="'text'", "label"="'exceptionHandler'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_VAR_CLEAR_GLOBAL_NO_CACHEABLE'", "kind"="'bss'", "label"="'uncached_bss'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_CODE_GLOBAL'", "kind"="'text'", "label"="'user_code'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_VAR_INIT_DFLASH'", "kind"="'rodata'", "label"="'dflash_data'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_VAR_CLEARED_GLOBAL'", "kind"="'bss'", "label"="'global_bss'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_VAR_CLEARED_GLOBAL_NO_CLEAR'", "kind"="'bss'", "label"="'unclear_bss'"!][!//
[!CALL "DriverPair", "suffix"="'SEC_VAR_INIT_GLOBAL'", "kind"="'data'", "label"="'global_data'"!][!//
[!CALL "PrivateAreas", "scope"="'PRIVATE_CLONE'", "name"="'clone'"!][!//
[!LOOP "node:order(as:modconf('Os')/OsPublishedInformation/OsDerivativeInformation/*[1]/OsPhysicalCore/*,'OsPhysicalCoreId')"!][!//
[!CALL "PrivateAreas", "scope"="concat('CORE',num:i(OsPhysicalCoreId))", "name"="concat('Core',num:i(OsPhysicalCoreId))"!][!//
[!ENDLOOP!][!//
[!FOR "index"="1" TO "3"!][!//
[!CALL "DriverPair", "suffix"="concat('SEC_VAR_INIT_LMU',$index,'_NO_CACHEABLE')", "kind"="'data'", "label"="concat('lmu',$index,'_uncached_data')"!][!//
[!ENDFOR!][!//
[!CALL "DriverPair", "suffix"="'OPTIMIZE_OFF'", "kind"="'opt'", "label"="''"!][!//
