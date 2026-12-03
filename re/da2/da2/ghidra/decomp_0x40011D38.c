// function: FUN_40011d38 @ 0x40011D38

/* WARNING: Removing unreachable block (ram,0x40011e6c) */

long FUN_40011d38(long param_1,undefined8 param_2,code *param_3)

{
  long *plVar1;
  char cVar2;
  bool bVar3;
  bool bVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  long lVar11;
  char *pcVar12;
  undefined8 uVar13;
  ulong uVar14;
  ulong uVar15;
  long lVar16;
  char *pcVar17;
  undefined *puVar18;
  char *pcVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  char *pcVar23;
  long lVar24;
  ulong uVar25;
  undefined1 *local_e0;
  undefined1 *local_d8;
  undefined8 local_b0;
  undefined4 local_a8;
  int local_a4;
  char *local_a0;
  char *local_98;
  int local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined1 *local_80;
  undefined1 *local_78;
  undefined1 *local_70;
  long local_68;
  
  local_68 = DAT_40070a68;
  local_8c = 1;
  local_b0 = param_2;
  lVar11 = FUN_40013b90();
  pcVar12 = (char *)FUN_4000c344(0x40);
  local_98 = pcVar12;
  if (pcVar12 == (char *)0x0) {
    FUN_40013ae8(s_Unable_to_allocate_string_buffer_4005a0f6);
    lVar11 = 0;
    goto LAB_40012f64;
  }
  local_a8 = 0;
  local_a4 = 0x40;
  local_a0 = pcVar12;
  if ((param_1 == 0) || (param_3 == (code *)0x0)) {
    iVar5 = 4;
    if (param_1 == 0) {
      iVar5 = -1;
    }
  }
  else {
    iVar5 = (*param_3)(param_1);
  }
  uVar6 = FUN_40013018(&local_b0,&local_a8);
  if (uVar6 == 0xffffffff) {
LAB_40012f5c:
    thunk_FUN_4000c7b4(pcVar12);
  }
  else {
    if ((param_1 != 0) || (uVar6 == 0x3c)) {
      lVar22 = 0;
      bVar4 = false;
      lVar24 = param_1;
LAB_40011e44:
      pcVar12 = local_98;
      uVar25 = (ulong)uVar6;
      lVar21 = lVar24;
      lVar20 = lVar22;
      if (((uVar6 != 0x3c) &&
          ((((0x20 < uVar6 || ((1L << (uVar25 & 0x3f) & 0x100002200U) == 0)) && (uVar6 != 10)) ||
           ((iVar5 == 2 || (iVar5 == 5)))))) || (local_a0 <= local_98)) {
        if ((uVar6 < 0x21) && ((1L << (uVar25 & 0x3f) & 0x100002200U) != 0)) {
          bVar3 = true;
        }
        else {
          bVar3 = uVar6 == 10;
        }
        if (iVar5 == 4 && bVar3) {
          bVar4 = true;
        }
        if (uVar6 == 10) goto LAB_40011f38;
LAB_400120e0:
        lVar22 = lVar20;
        if (((uVar6 == 0x3c) && (bVar4 != false)) && (iVar5 == 4)) {
          if (lVar24 == 0) {
            bVar4 = false;
          }
          else {
            lVar22 = FUN_40013a4c(lVar24,1,s____8_Enter_bootstrap2____400544f0 + 0x1b);
            bVar4 = false;
            if (lVar22 == 0 || lVar20 != 0) {
              lVar22 = lVar20;
            }
          }
        }
        else if (uVar6 != 0x3c) {
          if (uVar6 != 0x26) goto LAB_40011f44;
          uVar13 = FUN_400132ec(lVar24,&local_b0,&local_a8,&local_8c);
          if (((int)uVar13 == -1) ||
             (iVar7 = FUN_40013540(uVar13,&local_a0,&local_98,&local_a4), pcVar17 = local_a0,
             iVar7 != 0)) goto LAB_40012f50;
          goto LAB_40012bbc;
        }
        local_a0 = local_98;
LAB_4001218c:
        uVar14 = FUN_40013018(&local_b0,&local_a8);
        uVar25 = uVar14 & 0xffffffff;
        uVar6 = (uint)uVar14;
        switch(uVar6) {
        default:
          if ((((int)uVar6 < 0x30) && (2 < uVar6 - 0x2d)) && (uVar6 != 0x21)) goto LAB_40012f50;
          break;
        case 0x26:
          uVar13 = FUN_400132ec(lVar24,&local_b0,&local_a8,&local_8c);
          if (((int)uVar13 == -1) ||
             (iVar7 = FUN_40013540(uVar13,&local_a0,&local_98,&local_a4), iVar7 != 0))
          goto LAB_40012f50;
          if ((int)uVar13 == 10) {
            local_8c = local_8c + 1;
          }
          goto LAB_4001218c;
        case 0x2f:
          if (local_98 < local_a0) goto switchD_400121b4_caseD_ffffffff;
          break;
        case 0x3c:
          pcVar12 = s_Bare_<_in_element__4005a1e5;
          goto LAB_40012c68;
        case 0xffffffff:
        case 9:
        case 10:
        case 0xd:
        case 0x20:
        case 0x3e:
          goto switchD_400121b4_caseD_ffffffff;
        }
        iVar7 = FUN_40013540(uVar25,&local_a0,&local_98,&local_a4);
        if (iVar7 != 0) goto LAB_40012f50;
        lVar20 = (long)local_a0 - (long)local_98;
        if (lVar20 == 8) {
          iVar7 = FUN_4000fee8(local_98,s___CDATA__4005a1fc,8);
          if (iVar7 == 0) goto switchD_400121b4_caseD_ffffffff;
          goto LAB_4001218c;
        }
        if (lVar20 != 3) {
          if ((lVar20 == 1) && (*local_98 == '?')) goto switchD_400121b4_caseD_ffffffff;
          goto LAB_4001218c;
        }
        iVar7 = FUN_4000fee8(local_98,&DAT_4005a1f8,3);
        if (iVar7 != 0) goto LAB_4001218c;
switchD_400121b4_caseD_ffffffff:
        pcVar12 = local_98;
        pcVar19 = local_a0;
        *local_a0 = '\0';
        iVar8 = FUN_4000fd74(local_98,&DAT_4005a1f8);
        iVar7 = local_8c;
        if (iVar8 == 0) {
LAB_40012368:
          iVar8 = FUN_40013018(&local_b0,&local_a8);
          pcVar12 = local_98;
          if (iVar8 == 0x3e) {
            if (((local_98 + 4 < local_a0) && (local_a0[-3] != '-')) &&
               ((local_a0[-2] == '-' && (local_a0[-1] == '-')))) goto LAB_40012a98;
          }
          else if (iVar8 == -1) {
            pcVar12 = s_Early_EOF_in_comment_node_on_lin_4005a205;
            goto LAB_40012c54;
          }
          iVar9 = FUN_40013540(iVar8,&local_a0,&local_98,&local_a4);
          if (iVar9 != 0) goto LAB_40012f50;
          if (iVar8 == 10) {
            iVar7 = iVar7 + 1;
          }
          goto LAB_40012368;
        }
        iVar9 = FUN_4000fd74(pcVar12,s___CDATA__4005a1fc);
        pcVar23 = local_a0;
        pcVar17 = local_98;
        iVar8 = local_a4;
        iVar7 = local_8c;
        if (iVar9 == 0) {
          while( true ) {
            while (iVar9 = FUN_40013018(&local_b0,&local_a8), iVar9 != 0x3e) {
              if (iVar9 == -1) {
                local_a4 = iVar8;
                local_a0 = pcVar23;
                local_98 = pcVar17;
                FUN_40013ae8(s_Early_EOF_in_CDATA_node_on_line___4005a29d,iVar7);
                goto LAB_40012f50;
              }
              local_a4 = iVar8;
              local_a0 = pcVar23;
              local_98 = pcVar17;
              iVar8 = FUN_40013540(iVar9,&local_a0,&local_98,&local_a4);
              if (iVar8 != 0) goto LAB_40012f50;
              pcVar23 = local_a0;
              pcVar17 = local_98;
              iVar8 = local_a4;
              if (iVar9 == 10) {
                iVar7 = iVar7 + 1;
              }
            }
            iVar9 = FUN_4000fee8(pcVar23 + -2,&DAT_4005a29a,2);
            if (iVar9 == 0) break;
            pcVar12 = pcVar17;
            if (pcVar17 + (long)iVar8 + -4 <= pcVar23) {
              iVar9 = iVar8 + 0x400;
              bVar3 = 0x3ff < iVar8;
              iVar8 = iVar8 << 1;
              if (bVar3) {
                iVar8 = iVar9;
              }
              pcVar12 = (char *)FUN_4000c430(pcVar17,(long)iVar8);
              if (pcVar12 == (char *)0x0) {
                local_a4 = iVar8;
                local_a0 = pcVar23;
                local_98 = pcVar17;
                thunk_FUN_4000c7b4(pcVar17);
                FUN_40013ae8(s_Unable_to_expand_string_buffer_t_4005a5c7,iVar8);
                goto LAB_40012f50;
              }
              pcVar23 = pcVar12 + ((long)pcVar23 - (long)pcVar17);
            }
            *pcVar23 = '>';
            pcVar23 = pcVar23 + 1;
            pcVar17 = pcVar12;
          }
          pcVar23[-2] = '\0';
          *pcVar23 = '\0';
          local_8c = iVar7;
          if ((lVar24 != 0) ||
             (local_a4 = iVar8, local_a0 = pcVar23, local_98 = pcVar17, lVar22 == 0)) {
            local_a4 = iVar8;
            local_a0 = pcVar23;
            local_98 = pcVar17;
            lVar20 = FUN_400138d0(lVar24,pcVar17);
            if (lVar20 != 0) {
              if (lVar22 == 0) {
                lVar22 = lVar20;
              }
              goto LAB_40012bbc;
            }
            if (lVar24 == 0) {
              puVar18 = &DAT_40056aaf;
            }
            else {
              puVar18 = *(undefined **)(lVar24 + 0x30);
            }
            pcVar12 = s_Unable_to_add_CDATA_node_to_pare_4005a2c1;
LAB_40012ec8:
            FUN_40013ae8(pcVar12,puVar18,iVar7);
            goto LAB_40012f50;
          }
          goto LAB_40012e14;
        }
        cVar2 = *pcVar12;
        if (cVar2 != '!') {
          pcVar17 = pcVar12;
          if (cVar2 != '/') {
            if (cVar2 == '?') {
LAB_400122fc:
              iVar8 = FUN_40013018(&local_b0,&local_a8);
              pcVar17 = local_98;
              if (iVar8 != 0x3e) {
                if (iVar8 != -1) goto LAB_4001233c;
                pcVar12 = s_Early_EOF_in_processing_instruct_4005a2f5;
LAB_40012c54:
                FUN_40013ae8(pcVar12,iVar7);
                goto LAB_40012f50;
              }
              if ((local_a0 <= local_98) || (local_a0[-1] != '?')) {
LAB_4001233c:
                iVar9 = FUN_40013540(iVar8,&local_a0,&local_98,&local_a4);
                if (iVar9 == 0) goto code_r0x40012354;
                goto LAB_40012f50;
              }
              *local_a0 = '\0';
              local_8c = iVar7;
              if ((lVar24 == 0) && (lVar22 != 0)) goto LAB_40012e14;
              lVar20 = FUN_400138d0(lVar24,local_98);
              if (lVar20 == 0) {
                if (lVar24 == 0) {
                  puVar18 = &DAT_40056aaf;
                }
                else {
                  puVar18 = *(undefined **)(lVar24 + 0x30);
                }
                pcVar12 = s_Unable_to_add_processing_instruc_4005a32a;
                goto LAB_40012ec8;
              }
              if (lVar22 == 0) {
                lVar22 = lVar20;
              }
              lVar21 = lVar20;
              if (lVar24 != 0) {
                lVar21 = lVar24;
              }
              iVar7 = 4;
              if (lVar24 != 0) {
                iVar7 = iVar5;
              }
              iVar5 = iVar7;
              if ((param_3 != (code *)0x0) && (lVar24 == 0)) {
                iVar5 = (*param_3)(lVar20);
                lVar21 = lVar20;
              }
              goto LAB_40012bbc;
            }
            if ((lVar24 == 0) && (lVar22 != 0)) goto LAB_40012e00;
            lVar20 = FUN_400138d0(lVar24,pcVar12);
            if (lVar20 == 0) {
              if (lVar24 == 0) {
                puVar18 = &DAT_40056aaf;
              }
              else {
                puVar18 = *(undefined **)(lVar24 + 0x30);
              }
              FUN_40013ae8(s_Unable_to_add_element_node_to_pa_4005a412,puVar18,local_8c);
              goto LAB_40012f50;
            }
            if (uVar6 < 0x30) {
              if ((1L << (uVar14 & 0x3f) & 0x100002600U) == 0) {
                if (uVar25 != 0x2f) goto LAB_40012a20;
                iVar7 = FUN_40013018(&local_b0,&local_a8);
                if (iVar7 == 0x3e) {
                  local_a0 = pcVar12;
                  pcVar17 = local_a0;
                  if (lVar22 == 0) {
                    lVar22 = lVar20;
                  }
                  goto LAB_40012bbc;
                }
                FUN_40013ae8(s_Expected_>_but_got___c__instead_f_4005a448,iVar7,pcVar12,local_8c);
                FUN_400136cc(lVar20);
              }
              else {
                local_d8 = (undefined1 *)FUN_4000c344(0x40);
                local_70 = local_d8;
                if (local_d8 == (undefined1 *)0x0) {
                  pcVar12 = s_Unable_to_allocate_memory_for_na_4005a5f3;
                }
                else {
                  local_84 = 0x40;
                  local_78 = (undefined1 *)FUN_4000c344(0x40);
                  if (local_78 != (undefined1 *)0x0) {
                    local_88 = 0x40;
                    iVar7 = local_8c;
                    local_e0 = local_78;
switchD_4001263c_caseD_9:
                    uVar25 = FUN_40013018(&local_b0,&local_a8);
                    uVar6 = (uint)uVar25;
                    switch(uVar6) {
                    default:
                      if ((uVar6 & 0xffffffef) == 0x2f) {
                        local_8c = iVar7;
                        iVar7 = FUN_40013018(&local_b0,&local_a8);
                        if (iVar7 == 0x3e) goto LAB_40012a08;
                        FUN_40013ae8(s_Expected__>__after___c__for_elem_4005a63c,uVar25 & 0xffffffff
                                     ,*(undefined8 *)(lVar20 + 0x30),iVar7,local_8c);
                      }
                      else {
                        local_8c = iVar7;
                        if (uVar6 == 0x3e) goto LAB_40012a08;
                        if (uVar6 == 0x3c) {
                          FUN_40013ae8(s_Bare_<_in_element__s_on_line__d__4005a67d,
                                       *(undefined8 *)(lVar20 + 0x30),iVar7);
                        }
                        else {
                          local_80 = local_d8;
                          iVar7 = FUN_40013540(uVar25 & 0xffffffff,&local_80,&local_70,&local_84);
                          if (iVar7 == 0) {
                            if ((uVar6 != 0x27) && (uVar6 != 0x22)) {
                              do {
                                uVar25 = FUN_40013018(&local_b0,&local_a8);
                                uVar14 = uVar25 & 0xffffffff;
                                switch((int)uVar25) {
                                case 10:
                                  uVar14 = 10;
                                  local_8c = local_8c + 1;
                                  goto switchD_400127cc_caseD_ffffffff;
                                case 0x26:
                                  uVar25 = FUN_400132ec(lVar20,&local_b0,&local_a8,&local_8c);
                                  uVar14 = uVar25 & 0xffffffff;
                                  if ((int)uVar25 == -1) goto LAB_40012dec;
                                default:
                                  iVar7 = FUN_40013540(uVar14,&local_80,&local_70,&local_84);
                                  if (iVar7 != 0) goto LAB_40012dec;
                                  break;
                                case -1:
                                case 9:
                                case 0xd:
                                case 0x20:
                                case 0x2f:
                                case 0x3d:
                                case 0x3e:
                                case 0x3f:
                                  goto switchD_400127cc_caseD_ffffffff;
                                }
                              } while( true );
                            }
                            do {
                              uVar15 = FUN_40013018(&local_b0,&local_a8);
                              uVar14 = uVar15 & 0xffffffff;
                              iVar7 = (int)uVar15;
                              if (iVar7 == 10) {
                                local_8c = local_8c + 1;
                              }
                              else if (iVar7 == 0x26) {
                                uVar15 = FUN_400132ec(lVar20,&local_b0,&local_a8,&local_8c);
                                uVar14 = uVar15 & 0xffffffff;
                                if ((int)uVar15 == -1) goto LAB_40012dec;
                              }
                              else if (iVar7 == -1) goto switchD_400127cc_caseD_ffffffff;
                              iVar7 = FUN_40013540(uVar14,&local_80,&local_70,&local_84);
                              if (iVar7 != 0) goto LAB_40012dec;
                            } while ((uint)uVar14 != uVar6);
                            uVar14 = uVar25 & 0xffffffff;
switchD_400127cc_caseD_ffffffff:
                            local_d8 = local_70;
                            *local_80 = 0;
                            lVar16 = FUN_400119f0(lVar20,local_70);
                            if (lVar16 == 0) {
                              iVar7 = local_8c;
                              if ((uint)uVar14 < 0x3e) {
                                while ((1L << (uVar14 & 0x3f) & 0x100002600U) != 0) {
                                  uVar6 = FUN_40013018(&local_b0,&local_a8);
                                  uVar14 = (ulong)uVar6;
                                  if (uVar6 == 10) {
                                    iVar7 = iVar7 + 1;
                                  }
                                  if (0x3d < uVar6) goto switchD_4001282c_caseD_ffffffff;
                                }
                                if (uVar14 == 0x3d) {
switchD_4001282c_caseD_9:
                                  uVar10 = FUN_40013018(&local_b0,&local_a8);
                                  switch(uVar10) {
                                  default:
                                    goto switchD_4001282c_caseD_0;
                                  case 9:
                                  case 0xd:
                                  case 0x20:
                                    goto switchD_4001282c_caseD_9;
                                  case 10:
                                    iVar7 = iVar7 + 1;
                                    goto switchD_4001282c_caseD_9;
                                  case 0x22:
                                  case 0x27:
                                    local_80 = local_e0;
                                    local_8c = iVar7;
                                    goto LAB_4001286c;
                                  case 0xffffffff:
                                    break;
                                  }
                                }
                              }
switchD_4001282c_caseD_ffffffff:
                              FUN_40013ae8(s_Missing_value_for_attribute___s__4005a6d1,local_d8,
                                           *(undefined8 *)(lVar20 + 0x30),iVar7);
                            }
                            else {
                              FUN_40013ae8(s_Duplicate_attribute___s__in_elem_4005a69e,local_d8,
                                           *(undefined8 *)(lVar20 + 0x30),local_d8,local_8c);
                            }
                          }
                        }
                      }
LAB_40012dec:
                      thunk_FUN_4000c7b4(local_70);
                      thunk_FUN_4000c7b4(local_78);
                      goto LAB_40012f50;
                    case 9:
                    case 0xd:
                    case 0x20:
                      goto switchD_4001263c_caseD_9;
                    case 10:
                      iVar7 = iVar7 + 1;
                      goto switchD_4001263c_caseD_9;
                    case 0xffffffff:
                      goto switchD_4001263c_caseD_ffffffff;
                    }
                  }
                  thunk_FUN_4000c7b4(local_d8);
                  pcVar12 = s_Unable_to_allocate_memory_for_va_4005a617;
                }
LAB_40012c68:
                FUN_40013ae8(pcVar12);
              }
              goto LAB_40012f50;
            }
            goto LAB_40012a20;
          }
          if (lVar24 == 0) {
            pcVar19 = s__null__4005a40b;
LAB_40012e40:
            pcVar17 = s_Mismatched_close_tag_<_s>_under_p_4005a3d3;
            goto LAB_40012e4c;
          }
          pcVar19 = *(char **)(lVar24 + 0x30);
          iVar7 = FUN_4000fd74(pcVar12 + 1,pcVar19);
          if (iVar7 != 0) goto LAB_40012e40;
          for (; (uVar6 != 0xffffffff && ((int)uVar25 != 0x3e)); uVar25 = uVar25 & 0xffffffff) {
            uVar25 = FUN_40013018(&local_b0,&local_a8);
            uVar6 = (uint)uVar25;
          }
          lVar20 = *(long *)(lVar24 + 0x18);
          lVar21 = lVar20;
          if (param_3 != (code *)0x0) {
            if (lVar20 == 0) goto LAB_40012bbc;
            goto LAB_40012a48;
          }
          local_a0 = pcVar12;
          pcVar17 = local_a0;
          goto LAB_40012bbc;
        }
        if (uVar6 != 0x3e) {
          while( true ) {
            if ((int)uVar25 == 0x26) {
              uVar14 = FUN_400132ec(lVar24,&local_b0,&local_a8,&local_8c);
              uVar25 = uVar14 & 0xffffffff;
              if ((int)uVar14 == -1) goto LAB_40012f50;
            }
            iVar7 = FUN_40013540(uVar25,&local_a0,&local_98,&local_a4);
            if (iVar7 != 0) goto LAB_40012f50;
            if ((int)uVar25 == 10) {
              local_8c = local_8c + 1;
            }
            uVar6 = FUN_40013018(&local_b0,&local_a8);
            pcVar19 = local_a0;
            if (uVar6 == 0x3e) break;
            uVar25 = (ulong)uVar6;
            if (uVar6 == 0xffffffff) {
              FUN_40013ae8(s_Early_EOF_in_declaration_node_on_4005a36f,local_8c);
              goto LAB_40012f50;
            }
          }
        }
        pcVar17 = local_98;
        *pcVar19 = '\0';
        if ((lVar24 != 0) || (pcVar12 = local_98, lVar22 == 0)) {
          lVar20 = FUN_400138d0(lVar24,local_98);
          if (lVar20 == 0) {
            if (lVar24 == 0) {
              puVar18 = &DAT_40056aaf;
            }
            else {
              puVar18 = *(undefined **)(lVar24 + 0x30);
            }
            FUN_40013ae8(s_Unable_to_add_declaration_node_t_4005a399,puVar18,local_8c);
            goto LAB_40012f50;
          }
          if (lVar22 == 0) {
            lVar22 = lVar20;
          }
          lVar21 = lVar20;
          if (lVar24 != 0) {
            lVar21 = lVar24;
          }
          iVar7 = 4;
          if (lVar24 != 0) {
            iVar7 = iVar5;
          }
          iVar5 = iVar7;
          if ((param_3 != (code *)0x0) && (lVar24 == 0)) {
            iVar5 = (*param_3)(lVar20);
            lVar21 = lVar20;
          }
          goto LAB_40012bbc;
        }
LAB_40012e00:
        pcVar19 = *(char **)(lVar22 + 0x30);
        pcVar17 = s_<_s>_cannot_be_a_second_root_nod_4005a22b;
LAB_40012e4c:
        FUN_40013ae8(pcVar17,pcVar12,pcVar19,local_8c);
        goto LAB_40012f50;
      }
      *local_a0 = '\0';
      switch(iVar5) {
      case 1:
      case 3:
        uVar13 = FUN_40010038(local_98,&local_a0,0);
        lVar20 = FUN_40013954(lVar24,uVar13);
        break;
      case 2:
        lVar20 = FUN_400139c0(lVar24,local_98);
        break;
      case 4:
        lVar20 = FUN_40013a4c(lVar24,bVar4,local_98);
        break;
      case 5:
        if (*(long *)(lVar11 + 0x338) == 0) {
          lVar20 = 0;
        }
        else {
          lVar20 = FUN_4001385c(lVar24,0,0);
          iVar7 = (**(code **)(lVar11 + 0x338))(lVar20,pcVar12);
          if (iVar7 != 0) {
            if (lVar24 == 0) {
              puVar18 = &DAT_40056aaf;
            }
            else {
              puVar18 = *(undefined **)(lVar24 + 0x30);
            }
            FUN_40013ae8(s_Bad_custom_value___s__in_parent_<_4005a140,pcVar12,puVar18,local_8c);
            FUN_400136cc(lVar20);
            goto switchD_40011ecc_default;
          }
        }
        break;
      default:
switchD_40011ecc_default:
        lVar20 = 0;
      }
      if (*local_a0 == '\0') {
        local_a0 = pcVar12;
        if ((uVar6 < 0x21) && ((1L << (uVar25 & 0x3f) & 0x100002200U) != 0)) {
          bVar4 = true;
          if (lVar20 != 0) goto LAB_400120ac;
LAB_400120a4:
          if (iVar5 == -1) goto LAB_400120ac;
          if (lVar24 == 0) {
            puVar18 = &DAT_40056aaf;
          }
          else {
            puVar18 = *(undefined **)(lVar24 + 0x30);
          }
          FUN_40013ae8(s_Unable_to_add_value_node_of_type_4005a1a6,
                       (&PTR_s_MXML_ELEMENT_4005a080)[iVar5],puVar18,local_8c);
        }
        else {
          bVar4 = uVar6 == 10;
          if (lVar20 == 0) goto LAB_400120a4;
LAB_400120ac:
          bVar4 = bVar4 && iVar5 == 4;
          if (lVar20 == 0 || lVar22 != 0) {
            lVar20 = lVar22;
          }
          if (uVar6 != 10) goto LAB_400120e0;
LAB_40011f38:
          local_8c = local_8c + 1;
          lVar22 = lVar20;
LAB_40011f44:
          if ((((iVar5 != 2) && (iVar5 != 5)) &&
              (((pcVar17 = local_a0, uVar6 < 0x21 && ((1L << (uVar25 & 0x3f) & 0x100002200U) != 0))
               || (uVar6 == 10)))) ||
             (iVar7 = FUN_40013540(uVar6,&local_a0,&local_98,&local_a4), pcVar17 = local_a0,
             iVar7 == 0)) goto LAB_40012bbc;
        }
        goto LAB_40012f50;
      }
      pcVar17 = s_integer_4005a19e;
      if (iVar5 != 1) {
        pcVar17 = &DAT_40058e2e;
      }
      if (lVar24 == 0) {
        puVar18 = &DAT_40056aaf;
      }
      else {
        puVar18 = *(undefined **)(lVar24 + 0x30);
      }
      FUN_40013ae8(s_Bad__s_value___s__in_parent_<_s>_4005a171,pcVar17,pcVar12,puVar18,local_8c);
      goto LAB_40012d30;
    }
    thunk_FUN_4000c7b4(pcVar12);
    FUN_40013ae8(s_XML_does_not_start_with__<__(saw_4005a118,uVar6);
  }
  goto LAB_40012f60;
LAB_40012a98:
  *local_a0 = '\0';
  local_8c = iVar7;
  if ((lVar24 != 0) || (lVar22 == 0)) {
    lVar20 = FUN_400138d0(lVar24,local_98);
    if (lVar20 == 0) {
      if (lVar24 == 0) {
        puVar18 = &DAT_40056aaf;
      }
      else {
        puVar18 = *(undefined **)(lVar24 + 0x30);
      }
      FUN_40013ae8(s_Unable_to_add_comment_node_to_pa_4005a264,puVar18,iVar7);
      goto LAB_40012d30;
    }
    local_a0 = pcVar12;
    pcVar17 = local_a0;
    if (lVar22 == 0) {
      lVar22 = lVar20;
    }
    goto LAB_40012bbc;
  }
LAB_40012e14:
  FUN_40013ae8(s_<_s>_cannot_be_a_second_root_nod_4005a22b,local_98,*(undefined8 *)(lVar22 + 0x30),
               local_8c);
  goto LAB_40012f50;
code_r0x40012354:
  if (iVar8 == 10) {
    iVar7 = iVar7 + 1;
  }
  goto LAB_400122fc;
LAB_4001286c:
  uVar6 = FUN_40013018(&local_b0,&local_a8);
  if (uVar6 == 0xffffffff || uVar6 == uVar10) goto LAB_40012968;
  if (uVar6 == 10) {
    local_8c = local_8c + 1;
  }
  else if ((uVar6 == 0x26) &&
          (uVar6 = FUN_400132ec(lVar20,&local_b0,&local_a8,&local_8c), uVar6 == 0xffffffff))
  goto LAB_40012dec;
  iVar7 = FUN_40013540(uVar6,&local_80,&local_78,&local_88);
  if (iVar7 != 0) goto LAB_40012dec;
  goto LAB_4001286c;
switchD_4001282c_caseD_0:
  local_80 = local_e0;
  local_8c = iVar7;
  do {
    while( true ) {
      do {
        iVar7 = FUN_40013540(uVar10,&local_80,&local_78,&local_88);
        if (iVar7 != 0) goto LAB_40012dec;
        uVar10 = FUN_40013018(&local_b0,&local_a8);
        uVar25 = (ulong)(uVar10 + 1);
      } while (0x3f < uVar10 + 1);
      if (uVar25 != 0x27) break;
      uVar10 = FUN_400132ec(lVar20,&local_b0,&local_a8,&local_8c);
      if (uVar10 == 0xffffffff) goto LAB_40012dec;
    }
    uVar6 = uVar10;
    if ((1L << (uVar25 & 0x3f) & 0xc001000200004401U) != 0) goto LAB_40012968;
  } while (uVar25 != 0xb);
  uVar6 = 10;
  local_8c = local_8c + 1;
LAB_40012968:
  *local_80 = 0;
  local_e0 = local_78;
  FUN_40011a70(lVar20,local_d8);
  if ((uVar6 & 0xffffffef) == 0x2f) {
    iVar7 = FUN_40013018(&local_b0,&local_a8);
    if (iVar7 != 0x3e) {
      FUN_40013ae8(s_Expected__>__after___c__for_elem_4005a63c,uVar6,*(undefined8 *)(lVar20 + 0x30),
                   iVar7,local_8c);
      uVar6 = 0xffffffff;
    }
    goto LAB_40012a08;
  }
  iVar7 = local_8c;
  if (uVar6 == 0x3e) goto LAB_40012a08;
  goto switchD_4001263c_caseD_9;
switchD_4001263c_caseD_ffffffff:
  local_8c = iVar7;
LAB_40012a08:
  thunk_FUN_4000c7b4(local_d8);
  thunk_FUN_4000c7b4(local_e0);
  if (uVar6 != 0xffffffff) {
LAB_40012a20:
    if (lVar22 == 0) {
      lVar22 = lVar20;
    }
    if (uVar6 != 0x2f) {
      if (uVar6 == 0xffffffff) goto LAB_40012d30;
      if (param_3 == (code *)0x0) {
        lVar21 = lVar20;
        iVar5 = 4;
      }
      else {
LAB_40012a48:
        iVar5 = (*param_3)(lVar20);
        lVar21 = lVar20;
      }
    }
LAB_40012bbc:
    local_a0 = pcVar17;
    lVar24 = lVar21;
    uVar6 = FUN_40013018(&local_b0,&local_a8);
    pcVar12 = local_98;
    if (uVar6 == 0xffffffff) goto LAB_40012d30;
    goto LAB_40011e44;
  }
LAB_40012f50:
  FUN_400136cc(lVar22);
  pcVar12 = local_98;
  goto LAB_40012f5c;
LAB_40012d30:
  thunk_FUN_4000c7b4(pcVar12);
  lVar20 = lVar24;
  lVar11 = lVar22;
  if (lVar24 == 0) goto LAB_40012f64;
  do {
    lVar21 = param_1;
    if (lVar20 == param_1) break;
    plVar1 = (long *)(lVar20 + 0x18);
    lVar21 = lVar20;
    lVar20 = *plVar1;
  } while (*plVar1 != 0);
  lVar11 = lVar24;
  if (lVar24 == lVar21) goto LAB_40012f64;
  if (*(long *)(lVar24 + 0x18) == 0) {
    pcVar12 = s__null__4005a40b;
  }
  else {
    pcVar12 = *(char **)(*(long *)(lVar24 + 0x18) + 0x30);
  }
  FUN_40013ae8(s_Missing_close_tag_<__s>_under_pa_4005a486,*(undefined8 *)(lVar24 + 0x30),pcVar12,
               local_8c);
  FUN_400136cc(lVar22);
LAB_40012f60:
  lVar11 = 0;
LAB_40012f64:
  if (DAT_40070a68 != local_68) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return lVar11;
}

