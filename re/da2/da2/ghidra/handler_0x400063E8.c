// function: FUN_400063e8 @ 0x400063E8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_400063e8(ulong param_1,long param_2)

{
  bool bVar1;
  char cVar2;
  ulong uVar3;
  char cVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  long lVar10;
  int *piVar11;
  char *pcVar12;
  long lVar13;
  long lVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  uint *puVar17;
  uint *puVar18;
  long lVar19;
  ulong uVar20;
  uint *puVar21;
  int local_5bc;
  int local_5a8;
  undefined4 local_5a4;
  ulong local_5a0;
  undefined8 local_598;
  undefined1 *local_590;
  undefined8 uStack_588;
  undefined8 local_580;
  undefined8 uStack_578;
  char *local_570;
  int local_564;
  undefined8 local_560;
  undefined4 local_554;
  undefined8 local_550;
  undefined8 local_548;
  undefined1 *local_540;
  undefined8 uStack_538;
  undefined8 local_530;
  undefined8 uStack_528;
  undefined1 auStack_4c8 [8];
  undefined1 auStack_4c0 [64];
  undefined8 local_480;
  undefined8 uStack_478;
  char acStack_470 [512];
  undefined1 auStack_270 [512];
  long local_70;
  
  local_70 = DAT_40070a68;
  uVar5 = FUN_4000a1b8();
  if (uVar5 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_flash_update_400558ae);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar5 = FUN_4000a1b8();
    iVar7 = -0x3ffcfff9;
    if (uVar5 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
      iVar7 = -0x3ffcfff9;
    }
    goto LAB_40006568;
  }
  FUN_4000b684();
  lVar10 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (lVar10 == 0) {
    FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    iVar7 = -0x3ffeffff;
    goto LAB_40006568;
  }
  piVar11 = (int *)FUN_40013cf0(lVar10,s_da_arg_path_separator_400557e1);
  if ((((((piVar11 == (int *)0x0) || (*piVar11 != 2)) ||
        (pcVar12 = (char *)FUN_40013694(), pcVar12 == (char *)0x0)) ||
       ((piVar11 = (int *)FUN_40013cf0(lVar10,s_da_arg_source_file_40054e6e), piVar11 == (int *)0x0
        || (*piVar11 != 2)))) || (lVar13 = FUN_40013694(), lVar13 == 0)) ||
     (((piVar11 = (int *)FUN_40013cf0(lVar10,s_da_arg_backup_folder_400558bf), piVar11 == (int *)0x0
       || (*piVar11 != 2)) || (lVar14 = FUN_40013694(), lVar14 == 0)))) {
    pcVar12 = s_Required_XML_node_path_not_found_40054b57;
LAB_40006540:
    iVar7 = -0x3ffeffff;
LAB_40006544:
    FUN_4000b6f4(pcVar12);
  }
  else {
    piVar11 = (int *)FUN_40013cf0(lVar10,s_da_version_40054cf9);
    if ((piVar11 == (int *)0x0) || (*piVar11 != 2)) {
      uVar15 = 0;
    }
    else {
      uVar15 = FUN_40013694();
    }
    FUN_4000fcd0(auStack_270,0,0x200);
    FUN_400146f4(auStack_270,lVar14,0x200);
    FUN_40014680(auStack_270,pcVar12,0x200);
    uVar16 = thunk_FUN_40046c3c();
    FUN_40014680(auStack_270,uVar16,0x200);
    FUN_40014680(auStack_270,pcVar12,0x200);
    iVar6 = FUN_4000ffe0(auStack_270,0x200);
    FUN_4000fcd0(acStack_470,0,0x200);
    FUN_400146f4(acStack_470,lVar13,0x200);
    cVar4 = *pcVar12;
    uVar5 = FUN_4000ffe0(acStack_470,0x1ff);
    if (0 < (int)uVar5) {
      uVar20 = (ulong)uVar5;
      do {
        cVar2 = acStack_470[uVar20];
        if (((cVar2 == cVar4) || (cVar2 == '\\')) || (cVar2 == '/')) {
          acStack_470[(int)uVar20 + 1] = '\0';
          goto LAB_40006684;
        }
        uVar3 = uVar20 - 1;
        bVar1 = 0 < (long)uVar20;
        uVar20 = uVar3;
      } while (uVar3 != 0 && bVar1);
LAB_400066f8:
      pcVar12 = s_Unknow_path_separator__40055820;
      goto LAB_40006540;
    }
    if (uVar5 == 0) goto LAB_400066f8;
LAB_40006684:
    local_550 = 0;
    local_554 = 0;
    iVar7 = FUN_40035bf0(param_1,lVar13,&local_550,&local_554,s_scatter_file_400550c9);
    if (-1 < iVar7) {
      uVar5 = FUN_4000a1b8();
      if (uVar5 < 3) {
        FUN_4000a060(s_Host_packup_path__s__400558ef,auStack_270);
      }
      iVar7 = FUN_4000ff48(uVar15,&DAT_40055906,4);
      if (iVar7 == 0) {
        lVar13 = FUN_40013ba4(lVar10,lVar10,s_flash_list_400552b9,0,0,1);
        if (lVar13 == 0) {
          pcVar12 = s_XML_parser_exception__flash_list_40055837;
          goto LAB_40006714;
        }
        pcVar12 = (char *)0x0;
      }
      else {
        pcVar12 = acStack_470;
        lVar13 = 0;
      }
      iVar7 = FUN_40036f9c(pcVar12,lVar13,local_550,&DAT_40090cf0);
      FUN_40035fcc(local_550);
      if (iVar7 == 0) {
        puVar17 = (uint *)FUN_4000c3c8(1,0x490);
        if (puVar17 == (uint *)0x0) {
          FUN_4000b6f4(s_malloc_protected_record_t_memory_4005590a);
          FUN_400136cc(lVar10);
          iVar7 = -0x3ffeffed;
          goto LAB_40006568;
        }
        auStack_270[iVar6] = 0;
        FUN_40014680(auStack_270,s_record_history_bin_40055934,0x200);
        local_560 = 0;
        iVar7 = FUN_400368bc(param_1,1,auStack_270,&local_560);
        if (iVar7 < 0) {
          pcVar12 = s_Host_file_operation_error_EXISTS_40055323;
LAB_40006900:
          FUN_4000b6f4(pcVar12,auStack_270);
        }
        else {
          iVar8 = FUN_4000fee8(local_560,s_EXISTS_40054ff3,7);
          uVar5 = FUN_4000a1b8();
          if (iVar8 == 0) {
            if (uVar5 < 3) {
              FUN_4000a060(s_FW_record_structure_file_exists__40055947);
            }
            local_548 = 0;
            local_598 = local_598 & 0xffffffff00000000;
            iVar7 = FUN_40035bf0(param_1,auStack_270,&local_548,&local_598,s_FW_RECORD_40055969);
            if (iVar7 == 0) {
              cVar4 = FUN_400030c4(local_548,local_598 & 0xffffffff);
              uVar20 = local_548;
              if (cVar4 != '\0') {
                FUN_4000f9b0(puVar17,local_548,0x490);
                FUN_40035fcc(uVar20);
                iVar7 = 0;
                goto LAB_40006810;
              }
              uVar5 = FUN_4000a1b8();
              if (uVar5 < 5) {
                FUN_4000a060(s_Host_file_record_history_bin_cor_40055973);
              }
              iVar7 = -0x3ffeffff;
              FUN_4000b6f4(s_Host_file_record_history_bin_cor_400559bc);
            }
            else {
              FUN_4000b6f4(s_Read_host_file_failed___s__40054fff,auStack_270);
            }
            FUN_40035fcc(local_548);
            goto LAB_400072f0;
          }
          if (uVar5 < 3) {
            FUN_4000a060(s_FW_record_structure_file_NOT_exi_400559e2);
          }
          puVar17[0x121] = 0;
LAB_40006810:
          FUN_4000fcd0(auStack_4c8,0,0x58);
          uVar5 = FUN_4000a1b8();
          if (uVar5 < 3) {
            FUN_4000a060(s_rcd_>stage____x_40055a08,puVar17[0x121]);
          }
          if (puVar17[0x121] != 0) goto LAB_40006844;
          uVar5 = FUN_4000a1b8();
          if (uVar5 < 3) {
            FUN_4000a060(s_In_FU_S0_40055a19);
          }
          uVar5 = FUN_40037b24(&DAT_40090ce0,&DAT_40090cf0);
          puVar17[0x123] = uVar5;
          if (uVar5 == 2) {
            iVar7 = -0x3ffeffff;
            FUN_4000b6f4(s_FW_update_cannot_find_GPT__Use_F_40055a23);
          }
          else {
            iVar7 = FUN_40037dc4(&DAT_40090ce0,&DAT_40090cf0,puVar17);
            if (iVar7 == 0) {
              uVar20 = (ulong)*puVar17;
              if (0 < (int)*puVar17) {
                puVar18 = puVar17 + 0x11;
                do {
                  if (*puVar18 == 2) {
                    iVar7 = -0x3ffeffff;
                    FUN_4000b6f4(s_Protected_partition__s__size_cha_40055a83,puVar18 + -0x10);
                    goto LAB_400072f0;
                  }
                  puVar18 = puVar18 + 0x12;
                  uVar20 = uVar20 - 1;
                } while (uVar20 != 0);
              }
              auStack_270[iVar6] = 0;
              iVar7 = FUN_400368bc(param_1,0,auStack_270,0);
              if (iVar7 != 0) {
                pcVar12 = s_Host_file_operation_error_MKDIR__40055ac1;
                goto LAB_40006900;
              }
              uVar5 = FUN_4000a1b8();
              if (uVar5 < 3) {
                FUN_4000a060(s_rcd_>changed_status____x_40055ae8,puVar17[0x122]);
              }
              if (puVar17[0x122] == 1) {
                auStack_270[iVar6] = 0;
                FUN_40014680(auStack_270,s_record_history_bin_40055934,0x200);
                iVar7 = FUN_40036190(param_1,auStack_270,puVar17,0x490,s_record_file_40055b02);
                if (iVar7 != 0) {
                  FUN_4000b6f4(s_Write_host_file_operation_error__40055b0e);
                  goto LAB_400072f0;
                }
                uVar5 = *puVar17;
                if (0 < (int)uVar5) {
                  lVar13 = 0;
                  puVar18 = puVar17 + 0x11;
                  do {
                    puVar21 = puVar18 + -0x10;
                    if (*puVar18 != 0) {
                      uVar5 = FUN_4000a1b8();
                      if (uVar5 < 3) {
                        FUN_4000a060(s_Upload_partition___s__400554a7,puVar21);
                      }
                      iVar7 = FUN_40016ee8(puVar21,auStack_4c8);
                      if (iVar7 != 0) {
                        FUN_4000b6f4(s_Cannot_find__s__in_partition_tab_40055b44,puVar18 + -0x10);
                        goto LAB_400072f0;
                      }
                      auStack_270[iVar6] = 0;
                      FUN_40014680(auStack_270,puVar21,0x200);
                      iVar7 = FUN_40035fd8(param_1,auStack_270,auStack_4c8);
                      if (iVar7 < 0) {
                        FUN_4000b6f4(s_backup_partition__s__to_host_fil_40055b69,auStack_4c0,
                                     auStack_270);
                        goto LAB_400072f0;
                      }
                      uVar5 = *puVar17;
                    }
                    lVar13 = lVar13 + 1;
                    puVar18 = puVar18 + 0x12;
                  } while (lVar13 < (int)uVar5);
                }
                auStack_270[iVar6] = 0;
                FUN_40014680(auStack_270,s_record_history_bin_40055934,0x200);
                puVar17[0x121] = 1;
                iVar7 = FUN_40036190(param_1,auStack_270,puVar17,0x490,s_record_file_40055b02);
                if (-1 < iVar7) goto LAB_40006844;
LAB_40007620:
                pcVar12 = s_update_FW_record_file__s__failed_40055b98;
                goto LAB_40006900;
              }
              iVar7 = 0;
              puVar17[0x121] = 1;
LAB_40006844:
              local_564 = 0;
              iVar8 = FUN_40038368(&local_564);
              if (iVar8 != 0) {
                local_564 = 1;
              }
              uVar5 = puVar17[0x121];
              if (uVar5 == 1) {
                uVar5 = FUN_4000a1b8();
                if (uVar5 < 3) {
                  FUN_4000a060(s_In_FU_S1_40055bbb);
                }
                uVar5 = FUN_4000a1b8();
                if (uVar5 < 3) {
                  FUN_4000a060(s_rcd_>changed_status____x_40055ae8,puVar17[0x122]);
                }
                if (((puVar17[0x123] == 1) || (puVar17[0x122] != 0)) && (0 < _DAT_40090cf4)) {
                  lVar13 = 0;
                  lVar19 = 8;
                  lVar14 = 0x200;
                  do {
                    cVar4 = FUN_4003794c(_DAT_40090cf8 + lVar19);
                    if (cVar4 != '\0') {
                      iVar7 = FUN_40016ee8(_DAT_40090cf8 + lVar19,auStack_4c8);
                      if (iVar7 != 0) {
                        FUN_4000b6f4(s_Cannot_find_GPT_info__s__from_sy_40055bc5,
                                     _DAT_40090cf8 + lVar19);
                        goto LAB_400072f0;
                      }
                      local_530 = 0;
                      uStack_528 = 0;
                      local_540 = (undefined1 *)0x0;
                      uStack_538 = 0;
                      local_548 = 0;
                      if (local_564 != 0) {
                        FUN_400383b8(_DAT_40090cf8 + lVar19,&local_548);
                        if (local_548._3_1_ != '\0') {
                          lVar19 = _DAT_40090cf8 + lVar19;
                          goto LAB_400074b4;
                        }
                      }
                      uVar5 = FUN_4000a1b8();
                      if (uVar5 < 3) {
                        FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,auStack_4c0,
                                     local_480,uStack_478);
                      }
                      local_590 = &LAB_400365e4;
                      local_598 = param_1;
                      FUN_40036468(param_1,auStack_4c0);
                      iVar7 = (*(code *)PTR_FUN_4006c298)(auStack_4c8,&local_598);
                      FUN_40036780(param_1);
                      if (iVar7 != 0) goto LAB_40007320;
                      iVar7 = FUN_4000ff48(_DAT_40090cf8 + lVar19,&DAT_400551d9,0x40);
                      if (iVar7 == 0) {
                        if (*(char *)(_DAT_40090d08 + lVar14) == '\0') {
                          local_570 = (char *)0x0;
                          local_5a0 = local_5a0 & 0xffffffff00000000;
                          iVar7 = FUN_400159fc(2,&DAT_40090cf0,&local_570,&local_5a0);
                          if (iVar7 != 0) {
                            pcVar12 = s_generate_PGPT_failed__400551de;
                            goto LAB_400075b4;
                          }
                          iVar7 = FUN_40039a2c(local_480,local_570,(long)(int)local_5a0,auStack_4c8)
                          ;
                          thunk_FUN_4000c7b4(local_570);
                          if (iVar7 != 0) {
                            FUN_4000b6f4(s_write_PGPT_to_storage_failed__40055206);
                            goto LAB_400072f0;
                          }
                        }
LAB_40006a64:
                        FUN_40016e28();
                      }
                      else {
                        iVar7 = FUN_4000ff48(_DAT_40090cf8 + lVar19,&DAT_40055225,0x40);
                        if ((iVar7 == 0) && (*(char *)(_DAT_40090d08 + lVar14) == '\0')) {
                          local_570 = (char *)0x0;
                          local_5a0 = local_5a0 & 0xffffffff00000000;
                          iVar7 = FUN_400159fc(1,&DAT_40090cf0,&local_570,&local_5a0);
                          if (iVar7 != 0) {
                            pcVar12 = s_generate_SGPT_failed__4005522a;
LAB_400075b4:
                            FUN_4000b6f4(pcVar12);
                            thunk_FUN_4000c7b4(local_570);
                            goto LAB_400072f0;
                          }
                          iVar7 = FUN_40039a2c(local_480,local_570,(long)(int)local_5a0,auStack_4c8)
                          ;
                          thunk_FUN_4000c7b4(local_570);
                          if (iVar7 != 0) {
                            FUN_4000b6f4(s_write_SGPT_to_storage_failed__40055252);
                            goto LAB_400072f0;
                          }
                        }
                        else {
                          iVar7 = FUN_4000ff48(_DAT_40090cf8 + lVar19,&DAT_40055271,0x40);
                          if ((iVar7 == 0) && (*(char *)(_DAT_40090d08 + lVar14) == '\0')) {
                            local_570 = (char *)0x0;
                            local_5a0 = local_5a0 & 0xffffffff00000000;
                            iVar7 = FUN_400178a8(2,&DAT_40090cf0,&local_570,&local_5a0);
                            if (iVar7 != 0) {
                              pcVar12 = s_generate_PMT_failed__40055275;
                              goto LAB_400075b4;
                            }
                            iVar7 = FUN_40039a2c(local_480,local_570,(long)(int)local_5a0,
                                                 auStack_4c8);
                            thunk_FUN_4000c7b4(local_570);
                            if (iVar7 == 0) goto LAB_40006a64;
                            FUN_4000b6f4(s_write_PMT_to_storage_failed__4005529b);
                            goto LAB_400072f0;
                          }
                        }
                      }
                      iVar7 = 0;
                    }
                    lVar13 = lVar13 + 1;
                    lVar19 = lVar19 + 0x58;
                    lVar14 = lVar14 + 0x20c;
                  } while (lVar13 < _DAT_40090cf4);
                }
                if (puVar17[0x122] == 1) {
                  local_530 = 0;
                  uStack_528 = 0;
                  local_540 = (undefined1 *)0x0;
                  uStack_538 = 0;
                  local_548 = 0;
                  if (0 < (int)*puVar17) {
                    lVar13 = 0;
                    puVar18 = puVar17 + 0x11;
                    do {
                      puVar21 = puVar18 + -0x10;
                      uVar5 = *puVar18;
                      uVar9 = FUN_4000a1b8();
                      if (uVar5 == 0) {
                        if (uVar9 < 3) {
                          FUN_4000a060(s_protected_partition__s__not_chan_40055c05,puVar21);
                        }
                      }
                      else {
                        if (uVar9 < 3) {
                          FUN_4000a060(s_flash_protected_partition__s__40055c31,puVar21);
                        }
                        iVar7 = FUN_40016ee8(puVar21,auStack_4c8);
                        if (iVar7 != 0) {
                          FUN_4000b6f4(s_Cannot_find_partition__s__in_par_40055c50,puVar18 + -0x10);
                          goto LAB_400072f0;
                        }
                        uVar5 = FUN_4000a1b8();
                        if (uVar5 < 3) {
                          FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,auStack_4c0,
                                       local_480,uStack_478);
                        }
                        local_590 = &LAB_400365e4;
                        local_598 = param_1;
                        FUN_40036468(param_1,auStack_4c0);
                        iVar7 = (*(code *)PTR_FUN_4006c298)(auStack_4c8,&local_598);
                        FUN_40036780(param_1);
                        if (iVar7 != 0) goto LAB_40007320;
                        auStack_270[iVar6] = 0;
                        FUN_40014680(auStack_270,puVar21,0x200);
                        iVar7 = FUN_4003599c(param_1,auStack_270,auStack_4c8,&local_548,0);
                        if (iVar7 < 0) {
                          FUN_4000b6f4(s_write_protected_partition__s__fr_40055c7f,auStack_4c0,
                                       auStack_270);
                          goto LAB_400072f0;
                        }
                      }
                      lVar13 = lVar13 + 1;
                      puVar18 = puVar18 + 0x12;
                    } while (lVar13 < (int)*puVar17);
                  }
                  auStack_270[iVar6] = 0;
                  FUN_40014680(auStack_270,s_record_history_bin_40055934,0x200);
                  puVar17[0x121] = 2;
                  iVar7 = FUN_40036190(param_1,auStack_270,puVar17,0x490,s_record_file_40055b02);
                  if (iVar7 < 0) goto LAB_40007620;
                  uVar5 = puVar17[0x121];
                  goto LAB_40006ec4;
                }
                puVar17[0x121] = 2;
LAB_40006ecc:
                uVar5 = FUN_4000a1b8();
                if (uVar5 < 3) {
                  FUN_4000a060(s_In_FU_S2_40055cb9);
                }
                if (0 < _DAT_40090cf4) {
                  lVar13 = 0;
                  lVar14 = 8;
                  lVar19 = 0x200;
                  local_5a8 = 0;
                  do {
                    cVar4 = FUN_4003794c(_DAT_40090cf8 + lVar14);
                    if (((cVar4 == '\0') && (*(char *)(_DAT_40090d08 + lVar19) != '\0')) &&
                       (*(int *)(_DAT_40090d08 + lVar19 + 8) != 3)) {
                      local_5a8 = local_5a8 + 1;
                    }
                    lVar13 = lVar13 + 1;
                    lVar14 = lVar14 + 0x58;
                    lVar19 = lVar19 + 0x20c;
                  } while (lVar13 < _DAT_40090cf4);
                  if (0 < _DAT_40090cf4) {
                    uVar20 = 0;
                    local_5bc = 0;
LAB_40006fac:
                    cVar4 = FUN_4003794c(_DAT_40090cf8 + uVar20 * 0x58 + 8);
                    if (cVar4 != '\0') goto LAB_40006f9c;
                    if (0 < (int)*puVar17) {
                      lVar13 = 0;
                      puVar18 = puVar17 + 1;
                      do {
                        iVar8 = FUN_4000ff48(puVar18,_DAT_40090cf8 + uVar20 * 0x58 + 8,0x40);
                        if (iVar8 == 0) {
                          if (puVar17[0x122] != 2) goto LAB_40006f9c;
                          break;
                        }
                        lVar13 = lVar13 + 1;
                        puVar18 = puVar18 + 0x12;
                      } while (lVar13 < (int)*puVar17);
                    }
                    iVar7 = FUN_40016ee8(_DAT_40090cf8 + uVar20 * 0x58 + 8,auStack_4c8);
                    if (iVar7 == 0) {
                      local_580 = 0;
                      uStack_578 = 0;
                      local_590 = (undefined1 *)0x0;
                      uStack_588 = 0;
                      local_598 = 0;
                      if (local_564 != 0) {
                        FUN_400383b8(_DAT_40090cf8 + uVar20 * 0x58 + 8,&local_598);
                        if ((local_598._3_1_ == '\0') ||
                           (*(char *)(_DAT_40090d08 + uVar20 * 0x20c + 0x200) == '\0'))
                        goto LAB_40007078;
                        lVar19 = _DAT_40090cf8 + (uVar20 & 0xffffffff) * 0x58 + 8;
LAB_400074b4:
                        iVar7 = -0x3ffdfffc;
                        FUN_4000b6f4(s_Security_deny_for___s___40054f08,lVar19);
                        goto LAB_400072f0;
                      }
LAB_40007078:
                      cVar4 = FUN_400379dc(auStack_4c0);
                      if (((cVar4 == '\0') && (cVar4 = FUN_40037a84(auStack_4c0), cVar4 == '\0')) &&
                         (cVar4 = FUN_40037ad4(auStack_4c0), cVar4 == '\0')) {
                        uVar5 = FUN_4000a1b8();
                        if (uVar5 < 3) {
                          FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,auStack_4c0,
                                       local_480,uStack_478);
                        }
                        local_540 = &LAB_400365e4;
                        local_548 = param_1;
                        FUN_40036468(param_1,auStack_4c0);
                        iVar7 = (*(code *)PTR_FUN_4006c298)(auStack_4c8,&local_548);
                        FUN_40036780(param_1);
                        if (iVar7 < 0) goto LAB_40007320;
                      }
                      else {
                        iVar7 = 0;
                      }
                      if (*(char *)(_DAT_40090d08 + uVar20 * 0x20c + 0x200) == '\0')
                      goto LAB_40006f9c;
                      FUN_4000fcd0(&local_548,0,0x80);
                      local_5bc = local_5bc + 1;
                      FUN_4000eb74(&local_548,0x80,s__s___d__d__40055318,auStack_4c0,local_5bc,
                                   local_5a8);
                      lVar14 = _DAT_40090d08;
                      lVar19 = _DAT_40090d08 + uVar20 * 0x20c;
                      local_570 = s____8_Enter_bootstrap2____400544f0 + 0x1b;
                      lVar13 = FUN_4003873c(lVar19);
                      if (lVar13 == 0) goto LAB_4000719c;
                      iVar7 = FUN_400368bc(param_1,1,lVar13,&local_570);
                      if (iVar7 < 0) {
LAB_40007420:
                        pcVar12 = s_Host_file_operation_error_EXISTS_40055323;
                      }
                      else {
                        iVar7 = FUN_4000fee8(local_570,s_EXISTS_40054ff3,7);
                        if (iVar7 != 0) {
LAB_4000719c:
                          lVar13 = FUN_40038660(lVar19);
                          if ((lVar13 == 0) && (lVar14 != 0)) {
                            uVar5 = FUN_4000a1b8();
                            lVar13 = lVar19;
                            if (uVar5 < 3) {
                              FUN_4000a060(s_get_verified_image_name_failed_b_4005501b);
                            }
                          }
                          else if (lVar13 == 0) {
                            iVar7 = -0x3ffeffff;
                            FUN_4000b6f4(s_Sec_get_verified_image_name_fail_40055058);
                            goto LAB_400072f8;
                          }
                          iVar7 = FUN_400368bc(param_1,1,lVar13,&local_570);
                          if (iVar7 < 0) goto LAB_40007420;
                          iVar7 = FUN_4000fee8(local_570,s_EXISTS_40054ff3,7);
                          if (iVar7 != 0) {
                            lVar13 = lVar19;
                          }
                          iVar7 = FUN_4003599c(param_1,lVar13,auStack_4c8,&local_598,&local_548);
                          if (-1 < iVar7) goto LAB_40006f9c;
                          FUN_4000b6f4(s_write_protected_partition__s__fr_40055c7f,auStack_4c0,
                                       lVar13);
                          goto LAB_400072f0;
                        }
                        local_5a0 = 0;
                        local_5a4 = 0;
                        cVar4 = FUN_4003a7f4(&local_5a0,&local_5a4);
                        if (cVar4 == '\0') goto LAB_4000719c;
                        iVar7 = FUN_40035bf0(param_1,lVar13,&local_5a0,&local_5a4,&DAT_40054ffa);
                        if (-1 < iVar7) {
                          FUN_4003a8b0(local_5a4);
                          goto LAB_4000719c;
                        }
                        pcVar12 = s_Read_host_file_failed___s__40054fff;
                      }
                      FUN_4000b6f4(pcVar12,lVar13);
                    }
                    else {
                      FUN_4000b6f4(s_find_partition__s__info_from_par_400552e2,
                                   _DAT_40090cf8 + (uVar20 & 0xffffffff) * 0x58 + 8);
                    }
                    goto LAB_400072f0;
                  }
                }
              }
              else {
LAB_40006ec4:
                if (uVar5 == 2) goto LAB_40006ecc;
              }
LAB_400072a0:
              uVar5 = FUN_4000a1b8();
              if (uVar5 < 3) {
                FUN_4000a060(s_In_FU_S3_40055cc3);
              }
              if (puVar17[0x122] == 1) {
                auStack_270[iVar6] = 0;
                iVar7 = FUN_400368bc(param_1,3,auStack_270,0);
                if (iVar7 < 0) {
                  pcVar12 = s_Host_file_operation_error_Remove_40055ccd;
                  goto LAB_40006900;
                }
              }
              FUN_4000a568();
            }
            else {
              FUN_4000b6f4(s_get_protected_partitions_failed__40055a5b,iVar7);
            }
          }
        }
LAB_400072f0:
        FUN_400136cc(lVar10);
LAB_400072f8:
        thunk_FUN_4000c7b4(puVar17);
        goto LAB_40006568;
      }
      pcVar12 = s_resolve_scatter_file_error__40055863;
      goto LAB_40006544;
    }
    pcVar12 = s_read_scatter_file_failed__400558d4;
LAB_40006714:
    iVar7 = -0x3ffeffff;
    FUN_4000b6f4(pcVar12);
    FUN_40035fcc(local_550);
  }
  FUN_400136cc(lVar10);
LAB_40006568:
  if (DAT_40070a68 != local_70) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return iVar7;
LAB_40007320:
  FUN_4000b6f4(s_Error__Erase___s__At_0x_llx__Len_40055196,auStack_4c0,local_480,uStack_478,iVar7);
  goto LAB_400072f0;
LAB_40006f9c:
  uVar20 = uVar20 + 1;
  if ((long)_DAT_40090cf4 <= (long)uVar20) goto LAB_400072a0;
  goto LAB_40006fac;
}

