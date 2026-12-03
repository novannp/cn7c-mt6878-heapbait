// function: HANDLER_40007f18 @ 0x40007F18

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int HANDLER_40007f18(long param_1,long param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  long lVar5;
  int *piVar6;
  long lVar7;
  long lVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  char *pcVar12;
  undefined *puVar13;
  undefined8 in_stack_ffffffffffffff60;
  undefined8 uVar14;
  undefined4 uVar15;
  undefined8 in_stack_ffffffffffffff68;
  undefined8 uVar16;
  undefined4 uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 in_stack_ffffffffffffff80;
  undefined4 uVar20;
  
  uVar15 = (undefined4)((ulong)in_stack_ffffffffffffff60 >> 0x20);
  uVar17 = (undefined4)((ulong)in_stack_ffffffffffffff68 >> 0x20);
  uVar20 = (undefined4)((ulong)in_stack_ffffffffffffff80 >> 0x20);
  uVar2 = FUN_4000a1b8();
  if (uVar2 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_get_hw_info_40055ebd);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar2 = FUN_4000a1b8();
    if (4 < uVar2) {
      return -0x3ffcfff9;
    }
    FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    return -0x3ffcfff9;
  }
  FUN_4000b684();
  lVar5 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar5 == 0) {
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    return -0x3ffeffff;
  }
  piVar6 = (int *)FUN_40013cf0(lVar5,s_da_arg_target_file_40054d96);
  if (((piVar6 == (int *)0x0) || (*piVar6 != 2)) || (lVar7 = FUN_40013694(), lVar7 == 0)) {
    iVar4 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    goto LAB_40008080;
  }
  lVar8 = FUN_4000c3c8(1,0x800);
  if (lVar8 == 0) {
    FUN_400136cc(lVar5);
    FUN_4000b6f4(s_cmd_get_hw_info_malloc_failed___40055ecd);
    return -0x3ffefff9;
  }
  uVar3 = FUN_400353ac();
  uVar9 = thunk_FUN_40046c3c();
  uVar10 = FUN_40036af4();
  if (_DAT_40096650 == 0) {
    if (_DAT_400966c0 != 0) {
      uVar11 = FUN_4000b510(0x400966e2,0x14);
      pcVar12 = s_<_xml_version__1_0__encoding__ut_400560d6;
      puVar13 = &DAT_4005497a;
      uVar1 = _DAT_400966c4;
      uVar14 = _DAT_400966c8;
      uVar16 = _DAT_400966d0;
      uVar18 = _DAT_400966d8;
      uVar19 = uVar11;
      goto LAB_40008150;
    }
    if (_DAT_40096790 != 0) {
      uVar11 = FUN_4000b510(0x400967b2,0xc);
      pcVar12 = s_<_xml_version__1_0__encoding__ut_4005626e;
      puVar13 = &DAT_40056419;
      uVar1 = _DAT_40096798;
      uVar14 = CONCAT44(uVar15,_DAT_40096794);
      uVar16 = CONCAT44(uVar17,_DAT_4009679c);
      uVar18 = _DAT_400967a8;
      uVar19 = uVar11;
      uVar10 = CONCAT44(uVar20,_DAT_400967c0);
      goto LAB_40008150;
    }
    FUN_4000eb74(lVar8,0x800,s_<_xml_version__1_0__encoding__ut_4005641e,_DAT_400965d8,uVar3,uVar9,
                 &DAT_40054d2c);
    uVar11 = 0;
  }
  else {
    uVar11 = FUN_4000b510(0x40096698,0x10);
    pcVar12 = s_<_xml_version__1_0__encoding__ut_40055eed;
    puVar13 = &DAT_400560d1;
    uVar1 = _DAT_40096654;
    uVar14 = _DAT_40096658;
    uVar16 = _DAT_40096660;
    uVar18 = _DAT_40096668;
    uVar19 = _DAT_40096690;
    uVar10 = uVar11;
LAB_40008150:
    FUN_4000eb74(lVar8,0x800,pcVar12,_DAT_400965d8,uVar3,uVar9,puVar13,uVar1,uVar14,uVar16,uVar18,
                 uVar19,uVar10);
  }
  thunk_FUN_4000c7b4(uVar11);
  *(undefined1 *)(lVar8 + 0x7ff) = 0;
  iVar4 = FUN_4000ffe0(lVar8,0x800);
  iVar4 = FUN_40036190(param_1,lVar7,lVar8,iVar4 + 1,s_CMD_GET_HW_INFO_40054947 + 8);
  if (iVar4 != 0) {
    FUN_4000b6f4(s_Write_host_file_failed___s__40054db7,lVar7);
  }
  thunk_FUN_4000c7b4(lVar8);
LAB_40008080:
  FUN_400136cc(lVar5);
  return iVar4;
}

