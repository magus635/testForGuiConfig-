[!NOCODE!][!//
[!/* ModuleSpecificDefines.generalDefineBlock. The original project uses
     Tongxin_THA6206 and LlvmHighTec. Like Fee, accept complete platform
     define names from EB resources if the project provides them. */!]
[!MACRO "PlatformDefines"!][!//
[!IF "count(as:modconf('EcuC'))>0"!][!//
[!VAR "processor" = "'MEMIF_PROCESSOR_TONGXIN_THA6206'"!][!//
[!VAR "compiler" = "'MEMIF_COMP_LLVMHIGHTEC'"!][!//
[!IF "ecu:has('MemIf.Processor')"!][!//
[!VAR "processor" = "ecu:get('MemIf.Processor')"!][!//
[!ELSEIF "node:refexists(as:modconf('vBaseEnv')/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)"!][!//
[!VAR "part" = "node:ref(as:modconf('vBaseEnv')/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)/vBaseEnvTestedDerivative"!][!//
[!IF "string-length($part)>0"!][!VAR "processor" = "concat('MEMIF_PROCESSOR_',text:toupper(translate($part,'-. ','___')))"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "ecu:has('MemIf.Compiler')"!][!VAR "compiler" = "ecu:get('MemIf.Compiler')"!][!ENDIF!][!//
[!IF "node:exists(as:modconf('Board')/BoardGeneral/BoardOsType)"!][!//
[!VAR "os" = "text:toupper(as:modconf('Board')/BoardGeneral/BoardOsType)"!][!//
[!IF "$os!='AUTOSAR' and $os!='OSEK'"!][!VAR "os" = "'NONE'"!][!ENDIF!][!//
#ifndef MEMIF_OSTYPE_[!"$os"!]
#define MEMIF_OSTYPE_[!"$os"!]
#endif
[!ENDIF!][!//
[!VAR "dummyKind" = "'None'"!][!//
[!/* None is an actual vSet enumeration literal. node:exists() would
     treat it as absent and could incorrectly pick the EcuC value. */!]
[!IF "count(as:modconf('vSet')/vSetGeneral/vSetDummyStatementKind)>0"!][!//
[!VAR "dummyKind" = "as:modconf('vSet')/vSetGeneral/vSetDummyStatementKind"!][!//
[!ELSEIF "node:exists(as:modconf('EcuC')/EcucGeneral/DummyStatementKind)"!][!//
[!VAR "dummyKind" = "as:modconf('EcuC')/EcucGeneral/DummyStatementKind"!][!//
[!ENDIF!][!//
#ifndef MEMIF_USE_DUMMY_STATEMENT
#define MEMIF_USE_DUMMY_STATEMENT [!CALL "Std", "value"="$dummyKind!='None'"!]
#endif
#ifndef MEMIF_DUMMY_STATEMENT
#define MEMIF_DUMMY_STATEMENT(v)[!IF "$dummyKind='SelfAssignment'"!] (v)=(v)[!ELSEIF "$dummyKind='UserDefined'"!] USER_DUMMY_STATEMENT(v)[!ELSEIF "$dummyKind='VoidCast'"!] (void)(v)[!ENDIF!]
#endif
#ifndef MEMIF_DUMMY_STATEMENT_CONST
#define MEMIF_DUMMY_STATEMENT_CONST(v)[!IF "$dummyKind!='None'"!] (void)(v)[!ENDIF!]
#endif
[!IF "node:exists(as:modconf('EcuC')/EcucGeneral/CrcCheck)"!][!//
#ifndef MEMIF_CRC_CHECK
#define MEMIF_CRC_CHECK [!CALL "Std", "value"="as:modconf('EcuC')/EcucGeneral/CrcCheck='true'"!]
#endif
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')/EcucGeneral/AtomicBitAccessInBitfield)"!][!//
#ifndef MEMIF_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define MEMIF_ATOMIC_BIT_ACCESS_IN_BITFIELD [!CALL "Std", "value"="as:modconf('EcuC')/EcucGeneral/AtomicBitAccessInBitfield='true'"!]
#endif
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')/EcucGeneral/AtomicVariableAccess)"!][!//
[!VAR "atomic" = "substring-before(substring-after(as:modconf('EcuC')/EcucGeneral/AtomicVariableAccess,'Atomic'),'BitAccess')"!][!//
#ifndef MEMIF_ATOMIC_VARIABLE_ACCESS
#define MEMIF_ATOMIC_VARIABLE_ACCESS [!"num:i($atomic)"!]u
#endif
[!ENDIF!][!//
#ifndef [!"$processor"!]
#define [!"$processor"!]
#endif
#ifndef [!"$compiler"!]
#define [!"$compiler"!]
#endif
#ifndef MEMIF_GEN_GENERATOR_MSR
#define MEMIF_GEN_GENERATOR_MSR
#endif
[!VAR "order" = "''"!][!//
[!IF "node:exists(as:modconf('vSet')/vSetPlatform/vSetBitOrder)"!][!//
[!VAR "order" = "as:modconf('vSet')/vSetPlatform/vSetBitOrder"!][!//
[!ELSEIF "count(as:modconf('vSet'))=0 and node:exists(as:modconf('EcuC')/EcucGeneral/BitOrder)"!][!//
[!VAR "order" = "as:modconf('EcuC')/EcucGeneral/BitOrder"!][!//
[!ENDIF!][!//
[!IF "string-length($order)>0"!][!//
[!VAR "order" = "text:replace($order,'_to_','2')"!][!//
#ifndef MEMIF_CPUTYPE_BITORDER_[!"$order"!]
#define MEMIF_CPUTYPE_BITORDER_[!"$order"!]
#endif
[!ENDIF!][!//
#ifndef MEMIF_CONFIGURATION_VARIANT_PRECOMPILE
#define MEMIF_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef MEMIF_CONFIGURATION_VARIANT_LINKTIME
#define MEMIF_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef MEMIF_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define MEMIF_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef MEMIF_CONFIGURATION_VARIANT
#define MEMIF_CONFIGURATION_VARIANT MEMIF_CONFIGURATION_VARIANT_PRECOMPILE
#endif
#ifndef MEMIF_POSTBUILD_VARIANT_SUPPORT
#define MEMIF_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif
[!ELSE!][!//
#ifndef MEMIF_DUMMY_STATEMENT
# define MEMIF_DUMMY_STATEMENT(v) (void)(v)
#endif
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
