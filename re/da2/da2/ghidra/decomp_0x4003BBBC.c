// function: FUN_4003bbbc @ 0x4003BBBC

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_4003bbbc(long param_1,long param_2)

{
  int iVar1;
  uint uVar2;
  long lVar3;
  char *pcVar4;
  undefined1 auStack_2d8 [520];
  undefined1 auStack_d0 [120];
  long local_58;
  
  local_58 = DAT_40070a68;
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar1 = -0x3ffcfff9;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_4003bdd8;
  }
  FUN_4000fcd0(auStack_d0,0,0x78);
  FUN_4000fcd0(auStack_2d8,0,0x208);
  _DAT_400968c0 = auStack_d0;
  _DAT_400968c8 = auStack_2d8;
  iVar1 = FUN_4003a91c(auStack_2d8);
  if (iVar1 < 0) {
    pcVar4 = s_init_engine_context_failed__stat_40067ced;
  }
  else {
    FUN_4003a788(_DAT_400968c0,0,param_1,param_2);
    iVar1 = FUN_4000a5c8(*(long *)(_DAT_400968c0 + 0x20) + 8,
                         *(undefined8 *)(*(long *)(_DAT_400968c0 + 0x28) + 0x18),
                         s_Download_Started_400580cc);
    if (iVar1 < 0) {
      uVar2 = FUN_4000a1b8();
      if (uVar2 < 5) {
        FUN_4000a060(s_ERR__start_record_device_action_f_40067efb,iVar1);
      }
      uVar2 = FUN_4000a1b8();
      if (uVar2 < 3) {
        FUN_4000a060(s_start_record_DL_history_failed__i_40067d18);
      }
    }
    lVar3 = FUN_4000d2f0(s_write_storage_proc_40067d40,&LAB_4003b31c,0,0x10,0x10000);
    if (lVar3 == 0) {
      FUN_4000b6f4(s_create_write_storage_proc_thread_40067d53);
      iVar1 = -0x3ffbfffe;
      goto LAB_4003bdd8;
    }
    FUN_4000d318();
    FUN_4003b620();
    FUN_4000cba4(_DAT_400968c8 + 0x198,0xffffffff);
    FUN_4000cba4(_DAT_400968c8 + 0x1c8,0xffffffff);
    iVar1 = FUN_4000a778(s_Download_Finished_40058124,*(undefined4 *)(_DAT_400968c8 + 0x1f8),
                         *(undefined4 *)(_DAT_400968c8 + 0x1fc),
                         *(undefined4 *)(_DAT_400968c0 + 0x18),*(undefined4 *)(_DAT_400968c0 + 0x1c)
                         ,_DAT_400968c0 + 0x30,0x41);
    if (-1 < iVar1) {
      FUN_4003aabc(_DAT_400968c8);
      uVar2 = FUN_4000a1b8();
      if (uVar2 < 3) {
        FUN_4000a060(s_Download_data_end__40067daa);
      }
      FUN_4000acf0();
      iVar1 = *(int *)(_DAT_400968c8 + 0x1fc);
      if (-1 < iVar1) {
        iVar1 = *(int *)(_DAT_400968c8 + 0x1f8);
      }
      goto LAB_4003bdd8;
    }
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s_ERR__end_record_device_action_fa_40067f2a,iVar1);
    }
    FUN_4003aabc(_DAT_400968c8);
    pcVar4 = s_end_record_DL_history_failed__st_40067d7d;
  }
  FUN_4000b6f4(pcVar4,iVar1);
LAB_4003bdd8:
  if (DAT_40070a68 == local_58) {
    return iVar1;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

