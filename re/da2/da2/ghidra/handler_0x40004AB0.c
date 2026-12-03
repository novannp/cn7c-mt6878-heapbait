// function: HANDLER_40004ab0 @ 0x40004AB0

int HANDLER_40004ab0(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  int *piVar4;
  undefined1 *puVar5;
  long lVar6;
  char *pcVar7;
  undefined1 auStack_90 [8];
  undefined1 auStack_88 [80];
  long lStack_38;
  
  lStack_38 = DAT_40070a68;
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_readback_partition_40055490);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar2 = -0x3ffcfff9;
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_40004c20;
  }
  FUN_4000b684();
  FUN_4000fcd0(auStack_90,0,0x58);
  lVar3 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar3 == 0) {
    iVar2 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    goto LAB_40004c20;
  }
  piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_partition_40054e5d);
  if ((((piVar4 == (int *)0x0) || (*piVar4 != 2)) ||
      (puVar5 = (undefined1 *)FUN_40013694(), puVar5 == (undefined1 *)0x0)) ||
     (((piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_target_file_40054d96), piVar4 == (int *)0x0 ||
       (*piVar4 != 2)) || (lVar6 = FUN_40013694(), lVar6 == 0)))) {
    iVar2 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
  }
  else {
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 3) {
      FUN_4000a060(s_Upload_partition___s__400554a7,puVar5);
    }
    iVar2 = FUN_40016ee8(puVar5,auStack_90);
    if (iVar2 == 0) {
      iVar2 = FUN_40035fd8(param_1,lVar6,auStack_90);
      if (iVar2 == 0) goto LAB_40004c00;
      puVar5 = auStack_88;
      pcVar7 = s_Readback_partition__s__data_fail_400554ec;
    }
    else {
      pcVar7 = s_Cannot_find_partition__s__in_par_400554be;
      iVar2 = -0x3ffeffff;
    }
    FUN_4000b6f4(pcVar7,puVar5);
  }
LAB_40004c00:
  FUN_400136cc(lVar3);
LAB_40004c20:
  if (DAT_40070a68 == lStack_38) {
    return iVar2;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

