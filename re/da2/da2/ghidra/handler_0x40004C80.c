// function: HANDLER_40004c80 @ 0x40004C80

int HANDLER_40004c80(long param_1,long param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  int *piVar5;
  undefined1 *puVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  ulong uVar10;
  char *pcVar11;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  ulong uStack_a8;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined1 auStack_98 [64];
  ulong uStack_58;
  ulong uStack_50;
  long lStack_48;
  
  lStack_48 = DAT_40070a68;
  uVar2 = FUN_4000a1b8();
  if (uVar2 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_readback_flash_40055511);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar3 = -0x3ffcfff9;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_40004ed4;
  }
  FUN_4000b684();
  FUN_4000fcd0(&uStack_a0,0,0x58);
  lVar4 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar4 == 0) {
    iVar3 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    goto LAB_40004ed4;
  }
  piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_partition_40054e5d);
  if (((((piVar5 == (int *)0x0) || (*piVar5 != 2)) ||
       (puVar6 = (undefined1 *)FUN_40013694(), puVar6 == (undefined1 *)0x0)) ||
      ((((piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_target_file_40054d96), piVar5 == (int *)0x0 ||
         (*piVar5 != 2)) ||
        ((lVar7 = FUN_40013694(), lVar7 == 0 ||
         ((piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_offset_4005535b), piVar5 == (int *)0x0 ||
          (*piVar5 != 2)))))) || (lVar8 = FUN_40013694(), lVar8 == 0)))) ||
     (((piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_length_40055524), piVar5 == (int *)0x0 ||
       (*piVar5 != 2)) || (lVar9 = FUN_40013694(), lVar9 == 0)))) {
    pcVar11 = s_Required_XML_node_path_not_found_40054b57;
LAB_40004ea8:
    iVar3 = -0x3ffeffff;
    FUN_4000b6f4(pcVar11);
  }
  else {
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 3) {
      FUN_4000a060(s_Upload_partition___s__400554a7,puVar6);
    }
    cVar1 = FUN_40016b98(puVar6,&uStack_b0);
    if (cVar1 == '\0') {
      pcVar11 = s_Cannot_find___s__on_current_devi_40055369;
      iVar3 = -0x3ffeffff;
LAB_40004f18:
      FUN_4000b6f4(pcVar11,puVar6);
    }
    else {
      uStack_58 = FUN_4000f834(lVar8);
      if (uStack_a8 < uStack_58 || uStack_a8 - uStack_58 == 0) {
        pcVar11 = s_base_address_is_larger_than_part_40055532;
        goto LAB_40004ea8;
      }
      uStack_a0 = uStack_b0;
      uStack_9c = uStack_ac;
      uStack_50 = uStack_a8 - uStack_58;
      FUN_400146f4(auStack_98,puVar6,0x40);
      iVar3 = FUN_4000ff48(lVar9,&DAT_40054df7,4);
      uVar10 = uStack_50;
      if ((iVar3 == 0) || ((uVar10 = FUN_4000f834(lVar9), uVar10 != 0 && (uVar10 <= uStack_50)))) {
        uStack_50 = uVar10;
        iVar3 = FUN_40035fd8(param_1,lVar7,&uStack_a0);
        if (iVar3 != 0) {
          pcVar11 = s_Readback_partition__s__data_fail_400554ec;
          puVar6 = auStack_98;
          goto LAB_40004f18;
        }
      }
      else {
        iVar3 = -0x3ffeffff;
        FUN_4000b6f4(s_Read_length__llx__is_larger_than_40055562);
      }
    }
  }
  FUN_400136cc(lVar4);
LAB_40004ed4:
  if (DAT_40070a68 != lStack_48) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return iVar3;
}

