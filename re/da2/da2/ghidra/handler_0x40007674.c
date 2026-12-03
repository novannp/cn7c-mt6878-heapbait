// function: HANDLER_40007674 @ 0x40007674

int HANDLER_40007674(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  int *piVar4;
  long lVar5;
  int iStack_74;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined4 uStack_44;
  undefined8 uStack_40;
  long lStack_38;
  
  lStack_38 = DAT_40070a68;
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_write_efuse_40055cf9);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar2 = -0x3ffcfff9;
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_400077b4;
  }
  FUN_4000b684();
  lVar3 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar3 == 0) {
    iVar2 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    goto LAB_400077b4;
  }
  piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_source_file_40054e6e);
  if (((piVar4 == (int *)0x0) || (*piVar4 != 2)) || (lVar5 = FUN_40013694(), lVar5 == 0)) {
    iVar2 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
  }
  else {
    uStack_40 = 0;
    uStack_44 = 0;
    iVar2 = FUN_40035bf0(param_1,lVar5,&uStack_40,&uStack_44,s_cmd_read_efuse_40055d41 + 9);
    if (iVar2 < 0) {
      FUN_4000b6f4(s_Read_host_file_failed___s__40054fff,lVar5);
LAB_4000784c:
      FUN_400136cc(lVar3);
      FUN_40035fcc(uStack_40);
      goto LAB_400077b4;
    }
    uStack_58 = 0;
    uStack_50 = 0;
    uStack_68 = 0;
    uStack_60 = 0;
    uStack_70 = 0;
    iStack_74 = 0;
    iVar2 = FUN_40038368(&iStack_74);
    if (iVar2 == 0) {
      if (iStack_74 != 0) goto LAB_40007800;
    }
    else {
      iStack_74 = 1;
LAB_40007800:
      FUN_400383b8(s_cmd_read_efuse_40055d41 + 9,&uStack_70);
      uVar1 = FUN_4000a1b8();
      if (uVar1 < 3) {
        FUN_4000a060(s_hash_binding__d__img_auth_requir_40054ee1,uStack_70._1_1_,uStack_70._2_1_);
      }
      if (uStack_70._3_1_ != '\0') {
        iVar2 = -0x3ffeffff;
        FUN_4000b6f4(s_Security_deny_for__efuse___40055d09);
        goto LAB_4000784c;
      }
    }
    iVar2 = FUN_4000b2c4(uStack_40,uStack_44,&uStack_70);
    if (iVar2 != 0) {
      FUN_4000b6f4(s_efuse_write_failed_0x_x___40055d25,iVar2);
    }
    FUN_40035fcc(uStack_40);
  }
  FUN_400136cc(lVar3);
LAB_400077b4:
  if (DAT_40070a68 == lStack_38) {
    return iVar2;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

