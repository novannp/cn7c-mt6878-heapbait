// function: HANDLER_40004600 @ 0x40004600

undefined4 HANDLER_40004600(long param_1,long param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  int *piVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  long lVar8;
  char *pcVar9;
  undefined1 *puVar10;
  undefined4 uVar11;
  long lStack_108;
  undefined1 *puStack_100;
  uint uStack_f8;
  int iStack_f4;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined1 *puStack_c8;
  undefined8 uStack_c0;
  undefined1 *puStack_b8;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined1 auStack_a8 [64];
  undefined1 *puStack_68;
  undefined1 *puStack_60;
  long lStack_58;
  
  lStack_58 = DAT_40070a68;
  uVar2 = FUN_4000a1b8();
  if (uVar2 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_write_flash_4005534b);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar11 = 0xc0030007;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_40004830;
  }
  FUN_4000b684();
  FUN_4000fcd0(&uStack_b0,0,0x58);
  lVar4 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar4 == 0) {
    uVar11 = 0xc0010001;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    goto LAB_40004830;
  }
  piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_partition_40054e5d);
  if (((((piVar5 == (int *)0x0) || (*piVar5 != 2)) ||
       (puVar6 = (undefined1 *)FUN_40013694(), puVar6 == (undefined1 *)0x0)) ||
      (((piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_source_file_40054e6e), piVar5 == (int *)0x0 ||
        (*piVar5 != 2)) ||
       ((puVar7 = (undefined1 *)FUN_40013694(), puVar7 == (undefined1 *)0x0 ||
        ((piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_offset_4005535b), piVar5 == (int *)0x0 ||
         (*piVar5 != 2)))))))) || (lVar8 = FUN_40013694(), lVar8 == 0)) {
    uVar11 = 0xc0010001;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
  }
  else {
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 3) {
      FUN_4000a060(s_Download_partition___s__40054e92,puVar6);
    }
    uStack_c0 = 0;
    puStack_b8 = (undefined1 *)0x0;
    cVar1 = FUN_40016b98(puVar6,&uStack_c0);
    if (cVar1 == '\0') {
      pcVar9 = s_Cannot_find___s__on_current_devi_40055369;
LAB_4000489c:
      uVar11 = 0xc0010001;
      FUN_4000b6f4(pcVar9,puVar6);
    }
    else {
      puStack_68 = (undefined1 *)0x0;
      lVar8 = FUN_4000f834(lVar8);
      puStack_68 = (undefined1 *)((long)puStack_68 + lVar8);
      puStack_60 = puStack_b8;
      if (puStack_b8 < puStack_68 || puStack_b8 + -(long)puStack_68 == (undefined1 *)0x0) {
        uVar11 = 0xc0010001;
        FUN_4000b6f4(s___s_Base_address_0x_llx__is_larg_40055395,puVar6);
      }
      else {
        puVar10 = auStack_a8;
        uStack_b0 = (undefined4)uStack_c0;
        uStack_ac = uStack_c0._4_4_;
        puStack_60 = puStack_b8 + -(long)puStack_68;
        FUN_400146f4(puVar10,puVar6,0x40);
        puStack_c8 = &DAT_400584e0;
        iVar3 = FUN_400368bc(param_1,2,puVar7,&puStack_c8);
        if (iVar3 < 0) {
          pcVar9 = s_Get_host_file_size_failed___s__400553d8;
          puVar6 = puVar7;
          goto LAB_4000489c;
        }
        puVar6 = (undefined1 *)FUN_4000f834(puStack_c8);
        if (puStack_60 < puVar6) {
          pcVar9 = s_Host_file_size__llx__is_larger_t_400553f8;
          puVar10 = puVar6;
          puVar7 = puStack_60;
LAB_400047c8:
          uVar11 = 0xc0010001;
          FUN_4000b6f4(pcVar9,puVar10,puVar7);
        }
        else {
          puStack_60 = puVar6;
          uVar2 = FUN_4000a1b8();
          if (uVar2 < 3) {
            FUN_4000a060(s___s__storege_section_0x_x_0x_x___4005543f,puVar10,uStack_b0,uStack_ac,
                         puStack_68,puStack_60);
          }
          uStack_d8 = 0;
          uStack_d0 = 0;
          uStack_e8 = 0;
          uStack_e0 = 0;
          uStack_f0 = 0;
          iStack_f4 = 0;
          iVar3 = FUN_40038368(&iStack_f4);
          if (iVar3 == 0) {
            if (iStack_f4 != 0) goto LAB_40004904;
          }
          else {
            iStack_f4 = 1;
LAB_40004904:
            lStack_108 = 0;
            uStack_f8 = 0;
            iVar3 = FUN_4001704c(&uStack_b0,&lStack_108,&uStack_f8);
            if ((lStack_108 != 0) && (uVar2 = FUN_4000a1b8(), uVar2 < 3)) {
              FUN_4000a060(s_partition_list___s_4005547c,lStack_108);
            }
            if (iVar3 < 0) {
LAB_40004a4c:
              uVar11 = 0xc0010001;
              goto LAB_40004810;
            }
            if (uStack_f8 == 0) {
              FUN_40017314(lStack_108);
            }
            else {
              uVar2 = 0;
              lVar8 = lStack_108;
              do {
                FUN_400383b8(lVar8,&uStack_f0);
                if (((uStack_f0._3_1_ == '\x01') || (uStack_f0._2_1_ == '\x01')) ||
                   (uStack_f0._1_1_ == '\x01')) {
                  FUN_4000b6f4(s_Security_deny_for___s___40054f08,lVar8);
                  FUN_40017314(lStack_108);
                  goto LAB_40004a4c;
                }
                lVar8 = lVar8 + 0x40;
                uVar2 = uVar2 + 1;
              } while (uVar2 < uStack_f8);
              FUN_40017314(lStack_108);
              if (iVar3 < 0) goto LAB_40004a4c;
            }
          }
          uVar2 = FUN_4000a1b8();
          if (uVar2 < 3) {
            FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,puVar10,puStack_68,puStack_60);
          }
          puStack_100 = &LAB_400365e4;
          lStack_108 = param_1;
          FUN_40036468(param_1,puVar10);
          iVar3 = (*(code *)PTR_FUN_4006c298)(&uStack_b0,&lStack_108);
          FUN_40036780(param_1);
          if (iVar3 == 0) {
            iVar3 = FUN_4003599c(param_1,puVar7,&uStack_b0,&uStack_f0,0);
            if (iVar3 != 0) {
              pcVar9 = s_Write_partition__s__failed___s__4005507d;
              goto LAB_400047c8;
            }
            cVar1 = FUN_40037740(puVar10,puStack_68,puStack_60);
            if (cVar1 != '\0') {
              FUN_40016e1c();
            }
            FUN_4000a568();
            uVar11 = 0;
          }
          else {
            uVar11 = 0xc0010001;
            FUN_4000b6f4(s_Error__Erase___s__At_0x_llx__Len_40055196,puVar10,puStack_68,puStack_60,
                         iVar3);
          }
        }
      }
    }
  }
LAB_40004810:
  FUN_400136cc(lVar4);
LAB_40004830:
  if (DAT_40070a68 != lStack_58) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return uVar11;
}

