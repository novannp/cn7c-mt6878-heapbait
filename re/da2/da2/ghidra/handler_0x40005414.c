// function: HANDLER_40005414 @ 0x40005414

int HANDLER_40005414(long param_1,long param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  long lVar6;
  int *piVar7;
  long lVar8;
  undefined *puVar9;
  char *pcVar10;
  long lVar11;
  ulong uVar12;
  long *plVar13;
  undefined *puVar14;
  char *pcVar15;
  long lVar16;
  long lStack_128;
  undefined1 *puStack_120;
  uint uStack_118;
  int iStack_114;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  ulong uStack_e0;
  long alStack_d8 [2];
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined1 auStack_c0 [64];
  ulong uStack_80;
  ulong uStack_78;
  long lStack_70;
  
  lStack_70 = DAT_40070a68;
  uVar2 = FUN_4000a1b8();
  if (uVar2 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_erase_flash_400556ed);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar3 = -0x3ffcfff9;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_400055e8;
  }
  FUN_4000b684();
  FUN_4000fcd0(&uStack_c8,0,0x58);
  lVar6 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar6 == 0) {
    iVar3 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    goto LAB_400055e8;
  }
  piVar7 = (int *)FUN_40013cf0(lVar6,s_da_arg_partition_40054e5d);
  if ((((((piVar7 == (int *)0x0) || (*piVar7 != 2)) || (lVar8 = FUN_40013694(), lVar8 == 0)) ||
       ((piVar7 = (int *)FUN_40013cf0(lVar6,s_da_arg_length_40055524), piVar7 == (int *)0x0 ||
        (*piVar7 != 2)))) ||
      ((puVar9 = (undefined *)FUN_40013694(), puVar9 == (undefined *)0x0 ||
       ((piVar7 = (int *)FUN_40013cf0(lVar6,s_da_arg_offset_4005535b), piVar7 == (int *)0x0 ||
        (*piVar7 != 2)))))) || (pcVar10 = (char *)FUN_40013694(), pcVar10 == (char *)0x0)) {
    pcVar10 = s_Required_XML_node_path_not_found_40054b57;
LAB_400055bc:
    iVar3 = -0x3ffeffff;
    FUN_4000b6f4(pcVar10);
  }
  else {
    iVar3 = FUN_4000ff48(lVar8,&DAT_400556fd,9);
    if ((iVar3 == 0) || (iVar3 = FUN_4000ff48(lVar8,&DAT_40055702,4), iVar3 == 0)) {
      FUN_400136cc(lVar6);
      iVar3 = (*(code *)PTR_FUN_4006c2a0)(0x10,1,0,0,0,0,0);
      if (iVar3 != 0) {
        FUN_4000b6f4(s_Erase_NAND_BMT_failed__error_cod_40055706,iVar3);
      }
      goto LAB_400055e8;
    }
    alStack_d8[0] = 0;
    alStack_d8[1] = 0;
    iVar4 = FUN_4000ff48(lVar8,s_REMOVE_ALL_40066081 + 7,4);
    if (iVar4 == 0) {
      plVar13 = (long *)FUN_40016afc();
      if (plVar13 == (long *)0x0) {
        pcVar10 = s_get_all_native_partition_list_fa_40055730;
        goto LAB_400055bc;
      }
      lVar8 = *plVar13;
      if (lVar8 == 0) {
        iVar3 = 0;
        goto LAB_400055c8;
      }
    }
    else {
      plVar13 = alStack_d8;
      alStack_d8[0] = lVar8;
    }
    lVar16 = 0;
    iVar3 = 0;
    do {
      cVar1 = FUN_40016cf0(s_ERASE_400556a3,lVar8);
      puVar14 = puVar9;
      pcVar15 = pcVar10;
      if (cVar1 == '\0') {
        puVar14 = &DAT_40054df7;
        if (iVar4 != 0) {
          puVar14 = puVar9;
        }
        pcVar15 = s_mp______void__0_____prec_>_0_4006ae76 + 0x1b;
        if (iVar4 != 0) {
          pcVar15 = pcVar10;
        }
        cVar1 = FUN_40016b98(lVar8,&uStack_e8);
        if (cVar1 == '\0') {
          FUN_4000b6f4(s_Cannot_find___s__on_current_devi_40055369,lVar8);
        }
        else {
          uStack_80 = 0;
          lVar11 = FUN_4000f834(pcVar15);
          uStack_80 = uStack_80 + lVar11;
          uStack_78 = uStack_e0;
          if (uStack_e0 < uStack_80 || uStack_e0 - uStack_80 == 0) {
            pcVar10 = s_offset_0x_llx__is_larger_than_pa_40055757;
          }
          else {
            uStack_c8 = uStack_e8;
            uStack_c4 = uStack_e4;
            uStack_78 = uStack_e0 - uStack_80;
            iVar5 = FUN_4000ff48(puVar14,&DAT_40054df7,4);
            uVar12 = uStack_78;
            if ((iVar5 == 0) || (uVar12 = FUN_4000f834(puVar14), uVar12 <= uStack_78)) {
              uStack_78 = uVar12;
              FUN_400146f4(auStack_c0,lVar8,0x40);
              uStack_f8 = 0;
              uStack_f0 = 0;
              uStack_108 = 0;
              uStack_100 = 0;
              uStack_110 = 0;
              iStack_114 = 0;
              iVar5 = FUN_40038368(&iStack_114);
              if (iVar5 == 0) {
                if (iStack_114 != 0) goto LAB_40005754;
              }
              else {
                iStack_114 = 1;
LAB_40005754:
                lStack_128 = 0;
                uStack_118 = 0;
                iVar3 = FUN_4001704c(&uStack_c8,&lStack_128,&uStack_118);
                if ((lStack_128 != 0) && (uVar2 = FUN_4000a1b8(), uVar2 < 3)) {
                  FUN_4000a060(s_partition_list___s_4005547c,lStack_128);
                }
                if (-1 < iVar3) {
                  if (uStack_118 != 0) {
                    uVar2 = 0;
                    lVar8 = lStack_128;
                    do {
                      FUN_400383b8(lVar8,&uStack_110);
                      if (uStack_110._3_1_ == '\x01') {
                        FUN_4000b6f4(s_Security_deny_for___s___40054f08,lVar8);
                        iVar3 = -0x3ffdfff4;
                        break;
                      }
                      lVar8 = lVar8 + 0x40;
                      uVar2 = uVar2 + 1;
                    } while (uVar2 < uStack_118);
                  }
                  FUN_40017314(lStack_128);
                }
              }
              if (-1 < iVar3) {
                cVar1 = FUN_40037740(auStack_c0,uStack_80,uStack_78);
                if (cVar1 != '\0') {
                  FUN_40016e1c();
                }
                uVar2 = FUN_4000a1b8();
                if (uVar2 < 3) {
                  FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,auStack_c0,uStack_80,
                               uStack_78);
                }
                puStack_120 = &LAB_400365e4;
                lStack_128 = param_1;
                FUN_40036468(param_1,auStack_c0);
                iVar3 = (*(code *)PTR_FUN_4006c298)(&uStack_c8,&lStack_128);
                FUN_40036780(param_1);
                if (-1 < iVar3) goto LAB_4000565c;
                FUN_4000b6f4(s_Error__Erase___s__At_0x_llx__Len_40055196,auStack_c0,uStack_80,
                             uStack_78,iVar3);
              }
              break;
            }
            pcVar10 = s_erase_length_0x_llx__is_larger_t_40055792;
          }
          FUN_4000b6f4(pcVar10);
        }
        iVar3 = -0x3ffeffff;
        break;
      }
LAB_4000565c:
      lVar16 = lVar16 + 1;
      lVar8 = plVar13[lVar16];
      puVar9 = puVar14;
      pcVar10 = pcVar15;
    } while (lVar8 != 0);
  }
LAB_400055c8:
  FUN_400136cc(lVar6);
LAB_400055e8:
  if (DAT_40070a68 != lStack_70) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return iVar3;
}

