// function: FUN_40007a50 @ 0x40007A50

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_40007a50(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  int *piVar4;
  long lVar5;
  undefined4 uVar6;
  
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_reboot_40055d8c);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar1 = FUN_4000a1b8();
    if (4 < uVar1) {
      return 0xc0030007;
    }
    FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    return 0xc0030007;
  }
  FUN_4000b684();
  lVar3 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar3 == 0) {
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    return 0xc0010001;
  }
  piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_action_40055d97);
  if (((piVar4 == (int *)0x0) || (*piVar4 != 2)) || (lVar5 = FUN_40013694(), lVar5 == 0)) {
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
LAB_40007ba8:
    uVar6 = 0xc0010001;
    FUN_400136cc(lVar3);
  }
  else {
    thunk_FUN_40024bcc();
    _DAT_40090030 = s_cmd_reboot_40055d8c + 4;
    _DAT_40090040 = lVar5;
    iVar2 = FUN_4000ff48(lVar5,s_IMMEDIATE_40055da5,10);
    if ((iVar2 == 0) || (iVar2 = FUN_4000ff48(lVar5,s_WARM_RESET_40055daf,0xb), iVar2 == 0)) {
      _DAT_40090038 = FUN_4003d12c;
    }
    else {
      iVar2 = FUN_4000ff48(lVar5,s_COLD_RESET_40055dba,0xb);
      if (iVar2 == 0) {
        _DAT_40090038 = FUN_40035384;
      }
      else {
        iVar2 = FUN_4000ff48(lVar5,s_DISCONNECT_40055dc5,0xb);
        if (iVar2 != 0) {
          FUN_4000b6f4(s_Unknown_reboot_action___s_40055dd0,lVar5);
          goto LAB_40007ba8;
        }
        if ((DAT_400965e8 >> 1 & 1) != 0) {
          _DAT_400965e8 = 1;
        }
        _DAT_40090038 = FUN_4003d024;
      }
    }
    uVar6 = 0;
  }
  return uVar6;
}

