// function: FUN_400092dc @ 0x400092DC

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_400092dc(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  int *piVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  undefined8 uVar9;
  undefined *puVar10;
  undefined8 *puVar11;
  long *plVar12;
  
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_get_system_property_400569f9);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar1 = FUN_4000a1b8();
    iVar2 = -0x3ffcfff9;
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
      iVar2 = -0x3ffcfff9;
    }
  }
  else {
    FUN_4000b684();
    lVar3 = FUN_40011d38(0,param_2,&LAB_40013b9c);
    if (lVar3 == 0) {
      FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
      iVar2 = -0x3ffeffff;
    }
    else {
      piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_key_40056a11);
      if (((((piVar4 == (int *)0x0) || (*piVar4 != 2)) || (lVar5 = FUN_40013694(), lVar5 == 0)) ||
          ((piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_target_file_40054d96), piVar4 == (int *)0x0
           || (*piVar4 != 2)))) || (lVar6 = FUN_40013694(), lVar6 == 0)) {
        iVar2 = -0x3ffeffff;
        FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
      }
      else {
        lVar7 = FUN_4000c344(0x800);
        if (lVar7 == 0) {
          FUN_4000b6f4(s_get_sys_prop_string_malloc_faile_40056a1c);
          FUN_400136cc(lVar3);
          return -0x3ffefff9;
        }
        uVar1 = FUN_4000a1b8();
        if (uVar1 < 3) {
          FUN_4000a060(s_get_system_property_for_DA_Key___40056a40,lVar5);
        }
        FUN_4000fcd0(lVar7,0,0x800);
        lVar8 = FUN_400146f4(lVar7,s_<_xml_version__1_0__encoding__ut_40056a64,0x800);
        iVar2 = FUN_4000ff48(lVar5,s_cmd_flash_all_400557d3 + 10,4);
        if (iVar2 == 0) {
          if (_DAT_40090118 != (long *)0x0) {
            plVar12 = _DAT_40090118;
            do {
              puVar10 = (undefined *)plVar12[2];
              if (((undefined *)plVar12[2] == (undefined *)0x0) &&
                 (puVar10 = &DAT_40056aaf, (code *)plVar12[3] != (code *)0x0)) {
                puVar10 = (undefined *)(*(code *)plVar12[3])();
              }
              iVar2 = FUN_4000eb74(lVar7 + lVar8,0x800 - lVar8,s_<item_key___s_>_s<_item>_40056ab4,
                                   plVar12[1],puVar10);
              plVar12 = (long *)*plVar12;
              lVar8 = lVar8 + iVar2;
            } while (plVar12 != (long *)0x0);
          }
        }
        else {
          puVar11 = (undefined8 *)&DAT_40090118;
          do {
            puVar11 = (undefined8 *)*puVar11;
            if (puVar11 == (undefined8 *)0x0) goto LAB_40009570;
            iVar2 = FUN_4000ff48(puVar11[1],lVar5,0x40);
          } while (iVar2 != 0);
          puVar10 = (undefined *)puVar11[2];
          if (puVar10 == (undefined *)0x0) {
            if ((code *)puVar11[3] == (code *)0x0) {
              puVar10 = &DAT_40056aaf;
            }
            else {
              puVar10 = (undefined *)(*(code *)puVar11[3])();
            }
          }
          iVar2 = FUN_4000eb74(lVar7 + lVar8,0x800 - lVar8,s_<item_key___s_>_s<_item>_40056ab4,
                               puVar11[1],puVar10);
          lVar8 = lVar8 + iVar2;
        }
LAB_40009570:
        uVar9 = FUN_40014680(lVar7,s_<_sys_prop>_40056aa3,0x800 - lVar8);
        iVar2 = FUN_40036190(param_1,lVar6,lVar7,uVar9,s_sys_prop_40056acd);
        if (iVar2 != 0) {
          FUN_4000b6f4(s_Write_host_file_failed___s__40054db7,lVar6);
        }
        thunk_FUN_4000c7b4(lVar7);
      }
      FUN_400136cc(lVar3);
    }
  }
  return iVar2;
}

