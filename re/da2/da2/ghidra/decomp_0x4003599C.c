// function: FUN_4003599c @ 0x4003599C

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_4003599c(undefined8 *param_1,long param_2,long param_3,long param_4,long param_5)

{
  undefined *puVar1;
  long lVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  char *pcVar8;
  undefined4 local_518;
  undefined4 local_514;
  char *local_510;
  undefined8 uStack_508;
  undefined1 auStack_500 [128];
  undefined1 auStack_480 [1048];
  long local_68;
  
  local_68 = DAT_40070a68;
  uVar4 = FUN_4000a1b8();
  if ((((param_1 == (undefined8 *)0x0) || (param_2 == 0)) || (param_3 == 0)) || (param_4 == 0)) {
    uVar6 = 0xc0030007;
    if (uVar4 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
      uVar6 = 0xc0030007;
    }
  }
  else {
    if (uVar4 < 3) {
      FUN_4000a060(s_Download___s__with_file__s_40065b31,param_3 + 8,param_2);
    }
    FUN_4000fcd0(auStack_480,0,0x400);
    FUN_4000fcd0(auStack_500,0,0x80);
    uVar6 = _DAT_400965f4;
    cVar3 = FUN_40011738();
    puVar1 = &DAT_400572fb;
    if (cVar3 != '\0') {
      puVar1 = &DAT_40065c2b;
    }
    if ((DAT_400965e0 & 1) == 0) {
      pcVar8 = s_CHK_NO_40065c42;
    }
    else {
      cVar3 = FUN_40011738();
      pcVar8 = (char *)0x40065c3a;
      if (cVar3 != '\0') {
        pcVar8 = s_CHK_SHA256_40065c2f;
      }
    }
    lVar2 = param_3 + 8;
    if (param_5 != 0) {
      lVar2 = param_5;
    }
    uVar7 = FUN_4000ffe0(param_2,0x200);
    uVar7 = FUN_400357d4(param_2,uVar7);
    iVar5 = FUN_4000eb74(auStack_480,0x400,s_<_xml_version__1_0__encoding__ut_40065b4d,puVar1,pcVar8
                         ,lVar2,uVar7,uVar6);
    (*(code *)param_1[1])(auStack_480,iVar5 + 1);
    local_514 = 0x80;
    iVar5 = (*(code *)*param_1)(auStack_500,&local_514);
    if (iVar5 == 0) {
      local_510 = (char *)0x0;
      uStack_508 = 0;
      local_518 = 2;
      FUN_4000b480(auStack_500,&local_510,&local_518,0x40);
      if ((*local_510 == 'O') && (local_510[1] == 'K')) {
        *(long *)(param_4 + 0x18) = param_2;
        cVar3 = FUN_400379dc(param_3 + 8);
        if (cVar3 == '\0') {
          uVar6 = FUN_4003bbbc(param_3,param_4);
        }
        else {
          uVar6 = FUN_40010e94(param_3,param_4);
        }
        goto LAB_40035ba0;
      }
      pcVar8 = s_Host_notice_error__40065c49;
    }
    else {
      pcVar8 = s_USB_error_or_buffer_is_too_small_40065a64;
    }
    FUN_4000b6f4(pcVar8);
    uVar6 = 0xc0010001;
  }
LAB_40035ba0:
  if (DAT_40070a68 != local_68) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return uVar6;
}

