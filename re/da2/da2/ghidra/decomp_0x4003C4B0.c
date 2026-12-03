// function: FUN_4003c4b0 @ 0x4003C4B0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_4003c4b0(long param_1)

{
  int iVar1;
  uint uVar2;
  long lVar3;
  char *pcVar4;
  undefined1 auStack_270 [32];
  undefined1 auStack_250 [520];
  long local_48;
  
  local_48 = DAT_40070a68;
  if (param_1 == 0) {
    iVar1 = -0x3ffcfff9;
    uVar2 = FUN_4000a1b8();
    if (4 < uVar2) goto LAB_4003c5d8;
    pcVar4 = s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13;
    iVar1 = -0x3ffcfff9;
  }
  else {
    _DAT_400968c8 = auStack_250;
    _DAT_400968d0 = auStack_270;
    iVar1 = FUN_4003a91c(auStack_250);
    if (iVar1 < 0) goto LAB_4003c5d8;
    FUN_4003a740(_DAT_400968d0,*(undefined8 *)(param_1 + 0x50),param_1);
    lVar3 = FUN_4000d2f0(s_write_usb_proc_40067eaa,FUN_4003bf18,0,0x10,0x4000);
    if (lVar3 != 0) {
      FUN_4000d318();
      FUN_4003c308();
      FUN_4000cba4(_DAT_400968c8 + 0x198,0xffffffff);
      FUN_4000cba4(_DAT_400968c8 + 0x1c8,0xffffffff);
      FUN_4003aabc(_DAT_400968c8);
      uVar2 = FUN_4000a1b8();
      if (uVar2 < 3) {
        FUN_4000a060(s_Process_upload_data_40067ede);
      }
      iVar1 = *(int *)(_DAT_400968c8 + 0x1fc);
      if (-1 < iVar1) {
        iVar1 = *(int *)(_DAT_400968c8 + 0x1f8);
      }
      goto LAB_4003c5d8;
    }
    iVar1 = -0x3ffbfffe;
    uVar2 = FUN_4000a1b8();
    if (4 < uVar2) goto LAB_4003c5d8;
    pcVar4 = s_create_write_usb_proc_thread_fai_40067eb9;
  }
  FUN_4000a060(pcVar4);
LAB_4003c5d8:
  if (DAT_40070a68 != local_48) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return iVar1;
}

