// function: FUN_40007c28 @ 0x40007C28

undefined4 FUN_40007c28(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  int *piVar4;
  long lVar5;
  undefined4 uVar6;
  
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_set_boot_mode_40055deb);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar6 = 0xc0030007;
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
  }
  else {
    FUN_4000b684();
    lVar3 = FUN_40011d38(0,param_2,&LAB_40013b9c);
    if (lVar3 == 0) {
      uVar6 = 0xc0010001;
      FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    }
    else {
      piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_mode_40055dfd);
      if (((piVar4 == (int *)0x0) || (*piVar4 != 2)) || (lVar5 = FUN_40013694(), lVar5 == 0)) {
        uVar6 = 0xc0010001;
        FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
      }
      else {
        iVar2 = FUN_4000ff48(lVar5,s_FASTBOOT_40055e09,0xf);
        if (iVar2 == 0) {
          thunk_FUN_40034f44();
          uVar6 = 0;
        }
        else {
          FUN_4000b6f4(s_Unsupported_mode__s___40055e12,lVar5);
          uVar6 = 0xc0010003;
        }
      }
      FUN_400136cc(lVar3);
    }
  }
  return uVar6;
}

