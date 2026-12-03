// function: FUN_0208fc4c @ 0x208FC4C

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0208fc4c(undefined8 *param_1,long param_2,long *param_3,uint *param_4,char *param_5)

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
  
  local_88 = DAT_020c8e70;
  if ((((param_2 == 0) || (param_1 == (undefined8 *)0x0)) || (param_3 == (long *)0x0)) ||
     (param_4 == (uint *)0x0)) {
    FUN_02002c14(s_Invalid_parameters__02093000);
    uVar7 = 0xc0030007;
    goto LAB_0208fe38;
  }
  uVar3 = FUN_0200218c();
  if (uVar3 < 3) {
    FUN_02002034(s_Download_host_file__s_020b337f,param_2);
  }
  FUN_02005d84(auStack_4c0,0,0x400);
  uVar3 = _DAT_020da5bc;
  cVar2 = FUN_020063a8();
  puVar1 = &DAT_02095ef1;
  if (cVar2 != '\0') {
    puVar1 = &DAT_020b334d;
  }
  pcVar8 = s_WriteLocalFile_020b362a + 5;
  if (param_5 != (char *)0x0) {
    pcVar8 = param_5;
  }
  uVar6 = FUN_02005fac(param_2,0x200);
  uVar6 = FUN_0208fa84(param_2,uVar6);
  iVar4 = FUN_02004b40(auStack_4c0,0x400,s_<_xml_version__1_0__encoding__ut_020b3396,puVar1,pcVar8,
                       uVar6,uVar3);
  uVar5 = FUN_0200218c();
  if (uVar5 < 2) {
    FUN_02002034(s_ReadHostFile___s_020b3478,auStack_4c0);
  }
  (*(code *)param_1[1])(auStack_4c0,iVar4 + 1);
  FUN_02005d84(auStack_540,0,0x80);
  local_5d4 = 0x80;
  iVar4 = (*(code *)*param_1)(auStack_540,&local_5d4);
  if (iVar4 == 0) {
    local_550 = (char *)0x0;
    local_548 = 0;
    local_5d8 = 2;
    FUN_02002a7c(auStack_540,&local_550,&local_5d8,0x40);
    if ((*local_550 == 'O') && (local_550[1] == 'K')) {
      local_5dc = 0x80;
      iVar4 = (*(code *)*param_1)(auStack_5d0,&local_5dc);
      if (iVar4 == 0) {
        local_5d8 = 2;
        FUN_02002a7c(auStack_5d0,&local_550,&local_5d8,0x40);
        if ((*local_550 == 'O') && (local_550[1] == 'K')) {
          uVar5 = FUN_02005834(local_548);
          if (*param_3 == 0) {
LAB_0208ff04:
            *param_4 = uVar5;
            lVar9 = FUN_02003830(1,uVar5 + 4);
            *param_3 = lVar9;
            if (lVar9 == 0) {
              pcVar8 = s_fp_read_host_file_malloc_fail__020b34b2;
              goto LAB_0208fedc;
            }
          }
          else {
            if (*param_4 == 0) goto LAB_0208ff04;
            if (*param_4 <= uVar5) {
              pcVar8 = s_fp_read_host_file_buffer_is_too_s_020b348a;
              goto LAB_0208fedc;
            }
            *param_4 = uVar5;
          }
          (*(code *)param_1[1])(&DAT_0209516e,3);
          lVar9 = *param_3;
          if (uVar5 != 0) {
            uVar10 = 0;
            pcVar8 = s_USB_error_or_buffer_is_too_small_020b3186;
            do {
              local_5d4 = 0x80;
              iVar4 = (*(code *)*param_1)(auStack_540,&local_5d4);
              if (iVar4 != 0) goto LAB_0208fedc;
              local_5d8 = 1;
              FUN_02002a7c(auStack_540,&local_550,&local_5d8,0x40);
              if ((*local_550 != 'O') || (local_550[1] != 'K')) {
                pcVar8 = s_Host_notice_error_or_user_cancel_020b34d2;
                goto LAB_0208fedc;
              }
              (*(code *)param_1[1])(&DAT_0209516e,3);
              local_5d4 = uVar5 - uVar10;
              if (uVar3 <= uVar5 - uVar10) {
                local_5d4 = uVar3;
              }
              iVar4 = (*(code *)*param_1)(lVar9 + (ulong)uVar10,&local_5d4);
              if (iVar4 != 0) goto LAB_0208fedc;
              uVar10 = local_5d4 + uVar10;
              (*(code *)param_1[1])(&DAT_0209516e,3);
            } while (uVar10 < uVar5);
          }
          uVar7 = 0;
          *(undefined1 *)(lVar9 + (ulong)uVar5) = 0;
          goto LAB_0208fe38;
        }
        pcVar8 = s_Host_notice_error__020b336b;
      }
      else {
        pcVar8 = s_USB_error_or_buffer_is_too_small_020b3186;
      }
LAB_0208fedc:
      uVar7 = 0xc0010001;
      FUN_02002c14(pcVar8);
      (*(code *)param_1[1])(&DAT_02095fad,4);
      goto LAB_0208fe38;
    }
    pcVar8 = s_Host_notice_error__020b336b;
  }
  else {
    pcVar8 = s_USB_error_or_buffer_is_too_small_020b3186;
  }
  uVar7 = 0xc0010001;
  FUN_02002c14(pcVar8);
LAB_0208fe38:
  if (DAT_020c8e70 == local_88) {
    return uVar7;
  }
                    /* WARNING: Subroutine does not return */
  FUN_02090788();
}

