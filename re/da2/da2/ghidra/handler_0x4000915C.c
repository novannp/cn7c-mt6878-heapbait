// function: HANDLER_4000915c @ 0x4000915C

int HANDLER_4000915c(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  int *piVar4;
  long lVar5;
  char *pcVar6;
  undefined8 uStack_48;
  undefined4 uStack_3c;
  long lStack_38;
  
  lStack_38 = DAT_40070a68;
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_get_downloaded_image_feedbac_400569ae);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar2 = -0x3ffcfff9;
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_4000929c;
  }
  FUN_4000b684();
  lVar3 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar3 == 0) {
    iVar2 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    goto LAB_4000929c;
  }
  piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_target_file_40054d96);
  if (((piVar4 == (int *)0x0) || (*piVar4 != 2)) || (lVar5 = FUN_40013694(), lVar5 == 0)) {
    pcVar6 = s_Required_XML_node_path_not_found_40054b57;
    iVar2 = -0x3ffeffff;
LAB_40009278:
    FUN_4000b6f4(pcVar6);
  }
  else {
    uStack_3c = 0;
    uStack_48 = 0;
    iVar2 = FUN_4000ab74(&uStack_48,&uStack_3c);
    if (iVar2 < 0) {
      pcVar6 = s_Get_all_downloaded_image_chksum_f_400569d0;
      goto LAB_40009278;
    }
    iVar2 = FUN_40036190(param_1,lVar5,uStack_48,uStack_3c,s_mt6319_init_sdev_4005cf2a + 0xd);
    if (iVar2 != 0) {
      FUN_4000b6f4(s_Write_host_file_failed___s__40054db7,lVar5);
    }
  }
  FUN_400136cc(lVar3);
LAB_4000929c:
  if (DAT_40070a68 == lStack_38) {
    return iVar2;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

