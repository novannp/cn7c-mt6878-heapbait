// function: FUN_40035fd8 @ 0x40035FD8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_40035fd8(undefined8 *param_1,long param_2,long param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  char *pcVar5;
  undefined4 local_518;
  undefined4 local_514;
  char *local_510;
  undefined8 uStack_508;
  undefined1 auStack_500 [128];
  undefined1 auStack_480 [1064];
  long local_58;
  
  local_58 = DAT_40070a68;
  uVar1 = FUN_4000a1b8();
  if (((param_1 == (undefined8 *)0x0) || (param_2 == 0)) || (param_3 == 0)) {
    uVar3 = 0xc0030007;
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
      uVar3 = 0xc0030007;
    }
  }
  else {
    if (uVar1 < 3) {
      FUN_4000a060(s_Upload___s__to_file__s_40065db0,param_3 + 8,param_2);
    }
    FUN_4000fcd0(auStack_480,0,0x400);
    FUN_4000fcd0(auStack_500,0,0x80);
    uVar3 = _DAT_400965f8;
    uVar4 = FUN_4000ffe0(param_2,0x200);
    uVar4 = FUN_400357d4(param_2,uVar4);
    iVar2 = FUN_4000eb74(auStack_480,0x400,s_<_xml_version__1_0__encoding__ut_40065dc8,param_3 + 8,
                         uVar4,uVar3);
    (*(code *)param_1[1])(auStack_480,iVar2 + 1);
    local_514 = 0x80;
    iVar2 = (*(code *)*param_1)(auStack_500,&local_514);
    if (iVar2 == 0) {
      local_510 = (char *)0x0;
      uStack_508 = 0;
      local_518 = 2;
      FUN_4000b480(auStack_500,&local_510,&local_518,0x40);
      if ((*local_510 == 'O') && (local_510[1] == 'K')) {
        uVar3 = FUN_4003c4b0(param_3);
        goto LAB_40036158;
      }
      pcVar5 = s_Host_notice_error__40065c49;
    }
    else {
      pcVar5 = s_REVEIVING_CMD_Result_ERROR__40065ea9;
    }
    FUN_4000b6f4(pcVar5);
    uVar3 = 0xc0010001;
  }
LAB_40036158:
  if (DAT_40070a68 == local_58) {
    return uVar3;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

