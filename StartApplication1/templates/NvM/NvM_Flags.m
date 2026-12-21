[!NOCODE!][!//
[!/* Order follows NvM_BlockDescriptorFlagsType. Read/write participation
     requires permanent RAM or an explicit mirror. The generated config RAM
     is special: it allows WriteAll without a configured RAM address. */!]
[!MACRO "Flags"!][!//
[!VAR "rawRead" = "node:exists(NvMSelectBlockForReadAll) and NvMSelectBlockForReadAll='true'"!][!//
[!VAR "rawPre" = "node:exists(NvMSelectBlockForPreReadAll) and NvMSelectBlockForPreReadAll='true'"!][!//
[!VAR "rawWrite" = "node:exists(NvMSelectBlockForWriteAll) and NvMSelectBlockForWriteAll='true'"!][!//
[!VAR "canRead" = "($permanent='true' or $explicitSync='true') and NvMBlockManagementType!='NVM_BLOCK_DATASET'"!][!//
[!VAR "cbEnd" = "NvMUseJobendCallback='true' or $jobExt!='NULL_PTR'"!][!//
[!VAR "cbInit" = "NvMUseInitCallback='true' or $initExt!='NULL_PTR'"!][!//
[!VAR "onRead" = "($rawRead='true' or $rawPre='true') and ($cbEnd='true' or $cbInit='true') and NvMInvokeCallbacksForReadAll='true'"!][!//
[!VAR "onWrite" = "$rawWrite='true' and $cbEnd='true' and NvMInvokeCallbacksForWriteAll='true'"!][!//
    {
      NVM_CALC_RAM_BLOCK_CRC_[!IF "node:exists(NvMCalcRamBlockCrc) and NvMCalcRamBlockCrc='true' and $hasCrc='true' and ($rawRead='true' or $rawPre='true')"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_BLOCK_WRITE_PROT_[!IF "NvMBlockWriteProt='true'"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_BLOCK_WRITE_BLOCK_ONCE_[!IF "NvMWriteBlockOnce='true'"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_RESISTANT_TO_CHANGED_SW_[!IF "NvMResistantToChangedSw='true'"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_SELECT_BLOCK_FOR_READALL_[!IF "$rawRead='true' and $rawPre='false' and $canRead='true'"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_SELECT_BLOCK_FOR_PRE_READALL_[!IF "$rawPre='true' and $canRead='true'"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_SELECT_BLOCK_FOR_WRITEALL_[!IF "$rawWrite='true' and ($explicitSync='true' or $permanent='true' or $id=1)"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_INVOKE_CALLBACKS_FOR_READALL_[!IF "$onRead='true'"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_INVOKE_CALLBACKS_FOR_WRITEALL_[!IF "$onWrite='true'"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_BLOCK_USE_SET_RAM_BLOCK_STATUS_[!IF "$ramStatus='true' and NvMBlockUseSetRamBlockStatus='true'"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_BLOCK_CHECK_LOSS_OF_REDUNDANCY_[!IF "NvMCheckLossOfRedundancy='true'"!]ON[!ELSE!]OFF[!ENDIF!],
      NVM_BLOCK_NOTIFY_BSWM_[!IF "NvMBswMBlockStatusInformation='true'"!]ON[!ELSE!]OFF[!ENDIF!]
    },
[!ENDMACRO!][!//
[!ENDNOCODE!][!//
