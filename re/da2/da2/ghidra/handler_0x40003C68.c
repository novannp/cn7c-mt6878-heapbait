// function: HANDLER_40003c68 @ 0x40003C68

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int HANDLER_40003c68(char *param_1,long param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  long lVar6;
  int *piVar7;
  long lVar8;
  long lVar9;
  char *pcVar10;
  long lVar11;
  int iVar12;
  long lVar13;
  undefined4 uStack_19c;
  ulong uStack_198;
  char *pcStack_190;
  undefined1 *puStack_188;
  undefined8 uStack_180;
  undefined1 *puStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  int iStack_158;
  undefined4 uStack_154;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined1 auStack_c8 [8];
  undefined1 auStack_c0 [64];
  undefined8 uStack_80;
  undefined8 uStack_78;
  long lStack_70;
  
  lStack_70 = DAT_40070a68;
  uVar2 = FUN_4000a1b8();
  if (uVar2 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_write_partitions_400550b4);
  }
  if ((param_1 == (char *)0x0) || (param_2 == 0)) {
    iVar3 = -0x3ffcfff9;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_40003dc0;
  }
  FUN_4000b684();
  FUN_4000fcd0(auStack_c8,0,0x58);
  lVar6 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if ((((lVar6 == 0) ||
       (piVar7 = (int *)FUN_40013cf0(lVar6,s_da_arg_source_file_40054e6e), piVar7 == (int *)0x0)) ||
      (*piVar7 != 2)) || (lVar8 = FUN_40013694(), lVar8 == 0)) {
    iVar3 = -0x3ffeffff;
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
joined_r0x400044c8:
    if (lVar6 == 0) goto LAB_40003dc0;
  }
  else {
    uStack_150 = 0;
    uStack_154 = 0;
    iVar3 = FUN_40035bf0(param_1,lVar8,&uStack_150,&uStack_154,s_scatter_file_400550c9);
    if (iVar3 < 0) {
      pcVar10 = s_cmd_write_partitions_read_scatte_400550d6;
    }
    else {
      iVar3 = FUN_40036f9c(lVar8,0,uStack_150,&DAT_40090cf0);
      FUN_40035fcc(uStack_150);
      if (iVar3 == 0) {
        iVar3 = -0x3ffeffff;
        iVar4 = FUN_40037b24(&DAT_40090ce0,&DAT_40090cf0);
        if (iVar4 != 1) {
          if ((iVar4 == 2) && (0 < _DAT_40090cf4)) {
            lVar8 = 0;
            lVar13 = 8;
            lVar11 = 0x200;
            do {
              cVar1 = FUN_4003794c(_DAT_40090cf8 + lVar13);
              if (cVar1 != '\0') {
                iVar4 = FUN_40016ee8(_DAT_40090cf8 + lVar13,auStack_c8);
                if (iVar4 != 0) {
                  pcVar10 = s_Cannot_find_GPT__s__info_from_sy_40055156;
LAB_40004560:
                  FUN_4000b6f4(pcVar10,_DAT_40090cf8 + lVar13);
                  goto LAB_40004568;
                }
                uStack_130 = 0;
                uStack_128 = 0;
                uStack_140 = 0;
                uStack_138 = 0;
                uStack_148 = 0;
                uStack_198 = uStack_198 & 0xffffffff00000000;
                iVar4 = FUN_40038368(&uStack_198);
                if (iVar4 == 0) {
                  if ((int)uStack_198 != 0) goto LAB_40003f10;
                }
                else {
                  uStack_198 = CONCAT44(uStack_198._4_4_,1);
LAB_40003f10:
                  FUN_400383b8(_DAT_40090cf8 + lVar13,&uStack_148);
                  if (uStack_148._3_1_ != '\0') {
                    pcVar10 = s_Security_deny_for___s___40054f08;
                    goto LAB_40004560;
                  }
                }
                uVar2 = FUN_4000a1b8();
                if (uVar2 < 3) {
                  FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,auStack_c0,uStack_80,
                               uStack_78);
                }
                puStack_178 = &LAB_400365e4;
                uStack_180 = param_1;
                FUN_40036468(param_1,auStack_c0);
                iVar4 = (*(code *)PTR_FUN_4006c298)(auStack_c8,&uStack_180);
                FUN_40036780(param_1);
                if (iVar4 != 0) {
                  FUN_4000b6f4(s_Error__Erase___s__At_0x_llx__Len_40055196,auStack_c0,uStack_80,
                               uStack_78,iVar4);
                  goto LAB_40004568;
                }
                iVar4 = FUN_4000ff48(_DAT_40090cf8 + lVar13,&DAT_400551d9,0x40);
                if (iVar4 == 0) {
                  if (*(char *)(_DAT_40090d08 + lVar11) == '\0') {
                    pcStack_190 = (char *)0x0;
                    iStack_158 = 0;
                    iVar4 = FUN_400159fc(2,&DAT_40090cf0,&pcStack_190,&iStack_158);
                    if (iVar4 != 0) {
                      pcVar10 = s_generate_PGPT_failed__400551de;
                      goto LAB_400045dc;
                    }
                    uVar2 = FUN_4000a1b8();
                    if (uVar2 < 3) {
                      FUN_4000a060(s_Flash_new_PGPT__400551f5);
                    }
                    iVar4 = FUN_40039a2c(uStack_80,pcStack_190,(long)iStack_158,auStack_c8);
                    thunk_FUN_4000c7b4(pcStack_190);
                    if (iVar4 != 0) {
                      FUN_4000b6f4(s_write_PGPT_to_storage_failed__40055206);
                      goto LAB_40004568;
                    }
                  }
LAB_40003e98:
                  FUN_40016e28();
                }
                else {
                  iVar4 = FUN_4000ff48(_DAT_40090cf8 + lVar13,&DAT_40055225,0x40);
                  if ((iVar4 == 0) && (*(char *)(_DAT_40090d08 + lVar11) == '\0')) {
                    pcStack_190 = (char *)0x0;
                    iStack_158 = 0;
                    iVar4 = FUN_400159fc(1,&DAT_40090cf0,&pcStack_190,&iStack_158);
                    if (iVar4 != 0) {
                      pcVar10 = s_generate_SGPT_failed__4005522a;
LAB_400045dc:
                      FUN_4000b6f4(pcVar10);
                      thunk_FUN_4000c7b4(pcStack_190);
                      goto LAB_40004568;
                    }
                    uVar2 = FUN_4000a1b8();
                    if (uVar2 < 3) {
                      FUN_4000a060(s_Flash_new_SGPT__40055241);
                    }
                    iVar4 = FUN_40039a2c(uStack_80,pcStack_190,(long)iStack_158,auStack_c8);
                    thunk_FUN_4000c7b4(pcStack_190);
                    if (iVar4 != 0) {
                      FUN_4000b6f4(s_write_SGPT_to_storage_failed__40055252);
                      goto LAB_40004568;
                    }
                  }
                  else {
                    iVar4 = FUN_4000ff48(_DAT_40090cf8 + lVar13,&DAT_40055271,0x40);
                    if ((iVar4 == 0) && (*(char *)(_DAT_40090d08 + lVar11) == '\0')) {
                      pcStack_190 = (char *)0x0;
                      iStack_158 = 0;
                      iVar4 = FUN_400178a8(2,&DAT_40090cf0,&pcStack_190,&iStack_158);
                      if (iVar4 != 0) {
                        pcVar10 = s_generate_PMT_failed__40055275;
                        goto LAB_400045dc;
                      }
                      uVar2 = FUN_4000a1b8();
                      if (uVar2 < 3) {
                        FUN_4000a060(s_Flash_new_PMT__4005528b);
                      }
                      iVar4 = FUN_40039a2c(uStack_80,pcStack_190,(long)iStack_158,auStack_c8);
                      thunk_FUN_4000c7b4(pcStack_190);
                      if (iVar4 == 0) goto LAB_40003e98;
                      FUN_4000b6f4(s_write_PMT_to_storage_failed__4005529b);
                      goto LAB_40004568;
                    }
                  }
                }
              }
              lVar8 = lVar8 + 1;
              lVar13 = lVar13 + 0x58;
              lVar11 = lVar11 + 0x20c;
            } while (lVar8 < _DAT_40090cf4);
          }
          lVar8 = FUN_40013ba4(lVar6,lVar6,s_flash_list_400552b9,0,0,1);
          if (lVar8 == 0) {
            uVar2 = FUN_4000a1b8();
            if (uVar2 < 5) {
              FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
            }
            iVar4 = 0;
          }
          else {
            lVar13 = FUN_40013ba4(lVar8,lVar8,&DAT_40066a89,0,0,1);
            iVar4 = 0;
            for (; lVar13 != 0; lVar13 = FUN_40013ba4(lVar13,lVar8,&DAT_40066a89,0,0,1)) {
              iVar4 = iVar4 + 1;
            }
          }
          lVar13 = FUN_40013ba4(lVar8,lVar8,&DAT_40066a89,0,0,1);
          if (lVar13 != 0) {
            iVar12 = 1;
            do {
              lVar11 = FUN_40013694(lVar13);
              lVar9 = FUN_400119f0(lVar13,s_file_name_4006641b + 5);
              if ((lVar11 == 0) || (lVar9 == 0)) {
                FUN_4000b6f4(s_flash_list_elements_invalid__400552c4);
                goto joined_r0x400044c8;
              }
              uVar2 = FUN_4000a1b8();
              if (uVar2 < 3) {
                FUN_4000a060(s_Download_partition___s__40054e92,lVar9);
              }
              iVar5 = FUN_40016ee8(lVar9,auStack_c8);
              if (iVar5 != 0) {
                FUN_4000b6f4(s_find_partition__s__info_from_par_400552e2,lVar9);
                iVar3 = iVar5;
                goto joined_r0x400044c8;
              }
              uStack_168 = 0;
              uStack_160 = 0;
              puStack_178 = (undefined1 *)0x0;
              uStack_170 = 0;
              uStack_180 = (char *)0x0;
              iStack_158 = 0;
              iVar5 = FUN_40038368(&iStack_158);
              if (iVar5 == 0) {
                if (iStack_158 != 0) goto LAB_400042a8;
              }
              else {
                iStack_158 = 1;
LAB_400042a8:
                FUN_400383b8(lVar9,&uStack_180);
                uVar2 = FUN_4000a1b8();
                if (uVar2 < 3) {
                  FUN_4000a060(s_hash_binding__d__img_auth_requir_40054ee1,uStack_180._1_1_,
                               uStack_180._2_1_);
                }
                if (uStack_180._3_1_ != '\0') {
                  FUN_4000b6f4(s_Security_deny_for___s___40054f08,lVar9);
                  iVar3 = -0x3ffdfffc;
                  goto joined_r0x400044c8;
                }
              }
              FUN_4000eb74(&uStack_148,0x80,s__s___d__d__40055318,auStack_c0,iVar12,iVar4);
              cVar1 = FUN_400379dc(auStack_c0);
              if (cVar1 == '\0') {
                uVar2 = FUN_4000a1b8();
                if (uVar2 < 3) {
                  FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,auStack_c0,uStack_80,
                               uStack_78);
                }
                puStack_188 = &LAB_400365e4;
                pcStack_190 = param_1;
                FUN_40036468(param_1,auStack_c0);
                iVar5 = (*(code *)PTR_FUN_4006c298)(auStack_c8,&pcStack_190);
                FUN_40036780(param_1);
                if (iVar5 != 0) {
                  FUN_4000b6f4(s_Error__Erase___s__At_0x_llx__Len_40055196,auStack_c0,uStack_80,
                               uStack_78,iVar5);
                  iVar3 = iVar5;
                  goto joined_r0x400044c8;
                }
              }
              pcStack_190 = s____8_Enter_bootstrap2____400544f0 + 0x1b;
              lVar9 = FUN_4003873c(lVar11);
              if (lVar9 == 0) goto LAB_40004400;
              iVar5 = FUN_400368bc(param_1,1,lVar9,&pcStack_190);
              if (iVar5 < 0) {
LAB_4000449c:
                pcVar10 = s_Host_file_operation_error_EXISTS_40055323;
LAB_400044a8:
                FUN_4000b6f4(pcVar10,lVar9);
                iVar3 = iVar5;
                goto joined_r0x400044c8;
              }
              iVar5 = FUN_4000fee8(pcStack_190,s_EXISTS_40054ff3,7);
              if (iVar5 == 0) {
                uStack_198 = 0;
                uStack_19c = 0;
                cVar1 = FUN_4003a7f4(&uStack_198,&uStack_19c);
                if (cVar1 == '\0') goto LAB_40004400;
                iVar5 = FUN_40035bf0(param_1,lVar9,&uStack_198,&uStack_19c,&DAT_40054ffa);
                if (-1 < iVar5) {
                  FUN_4003a8b0(uStack_19c);
                  goto LAB_40004400;
                }
                pcVar10 = s_Read_host_file_failed___s__40054fff;
                goto LAB_400044a8;
              }
LAB_40004400:
              lVar9 = FUN_40038660(lVar11);
              if ((lVar9 == 0) && (uVar2 = FUN_4000a1b8(), lVar9 = lVar11, uVar2 < 3)) {
                FUN_4000a060(s_get_verified_image_name_failed_b_4005501b);
              }
              iVar5 = FUN_400368bc(param_1,1,lVar9,&pcStack_190);
              if (iVar5 < 0) goto LAB_4000449c;
              iVar5 = FUN_4000fee8(pcStack_190,s_EXISTS_40054ff3,7);
              if (iVar5 != 0) {
                lVar9 = lVar11;
              }
              iVar5 = FUN_4003599c(param_1,lVar9,auStack_c8,&uStack_180,&uStack_148);
              if (iVar5 != 0) {
                FUN_4000b6f4(s_Write_partition__s__failed___s__4005507d,auStack_c0,lVar9);
                iVar3 = iVar5;
                goto joined_r0x400044c8;
              }
              cVar1 = FUN_4003794c(auStack_c0);
              if (cVar1 != '\0') {
                FUN_40016e28();
              }
              lVar13 = FUN_40013ba4(lVar13,lVar8,&DAT_40066a89,0,0,1);
              iVar12 = iVar12 + 1;
            } while (lVar13 != 0);
          }
          FUN_4000a568();
LAB_40004568:
          iVar3 = 0;
          goto joined_r0x400044c8;
        }
        pcVar10 = s_GPT_layout_change__FW_upgrade_or_40055123;
      }
      else {
        pcVar10 = s_Resolve_scatter_file_failed__40055105;
      }
    }
    FUN_4000b6f4(pcVar10);
  }
  FUN_400136cc(lVar6);
LAB_40003dc0:
  if (DAT_40070a68 != lStack_70) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return iVar3;
}

