// function: FUN_400368bc @ 0x400368BC

undefined4 FUN_400368bc(undefined8 *param_1,uint param_2,long param_3,undefined8 *param_4)

{
  int iVar1;
  uint uVar2;
  undefined8 uVar3;
  char *pcVar4;
  undefined4 uVar5;
  undefined *puVar6;
  undefined4 local_498;
  undefined4 local_494;
  char *local_490;
  undefined8 local_488;
  undefined1 auStack_480 [1080];
  long local_48;
  
  local_48 = DAT_40070a68;
  if ((param_1 == (undefined8 *)0x0) || (param_3 == 0)) {
    uVar5 = 0xc0030007;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_40036ab4;
  }
  if (param_2 < 5) {
    puVar6 = (&PTR_s_MKDIR_400660d0)[(int)param_2];
    FUN_4000fcd0(auStack_480,0,0x400);
    FUN_4000fcd0(0x40096040,0,0x80);
    uVar3 = FUN_4000ffe0(param_3,0x200);
    uVar3 = FUN_400357d4(param_3,uVar3);
    iVar1 = FUN_4000eb74(auStack_480,0x400,s_<_xml_version__1_0__encoding__ut_40065fcd,puVar6,uVar3)
    ;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 3) {
      FUN_4000a060(s_Host_file_system_OP___s_400660b3,auStack_480);
    }
    (*(code *)param_1[1])(auStack_480,iVar1 + 1);
    local_494 = 0x80;
    iVar1 = (*(code *)*param_1)(0x40096040,&local_494);
    if (iVar1 == 0) {
      local_490 = (char *)0x0;
      local_488 = 0;
      local_498 = 1;
      FUN_4000b480(0x40096040,&local_490,&local_498,0x40);
      if ((*local_490 == 'O') && (local_490[1] == 'K')) {
        local_494 = 0x80;
        iVar1 = (*(code *)*param_1)(0x40096040,&local_494);
        if (iVar1 != 0) goto LAB_400369b4;
        local_498 = 2;
        FUN_4000b480(0x40096040,&local_490,&local_498,0x40);
        if ((*local_490 == 'O') && (local_490[1] == 'K')) {
          if (param_4 == (undefined8 *)0x0) {
            uVar5 = 0;
          }
          else {
            uVar5 = 0;
            *param_4 = local_488;
          }
          goto LAB_40036ab4;
        }
      }
      pcVar4 = s_Host_notice_error__40065c49;
    }
    else {
LAB_400369b4:
      pcVar4 = s_REVEIVING_CMD_Result_ERROR__40065ea9;
    }
  }
  else {
    pcVar4 = s_Unknown_file_system_operation__40066093;
  }
  uVar5 = 0xc0010001;
  FUN_4000b6f4(pcVar4);
LAB_40036ab4:
  if (DAT_40070a68 == local_48) {
    return uVar5;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

