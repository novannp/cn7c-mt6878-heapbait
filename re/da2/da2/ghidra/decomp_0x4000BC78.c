// function: FUN_4000bc78 @ 0x4000BC78

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_4000bc78(void)

{
  char *pcVar1;
  undefined *puVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  int *piVar8;
  long lVar9;
  long lVar10;
  undefined8 uVar11;
  long *plVar12;
  undefined8 *puVar13;
  char *pcVar14;
  code *pcVar15;
  undefined4 local_130;
  undefined4 local_12c;
  undefined8 local_128;
  undefined8 uStack_120;
  undefined8 local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  char *local_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined1 auStack_c0 [88];
  long local_68;
  
  local_68 = DAT_40070a68;
  if ((_DAT_40090128 == 0) && (_DAT_40090128 = FUN_4000c384(0x40,0x80000), _DAT_40090128 == 0)) {
    uVar4 = FUN_4000a1b8();
    if (uVar4 < 5) {
      if (DAT_40070a68 == local_68) {
        FUN_4000a060(s_Fatal__Alloc_cmd_buffer_fail__40057a1b);
        return;
      }
      goto LAB_4000c240;
    }
  }
  else {
    iVar3 = FUN_4000ffe0(PTR_s_<_xml_version__1_0__encoding__ut_4006c2b0,0x200);
    local_12c = 0;
    _DAT_40090120 = 1;
    while( true ) {
      uVar4 = FUN_4000a1b8();
      if (uVar4 < 2) {
        FUN_4000a060(s__Protocol__Tx_START_CMD__s__40057a39,
                     PTR_s_<_xml_version__1_0__encoding__ut_4006c2b0);
      }
      (*(code *)PTR_FUN_4006c1e8)(PTR_s_<_xml_version__1_0__encoding__ut_4006c2b0,iVar3 + 1);
      local_12c = 0x40;
      iVar5 = (*(code *)PTR_FUN_4006c1e0)(auStack_c0,&local_12c);
      if (iVar5 != 0) break;
      local_d0 = 0;
      uStack_c8 = 0;
      local_d8 = (char *)0x0;
      local_130 = 3;
      FUN_4000b480(auStack_c0,&local_d8,&local_130,0x40);
      lVar7 = _DAT_40090128;
      if ((*local_d8 == 'O') && (local_d8[1] == 'K')) {
        local_12c = 0x80000;
        FUN_4000fcd0(_DAT_40090128,0,0x80000);
        iVar5 = (*(code *)PTR_FUN_4006c1e0)(lVar7,&local_12c);
        if (iVar5 == 0) {
          uVar4 = FUN_4000a1b8();
          if (uVar4 < 2) {
            FUN_4000a060(s__Protocol__Rx_Host_CMD__s__40057acb,_DAT_40090128);
          }
          local_118 = 0;
          uStack_110 = 0;
          local_108 = 0;
          uStack_100 = 0;
          local_f8 = 0;
          uStack_f0 = 0;
          local_e8 = 0;
          uStack_e0 = 0;
          local_128 = 0;
          uStack_120 = 0;
          lVar7 = FUN_40011d38(0,_DAT_40090128,&LAB_40013b9c);
          if (((((lVar7 == 0) ||
                (piVar8 = (int *)FUN_40013cf0(lVar7,s_da_command_40057ae8), piVar8 == (int *)0x0))
               || (*piVar8 != 2)) ||
              ((lVar9 = FUN_40013694(), lVar9 == 0 ||
               (piVar8 = (int *)FUN_40013cf0(lVar7,s_da_version_40054cf9), piVar8 == (int *)0x0))))
             || ((*piVar8 != 2 || (lVar10 = FUN_40013694(), lVar10 == 0)))) {
            FUN_400146f4(&local_118,s__XML_FORMAT_ERR__40057af3,0x40);
            FUN_400146f4(&local_128,&DAT_40057b04,0x10);
            uVar4 = FUN_4000a1b8();
            if (uVar4 < 5) {
              FUN_4000a060(s__Protocol__CMD_XML__s__invalid__40057b08,_DAT_40090128);
            }
            plVar12 = (long *)PTR_DAT_4006c2c0;
            if (lVar7 != 0) goto LAB_4000bf20;
          }
          else {
            FUN_400146f4(&local_118,lVar9,0x40);
            FUN_400146f4(&local_128,lVar10,0x10);
LAB_4000bf20:
            FUN_400136cc(lVar7);
            plVar12 = (long *)PTR_DAT_4006c2c0;
          }
          for (; pcVar14 = s_ERR_UNSUPPORTED_40057b2a, *plVar12 != 0; plVar12 = (long *)*plVar12) {
            iVar5 = FUN_4000ff48(plVar12[2],&local_118,0x40);
            if (iVar5 == 0) {
              if (plVar12[1] == 0) {
                uVar4 = FUN_4000a1b8();
                if (uVar4 < 5) {
                  FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
                }
                iVar5 = 0;
              }
              else {
                iVar5 = FUN_4000f780();
              }
              iVar6 = FUN_4000f780(&local_128);
              if (iVar5 == iVar6) {
                pcVar14 = &DAT_400565f3;
                break;
              }
            }
          }
          iVar5 = FUN_4000ff48(plVar12[2],s_CMD_UNKNOWN_40057a0f,0x80000);
          puVar2 = PTR_FUN_4006c1e8;
          pcVar1 = s_ERR_UNSUPPORTED_40057b2a;
          if (iVar5 != 0) {
            pcVar1 = pcVar14;
          }
          iVar5 = FUN_4000fe9c(pcVar1);
          (*(code *)puVar2)(pcVar1,iVar5 + 1);
          uVar4 = FUN_4000a1b8();
          if (uVar4 < 3) {
            FUN_4000a060(s__Protocol__Execute_CMD__s__40057b3a,&local_118);
          }
          iVar6 = _DAT_40096600;
          if (_DAT_40096600 == 0) {
            iVar6 = (*(code *)plVar12[4])(&PTR_FUN_4006c1e0,_DAT_40090128);
          }
          lVar7 = _DAT_40090128;
          puVar2 = PTR_s_<_xml_version__1_0__encoding__ut_4006c2b8;
          pcVar14 = s_ERR_UNSUPPORTED_40057b2a;
          if (iVar6 != -0x3ffefffd) {
            pcVar14 = &DAT_40057ac7;
          }
          pcVar1 = &DAT_400565f3;
          if (iVar6 != 0) {
            pcVar1 = pcVar14;
          }
          uVar11 = FUN_4000b7d8();
          FUN_40013e94(lVar7,0x80000,puVar2,pcVar1,uVar11);
          uVar4 = FUN_4000a1b8();
          if (uVar4 < 2) {
            FUN_4000a060(s__Protocol__Tx_END_CMD__s__40057b57,_DAT_40090128);
          }
          lVar7 = _DAT_40090128;
          iVar5 = FUN_4000ffe0(_DAT_40090128,0x80000);
          (*(code *)PTR_FUN_4006c1e8)(lVar7,iVar5 + 1);
          local_12c = 0x40;
          iVar5 = (*(code *)PTR_FUN_4006c1e0)(auStack_c0,&local_12c);
          uVar4 = FUN_4000a1b8();
          if (iVar5 == 0) {
            if (uVar4 < 2) {
              FUN_4000a060(s__Protocol__Rx_END_RESP__s__40057ba6,auStack_c0);
            }
            lVar7 = FUN_40003428();
            if (*(long *)(lVar7 + 8) != 0) {
              uVar4 = FUN_4000a1b8();
              if (uVar4 < 2) {
                FUN_4000a060(s__Protocol__DPC_CALL_40057bc3);
              }
              lVar7 = FUN_40003428();
              pcVar15 = *(code **)(lVar7 + 8);
              lVar7 = FUN_40003428();
              (*pcVar15)(*(undefined8 *)(lVar7 + 0x10));
              plVar12 = (long *)FUN_40003428();
              if (*plVar12 != 0) {
                puVar13 = (undefined8 *)FUN_40003428();
                iVar5 = FUN_4000ff48(*puVar13,s_cmd_reboot_40055d8c + 4,7);
                if (iVar5 == 0) {
                  _DAT_40090120 = 0;
                }
              }
              FUN_40003434();
            }
            iVar5 = 0;
            if ((iVar6 != -0x3ffefffd) && (iVar6 != 0)) {
              iVar5 = 0;
              _DAT_40090120 = 3;
            }
          }
          else if (uVar4 < 5) {
            FUN_4000a060(s__Protocol__REVEIVING_END_CMD_Res_40057b73);
            iVar5 = 5;
          }
          else {
            iVar5 = 5;
          }
        }
        else {
          iVar5 = 4;
          (*(code *)PTR_FUN_4006c1e8)(&DAT_40057ac7,4);
        }
      }
      else {
        uVar4 = FUN_4000a1b8();
        if (uVar4 < 3) {
          FUN_4000a060(s__Protocol__Host_notice_error__or_40057a92);
        }
        iVar5 = 4;
      }
      if ((iVar5 == 5) || (_DAT_40090120 != 1)) goto LAB_4000c1c0;
    }
    uVar4 = FUN_4000a1b8();
    if (uVar4 < 5) {
      FUN_4000a060(s__Protocol__REVEIVING_Start_CMD_R_40057a57,iVar5);
    }
LAB_4000c1c0:
    _DAT_40090120 = 0;
  }
  if (DAT_40070a68 == local_68) {
    return;
  }
LAB_4000c240:
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

