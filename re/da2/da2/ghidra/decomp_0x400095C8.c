// function: FUN_400095c8 @ 0x400095C8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_400095c8(long param_1,long param_2)

{
  uint uVar1;
  long lVar2;
  int *piVar3;
  long lVar4;
  undefined4 uVar5;
  
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_host_supported_cmds_40056ad6);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar5 = 0xc0030007;
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
  }
  else {
    lVar2 = FUN_40011d38(0,param_2,&LAB_40013b9c);
    if (lVar2 == 0) {
      uVar5 = 0xc0010001;
      FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    }
    else {
      piVar3 = (int *)FUN_40013cf0(lVar2,s_da_arg_host_capability_40056aee);
      if (((piVar3 == (int *)0x0) || (*piVar3 != 2)) || (lVar4 = FUN_40013694(), lVar4 == 0)) {
        uVar5 = 0xc0010001;
        FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
        FUN_400136cc(lVar2);
      }
      else {
        if ((_DAT_400965c0 == 0) && (_DAT_400965c0 = FUN_4000c344(0x180), _DAT_400965c0 == 0)) {
          FUN_4000b6f4(s_malloc_host_info_buffer_failed__40056b05);
          FUN_400136cc(lVar2);
          return 0xc0010013;
        }
        FUN_4000fcd0(_DAT_400965c0,0,0x180);
        FUN_400146f4(_DAT_400965c0 + 0x80,lVar4,0xff);
        FUN_400136cc(lVar2);
        uVar5 = 0;
      }
    }
  }
  return uVar5;
}

