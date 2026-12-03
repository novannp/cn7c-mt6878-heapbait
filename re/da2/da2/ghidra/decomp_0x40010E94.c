// function: FUN_40010e94 @ 0x40010E94

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_40010e94(long param_1,long param_2)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  undefined1 auStack_b0 [120];
  long local_38;
  
  local_38 = DAT_40070a68;
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar1 = -0x3ffcfff9;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
  }
  else {
    FUN_4000fcd0(auStack_b0,0,0x78);
    _DAT_40090840 = auStack_b0;
    FUN_4003a788(auStack_b0,0,param_1,param_2);
    iVar1 = FUN_4000a5c8(param_1 + 8,*(undefined8 *)(param_2 + 0x18),s_Download_Started_400580cc);
    if ((iVar1 != 0) && (uVar2 = FUN_4000a1b8(), uVar2 < 3)) {
      FUN_4000a060(s_start_record_DL_info_failed__ign_400580dd);
    }
    iVar1 = FUN_400104ac(param_1);
    if (iVar1 == 0) {
      iVar1 = FUN_4000a778(s_Download_Finished_40058124,0,0,*(undefined4 *)(_DAT_40090840 + 0x18),
                           *(undefined4 *)(_DAT_40090840 + 0x1c),_DAT_40090840 + 0x30,0x41);
      if (iVar1 == 0) goto LAB_40010f9c;
      pcVar3 = s_end_record_DL_info_failed__40058136;
    }
    else {
      pcVar3 = s_download_preloader_data_failed__40058103;
    }
    FUN_4000b6f4(pcVar3);
  }
LAB_40010f9c:
  if (DAT_40070a68 == local_38) {
    return iVar1;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

