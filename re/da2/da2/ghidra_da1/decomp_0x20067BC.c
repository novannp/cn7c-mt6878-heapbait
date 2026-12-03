// function: FUN_020067bc @ 0x20067BC

/* WARNING: Removing unreachable block (ram,0x020068f0) */

long FUN_020067bc(long param_1,undefined8 param_2,code *param_3)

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
  
  local_68 = DAT_020c8e70;
  local_8c = 1;
  local_b0 = param_2;
  lVar11 = FUN_02008614();
  pcVar12 = (char *)FUN_020037ac(0x40);
  local_98 = pcVar12;
  if (pcVar12 == (char *)0x0) {
    FUN_0200856c(s_Unable_to_allocate_string_buffer_02097b76);
    lVar11 = 0;
    goto LAB_020079e8;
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
  uVar6 = FUN_02007a9c(&local_b0,&local_a8);
  if (uVar6 == 0xffffffff) {
LAB_020079e0:
    thunk_FUN_02003bb4(pcVar12);
  }
  else {
    if ((param_1 != 0) || (uVar6 == 0x3c)) {
      lVar22 = 0;
      bVar4 = false;
      lVar24 = param_1;
LAB_020068c8:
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
        if (uVar6 == 10) goto LAB_020069bc;
LAB_02006b64:
        lVar22 = lVar20;
        if (((uVar6 == 0x3c) && (bVar4 != false)) && (iVar5 == 4)) {
          if (lVar24 == 0) {
            bVar4 = false;
          }
          else {
            lVar22 = FUN_020084d0(lVar24,1,&DAT_02095a92);
            bVar4 = false;
            if (lVar22 == 0 || lVar20 != 0) {
              lVar22 = lVar20;
            }
          }
        }
        else if (uVar6 != 0x3c) {
          if (uVar6 != 0x26) goto LAB_020069c8;
          uVar13 = FUN_02007d70(lVar24,&local_b0,&local_a8,&local_8c);
          if (((int)uVar13 == -1) ||
             (iVar7 = FUN_02007fc4(uVar13,&local_a0,&local_98,&local_a4), pcVar17 = local_a0,
             iVar7 != 0)) goto LAB_020079d4;
          goto LAB_02007640;
        }
        local_a0 = local_98;
LAB_02006c10:
        uVar14 = FUN_02007a9c(&local_b0,&local_a8);
        uVar25 = uVar14 & 0xffffffff;
        uVar6 = (uint)uVar14;
        switch(uVar6) {
        default:
          if ((((int)uVar6 < 0x30) && (2 < uVar6 - 0x2d)) && (uVar6 != 0x21)) goto LAB_020079d4;
          break;
        case 0x26:
          uVar13 = FUN_02007d70(lVar24,&local_b0,&local_a8,&local_8c);
          if (((int)uVar13 == -1) ||
             (iVar7 = FUN_02007fc4(uVar13,&local_a0,&local_98,&local_a4), iVar7 != 0))
          goto LAB_020079d4;
          if ((int)uVar13 == 10) {
            local_8c = local_8c + 1;
          }
          goto LAB_02006c10;
        case 0x2f:
          if (local_98 < local_a0) goto switchD_02006c38_caseD_ffffffff;
          break;
        case 0x3c:
          pcVar12 = s_Bare_<_in_element__02097c65;
          goto LAB_020076ec;
        case 0xffffffff:
        case 9:
        case 10:
        case 0xd:
        case 0x20:
        case 0x3e:
          goto switchD_02006c38_caseD_ffffffff;
        }
        iVar7 = FUN_02007fc4(uVar25,&local_a0,&local_98,&local_a4);
        if (iVar7 != 0) goto LAB_020079d4;
        lVar20 = (long)local_a0 - (long)local_98;
        if (lVar20 == 8) {
          iVar7 = FUN_02005eb4(local_98,s___CDATA__02097c7c,8);
          if (iVar7 == 0) goto switchD_02006c38_caseD_ffffffff;
          goto LAB_02006c10;
        }
        if (lVar20 != 3) {
          if ((lVar20 == 1) && (*local_98 == '?')) goto switchD_02006c38_caseD_ffffffff;
          goto LAB_02006c10;
        }
        iVar7 = FUN_02005eb4(local_98,&DAT_02097c78,3);
        if (iVar7 != 0) goto LAB_02006c10;
switchD_02006c38_caseD_ffffffff:
        pcVar12 = local_98;
        pcVar19 = local_a0;
        *local_a0 = '\0';
        iVar8 = FUN_02005e04(local_98,&DAT_02097c78);
        iVar7 = local_8c;
        if (iVar8 == 0) {
LAB_02006dec:
          iVar8 = FUN_02007a9c(&local_b0,&local_a8);
          pcVar12 = local_98;
          if (iVar8 == 0x3e) {
            if (((local_98 + 4 < local_a0) && (local_a0[-3] != '-')) &&
               ((local_a0[-2] == '-' && (local_a0[-1] == '-')))) goto LAB_0200751c;
          }
          else if (iVar8 == -1) {
            pcVar12 = s_Early_EOF_in_comment_node_on_lin_02097c85;
            goto LAB_020076d8;
          }
          iVar9 = FUN_02007fc4(iVar8,&local_a0,&local_98,&local_a4);
          if (iVar9 != 0) goto LAB_020079d4;
          if (iVar8 == 10) {
            iVar7 = iVar7 + 1;
          }
          goto LAB_02006dec;
        }
        iVar9 = FUN_02005e04(pcVar12,s___CDATA__02097c7c);
        pcVar23 = local_a0;
        pcVar17 = local_98;
        iVar8 = local_a4;
        iVar7 = local_8c;
        if (iVar9 == 0) {
          while( true ) {
            while (iVar9 = FUN_02007a9c(&local_b0,&local_a8), iVar9 != 0x3e) {
              if (iVar9 == -1) {
                local_a4 = iVar8;
                local_a0 = pcVar23;
                local_98 = pcVar17;
                FUN_0200856c(s_Early_EOF_in_CDATA_node_on_line___02097d1d,iVar7);
                goto LAB_020079d4;
              }
              local_a4 = iVar8;
              local_a0 = pcVar23;
              local_98 = pcVar17;
              iVar8 = FUN_02007fc4(iVar9,&local_a0,&local_98,&local_a4);
              if (iVar8 != 0) goto LAB_020079d4;
              pcVar23 = local_a0;
              pcVar17 = local_98;
              iVar8 = local_a4;
              if (iVar9 == 10) {
                iVar7 = iVar7 + 1;
              }
            }
            iVar9 = FUN_02005eb4(pcVar23 + -2,&DAT_02097d1a,2);
            if (iVar9 == 0) break;
            pcVar12 = pcVar17;
            if (pcVar17 + (long)iVar8 + -4 <= pcVar23) {
              iVar9 = iVar8 + 0x400;
              bVar3 = 0x3ff < iVar8;
              iVar8 = iVar8 << 1;
              if (bVar3) {
                iVar8 = iVar9;
              }
              pcVar12 = (char *)FUN_02003898(pcVar17,(long)iVar8);
              if (pcVar12 == (char *)0x0) {
                local_a4 = iVar8;
                local_a0 = pcVar23;
                local_98 = pcVar17;
                thunk_FUN_02003bb4(pcVar17);
                FUN_0200856c(s_Unable_to_expand_string_buffer_t_02098047,iVar8);
                goto LAB_020079d4;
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
            lVar20 = FUN_02008354(lVar24,pcVar17);
            if (lVar20 != 0) {
              if (lVar22 == 0) {
                lVar22 = lVar20;
              }
              goto LAB_02007640;
            }
            if (lVar24 == 0) {
              puVar18 = &DAT_02095588;
            }
            else {
              puVar18 = *(undefined **)(lVar24 + 0x30);
            }
            pcVar12 = s_Unable_to_add_CDATA_node_to_pare_02097d41;
LAB_0200794c:
            FUN_0200856c(pcVar12,puVar18,iVar7);
            goto LAB_020079d4;
          }
          goto LAB_02007898;
        }
        cVar2 = *pcVar12;
        if (cVar2 != '!') {
          pcVar17 = pcVar12;
          if (cVar2 != '/') {
            if (cVar2 == '?') {
LAB_02006d80:
              iVar8 = FUN_02007a9c(&local_b0,&local_a8);
              pcVar17 = local_98;
              if (iVar8 != 0x3e) {
                if (iVar8 != -1) goto LAB_02006dc0;
                pcVar12 = s_Early_EOF_in_processing_instruct_02097d75;
LAB_020076d8:
                FUN_0200856c(pcVar12,iVar7);
                goto LAB_020079d4;
              }
              if ((local_a0 <= local_98) || (local_a0[-1] != '?')) {
LAB_02006dc0:
                iVar9 = FUN_02007fc4(iVar8,&local_a0,&local_98,&local_a4);
                if (iVar9 == 0) goto code_r0x02006dd8;
                goto LAB_020079d4;
              }
              *local_a0 = '\0';
              local_8c = iVar7;
              if ((lVar24 == 0) && (lVar22 != 0)) goto LAB_02007898;
              lVar20 = FUN_02008354(lVar24,local_98);
              if (lVar20 == 0) {
                if (lVar24 == 0) {
                  puVar18 = &DAT_02095588;
                }
                else {
                  puVar18 = *(undefined **)(lVar24 + 0x30);
                }
                pcVar12 = s_Unable_to_add_processing_instruc_02097daa;
                goto LAB_0200794c;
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
              goto LAB_02007640;
            }
            if ((lVar24 == 0) && (lVar22 != 0)) goto LAB_02007884;
            lVar20 = FUN_02008354(lVar24,pcVar12);
            if (lVar20 == 0) {
              if (lVar24 == 0) {
                puVar18 = &DAT_02095588;
              }
              else {
                puVar18 = *(undefined **)(lVar24 + 0x30);
              }
              FUN_0200856c(s_Unable_to_add_element_node_to_pa_02097e92,puVar18,local_8c);
              goto LAB_020079d4;
            }
            if (uVar6 < 0x30) {
              if ((1L << (uVar14 & 0x3f) & 0x100002600U) == 0) {
                if (uVar25 != 0x2f) goto LAB_020074a4;
                iVar7 = FUN_02007a9c(&local_b0,&local_a8);
                if (iVar7 == 0x3e) {
                  local_a0 = pcVar12;
                  pcVar17 = local_a0;
                  if (lVar22 == 0) {
                    lVar22 = lVar20;
                  }
                  goto LAB_02007640;
                }
                FUN_0200856c(s_Expected_>_but_got___c__instead_f_02097ec8,iVar7,pcVar12,local_8c);
                FUN_02008150(lVar20);
              }
              else {
                local_d8 = (undefined1 *)FUN_020037ac(0x40);
                local_70 = local_d8;
                if (local_d8 == (undefined1 *)0x0) {
                  pcVar12 = s_Unable_to_allocate_memory_for_na_02098073;
                }
                else {
                  local_84 = 0x40;
                  local_78 = (undefined1 *)FUN_020037ac(0x40);
                  if (local_78 != (undefined1 *)0x0) {
                    local_88 = 0x40;
                    iVar7 = local_8c;
                    local_e0 = local_78;
switchD_020070c0_caseD_9:
                    uVar25 = FUN_02007a9c(&local_b0,&local_a8);
                    uVar6 = (uint)uVar25;
                    switch(uVar6) {
                    default:
                      if ((uVar6 & 0xffffffef) == 0x2f) {
                        local_8c = iVar7;
                        iVar7 = FUN_02007a9c(&local_b0,&local_a8);
                        if (iVar7 == 0x3e) goto LAB_0200748c;
                        FUN_0200856c(s_Expected__>__after___c__for_elem_020980bc,uVar25 & 0xffffffff
                                     ,*(undefined8 *)(lVar20 + 0x30),iVar7,local_8c);
                      }
                      else {
                        local_8c = iVar7;
                        if (uVar6 == 0x3e) goto LAB_0200748c;
                        if (uVar6 == 0x3c) {
                          FUN_0200856c(s_Bare_<_in_element__s_on_line__d__020980fd,
                                       *(undefined8 *)(lVar20 + 0x30),iVar7);
                        }
                        else {
                          local_80 = local_d8;
                          iVar7 = FUN_02007fc4(uVar25 & 0xffffffff,&local_80,&local_70,&local_84);
                          if (iVar7 == 0) {
                            if ((uVar6 != 0x27) && (uVar6 != 0x22)) {
                              do {
                                uVar25 = FUN_02007a9c(&local_b0,&local_a8);
                                uVar14 = uVar25 & 0xffffffff;
                                switch((int)uVar25) {
                                case 10:
                                  uVar14 = 10;
                                  local_8c = local_8c + 1;
                                  goto switchD_02007250_caseD_ffffffff;
                                case 0x26:
                                  uVar25 = FUN_02007d70(lVar20,&local_b0,&local_a8,&local_8c);
                                  uVar14 = uVar25 & 0xffffffff;
                                  if ((int)uVar25 == -1) goto LAB_02007870;
                                default:
                                  iVar7 = FUN_02007fc4(uVar14,&local_80,&local_70,&local_84);
                                  if (iVar7 != 0) goto LAB_02007870;
                                  break;
                                case -1:
                                case 9:
                                case 0xd:
                                case 0x20:
                                case 0x2f:
                                case 0x3d:
                                case 0x3e:
                                case 0x3f:
                                  goto switchD_02007250_caseD_ffffffff;
                                }
                              } while( true );
                            }
                            do {
                              uVar15 = FUN_02007a9c(&local_b0,&local_a8);
                              uVar14 = uVar15 & 0xffffffff;
                              iVar7 = (int)uVar15;
                              if (iVar7 == 10) {
                                local_8c = local_8c + 1;
                              }
                              else if (iVar7 == 0x26) {
                                uVar15 = FUN_02007d70(lVar20,&local_b0,&local_a8,&local_8c);
                                uVar14 = uVar15 & 0xffffffff;
                                if ((int)uVar15 == -1) goto LAB_02007870;
                              }
                              else if (iVar7 == -1) goto switchD_02007250_caseD_ffffffff;
                              iVar7 = FUN_02007fc4(uVar14,&local_80,&local_70,&local_84);
                              if (iVar7 != 0) goto LAB_02007870;
                            } while ((uint)uVar14 != uVar6);
                            uVar14 = uVar25 & 0xffffffff;
switchD_02007250_caseD_ffffffff:
                            local_d8 = local_70;
                            *local_80 = 0;
                            lVar16 = FUN_02006474(lVar20,local_70);
                            if (lVar16 == 0) {
                              iVar7 = local_8c;
                              if ((uint)uVar14 < 0x3e) {
                                while ((1L << (uVar14 & 0x3f) & 0x100002600U) != 0) {
                                  uVar6 = FUN_02007a9c(&local_b0,&local_a8);
                                  uVar14 = (ulong)uVar6;
                                  if (uVar6 == 10) {
                                    iVar7 = iVar7 + 1;
                                  }
                                  if (0x3d < uVar6) goto switchD_020072b0_caseD_ffffffff;
                                }
                                if (uVar14 == 0x3d) {
switchD_020072b0_caseD_9:
                                  uVar10 = FUN_02007a9c(&local_b0,&local_a8);
                                  switch(uVar10) {
                                  default:
                                    goto switchD_020072b0_caseD_0;
                                  case 9:
                                  case 0xd:
                                  case 0x20:
                                    goto switchD_020072b0_caseD_9;
                                  case 10:
                                    iVar7 = iVar7 + 1;
                                    goto switchD_020072b0_caseD_9;
                                  case 0x22:
                                  case 0x27:
                                    local_80 = local_e0;
                                    local_8c = iVar7;
                                    goto LAB_020072f0;
                                  case 0xffffffff:
                                    break;
                                  }
                                }
                              }
switchD_020072b0_caseD_ffffffff:
                              FUN_0200856c(s_Missing_value_for_attribute___s__02098151,local_d8,
                                           *(undefined8 *)(lVar20 + 0x30),iVar7);
                            }
                            else {
                              FUN_0200856c(s_Duplicate_attribute___s__in_elem_0209811e,local_d8,
                                           *(undefined8 *)(lVar20 + 0x30),local_d8,local_8c);
                            }
                          }
                        }
                      }
LAB_02007870:
                      thunk_FUN_02003bb4(local_70);
                      thunk_FUN_02003bb4(local_78);
                      goto LAB_020079d4;
                    case 9:
                    case 0xd:
                    case 0x20:
                      goto switchD_020070c0_caseD_9;
                    case 10:
                      iVar7 = iVar7 + 1;
                      goto switchD_020070c0_caseD_9;
                    case 0xffffffff:
                      goto switchD_020070c0_caseD_ffffffff;
                    }
                  }
                  thunk_FUN_02003bb4(local_d8);
                  pcVar12 = s_Unable_to_allocate_memory_for_va_02098097;
                }
LAB_020076ec:
                FUN_0200856c(pcVar12);
              }
              goto LAB_020079d4;
            }
            goto LAB_020074a4;
          }
          if (lVar24 == 0) {
            pcVar19 = s__null__02097e8b;
LAB_020078c4:
            pcVar17 = s_Mismatched_close_tag_<_s>_under_p_02097e53;
            goto LAB_020078d0;
          }
          pcVar19 = *(char **)(lVar24 + 0x30);
          iVar7 = FUN_02005e04(pcVar12 + 1,pcVar19);
          if (iVar7 != 0) goto LAB_020078c4;
          for (; (uVar6 != 0xffffffff && ((int)uVar25 != 0x3e)); uVar25 = uVar25 & 0xffffffff) {
            uVar25 = FUN_02007a9c(&local_b0,&local_a8);
            uVar6 = (uint)uVar25;
          }
          lVar20 = *(long *)(lVar24 + 0x18);
          lVar21 = lVar20;
          if (param_3 != (code *)0x0) {
            if (lVar20 == 0) goto LAB_02007640;
            goto LAB_020074cc;
          }
          local_a0 = pcVar12;
          pcVar17 = local_a0;
          goto LAB_02007640;
        }
        if (uVar6 != 0x3e) {
          while( true ) {
            if ((int)uVar25 == 0x26) {
              uVar14 = FUN_02007d70(lVar24,&local_b0,&local_a8,&local_8c);
              uVar25 = uVar14 & 0xffffffff;
              if ((int)uVar14 == -1) goto LAB_020079d4;
            }
            iVar7 = FUN_02007fc4(uVar25,&local_a0,&local_98,&local_a4);
            if (iVar7 != 0) goto LAB_020079d4;
            if ((int)uVar25 == 10) {
              local_8c = local_8c + 1;
            }
            uVar6 = FUN_02007a9c(&local_b0,&local_a8);
            pcVar19 = local_a0;
            if (uVar6 == 0x3e) break;
            uVar25 = (ulong)uVar6;
            if (uVar6 == 0xffffffff) {
              FUN_0200856c(s_Early_EOF_in_declaration_node_on_02097def,local_8c);
              goto LAB_020079d4;
            }
          }
        }
        pcVar17 = local_98;
        *pcVar19 = '\0';
        if ((lVar24 != 0) || (pcVar12 = local_98, lVar22 == 0)) {
          lVar20 = FUN_02008354(lVar24,local_98);
          if (lVar20 == 0) {
            if (lVar24 == 0) {
              puVar18 = &DAT_02095588;
            }
            else {
              puVar18 = *(undefined **)(lVar24 + 0x30);
            }
            FUN_0200856c(s_Unable_to_add_declaration_node_t_02097e19,puVar18,local_8c);
            goto LAB_020079d4;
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
          goto LAB_02007640;
        }
LAB_02007884:
        pcVar19 = *(char **)(lVar22 + 0x30);
        pcVar17 = s_<_s>_cannot_be_a_second_root_nod_02097cab;
LAB_020078d0:
        FUN_0200856c(pcVar17,pcVar12,pcVar19,local_8c);
        goto LAB_020079d4;
      }
      *local_a0 = '\0';
      switch(iVar5) {
      case 1:
      case 3:
        uVar13 = FUN_02005fdc(local_98,&local_a0,0);
        lVar20 = FUN_020083d8(lVar24,uVar13);
        break;
      case 2:
        lVar20 = FUN_02008444(lVar24,local_98);
        break;
      case 4:
        lVar20 = FUN_020084d0(lVar24,bVar4,local_98);
        break;
      case 5:
        if (*(long *)(lVar11 + 0x338) == 0) {
          lVar20 = 0;
        }
        else {
          lVar20 = FUN_020082e0(lVar24,0,0);
          iVar7 = (**(code **)(lVar11 + 0x338))(lVar20,pcVar12);
          if (iVar7 != 0) {
            if (lVar24 == 0) {
              puVar18 = &DAT_02095588;
            }
            else {
              puVar18 = *(undefined **)(lVar24 + 0x30);
            }
            FUN_0200856c(s_Bad_custom_value___s__in_parent_<_02097bc0,pcVar12,puVar18,local_8c);
            FUN_02008150(lVar20);
            goto switchD_02006950_default;
          }
        }
        break;
      default:
switchD_02006950_default:
        lVar20 = 0;
      }
      if (*local_a0 == '\0') {
        local_a0 = pcVar12;
        if ((uVar6 < 0x21) && ((1L << (uVar25 & 0x3f) & 0x100002200U) != 0)) {
          bVar4 = true;
          if (lVar20 != 0) goto LAB_02006b30;
LAB_02006b28:
          if (iVar5 == -1) goto LAB_02006b30;
          if (lVar24 == 0) {
            puVar18 = &DAT_02095588;
          }
          else {
            puVar18 = *(undefined **)(lVar24 + 0x30);
          }
          FUN_0200856c(s_Unable_to_add_value_node_of_type_02097c26,
                       (&PTR_s_MXML_ELEMENT_02097b00)[iVar5],puVar18,local_8c);
        }
        else {
          bVar4 = uVar6 == 10;
          if (lVar20 == 0) goto LAB_02006b28;
LAB_02006b30:
          bVar4 = bVar4 && iVar5 == 4;
          if (lVar20 == 0 || lVar22 != 0) {
            lVar20 = lVar22;
          }
          if (uVar6 != 10) goto LAB_02006b64;
LAB_020069bc:
          local_8c = local_8c + 1;
          lVar22 = lVar20;
LAB_020069c8:
          if ((((iVar5 != 2) && (iVar5 != 5)) &&
              (((pcVar17 = local_a0, uVar6 < 0x21 && ((1L << (uVar25 & 0x3f) & 0x100002200U) != 0))
               || (uVar6 == 10)))) ||
             (iVar7 = FUN_02007fc4(uVar6,&local_a0,&local_98,&local_a4), pcVar17 = local_a0,
             iVar7 == 0)) goto LAB_02007640;
        }
        goto LAB_020079d4;
      }
      pcVar17 = s_integer_02097c1e;
      if (iVar5 != 1) {
        pcVar17 = &DAT_020968ac;
      }
      if (lVar24 == 0) {
        puVar18 = &DAT_02095588;
      }
      else {
        puVar18 = *(undefined **)(lVar24 + 0x30);
      }
      FUN_0200856c(s_Bad__s_value___s__in_parent_<_s>_02097bf1,pcVar17,pcVar12,puVar18,local_8c);
      goto LAB_020077b4;
    }
    thunk_FUN_02003bb4(pcVar12);
    FUN_0200856c(s_XML_does_not_start_with__<__(saw_02097b98,uVar6);
  }
  goto LAB_020079e4;
LAB_0200751c:
  *local_a0 = '\0';
  local_8c = iVar7;
  if ((lVar24 != 0) || (lVar22 == 0)) {
    lVar20 = FUN_02008354(lVar24,local_98);
    if (lVar20 == 0) {
      if (lVar24 == 0) {
        puVar18 = &DAT_02095588;
      }
      else {
        puVar18 = *(undefined **)(lVar24 + 0x30);
      }
      FUN_0200856c(s_Unable_to_add_comment_node_to_pa_02097ce4,puVar18,iVar7);
      goto LAB_020077b4;
    }
    local_a0 = pcVar12;
    pcVar17 = local_a0;
    if (lVar22 == 0) {
      lVar22 = lVar20;
    }
    goto LAB_02007640;
  }
LAB_02007898:
  FUN_0200856c(s_<_s>_cannot_be_a_second_root_nod_02097cab,local_98,*(undefined8 *)(lVar22 + 0x30),
               local_8c);
  goto LAB_020079d4;
code_r0x02006dd8:
  if (iVar8 == 10) {
    iVar7 = iVar7 + 1;
  }
  goto LAB_02006d80;
LAB_020072f0:
  uVar6 = FUN_02007a9c(&local_b0,&local_a8);
  if (uVar6 == 0xffffffff || uVar6 == uVar10) goto LAB_020073ec;
  if (uVar6 == 10) {
    local_8c = local_8c + 1;
  }
  else if ((uVar6 == 0x26) &&
          (uVar6 = FUN_02007d70(lVar20,&local_b0,&local_a8,&local_8c), uVar6 == 0xffffffff))
  goto LAB_02007870;
  iVar7 = FUN_02007fc4(uVar6,&local_80,&local_78,&local_88);
  if (iVar7 != 0) goto LAB_02007870;
  goto LAB_020072f0;
switchD_020072b0_caseD_0:
  local_80 = local_e0;
  local_8c = iVar7;
  do {
    while( true ) {
      do {
        iVar7 = FUN_02007fc4(uVar10,&local_80,&local_78,&local_88);
        if (iVar7 != 0) goto LAB_02007870;
        uVar10 = FUN_02007a9c(&local_b0,&local_a8);
        uVar25 = (ulong)(uVar10 + 1);
      } while (0x3f < uVar10 + 1);
      if (uVar25 != 0x27) break;
      uVar10 = FUN_02007d70(lVar20,&local_b0,&local_a8,&local_8c);
      if (uVar10 == 0xffffffff) goto LAB_02007870;
    }
    uVar6 = uVar10;
    if ((1L << (uVar25 & 0x3f) & 0xc001000200004401U) != 0) goto LAB_020073ec;
  } while (uVar25 != 0xb);
  uVar6 = 10;
  local_8c = local_8c + 1;
LAB_020073ec:
  *local_80 = 0;
  local_e0 = local_78;
  FUN_020064f4(lVar20,local_d8);
  if ((uVar6 & 0xffffffef) == 0x2f) {
    iVar7 = FUN_02007a9c(&local_b0,&local_a8);
    if (iVar7 != 0x3e) {
      FUN_0200856c(s_Expected__>__after___c__for_elem_020980bc,uVar6,*(undefined8 *)(lVar20 + 0x30),
                   iVar7,local_8c);
      uVar6 = 0xffffffff;
    }
    goto LAB_0200748c;
  }
  iVar7 = local_8c;
  if (uVar6 == 0x3e) goto LAB_0200748c;
  goto switchD_020070c0_caseD_9;
switchD_020070c0_caseD_ffffffff:
  local_8c = iVar7;
LAB_0200748c:
  thunk_FUN_02003bb4(local_d8);
  thunk_FUN_02003bb4(local_e0);
  if (uVar6 != 0xffffffff) {
LAB_020074a4:
    if (lVar22 == 0) {
      lVar22 = lVar20;
    }
    if (uVar6 != 0x2f) {
      if (uVar6 == 0xffffffff) goto LAB_020077b4;
      if (param_3 == (code *)0x0) {
        lVar21 = lVar20;
        iVar5 = 4;
      }
      else {
LAB_020074cc:
        iVar5 = (*param_3)(lVar20);
        lVar21 = lVar20;
      }
    }
LAB_02007640:
    local_a0 = pcVar17;
    lVar24 = lVar21;
    uVar6 = FUN_02007a9c(&local_b0,&local_a8);
    pcVar12 = local_98;
    if (uVar6 == 0xffffffff) goto LAB_020077b4;
    goto LAB_020068c8;
  }
LAB_020079d4:
  FUN_02008150(lVar22);
  pcVar12 = local_98;
  goto LAB_020079e0;
LAB_020077b4:
  thunk_FUN_02003bb4(pcVar12);
  lVar20 = lVar24;
  lVar11 = lVar22;
  if (lVar24 == 0) goto LAB_020079e8;
  do {
    lVar21 = param_1;
    if (lVar20 == param_1) break;
    plVar1 = (long *)(lVar20 + 0x18);
    lVar21 = lVar20;
    lVar20 = *plVar1;
  } while (*plVar1 != 0);
  lVar11 = lVar24;
  if (lVar24 == lVar21) goto LAB_020079e8;
  if (*(long *)(lVar24 + 0x18) == 0) {
    pcVar12 = s__null__02097e8b;
  }
  else {
    pcVar12 = *(char **)(*(long *)(lVar24 + 0x18) + 0x30);
  }
  FUN_0200856c(s_Missing_close_tag_<__s>_under_pa_02097f06,*(undefined8 *)(lVar24 + 0x30),pcVar12,
               local_8c);
  FUN_02008150(lVar22);
LAB_020079e4:
  lVar11 = 0;
LAB_020079e8:
  if (DAT_020c8e70 != local_68) {
                    /* WARNING: Subroutine does not return */
    FUN_02090788();
  }
  return lVar11;
}

