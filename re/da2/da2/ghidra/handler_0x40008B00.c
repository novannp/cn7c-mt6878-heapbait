// function: HANDLER_40008b00 @ 0x40008B00

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int HANDLER_40008b00(long param_1,long param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  int *piVar5;
  long lVar6;
  char *pcVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  uint uStack_c4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  uint uStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  long lStack_90;
  undefined8 uStack_88;
  undefined1 auStack_80 [8];
  long lStack_78;
  uint uStack_70;
  long lStack_68;
  
  lStack_68 = DAT_40070a68;
  uVar2 = FUN_4000a1b8();
  if (uVar2 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_ufs_setting_400566ca);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar3 = -0x3ffcfff9;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_4000907c;
  }
  FUN_4000b684();
  FUN_4000fcd0(&uStack_b0,0,0x48);
  lVar4 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar4 == 0) {
    iVar3 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    goto LAB_4000907c;
  }
  piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_function_400565bf);
  if (((piVar5 == (int *)0x0) || (*piVar5 != 2)) || (lVar6 = FUN_40013694(), lVar6 == 0)) {
LAB_40009060:
    pcVar7 = s_Required_XML_node_path_not_found_40054b57;
LAB_4000906c:
    iVar3 = -0x3ffeffff;
    FUN_4000b6f4(pcVar7);
  }
  else {
    iVar3 = FUN_4000ff48(lVar6,s_UPDATE_FIRMWARE_400566da,0xf);
    if (iVar3 == 0) {
      piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_source_file_40054e6e);
      if (((piVar5 != (int *)0x0) && (*piVar5 == 2)) && (lVar6 = FUN_40013694(), lVar6 != 0)) {
        iVar3 = FUN_40035bf0(param_1,lVar6,&uStack_88,auStack_80,&DAT_400566ea);
        if (iVar3 < 0) {
          FUN_4000b6f4(s_Read_host_file_failed___s__40054fff,lVar6);
        }
        else {
          iVar3 = FUN_4003c9bc(&uStack_b0);
          if (iVar3 != 0) {
            FUN_4000b6f4(s_UFS_update_firmware_failed_0x_x__400566ed,iVar3);
          }
        }
        FUN_40035fcc(uStack_88);
        goto LAB_40009074;
      }
      goto LAB_40009060;
    }
    iVar3 = FUN_4000ff48(lVar6,s_SETTING_40056710,7);
    if (iVar3 == 0) {
      cVar1 = FUN_40016cf0(s_ERASE_400556a3,s_preloader_40055e3b);
      if (cVar1 == '\0') {
        lVar8 = FUN_400032bc(lVar4,s_da_arg_write_turbo_size_40056738);
        if (((lVar8 == 0) ||
            (lVar9 = FUN_400032bc(lVar4,s_da_arg_write_turbo_reduction_40056750), lVar9 == 0)) ||
           ((lVar10 = FUN_400032bc(lVar4,s_da_arg_hpb_size_4005676d), lVar10 == 0 ||
            ((((lVar11 = FUN_400032bc(lVar4,s_da_arg_hpb_pinned_region_start_i_4005677d),
               lVar11 == 0 ||
               (lVar12 = FUN_400032bc(lVar4,s_da_arg_hpb_pinned_region_count_400567a2), lVar12 == 0)
               ) || (lVar13 = FUN_400032bc(lVar4,s_da_arg_split_last_lua_size_400567c1), lVar13 == 0
                    )) ||
             ((lVar14 = FUN_400032bc(lVar4,s_da_arg_split_last_lua_type_400567dc), lVar14 == 0 ||
              (lVar15 = FUN_400032bc(lVar4,s_da_version_40054cf9), lVar15 == 0))))))))
        goto LAB_40009060;
        iVar3 = FUN_4000b96c();
        if (iVar3 == 0) {
          lVar16 = 0;
          uStack_c4 = 0xdf;
        }
        else {
          lVar16 = FUN_400032bc(lVar4,s_da_arg_hpb_ctrl_mode_400567f7);
          if (lVar16 == 0) goto LAB_40009060;
          uStack_c4 = 0xff;
        }
        uVar2 = FUN_4000b96c(lVar15);
        if (1 < uVar2) {
          lVar15 = FUN_40013cf0(lVar4,s_da_arg_switch_4005680c);
          if (((lVar15 == 0) || (lVar17 = FUN_400119f0(lVar15,s_wt_size_4005681a), lVar17 == 0)) ||
             (((lVar18 = FUN_400119f0(lVar15,s_wt_reduction_40056822), lVar18 == 0 ||
               (((lVar19 = FUN_400119f0(lVar15,s_hpb_size_4005682f), lVar19 == 0 ||
                 (lVar20 = FUN_400119f0(lVar15,s_hpb_pinned_region_start_index_40056838),
                 lVar20 == 0)) ||
                (lVar21 = FUN_400119f0(lVar15,s_hpb_pinned_region_count_40056856), lVar21 == 0))))
              || (((lVar22 = FUN_400119f0(lVar15,s_hpb_ctrl_mode_4005686e), lVar22 == 0 ||
                   (lVar23 = FUN_400119f0(lVar15,s_sll_size_4005687c), lVar23 == 0)) ||
                  (lVar15 = FUN_400119f0(lVar15,s_sll_type_40056885), lVar15 == 0))))))
          goto LAB_40009060;
          iVar3 = FUN_4000ff48(lVar17,s_BINREGION_400662de + 7,3);
          if (iVar3 != 0) {
            uStack_c4 = uStack_c4 & 0xfe;
          }
          iVar3 = FUN_4000ff48(lVar18,s_BINREGION_400662de + 7,3);
          if (iVar3 != 0) {
            uStack_c4 = uStack_c4 & 0xfffffffd;
          }
          iVar3 = FUN_4000ff48(lVar19,s_BINREGION_400662de + 7,3);
          if (iVar3 != 0) {
            uStack_c4 = uStack_c4 & 0xffffffef;
          }
          iVar3 = FUN_4000ff48(lVar20,s_BINREGION_400662de + 7,3);
          if (iVar3 != 0) {
            uStack_c4 = uStack_c4 & 0xfffffff7;
          }
          iVar3 = FUN_4000ff48(lVar21,s_BINREGION_400662de + 7,3);
          if (iVar3 != 0) {
            uStack_c4 = uStack_c4 & 0xfffffffb;
          }
          iVar3 = FUN_4000ff48(lVar22,s_BINREGION_400662de + 7,3);
          if (iVar3 != 0) {
            uStack_c4 = uStack_c4 & 0xffffffdf;
          }
          iVar3 = FUN_4000ff48(lVar23,s_BINREGION_400662de + 7,3);
          if (iVar3 != 0) {
            uStack_c4 = uStack_c4 & 0xffffffbf;
          }
          iVar3 = FUN_4000ff48(lVar15,s_BINREGION_400662de + 7,3);
          if (iVar3 != 0) {
            uStack_c4 = uStack_c4 & 0xffffff7f;
          }
        }
        uStack_98 = FUN_4000f780(lVar13);
        lStack_90 = lVar14;
        uStack_ac = FUN_4000f780(lVar8);
        iVar3 = FUN_4000ff48(lVar9,&DAT_40054d3d,3);
        uStack_a8 = (uint)(iVar3 != 0);
        uStack_a0 = FUN_4000f780(lVar11);
        uStack_9c = FUN_4000f780(lVar10);
        uStack_a4 = FUN_4000f780(lVar12);
        uStack_70 = uStack_c4;
        uStack_b0 = 1;
        lStack_78 = lVar16;
        iVar3 = FUN_4003c9bc(&uStack_b0);
        if (iVar3 == 0) {
          uVar2 = FUN_4000a1b8();
          if (uVar2 < 2) {
            FUN_4000a060(s_UFS_info_before_UFS__s__block_si_400568c1,lVar6,_DAT_400966c4,
                         _DAT_400966c8,_DAT_400966d0,_DAT_400966d8);
          }
          FUN_4000fcd0(&DAT_400966c0,0,0xd0);
          iVar3 = FUN_4003c950(&DAT_400966c0);
          if (iVar3 != 0) {
            pcVar7 = s_re_get_UFS_info_failed_after_UFS_40056988;
            goto LAB_40008bf0;
          }
          uVar2 = FUN_4000a1b8();
          if (uVar2 < 2) {
            FUN_4000a060(s_UFS_info_after_UFS__s__block_siz_40056925,lVar6,_DAT_400966c4,
                         _DAT_400966c8,_DAT_400966d0,_DAT_400966d8);
          }
          iVar3 = 0;
        }
        else {
          FUN_4000b6f4(s_UFS_config_failed_0x_x___4005688e,iVar3);
        }
        goto LAB_40009074;
      }
      pcVar7 = s_This_operation_is_not_allowed__40056718;
      goto LAB_4000906c;
    }
    pcVar7 = s_Unsupported_function___s_400568a8;
    iVar3 = -0x3ffeffff;
LAB_40008bf0:
    FUN_4000b6f4(pcVar7,lVar6);
  }
LAB_40009074:
  FUN_400136cc(lVar4);
LAB_4000907c:
  if (DAT_40070a68 != lStack_68) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return iVar3;
}

