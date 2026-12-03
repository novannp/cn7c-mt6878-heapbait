// function: FUN_40008438 @ 0x40008438

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_40008438(long param_1,long param_2)

{
  char *pcVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  long lVar5;
  int *piVar6;
  long lVar7;
  long lVar8;
  undefined4 uVar9;
  
  uVar3 = FUN_4000a1b8();
  if (uVar3 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_emmc_control_400565ae);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar4 = -0x3ffcfff9;
    uVar3 = FUN_4000a1b8();
    if (uVar3 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
  }
  else {
    FUN_4000b684();
    lVar5 = FUN_40011d38(0,param_2,&LAB_40013b9c);
    if (lVar5 == 0) {
      iVar4 = -0x3ffeffff;
      FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    }
    else {
      piVar6 = (int *)FUN_40013cf0(lVar5,s_da_arg_function_400565bf);
      if ((((piVar6 == (int *)0x0) || (*piVar6 != 2)) || (lVar7 = FUN_40013694(), lVar7 == 0)) ||
         (((piVar6 = (int *)FUN_40013cf0(lVar5,s_da_arg_target_file_40054d96), piVar6 == (int *)0x0
           || (*piVar6 != 2)) || (lVar8 = FUN_40013694(), lVar8 == 0)))) {
        iVar4 = -0x3ffeffff;
        FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
      }
      else {
        iVar4 = FUN_4000fee8(lVar7,s_LIFE_CYCLE_STATUS_400565cf,0x40);
        if (iVar4 == 0) {
          uVar9 = 0x10;
          if (_DAT_400966c0 != 0) {
            uVar9 = 0x30;
          }
          if (_DAT_40096650 != 0) {
            uVar9 = 1;
          }
          iVar4 = (*(code *)PTR_FUN_4006c2a0)(uVar9,9,0,0,0,0,0);
          pcVar1 = s_WARNING_400565eb;
          if (iVar4 != -0x3ffcffe4) {
            pcVar1 = &DAT_400565f3;
          }
          pcVar2 = s_EXHAUSTED_400565e1;
          if (iVar4 != -0x3ffcffe3) {
            pcVar2 = pcVar1;
          }
          iVar4 = FUN_4000fe9c(pcVar2);
          iVar4 = FUN_40036190(param_1,lVar8,pcVar2,iVar4 + 1,s_LIFE_CYCLE_STATUS_400565cf);
          if (iVar4 != 0) {
            FUN_4000b6f4(s_Write_host_file_failed___s__40054db7,lVar8);
          }
        }
        else {
          FUN_4000b6f4(s_Unsupported_function__s___400565f6,lVar7);
          iVar4 = -0x3ffefffd;
        }
      }
      FUN_400136cc(lVar5);
    }
  }
  return iVar4;
}

