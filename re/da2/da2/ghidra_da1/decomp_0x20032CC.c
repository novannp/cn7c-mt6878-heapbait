// function: FUN_020030e0 @ 0x20030E0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_020030e0(void)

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
  
  local_68 = DAT_020c8e70;
  if ((_DAT_020d20a8 == 0) && (_DAT_020d20a8 = FUN_020037ec(0x40,0x800), _DAT_020d20a8 == 0)) {
    uVar4 = FUN_0200218c();
    if (uVar4 < 5) {
      if (DAT_020c8e70 == local_68) {
        FUN_02002034(s_Fatal__Alloc_cmd_buffer_fail__02095f01);
        return;
      }
      goto LAB_020036a8;
    }
  }
  else {
    iVar3 = FUN_02005fac(PTR_s_<_xml_version__1_0__encoding__ut_020b4488,0x200);
    local_12c = 0;
    _DAT_020d20a0 = 1;
    while( true ) {
      uVar4 = FUN_0200218c();
      if (uVar4 < 2) {
        FUN_02002034(s__Protocol__Tx_START_CMD__s__02095f1f,
                     PTR_s_<_xml_version__1_0__encoding__ut_020b4488);
      }
      (*(code *)PTR_FUN_020b43e8)(PTR_s_<_xml_version__1_0__encoding__ut_020b4488,iVar3 + 1);
      local_12c = 0x40;
      iVar5 = (*(code *)PTR_FUN_020b43e0)(auStack_c0,&local_12c);
      if (iVar5 != 0) break;
      local_d0 = 0;
      uStack_c8 = 0;
      local_d8 = (char *)0x0;
      local_130 = 3;
      FUN_02002a7c(auStack_c0,&local_d8,&local_130,0x40);
      lVar7 = _DAT_020d20a8;
      if ((*local_d8 == 'O') && (local_d8[1] == 'K')) {
        local_12c = 0x800;
        FUN_02005d84(_DAT_020d20a8,0,0x800);
        iVar5 = (*(code *)PTR_FUN_020b43e0)(lVar7,&local_12c);
        if (iVar5 == 0) {
          uVar4 = FUN_0200218c();
          if (uVar4 < 2) {
            FUN_02002034(s__Protocol__Rx_Host_CMD__s__02095fb1,_DAT_020d20a8);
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
          lVar7 = FUN_020067bc(0,_DAT_020d20a8,&LAB_02008620);
          if (((((lVar7 == 0) ||
                (piVar8 = (int *)FUN_02008628(lVar7,s_da_command_02095fce), piVar8 == (int *)0x0))
               || (*piVar8 != 2)) ||
              ((lVar9 = FUN_02008118(), lVar9 == 0 ||
               (piVar8 = (int *)FUN_02008628(lVar7,s_da_version_020938ac), piVar8 == (int *)0x0))))
             || ((*piVar8 != 2 || (lVar10 = FUN_02008118(), lVar10 == 0)))) {
            FUN_02008fb8(&local_118,s__XML_FORMAT_ERR__02095fd9,0x40);
            FUN_02008fb8(&local_128,&DAT_02095fea,0x10);
            uVar4 = FUN_0200218c();
            if (uVar4 < 5) {
              FUN_02002034(s__Protocol__CMD_XML__s__invalid__02095fee,_DAT_020d20a8);
            }
            plVar12 = (long *)PTR_DAT_020b4498;
            if (lVar7 != 0) goto LAB_02003388;
          }
          else {
            FUN_02008fb8(&local_118,lVar9,0x40);
            FUN_02008fb8(&local_128,lVar10,0x10);
LAB_02003388:
            FUN_02008150(lVar7);
            plVar12 = (long *)PTR_DAT_020b4498;
          }
          for (; pcVar14 = s_ERR_UNSUPPORTED_02096010, *plVar12 != 0; plVar12 = (long *)*plVar12) {
            iVar5 = FUN_02005f14(plVar12[2],&local_118,0x40);
            if (iVar5 == 0) {
              if (plVar12[1] == 0) {
                uVar4 = FUN_0200218c();
                if (uVar4 < 5) {
                  FUN_02002034(s_Invalid_parameters__02093000);
                }
                iVar5 = 0;
              }
              else {
                iVar5 = FUN_02005834();
              }
              iVar6 = FUN_02005834(&local_128);
              if (iVar5 == iVar6) {
                pcVar14 = &DAT_0209516e;
                break;
              }
            }
          }
          iVar5 = FUN_02005f14(plVar12[2],s_CMD_UNKNOWN_02095ef5,0x800);
          puVar2 = PTR_FUN_020b43e8;
          pcVar1 = s_ERR_UNSUPPORTED_02096010;
          if (iVar5 != 0) {
            pcVar1 = pcVar14;
          }
          iVar5 = FUN_02005e9c(pcVar1);
          (*(code *)puVar2)(pcVar1,iVar5 + 1);
          uVar4 = FUN_0200218c();
          if (uVar4 < 3) {
            FUN_02002034(s__Protocol__Execute_CMD__s__02096020,&local_118);
          }
          iVar6 = _DAT_020da5c8;
          if (_DAT_020da5c8 == 0) {
            iVar6 = (*(code *)plVar12[4])(&PTR_FUN_020b43e0,_DAT_020d20a8);
          }
          lVar7 = _DAT_020d20a8;
          puVar2 = PTR_s_<_xml_version__1_0__encoding__ut_020b4490;
          pcVar14 = s_ERR_UNSUPPORTED_02096010;
          if (iVar6 != -0x3ffefffd) {
            pcVar14 = &DAT_02095fad;
          }
          pcVar1 = &DAT_0209516e;
          if (iVar6 != 0) {
            pcVar1 = pcVar14;
          }
          uVar11 = FUN_02002cf8();
          FUN_020087cc(lVar7,0x800,puVar2,pcVar1,uVar11);
          uVar4 = FUN_0200218c();
          if (uVar4 < 2) {
            FUN_02002034(s__Protocol__Tx_END_CMD__s__0209603d,_DAT_020d20a8);
          }
          lVar7 = _DAT_020d20a8;
          iVar5 = FUN_02005fac(_DAT_020d20a8,0x800);
          (*(code *)PTR_FUN_020b43e8)(lVar7,iVar5 + 1);
          local_12c = 0x40;
          iVar5 = (*(code *)PTR_FUN_020b43e0)(auStack_c0,&local_12c);
          uVar4 = FUN_0200218c();
          if (iVar5 == 0) {
            if (uVar4 < 2) {
              FUN_02002034(s__Protocol__Rx_END_RESP__s__0209608c,auStack_c0);
            }
            lVar7 = FUN_02000ae4();
            if (*(long *)(lVar7 + 8) != 0) {
              uVar4 = FUN_0200218c();
              if (uVar4 < 2) {
                FUN_02002034(s__Protocol__DPC_CALL_020960a9);
              }
              lVar7 = FUN_02000ae4();
              pcVar15 = *(code **)(lVar7 + 8);
              lVar7 = FUN_02000ae4();
              (*pcVar15)(*(undefined8 *)(lVar7 + 0x10));
              plVar12 = (long *)FUN_02000ae4();
              if (*plVar12 != 0) {
                puVar13 = (undefined8 *)FUN_02000ae4();
                iVar5 = FUN_02005f14(*puVar13,s_cmd_reboot_02094920 + 4,7);
                if (iVar5 == 0) {
                  _DAT_020d20a0 = 0;
                }
              }
              FUN_02000af0();
            }
            iVar5 = 0;
            if ((iVar6 != -0x3ffefffd) && (iVar6 != 0)) {
              iVar5 = 0;
              _DAT_020d20a0 = 3;
            }
          }
          else if (uVar4 < 5) {
            FUN_02002034(s__Protocol__REVEIVING_END_CMD_Res_02096059);
            iVar5 = 5;
          }
          else {
            iVar5 = 5;
          }
        }
        else {
          iVar5 = 4;
          (*(code *)PTR_FUN_020b43e8)(&DAT_02095fad,4);
        }
      }
      else {
        uVar4 = FUN_0200218c();
        if (uVar4 < 3) {
          FUN_02002034(s__Protocol__Host_notice_error__or_02095f78);
        }
        iVar5 = 4;
      }
      if ((iVar5 == 5) || (_DAT_020d20a0 != 1)) goto LAB_02003628;
    }
    uVar4 = FUN_0200218c();
    if (uVar4 < 5) {
      FUN_02002034(s__Protocol__REVEIVING_Start_CMD_R_02095f3d,iVar5);
    }
LAB_02003628:
    _DAT_020d20a0 = 0;
  }
  if (DAT_020c8e70 == local_68) {
    return;
  }
LAB_020036a8:
                    /* WARNING: Subroutine does not return */
  FUN_02090788();
}

