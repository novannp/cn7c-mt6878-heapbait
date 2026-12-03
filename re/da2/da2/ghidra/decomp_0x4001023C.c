// function: FUN_4001023c @ 0x4001023C

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_4001023c(long param_1,undefined4 param_2,long param_3)

{
  int iVar1;
  uint uVar2;
  ulong uVar3;
  char *pcVar4;
  uint unaff_w21;
  undefined4 local_8c;
  long local_88;
  ulong local_80;
  long local_78;
  undefined4 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 uStack_50;
  long local_48;
  
  local_48 = DAT_40070a68;
  if ((param_1 == 0) || (param_3 == 0)) {
    uVar2 = FUN_4000a1b8();
    iVar1 = -0x3ffcfff9;
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
      iVar1 = -0x3ffcfff9;
    }
    goto LAB_4001041c;
  }
  local_58 = 0;
  uStack_50 = 0;
  local_68 = 0;
  local_60 = 0;
  local_80 = 0;
  local_88 = 0;
  local_78 = param_1;
  local_70 = param_2;
  if (_DAT_40096650 == 0 && _DAT_400966c0 == 0) {
    if (_DAT_40096790 != 0) {
      local_60 = CONCAT44(_DAT_400967c0,_DAT_40096798);
      local_58 = _DAT_400967a0;
      uStack_50 = 0;
      local_68 = CONCAT44(_DAT_40096794,_DAT_40096790 + -0x11);
      uVar3 = FUN_4003faf8(&local_68);
      local_80 = CONCAT44(local_80._4_4_,(int)uVar3);
      goto LAB_4001032c;
    }
    pcVar4 = s_0123456789abcdefNo_storage_is_fo_40057ee1 + 0x10;
  }
  else {
    unaff_w21 = (uint)(_DAT_40096650 == 0);
    iVar1 = FUN_4003ffd0(unaff_w21,&local_78,&local_80);
    if (iVar1 == 0) {
      uVar3 = local_80 & 0xffffffff;
LAB_4001032c:
      uVar3 = uVar3 & 0xffffffff;
      local_88 = FUN_4000c3c8(1,uVar3);
      if (local_88 == 0) {
        FUN_4000b6f4(s_Cannot_alloc_0x_x__40057f19,uVar3);
        iVar1 = -0x3ffefff9;
        goto LAB_4001041c;
      }
      iVar1 = (*(code *)PTR_FUN_4006c288)(0,local_88,uVar3,param_3);
      if (iVar1 < 0) {
        pcVar4 = s_cert_file_invalid__40057f06;
LAB_40010410:
        FUN_4000b6f4(pcVar4);
      }
      else {
        local_8c = 0;
        if (_DAT_40096650 == 0 && _DAT_400966c0 == 0) {
          if (_DAT_40096790 != 0) {
            iVar1 = FUN_4003fdb8(&local_88,&local_78,&local_8c,&local_68);
          }
        }
        else {
          iVar1 = FUN_40040300(unaff_w21,&local_88,&local_78,&local_8c);
        }
        if (iVar1 != 0) {
          pcVar4 = s_cert_file_is_invalid__40057f2c;
          iVar1 = -0x3ffeffff;
          goto LAB_40010410;
        }
        iVar1 = (*(code *)PTR_FUN_4006c290)(0,local_88,local_80 & 0xffffffff,param_3);
        if (iVar1 < 0) {
          pcVar4 = s_write_cert_file_header_fail__40057f42;
          goto LAB_40010410;
        }
        iVar1 = (*(code *)PTR_FUN_4006c290)(local_8c,local_78,local_70,param_3);
        if (iVar1 < 0) {
          pcVar4 = s_write_cert_file_fail__40057f5f;
          goto LAB_40010410;
        }
      }
      thunk_FUN_4000c7b4(local_88);
      goto LAB_4001041c;
    }
    pcVar4 = s_cert_file_invalid__40057f06;
  }
  FUN_4000b6f4(pcVar4);
  iVar1 = -0x3ffeffff;
LAB_4001041c:
  if (DAT_40070a68 != local_48) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return iVar1;
}

