[!NOCODE!][!//
[!/* ModuleSpecificDefines.generalDefineBlock. The original project uses
     Tongxin_THA6206 and LlvmHighTec. Like Fee, accept complete platform
     define names from EB resources if the project provides them. */!]
[!MACRO "PlatformDefines"!][!//
[!IF "count(as:modconf('EcuC'))>0"!][!//
[!VAR "processor" = "'DLT_PROCESSOR_TONGXIN_THA6206'"!][!//
[!VAR "compiler" = "'DLT_COMP_LLVMHIGHTEC'"!][!//
[!IF "ecu:has('Dlt.Processor')"!][!//
[!VAR "processor" = "ecu:get('Dlt.Processor')"!][!//
[!ELSEIF "node:refexists(as:modconf('vBaseEnv')/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)"!][!//
[!VAR "part" = "node:ref(as:modconf('vBaseEnv')/vBaseEnvGeneral/vBaseEnvTestedDerivativeRef)/vBaseEnvTestedDerivative"!][!//
[!IF "string-length($part)>0"!][!VAR "processor" = "concat('DLT_PROCESSOR_',text:toupper(translate($part,'-. ','___')))"!][!ENDIF!][!//
[!ENDIF!][!//
[!IF "ecu:has('Dlt.Compiler')"!][!VAR "compiler" = "ecu:get('Dlt.Compiler')"!][!ENDIF!][!//
[!IF "node:exists(as:modconf('Board')/BoardGeneral/BoardOsType)"!][!//
[!VAR "os" = "text:toupper(as:modconf('Board')/BoardGeneral/BoardOsType)"!][!//
[!IF "$os!='AUTOSAR' and $os!='OSEK'"!][!VAR "os" = "'NONE'"!][!ENDIF!][!//
#ifndef DLT_OSTYPE_[!"$os"!]
#define DLT_OSTYPE_[!"$os"!]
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
#ifndef DLT_USE_DUMMY_STATEMENT
#define DLT_USE_DUMMY_STATEMENT [!CALL "Std", "value"="$dummyKind!='None'"!]
#endif
#ifndef DLT_DUMMY_STATEMENT
#define DLT_DUMMY_STATEMENT(v)[!IF "$dummyKind='SelfAssignment'"!] (v)=(v)[!ELSEIF "$dummyKind='UserDefined'"!] USER_DUMMY_STATEMENT(v)[!ELSEIF "$dummyKind='VoidCast'"!] (void)(v)[!ENDIF!]
#endif
#ifndef DLT_DUMMY_STATEMENT_CONST
#define DLT_DUMMY_STATEMENT_CONST(v)[!IF "$dummyKind!='None'"!] (void)(v)[!ENDIF!]
#endif
[!IF "node:exists(as:modconf('EcuC')/EcucGeneral/CrcCheck)"!][!//
#ifndef DLT_CRC_CHECK
#define DLT_CRC_CHECK [!CALL "Std", "value"="as:modconf('EcuC')/EcucGeneral/CrcCheck='true'"!]
#endif
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')/EcucGeneral/AtomicBitAccessInBitfield)"!][!//
#ifndef DLT_ATOMIC_BIT_ACCESS_IN_BITFIELD
#define DLT_ATOMIC_BIT_ACCESS_IN_BITFIELD [!CALL "Std", "value"="as:modconf('EcuC')/EcucGeneral/AtomicBitAccessInBitfield='true'"!]
#endif
[!ENDIF!][!//
[!IF "node:exists(as:modconf('EcuC')/EcucGeneral/AtomicVariableAccess)"!][!//
[!VAR "atomic" = "substring-before(substring-after(as:modconf('EcuC')/EcucGeneral/AtomicVariableAccess,'Atomic'),'BitAccess')"!][!//
#ifndef DLT_ATOMIC_VARIABLE_ACCESS
#define DLT_ATOMIC_VARIABLE_ACCESS [!"num:i($atomic)"!]u
#endif
[!ENDIF!][!//
#ifndef [!"$processor"!]
#define [!"$processor"!]
#endif
#ifndef [!"$compiler"!]
#define [!"$compiler"!]
#endif
#ifndef DLT_GEN_GENERATOR_MSR
#define DLT_GEN_GENERATOR_MSR
#endif
[!VAR "order" = "''"!][!//
[!IF "node:exists(as:modconf('vSet')/vSetPlatform/vSetBitOrder)"!][!//
[!VAR "order" = "as:modconf('vSet')/vSetPlatform/vSetBitOrder"!][!//
[!ELSEIF "count(as:modconf('vSet'))=0 and node:exists(as:modconf('EcuC')/EcucGeneral/BitOrder)"!][!//
[!VAR "order" = "as:modconf('EcuC')/EcucGeneral/BitOrder"!][!//
[!ENDIF!][!//
[!IF "string-length($order)>0"!][!//
[!VAR "order" = "text:replace($order,'_to_','2')"!][!//
#ifndef DLT_CPUTYPE_BITORDER_[!"$order"!]
#define DLT_CPUTYPE_BITORDER_[!"$order"!]
#endif
[!ENDIF!][!//
#ifndef DLT_CONFIGURATION_VARIANT_PRECOMPILE
#define DLT_CONFIGURATION_VARIANT_PRECOMPILE 1
#endif
#ifndef DLT_CONFIGURATION_VARIANT_LINKTIME
#define DLT_CONFIGURATION_VARIANT_LINKTIME 2
#endif
#ifndef DLT_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE
#define DLT_CONFIGURATION_VARIANT_POSTBUILD_LOADABLE 3
#endif
#ifndef DLT_CONFIGURATION_VARIANT
#define DLT_CONFIGURATION_VARIANT [!IF "$linkTime='true'"!]DLT_CONFIGURATION_VARIANT_LINKTIME[!ELSE!]DLT_CONFIGURATION_VARIANT_PRECOMPILE[!ENDIF!]
#endif
#ifndef DLT_POSTBUILD_VARIANT_SUPPORT
#define DLT_POSTBUILD_VARIANT_SUPPORT STD_OFF
#endif
[!ELSE!][!//
#ifndef DLT_DUMMY_STATEMENT
# define DLT_DUMMY_STATEMENT(v) (void)(v)
#endif
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
