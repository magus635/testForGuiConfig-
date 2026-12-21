[!NOCODE!][!//
[!/* ConfigBlockRamBlockFunctions declares a private two-byte configuration
     ID followed by the selected CRC when no external RAM was supplied. */!]
[!MACRO "ConfigurationRam"!][!//
[!LOOP "NvMBlockDescriptor/*[NvMNvramBlockIdentifier=1]"!][!//
[!CALL "Addresses"!][!//
[!CALL "Integrity"!][!//
[!IF "$permanent='false'"!][!//
static VAR(uint8, NVM_PRIVATE_DATA) [!"$block"!]_RamBlock_au8[[!"num:i(2+$crcSize)"!]u];
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!MACRO "IntegrityBuffers", "kind"=""!][!//
[!LOOP "$blocks"!][!//
[!IF "NvMNvramBlockIdentifier!=1"!][!//
[!CALL "Integrity"!][!//
[!CALL "Addresses"!][!//
[!VAR "mirror" = "$permanent='true' or $explicitSync='true'"!][!//
[!IF "$kind='Crc' and $vendorBuffer='true' and $hasCrc='true' and $mirror='true'"!][!//
static VAR(uint8, NVM_PRIVATE_DATA) [!"$block"!]_Crc[[!"num:i($crcSize)"!]u];
[!ELSEIF "$kind='Mac' and $vendorBuffer='true' and $hasMac='true' and $mirror='true'"!][!//
static VAR(uint8, NVM_PRIVATE_DATA) [!"$block"!]_Mac[[!"num:i($macSize)"!]u];
[!ELSEIF "$kind='CompCrc' and $crcCompare='true'"!][!//
static VAR(uint8, NVM_PRIVATE_DATA) [!"$block"!]_CompCrc[[!"num:i($crcSize)"!]u];
[!ELSEIF "$kind='CompMac' and $macCompare='true'"!][!//
static VAR(uint8, NVM_PRIVATE_DATA) [!"$block"!]_CompMac[[!"num:i($macSize)"!]u];
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!ENDMACRO!][!//

[!/* The SIP uses negative bit-field widths for compile-time size checks.
     Automatic length treats the configured length as an upper limit. */!]
[!MACRO "LengthChecks", "memory"=""!][!//
[!VAR "opened" = "false()"!][!//
[!LOOP "$blocks"!][!//
[!IF "node:exists(NvMBlockLengthCheck) and NvMBlockLengthCheck='true'"!][!//
[!CALL "Addresses"!][!//
[!CALL "Integrity"!][!//
[!VAR "bytes" = "num:i(NvMNvBlockLength)"!][!//
[!VAR "embeddedCrc" = "num:i(0)"!][!//
[!IF "$vendorBuffer='false'"!][!VAR "embeddedCrc" = "num:i($crcSize)"!][!ENDIF!][!//
[!IF "$memory='RAM' and $permanent='true'"!][!//
[!IF "$opened='false'"!][!//
struct PermanentRamBlockLengthChecks {
[!VAR "opened" = "true()"!][!//
[!ENDIF!][!//
[!VAR "relation" = "'LessThan'"!][!//
[!IF "$autoLength='true'"!][!VAR "relation" = "'GreaterThan'"!][!//
[!ELSEIF "$strictLength='true'"!][!VAR "relation" = "'DoesNotMatch'"!][!ENDIF!][!//
  NvM_LengthCheck Block_[!"$block"!] : SizeOfRamBlock[!"$relation"!]ConfiguredLength([!"$ram"!], [!"$embeddedCrc"!]u, [!"$bytes"!]u);
[!ELSEIF "$memory='ROM' and $hasDefault='true'"!][!//
[!IF "$opened='false'"!][!//
struct PermRomBlockLengthCheck {
[!VAR "opened" = "true()"!][!//
[!ENDIF!][!//
[!IF "$autoLength='true'"!][!//
  NvM_LengthCheck Block_[!"$block"!] : SizeOfRomBlockLessThanSizeOfRamBlock([!"$rom"!], [!"$ram"!]);
[!ELSE!][!//
  NvM_LengthCheck Block_[!"$block"!] : SizeOfRomBlock[!IF "$strictLength='true'"!]DoesNotMatch[!ELSE!]LessThan[!ENDIF!]ConfiguredLength([!"$rom"!], [!"$bytes"!]u);
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDIF!][!//
[!ENDLOOP!][!//
[!IF "$opened='true'"!][!//
};
[!ENDIF!][!//
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
