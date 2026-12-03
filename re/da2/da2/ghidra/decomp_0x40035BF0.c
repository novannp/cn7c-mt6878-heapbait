// function: FUN_40035bf0 @ 0x40035BF0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_40035bf0(undefined8 *param_1,long param_2,long *param_3,uint *param_4,char *param_5)

{
  undefined *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  undefined4 uVar7;
  char *pcVar8;
  long lVar9;
  uint uVar10;
  undefined4 local_5dc;
  undefined4 local_5d8;
  uint local_5d4;
  undefined1 auStack_5d0 [128];
  char *local_550;
  undefined8 local_548;
  undefined1 auStack_540 [128];
  undefined1 auStack_4c0 [1080];
  long local_88;
  
  local_88 = DAT_40070a68;
  if ((((param_2 == 0) || (param_1 == (undefined8 *)0x0)) || (param_3 == (long *)0x0)) ||
     (param_4 == (uint *)0x0)) {
    FUN_4000b6f4(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    uVar7 = 0xc0030007;
    goto LAB_40035ddc;
  }
  uVar3 = FUN_4000a1b8();
  if (uVar3 < 3) {
    FUN_4000a060(s_Download_host_file__s_40065c5d,param_2);
  }
  FUN_4000fcd0(auStack_4c0,0,0x400);
  uVar3 = _DAT_400965f4;
  cVar2 = FUN_40011738();
  puVar1 = &DAT_400572fb;
  if (cVar2 != '\0') {
    puVar1 = &DAT_40065c2b;
  }
  pcVar8 = s_WriteLocalFile_40065ee3 + 5;
  if (param_5 != (char *)0x0) {
    pcVar8 = param_5;
  }
  uVar6 = FUN_4000ffe0(param_2,0x200);
  uVar6 = FUN_400357d4(param_2,uVar6);
  iVar4 = FUN_4000eb74(auStack_4c0,0x400,s_<_xml_version__1_0__encoding__ut_40065c74,puVar1,pcVar8,
                       uVar6,uVar3);
  uVar5 = FUN_4000a1b8();
  if (uVar5 < 2) {
    FUN_4000a060(s_ReadHostFile___s_40065d56,auStack_4c0);
  }
  (*(code *)param_1[1])(auStack_4c0,iVar4 + 1);
  FUN_4000fcd0(auStack_540,0,0x80);
  local_5d4 = 0x80;
  iVar4 = (*(code *)*param_1)(auStack_540,&local_5d4);
  if (iVar4 == 0) {
    local_550 = (char *)0x0;
    local_548 = 0;
    local_5d8 = 2;
    FUN_4000b480(auStack_540,&local_550,&local_5d8,0x40);
    if ((*local_550 == 'O') && (local_550[1] == 'K')) {
      local_5dc = 0x80;
      iVar4 = (*(code *)*param_1)(auStack_5d0,&local_5dc);
      if (iVar4 == 0) {
        local_5d8 = 2;
        FUN_4000b480(auStack_5d0,&local_550,&local_5d8,0x40);
        if ((*local_550 == 'O') && (local_550[1] == 'K')) {
          uVar5 = FUN_4000f780(local_548);
          if (*param_3 == 0) {
LAB_40035ea8:
            *param_4 = uVar5;
            lVar9 = FUN_4000c3c8(1,uVar5 + 4);
            *param_3 = lVar9;
            if (lVar9 == 0) {
              pcVar8 = s_fp_read_host_file_malloc_fail__40065d90;
              goto LAB_40035e80;
            }
          }
          else {
            if (*param_4 == 0) goto LAB_40035ea8;
            if (*param_4 <= uVar5) {
              pcVar8 = s_fp_read_host_file_buffer_is_too_s_40065d68;
              goto LAB_40035e80;
            }
            *param_4 = uVar5;
          }
          (*(code *)param_1[1])(&DAT_400565f3,3);
          lVar9 = *param_3;
          if (uVar5 != 0) {
            uVar10 = 0;
            pcVar8 = s_USB_error_or_buffer_is_too_small_40065a64;
            do {
              local_5d4 = 0x80;
              iVar4 = (*(code *)*param_1)(auStack_540,&local_5d4);
              if (iVar4 != 0) goto LAB_40035e80;
              local_5d8 = 1;
              FUN_4000b480(auStack_540,&local_550,&local_5d8,0x40);
              if ((*local_550 != 'O') || (local_550[1] != 'K')) {
                pcVar8 = s_Host_notice_error_or_user_cancel_400584b8;
                goto LAB_40035e80;
              }
              (*(code *)param_1[1])(&DAT_400565f3,3);
              local_5d4 = uVar5 - uVar10;
              if (uVar3 <= uVar5 - uVar10) {
                local_5d4 = uVar3;
              }
              iVar4 = (*(code *)*param_1)(lVar9 + (ulong)uVar10,&local_5d4);
              if (iVar4 != 0) goto LAB_40035e80;
              uVar10 = local_5d4 + uVar10;
              (*(code *)param_1[1])(&DAT_400565f3,3);
            } while (uVar10 < uVar5);
          }
          uVar7 = 0;
          *(undefined1 *)(lVar9 + (ulong)uVar5) = 0;
          goto LAB_40035ddc;
        }
        pcVar8 = s_Host_notice_error__40065c49;
      }
      else {
        pcVar8 = s_USB_error_or_buffer_is_too_small_40065a64;
      }
LAB_40035e80:
      uVar7 = 0xc0010001;
      FUN_4000b6f4(pcVar8);
      (*(code *)param_1[1])(&DAT_40057ac7,4);
      goto LAB_40035ddc;
    }
    pcVar8 = s_Host_notice_error__40065c49;
  }
  else {
    pcVar8 = s_USB_error_or_buffer_is_too_small_40065a64;
  }
  uVar7 = 0xc0010001;
  FUN_4000b6f4(pcVar8);
LAB_40035ddc:
  if (DAT_40070a68 == local_88) {
    return uVar7;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

