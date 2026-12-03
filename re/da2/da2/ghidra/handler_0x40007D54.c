// function: HANDLER_40007d54 @ 0x40007D54

int HANDLER_40007d54(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  int *piVar4;
  long lVar5;
  char *pcVar6;
  undefined4 uStack_9c;
  undefined8 uStack_98;
  undefined1 auStack_90 [88];
  long lStack_38;
  
  lStack_38 = DAT_40070a68;
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_set_cert_file_40055e29);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar2 = -0x3ffcfff9;
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_40007eb4;
  }
  FUN_4000b684();
  lVar3 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar3 == 0) {
    iVar2 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    goto LAB_40007eb4;
  }
  piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_source_file_40054e6e);
  if (((piVar4 == (int *)0x0) || (*piVar4 != 2)) || (lVar5 = FUN_40013694(), lVar5 == 0)) {
    iVar2 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
  }
  else {
    uStack_98 = 0;
    uStack_9c = 0;
    iVar2 = FUN_40035bf0(param_1,lVar5,&uStack_98,&uStack_9c,s_dui_cert_40055e8d + 4);
    if (iVar2 < 0) {
      FUN_4000b6f4(s_Read_host_file_failed___s__40054fff,lVar5);
    }
    else {
      FUN_4000fcd0(auStack_90,0,0x58);
      iVar2 = FUN_40016ee8(s_preloader_40055e3b,auStack_90);
      if (iVar2 < 0) {
        pcVar6 = s_No_boot_partition_found__40055e45;
      }
      else {
        iVar2 = FUN_4001023c(uStack_98,uStack_9c,auStack_90);
        if (iVar2 == 0) goto LAB_40007f08;
        pcVar6 = s_write_cert_file_failed__40055e5e;
      }
      FUN_4000b6f4(pcVar6);
    }
LAB_40007f08:
    FUN_40035fcc(uStack_98);
  }
  FUN_400136cc(lVar3);
LAB_40007eb4:
  if (DAT_40070a68 == lStack_38) {
    return iVar2;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

