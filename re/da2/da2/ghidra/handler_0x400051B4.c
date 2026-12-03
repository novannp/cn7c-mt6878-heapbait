// function: HANDLER_400051b4 @ 0x400051B4

int HANDLER_400051b4(long param_1,long param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  int *piVar5;
  long lVar6;
  char *pcVar7;
  undefined8 uStack_c0;
  undefined1 *puStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  int iStack_94;
  undefined1 auStack_90 [8];
  undefined1 auStack_88 [64];
  undefined8 uStack_48;
  undefined8 uStack_40;
  long lStack_38;
  
  lStack_38 = DAT_40070a68;
  uVar2 = FUN_4000a1b8();
  if (uVar2 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_erase_partition_4005568f);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar2 = FUN_4000a1b8();
    iVar3 = -0x3ffcfff9;
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
      iVar3 = -0x3ffcfff9;
    }
    goto LAB_400052cc;
  }
  FUN_4000b684();
  lVar4 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar4 == 0) {
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    iVar3 = -0x3ffeffff;
    goto LAB_400052cc;
  }
  piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_partition_40054e5d);
  if (((piVar5 == (int *)0x0) || (*piVar5 != 2)) || (lVar6 = FUN_40013694(), lVar6 == 0)) {
    iVar3 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
  }
  else {
    cVar1 = FUN_40016cf0(s_ERASE_400556a3,lVar6);
    if (cVar1 == '\0') {
      FUN_4000fcd0(auStack_90,0,0x58);
      iVar3 = FUN_40016ee8(lVar6,auStack_90);
      if (iVar3 == 0) {
        iStack_94 = 0;
        iVar3 = FUN_40038368(&iStack_94);
        if (iVar3 == 0) {
          if (iStack_94 != 0) goto LAB_40005358;
        }
        else {
          iStack_94 = 1;
LAB_40005358:
          uStack_a8 = 0;
          uStack_a0 = 0;
          puStack_b8 = (undefined1 *)0x0;
          uStack_b0 = 0;
          uStack_c0 = 0;
          FUN_400383b8(lVar6,&uStack_c0);
          if (uStack_c0._3_1_ != '\0') {
            FUN_4000b6f4(s_Security_deny_for___s___40054f08,lVar6);
            FUN_400136cc(lVar4);
            iVar3 = -0x3ffdfffc;
            goto LAB_400052cc;
          }
        }
        cVar1 = FUN_4003794c(auStack_88);
        if (cVar1 != '\0') {
          FUN_40016e1c();
        }
        puStack_b8 = &LAB_400365e4;
        uStack_c0 = param_1;
        FUN_40036468(param_1,auStack_88);
        iVar3 = (*(code *)PTR_FUN_4006c298)(auStack_90,&uStack_c0);
        FUN_40036780(param_1);
        if (iVar3 != 0) {
          FUN_4000b6f4(s_Error__Erase___s__At_0x_llx__Len_40055196,auStack_88,uStack_48,uStack_40,
                       iVar3);
        }
        goto LAB_400052ac;
      }
      pcVar7 = s_Find___s__from_partition_table_f_400556c5;
    }
    else {
      pcVar7 = s_Erase___s__is_not_allowed__400556a9;
    }
    iVar3 = -0x3ffeffff;
    FUN_4000b6f4(pcVar7,lVar6);
  }
LAB_400052ac:
  FUN_400136cc(lVar4);
LAB_400052cc:
  if (DAT_40070a68 == lStack_38) {
    return iVar3;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

