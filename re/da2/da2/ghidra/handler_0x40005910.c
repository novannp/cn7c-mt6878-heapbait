// function: FUN_40005910 @ 0x40005910

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_40005910(char *param_1,long param_2)

{
  bool bVar1;
  char *pcVar2;
  char cVar3;
  long lVar4;
  char cVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  long lVar9;
  int *piVar10;
  char *pcVar11;
  long lVar12;
  long lVar13;
  ulong uVar14;
  ulong uVar15;
  int iVar16;
  long lVar17;
  int iVar18;
  ulong uVar19;
  undefined4 local_39c;
  ulong local_398;
  char *local_390;
  undefined1 *puStack_388;
  undefined8 local_380;
  undefined1 *local_378;
  undefined8 uStack_370;
  undefined8 local_368;
  undefined8 uStack_360;
  int local_358 [2];
  undefined8 local_350;
  undefined8 local_348;
  undefined8 local_340;
  undefined8 uStack_338;
  undefined8 local_330;
  undefined8 uStack_328;
  undefined1 auStack_2c8 [8];
  undefined1 auStack_2c0 [64];
  undefined8 local_280;
  undefined8 uStack_278;
  char acStack_270 [512];
  long local_70;
  
  local_70 = DAT_40070a68;
  uVar6 = FUN_4000a1b8();
  if (uVar6 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_flash_all_400557d3);
  }
  if ((param_1 == (char *)0x0) || (param_2 == 0)) {
    iVar7 = -0x3ffcfff9;
    uVar6 = FUN_4000a1b8();
    if (uVar6 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_40005acc;
  }
  FUN_4000b684();
  lVar9 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar9 == 0) {
    pcVar11 = s_Scatter_file_XML_parser_exceptio_400663b1 + 0xd;
LAB_40005ac0:
    iVar7 = -0x3ffeffff;
LAB_40005ac8:
    FUN_4000b6f4(pcVar11);
    goto LAB_40005acc;
  }
  piVar10 = (int *)FUN_40013cf0(lVar9,s_da_arg_path_separator_400557e1);
  if (((((piVar10 == (int *)0x0) || (*piVar10 != 2)) ||
       (pcVar11 = (char *)FUN_40013694(), pcVar11 == (char *)0x0)) ||
      ((piVar10 = (int *)FUN_40013cf0(lVar9,s_da_arg_source_file_40054e6e), piVar10 == (int *)0x0 ||
       (*piVar10 != 2)))) || (lVar12 = FUN_40013694(), lVar12 == 0)) {
    pcVar11 = s_Scatter_file_XML_parser_exceptio_400663b1 + 0xd;
LAB_40005aa0:
    iVar7 = -0x3ffeffff;
    FUN_4000b6f4(pcVar11);
  }
  else {
    piVar10 = (int *)FUN_40013cf0(lVar9,s_da_version_40054cf9);
    if (((piVar10 == (int *)0x0) || (*piVar10 != 2)) || (lVar13 = FUN_40013694(), lVar13 == 0)) {
      pcVar11 = s_XML_parser_exception__get_versio_400557f7;
      goto LAB_40005aa0;
    }
    FUN_4000fcd0(acStack_270,0,0x200);
    FUN_400146f4(acStack_270,lVar12,0x200);
    cVar5 = *pcVar11;
    uVar6 = FUN_4000ffe0(acStack_270,0x1ff);
    if (0 < (int)uVar6) {
      uVar14 = (ulong)uVar6;
      do {
        cVar3 = acStack_270[uVar14];
        if (((cVar3 == cVar5) || (cVar3 == '\\')) || (cVar3 == '/')) {
          acStack_270[(int)uVar14 + 1] = '\0';
          goto LAB_40005b24;
        }
        uVar19 = uVar14 - 1;
        bVar1 = 0 < (long)uVar14;
        uVar14 = uVar19;
      } while (uVar19 != 0 && bVar1);
LAB_40005b64:
      pcVar11 = s_Unknow_path_separator__40055820;
      goto LAB_40005aa0;
    }
    if (uVar6 == 0) goto LAB_40005b64;
LAB_40005b24:
    local_350 = 0;
    local_358[1] = 0;
    iVar7 = FUN_40035bf0(param_1,lVar12,&local_350,local_358 + 1,s_scatter_file_400550c9);
    if (iVar7 == 0) {
      iVar7 = FUN_4000b938(lVar13);
      if (iVar7 == 2) {
        lVar12 = FUN_40013ba4(lVar9,lVar9,s_flash_list_400552b9,0,0,1);
        if (lVar12 == 0) {
          iVar7 = -0x3ffeffff;
          FUN_4000b6f4(s_XML_parser_exception__flash_list_40055837);
          FUN_40035fcc(local_350);
          goto LAB_40005aac;
        }
        pcVar11 = (char *)0x0;
      }
      else {
        pcVar11 = acStack_270;
        lVar12 = 0;
      }
      iVar7 = FUN_40036f9c(pcVar11,lVar12,local_350,&DAT_40090cf0);
      FUN_40035fcc(local_350);
      FUN_400136cc(lVar9);
      if (iVar7 < 0) {
        pcVar11 = s_resolve_scatter_file_error__40055863;
        goto LAB_40005ac8;
      }
      local_358[0] = 0;
      iVar7 = FUN_40038368(local_358);
      if (iVar7 != 0) {
        local_358[0] = 1;
      }
      FUN_4000fcd0(auStack_2c8,0,0x58);
      iVar7 = FUN_40037b24(&DAT_40090ce0,&DAT_40090cf0);
      if (iVar7 == 1) {
        pcVar11 = s_GPT_layout_change__FW_upgrade_or_40055123;
        goto LAB_40005ac0;
      }
      if (iVar7 == 2) {
        if (_DAT_40090cf4 != 0) {
          uVar19 = 0;
          lVar12 = 8;
          lVar9 = 0x200;
          do {
            cVar5 = FUN_4003794c(_DAT_40090cf8 + lVar12);
            if (cVar5 != '\0') {
              iVar7 = FUN_40016ee8(_DAT_40090cf8 + lVar12,auStack_2c8);
              if (iVar7 != 0) {
                lVar12 = _DAT_40090cf8 + lVar12;
                goto LAB_400062b0;
              }
              local_330 = 0;
              uStack_328 = 0;
              local_340 = 0;
              uStack_338 = 0;
              local_348 = 0;
              if (local_358[0] != 0) {
                FUN_400383b8(_DAT_40090cf8 + lVar12,&local_348);
                uVar6 = FUN_4000a1b8();
                if (uVar6 < 3) {
                  FUN_4000a060(s_hash_binding__d__img_auth_requir_40054ee1,local_348._1_1_,
                               local_348._2_1_);
                }
                if (local_348._3_1_ != '\0') {
                  lVar12 = _DAT_40090cf8 + lVar12;
                  goto LAB_40006304;
                }
              }
              uVar6 = FUN_4000a1b8();
              if (uVar6 < 3) {
                FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,auStack_2c0,local_280,
                             uStack_278);
              }
              local_378 = &LAB_400365e4;
              local_380 = param_1;
              FUN_40036468(param_1,auStack_2c0);
              iVar7 = (*(code *)PTR_FUN_4006c298)(auStack_2c8,&local_380);
              FUN_40036780(param_1);
              if (iVar7 != 0) {
                FUN_4000b6f4(s_Error__Erase___s__At_0x_llx__Len_40055196,auStack_2c0,local_280,
                             uStack_278,iVar7);
                goto LAB_40005acc;
              }
              iVar7 = FUN_4000ff48(_DAT_40090cf8 + lVar12,&DAT_400551d9,0x40);
              if (iVar7 == 0) {
                if (*(char *)(_DAT_40090d08 + lVar9) == '\0') {
                  local_390 = (char *)0x0;
                  local_398 = local_398 & 0xffffffff00000000;
                  iVar7 = FUN_400159fc(2,&DAT_40090cf0,&local_390,&local_398);
                  if (iVar7 != 0) {
                    pcVar11 = s_generate_PGPT_failed__400551de;
                    goto LAB_400063bc;
                  }
                  uVar6 = FUN_4000a1b8();
                  if (uVar6 < 3) {
                    FUN_4000a060(s_Flash_new_PGPT_4005587f);
                  }
                  iVar7 = FUN_40039a2c(local_280,local_390,(long)(int)local_398,auStack_2c8);
                  thunk_FUN_4000c7b4(local_390);
                  if (iVar7 != 0) {
                    pcVar11 = s_write_PGPT_to_storage_failed__40055206;
                    goto LAB_40005ac8;
                  }
                }
LAB_40005cf0:
                FUN_40016e28();
              }
              else {
                iVar7 = FUN_4000ff48(_DAT_40090cf8 + lVar12,&DAT_40055225,0x40);
                if ((iVar7 == 0) && (*(char *)(_DAT_40090d08 + lVar9) == '\0')) {
                  local_390 = (char *)0x0;
                  local_398 = local_398 & 0xffffffff00000000;
                  iVar7 = FUN_400159fc(1,&DAT_40090cf0,&local_390,&local_398);
                  if (iVar7 != 0) {
                    pcVar11 = s_generate_SGPT_failed__4005522a;
LAB_400063bc:
                    FUN_4000b6f4(pcVar11);
                    thunk_FUN_4000c7b4(local_390);
                    goto LAB_40005acc;
                  }
                  uVar6 = FUN_4000a1b8();
                  if (uVar6 < 3) {
                    FUN_4000a060(s_Flash_new_SGPT_4005588f);
                  }
                  iVar7 = FUN_40039a2c(local_280,local_390,(long)(int)local_398,auStack_2c8);
                  thunk_FUN_4000c7b4(local_390);
                  if (iVar7 != 0) {
                    pcVar11 = s_write_SGPT_to_storage_failed__40055252;
                    goto LAB_40005ac8;
                  }
                }
                else {
                  iVar7 = FUN_4000ff48(_DAT_40090cf8 + lVar12,&DAT_40055271,0x40);
                  if ((iVar7 == 0) && (*(char *)(_DAT_40090d08 + lVar9) == '\0')) {
                    local_390 = (char *)0x0;
                    local_398 = local_398 & 0xffffffff00000000;
                    iVar7 = FUN_400178a8(2,&DAT_40090cf0,&local_390,&local_398);
                    if (iVar7 != 0) {
                      pcVar11 = s_generate_PMT_failed__40055275;
                      goto LAB_400063bc;
                    }
                    uVar6 = FUN_4000a1b8();
                    if (uVar6 < 3) {
                      FUN_4000a060(s_Flash_new_PMT_4005589f);
                    }
                    iVar7 = FUN_40039a2c(local_280,local_390,(long)(int)local_398,auStack_2c8);
                    thunk_FUN_4000c7b4(local_390);
                    if (iVar7 == 0) goto LAB_40005cf0;
                    pcVar11 = s_write_PMT_to_storage_failed__4005529b;
                    goto LAB_40005ac8;
                  }
                }
              }
            }
            uVar14 = (ulong)_DAT_40090cf4;
            uVar19 = uVar19 + 1;
            lVar12 = lVar12 + 0x58;
            lVar9 = lVar9 + 0x20c;
          } while (uVar19 < uVar14);
          goto LAB_40005ca8;
        }
      }
      else {
        uVar14 = (ulong)_DAT_40090cf4;
LAB_40005ca8:
        iVar7 = (int)uVar14;
        if (iVar7 != 0) {
          if (iVar7 == 1) {
            uVar15 = 0;
            iVar18 = 0;
LAB_40005fb8:
            lVar9 = uVar14 - uVar15;
            pcVar11 = (char *)(_DAT_40090d08 + uVar15 * 0x20c + 0x200);
            do {
              cVar5 = *pcVar11;
              pcVar11 = pcVar11 + 0x20c;
              if (cVar5 != '\0') {
                iVar18 = iVar18 + 1;
              }
              lVar9 = lVar9 + -1;
            } while (lVar9 != 0);
          }
          else {
            uVar15 = uVar14 & 0xfffffffe;
            iVar16 = 0;
            iVar18 = 0;
            uVar19 = uVar15;
            lVar9 = _DAT_40090d08;
            do {
              pcVar11 = (char *)(lVar9 + 0x200);
              pcVar2 = (char *)(lVar9 + 0x40c);
              lVar9 = lVar9 + 0x418;
              if (*pcVar11 != '\0') {
                iVar16 = iVar16 + 1;
              }
              if (*pcVar2 != '\0') {
                iVar18 = iVar18 + 1;
              }
              uVar19 = uVar19 - 2;
            } while (uVar19 != 0);
            iVar18 = iVar18 + iVar16;
            if (uVar15 != uVar14) goto LAB_40005fb8;
          }
          if (iVar7 != 0) {
            uVar14 = 0;
            iVar16 = 0;
            lVar12 = 8;
            lVar9 = 0x200;
            do {
              iVar7 = FUN_40016ee8(_DAT_40090cf8 + lVar12,auStack_2c8);
              if (iVar7 != 0) {
                lVar12 = _DAT_40090cf8 + lVar12;
LAB_400062b0:
                iVar7 = -0x3ffeffff;
                FUN_4000b6f4(s_find_partition__s__info_from_par_400552e2,lVar12);
                goto LAB_40005acc;
              }
              local_368 = 0;
              uStack_360 = 0;
              local_378 = (undefined1 *)0x0;
              uStack_370 = 0;
              local_380 = (char *)0x0;
              if (local_358[0] != 0) {
                FUN_400383b8(_DAT_40090cf8 + lVar12,&local_380);
                uVar6 = FUN_4000a1b8();
                if (uVar6 < 3) {
                  FUN_4000a060(s_hash_binding__d__img_auth_requir_40054ee1,local_380._1_1_,
                               local_380._2_1_);
                }
                if ((local_380._3_1_ != '\0') && (*(char *)(_DAT_40090d08 + lVar9) != '\0')) {
                  lVar12 = _DAT_40090cf8 + lVar12;
LAB_40006304:
                  iVar7 = -0x3ffdfffc;
                  FUN_4000b6f4(s_Security_deny_for___s___40054f08,lVar12);
                  goto LAB_40005acc;
                }
              }
              cVar5 = FUN_4003794c(_DAT_40090cf8 + lVar12);
              if ((cVar5 == '\0') && (*(char *)(_DAT_40090d08 + lVar9) != '\0')) {
                iVar16 = iVar16 + 1;
                FUN_4000eb74(&local_348,0x80,s__s___d__d__40055318,auStack_2c0,iVar16,iVar18);
                cVar5 = FUN_400379dc(auStack_2c0);
                if (cVar5 == '\0') {
                  uVar6 = FUN_4000a1b8();
                  if (uVar6 < 3) {
                    FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,auStack_2c0,local_280,
                                 uStack_278);
                  }
                  puStack_388 = &LAB_400365e4;
                  local_390 = param_1;
                  FUN_40036468(param_1,auStack_2c0);
                  iVar8 = (*(code *)PTR_FUN_4006c298)(auStack_2c8,&local_390);
                  FUN_40036780(param_1);
                  if (iVar8 != 0) {
                    iVar7 = -0x3ffeffff;
                    FUN_4000b6f4(s_Error__Erase___s__At_0x_llx__Len_40055196,auStack_2c0,local_280,
                                 uStack_278,iVar8);
                    goto LAB_40005acc;
                  }
                }
                lVar4 = _DAT_40090d08;
                lVar17 = _DAT_40090d08 + lVar9 + -0x200;
                local_390 = s____8_Enter_bootstrap2____400544f0 + 0x1b;
                lVar13 = FUN_4003873c(lVar17);
                if (lVar13 == 0) goto LAB_400061ec;
                iVar7 = FUN_400368bc(param_1,1,lVar13,&local_390);
                if (iVar7 < 0) {
LAB_40006314:
                  pcVar11 = s_Host_file_operation_error_EXISTS_40055323;
                }
                else {
                  iVar7 = FUN_4000fee8(local_390,s_EXISTS_40054ff3,7);
                  if (iVar7 != 0) {
LAB_400061ec:
                    lVar13 = FUN_40038660(lVar17);
                    if ((lVar13 == 0) && (lVar4 != 0)) {
                      uVar6 = FUN_4000a1b8();
                      lVar13 = lVar17;
                      if (uVar6 < 3) {
                        FUN_4000a060(s_get_verified_image_name_failed_b_4005501b);
                      }
                    }
                    else if (lVar13 == 0) {
                      pcVar11 = s_Sec_get_verified_image_name_fail_40055058;
                      goto LAB_40005ac0;
                    }
                    iVar7 = FUN_400368bc(param_1,1,lVar13,&local_390);
                    if (iVar7 < 0) goto LAB_40006314;
                    iVar7 = FUN_4000fee8(local_390,s_EXISTS_40054ff3,7);
                    if (iVar7 != 0) {
                      lVar13 = lVar17;
                    }
                    iVar7 = FUN_4003599c(param_1,lVar13,auStack_2c8,&local_380,&local_348);
                    if (-1 < iVar7) goto LAB_40006010;
                    FUN_4000b6f4(s_Write_partition__s__failed___s__4005507d,auStack_2c0,lVar13);
                    goto LAB_40005acc;
                  }
                  local_398 = 0;
                  local_39c = 0;
                  cVar5 = FUN_4003a7f4(&local_398,&local_39c);
                  if (cVar5 == '\0') goto LAB_400061ec;
                  iVar7 = FUN_40035bf0(param_1,lVar13,&local_398,&local_39c,&DAT_40054ffa);
                  if (-1 < iVar7) {
                    FUN_4003a8b0(local_39c);
                    goto LAB_400061ec;
                  }
                  pcVar11 = s_Read_host_file_failed___s__40054fff;
                }
                iVar7 = -0x3ffeffff;
                FUN_4000b6f4(pcVar11,lVar13);
                goto LAB_40005acc;
              }
LAB_40006010:
              uVar14 = uVar14 + 1;
              lVar12 = lVar12 + 0x58;
              lVar9 = lVar9 + 0x20c;
            } while (uVar14 < _DAT_40090cf4);
          }
        }
      }
      FUN_4000a568();
      iVar7 = 0;
      goto LAB_40005acc;
    }
    FUN_4000b6f4(s_Read_host_file_failed___s__40054fff,lVar12);
  }
LAB_40005aac:
  FUN_400136cc(lVar9);
LAB_40005acc:
  if (DAT_40070a68 != local_70) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return iVar7;
}

