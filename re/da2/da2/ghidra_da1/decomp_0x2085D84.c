// function: FUN_02085d48 @ 0x2085D48

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong FUN_02085d48(long param_1)

{
  undefined1 *puVar1;
  long lVar2;
  char *pcVar3;
  undefined4 uVar4;
  byte bVar5;
  undefined1 uVar6;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined2 uVar13;
  undefined8 uVar14;
  uint uVar15;
  uint uVar16;
  int iVar17;
  ulong uVar18;
  ulong uVar19;
  ulong uVar20;
  char cVar21;
  ulong uVar22;
  ulong uVar23;
  ulong uVar24;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  ulong local_80;
  undefined8 local_78;
  long local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined1 local_54 [4];
  undefined4 local_50;
  undefined4 local_4c;
  long local_48;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  
  local_48 = DAT_020c8e70;
  local_54[0] = 1;
  local_68 = 0;
  local_60 = 0;
  local_78 = 0;
  local_70 = 0;
  local_88 = 0;
  local_80 = 0;
  local_98 = 0;
  local_90 = 0;
  FUN_02005d84(&DAT_020d8040,0,0x100);
  uVar18 = (**(code **)(param_1 + 0x230))
                     (param_1,7,0,*(undefined1 *)(param_1 + 0x1b8),&DAT_020d8040,DAT_020c8dcc);
  uVar15 = FUN_0200218c();
  if ((int)uVar18 == 0) {
    if (uVar15 < 3) {
      FUN_02002034(s__UFS___s__Geometry_Desc__020af32b,s_ufs_aio_configure_new_ufs_020af345);
    }
    FUN_02089550(&DAT_020d8040,DAT_020c8dcc,0x10,8);
    uVar14 = local_90;
    local_80 = (ulong)DAT_020d8044 << 0x38 | (ulong)DAT_020d8045 << 0x30 |
               (ulong)DAT_020d8046 << 0x28 | (ulong)DAT_020d8047 << 0x20 |
               (ulong)DAT_020d8048 << 0x18 | (ulong)DAT_020d8049 << 0x10 | (ulong)DAT_020d804a << 8
               | (ulong)DAT_020d804b;
    local_98 = CONCAT71(local_98._1_7_,DAT_020d8051);
    local_88 = CONCAT44(local_88._4_4_,
                        (uint)DAT_020d804d << 0x18 | (uint)DAT_020d804e << 0x10 |
                        (uint)DAT_020d804f << 8 | (uint)DAT_020d8050);
    local_98 = CONCAT26(_DAT_020d8070 >> 8 | _DAT_020d8070 << 8,
                        CONCAT24(_DAT_020d806a >> 8 | _DAT_020d806a << 8,
                                 CONCAT22(_DAT_020d8064 >> 8 | _DAT_020d8064 << 8,
                                          (undefined2)local_98)));
    local_90._6_2_ = SUB82(uVar14,6);
    local_90._0_6_ =
         CONCAT24(_DAT_020d8082 >> 8 | _DAT_020d8082 << 8,
                  CONCAT22(_DAT_020d807c >> 8 | _DAT_020d807c << 8,
                           _DAT_020d8076 >> 8 | _DAT_020d8076 << 8));
    if (*(char *)(param_1 + 0x121) != '\0') {
      lVar2 = (ulong)(uint)(1 << (ulong)(DAT_020d8088 & 0x1f)) << 0x20;
      if (DAT_020d8088 < 0x20) {
        lVar2 = 1L << ((ulong)DAT_020d8088 & 0x3f);
      }
      uVar13 = CONCAT11(DAT_020d808b,DAT_020d808c);
      local_78 = CONCAT62(local_78._2_6_,uVar13);
      local_70 = lVar2;
      uVar15 = FUN_0200218c();
      if (uVar15 < 3) {
        FUN_02002034(s__UFS__HPB_device_max_active_regi_020af35f,uVar13,lVar2);
      }
    }
    uVar14 = local_60;
    uVar8 = DAT_020d8096;
    uVar7 = DAT_020d8095;
    uVar6 = DAT_020d8094;
    if (*(char *)(param_1 + 0x125) != '\0') {
      uVar15 = (uint)DAT_020d808f << 0x18 | (uint)DAT_020d8090 << 0x10 | (uint)DAT_020d8091 << 8 |
               (uint)DAT_020d8092;
      local_68 = CONCAT44(local_68._4_4_,uVar15);
      local_60._3_5_ = SUB85(uVar14,3);
      local_60._0_3_ = CONCAT12(DAT_020d8096,CONCAT11(DAT_020d8095,DAT_020d8094));
      uVar16 = FUN_0200218c();
      if (uVar16 < 3) {
        FUN_02002034(s__UFS__TW_max_AU_0x_x__TW_adj__d__020af39d,uVar15,uVar6,uVar7,uVar8);
      }
    }
    FUN_02005d84(&DAT_020d8040,0,0x100);
    _DAT_020d8044 = 0x101;
    DAT_020d8040 = *(char *)(param_1 + 0x11f) + *(char *)(param_1 + 0x120) * '\b';
    DAT_020d8046 = 0x7f;
    DAT_020c8db4 = (uint)DAT_020d8040;
    DAT_020d8041 = 1;
    DAT_020d8043 = 1;
    if (0x2ff < *(ushort *)(param_1 + 0x84)) {
      _DAT_020d804c = 0x106;
      DAT_020d804e = 1;
      if ((0x3ff < *(ushort *)(param_1 + 0x84)) && ((*(byte *)(param_1 + 0x47) >> 3 & 1) == 0)) {
        _DAT_020d804c = 0x126;
      }
    }
    uVar15 = FUN_0200218c();
    if (uVar15 < 3) {
      pcVar3 = s_unsupported_020af3fd;
      if ((_DAT_020d804c & 0x20) != 0) {
        pcVar3 = s_get_sys_prop_dui_enabled_020955ff + 0x11;
      }
      FUN_02002034(s__UFS__info__RPMB_purge__s_020af3e2,pcVar3);
    }
    uVar18 = FUN_020855d8(param_1,&local_98,0);
    uVar22 = uVar18 & 0xffffffff;
    if ((int)uVar18 < 0) {
      uVar15 = FUN_0200218c();
      uVar23 = uVar22;
      if (uVar15 < 3) {
        FUN_02002034(s__UFS__info__d_num_alloc_units_bo_020af409);
      }
    }
    else {
      uVar19 = FUN_020855d8(param_1,&local_98,2);
      uVar24 = uVar19 & 0xffffffff;
      if ((int)uVar19 < 0) {
        uVar15 = FUN_0200218c();
        uVar23 = uVar24;
        if (uVar15 < 3) {
          FUN_02002034(s__UFS__info__d_num_alloc_units_us_020af43b);
        }
      }
      else {
        uVar20 = FUN_020855d8(param_1,&local_98,3);
        uVar23 = uVar20 & 0xffffffff;
        if ((int)uVar20 < 0) {
          uVar15 = FUN_0200218c();
          if (uVar15 < 3) {
            FUN_02002034(s__UFS__info__d_num_alloc_units_lu_020af46d);
          }
        }
        else {
          if (*(char *)(param_1 + 0x121) != '\0') {
            DAT_020d804b = (byte)*(undefined4 *)(param_1 + 0x17c);
          }
          uVar6 = (undefined1)((ulong)local_68 >> 0x20);
          uVar7 = (undefined1)((ulong)local_68 >> 0x28);
          uVar8 = (undefined1)((ulong)local_68 >> 0x30);
          uVar9 = (undefined1)((ulong)local_68 >> 0x38);
          cVar21 = '\0';
          if (*(char *)(param_1 + 0x125) != '\0') {
            DAT_020d8051 = '\0';
            if (local_60._2_1_ != '\x02') {
              DAT_020d8051 = local_60._2_1_;
            }
            DAT_020d8050 = (byte)*(undefined4 *)(param_1 + 0x164);
            cVar21 = DAT_020d8051;
            if (DAT_020d8051 == '\x01') {
              cVar21 = '\x01';
              DAT_020d8052 = uVar9;
              DAT_020d8053 = uVar8;
              DAT_020d8054 = uVar7;
              DAT_020d8055 = uVar6;
            }
          }
          bVar5 = *(byte *)(param_1 + 0x11f);
          uVar11 = (undefined1)(uVar22 >> 0x10);
          uVar12 = (undefined1)(uVar22 >> 8);
          (&DAT_020d8040)[bVar5] = 1;
          (&DAT_020d8049)[bVar5] = 0xc;
          (&DAT_020d804a)[bVar5] = 2;
          (&DAT_020d8048)[bVar5] = 1;
          (&DAT_020d8041)[bVar5] = 1;
          (&DAT_020d8043)[bVar5] = 3;
          uVar10 = (undefined1)(uVar22 >> 0x18);
          (&DAT_020d8044)[bVar5] = uVar10;
          (&DAT_020d8045)[bVar5] = uVar11;
          (&DAT_020d8046)[bVar5] = uVar12;
          (&DAT_020d8047)[bVar5] = (char)uVar18;
          puVar1 = &DAT_020d8040 + bVar5 + *(byte *)(param_1 + 0x120);
          *puVar1 = 1;
          puVar1[9] = 0xc;
          puVar1[10] = 2;
          puVar1[8] = 1;
          puVar1[1] = 2;
          puVar1[3] = 3;
          puVar1[4] = uVar10;
          puVar1[5] = uVar11;
          puVar1[6] = uVar12;
          puVar1[7] = (char)uVar18;
          puVar1 = puVar1 + *(byte *)(param_1 + 0x120);
          if ((*(char *)(param_1 + 0x121) == '\0') || (local_78._2_2_ == 0)) {
            *puVar1 = 1;
          }
          else {
            puVar1[0x11] = (char)((ulong)local_78 >> 0x10);
            *puVar1 = 2;
            puVar1[0x10] = (char)((ulong)local_78 >> 0x18);
            puVar1[0x12] = *(undefined1 *)(param_1 + 0x181);
            puVar1[0x13] = *(undefined1 *)(param_1 + 0x180);
            puVar1[0x14] = *(undefined1 *)(param_1 + 0x183);
            puVar1[0x15] = *(undefined1 *)(param_1 + 0x182);
          }
          if ((*(char *)(param_1 + 0x125) != '\0') && (cVar21 == '\0')) {
            puVar1[0x19] = uVar6;
            puVar1[0x16] = uVar9;
            puVar1[0x17] = uVar8;
            puVar1[0x18] = uVar7;
          }
          puVar1[3] = 0;
          puVar1[9] = 0xc;
          puVar1[10] = 2;
          puVar1[4] = (char)(uVar24 >> 0x18);
          puVar1[5] = (char)(uVar24 >> 0x10);
          puVar1[6] = (char)(uVar24 >> 8);
          puVar1[7] = (char)uVar19;
          puVar1 = puVar1 + *(byte *)(param_1 + 0x120);
          *puVar1 = 1;
          puVar1[9] = 0xc;
          puVar1[10] = 2;
          if ((int)uVar20 == 0) {
            *puVar1 = 0;
            puVar1[9] = 0;
            puVar1[10] = 0;
            if ((*(byte *)(param_1 + 0x47) >> 6 & 1) != 0) {
              puVar1[9] = 0xc;
            }
          }
          else {
            uVar4 = *(undefined4 *)(param_1 + 0x178);
            puVar1[7] = (char)uVar20;
            puVar1[3] = (char)uVar4;
            puVar1[4] = (char)(uVar20 >> 0x18);
            puVar1[5] = (char)(uVar20 >> 0x10);
            puVar1[6] = (char)(uVar20 >> 8);
          }
          uVar22 = (ulong)*(byte *)(param_1 + 0x120);
          uVar18 = uVar22;
          if ((*(byte *)(param_1 + 0x47) >> 6 & 1) != 0) {
            puVar1[uVar22 + 9] = 0xc;
            uVar18 = (ulong)*(byte *)(param_1 + 0x120);
          }
          lVar2 = uVar18 + uVar22;
          if ((*(byte *)(param_1 + 0x47) >> 6 & 1) != 0) {
            puVar1[lVar2 + 9] = 0xc;
            uVar18 = (ulong)*(byte *)(param_1 + 0x120);
          }
          lVar2 = uVar18 + lVar2;
          if ((*(byte *)(param_1 + 0x47) >> 6 & 1) != 0) {
            puVar1[lVar2 + 9] = 0xc;
            uVar18 = (ulong)*(byte *)(param_1 + 0x120);
          }
          if ((*(byte *)(param_1 + 0x47) >> 6 & 1) != 0) {
            puVar1[uVar18 + lVar2 + 9] = 0xc;
          }
          *(undefined1 *)(param_1 + 0x18a) = 0;
          local_50 = 8;
          uVar15 = FUN_0200218c();
          if (uVar15 < 3) {
            FUN_02002034(s__UFS___s__new_Configuration_Desc_020af49b,
                         s_ufs_aio_configure_new_ufs_020af345);
          }
          FUN_020897cc(&DAT_020d8040,DAT_020c8db4,*(undefined1 *)(param_1 + 0x11f),
                       *(undefined1 *)(param_1 + 0x120));
          uVar23 = (**(code **)(param_1 + 0x238))
                             (param_1,1,0,*(undefined1 *)(param_1 + 0x1b8),&DAT_020d8040,
                              DAT_020c8db4);
          if ((int)uVar23 == 0) {
            local_4c = 1;
            uVar18 = (**(code **)(param_1 + 0x228))(param_1,4,0,0,0,&local_4c);
            uVar23 = uVar18 & 0xffffffff;
            if ((int)uVar18 == 0) {
              if (((*(char *)(param_1 + 0x121) != '\0') && (*(char *)(param_1 + 0x1b8) == '\0')) &&
                 (0x1ff < *(ushort *)(param_1 + 0x122))) {
                uVar15 = FUN_0200218c();
                if (uVar15 < 3) {
                  FUN_02002034(s__UFS__fHPBEn_set_to__d_020af506,local_54[0]);
                }
                iVar17 = (**(code **)(param_1 + 0x220))(param_1,6,0x12,local_54);
                if (iVar17 != 0) {
                  uVar15 = FUN_0200218c();
                  if (uVar15 < 3) {
                    FUN_02002034(s__UFS__error__d___failed_to_set_f_020af51f,iVar17,local_54[0]);
                  }
                }
              }
              if (*(int *)(param_1 + 0x44) < 0) {
                local_50 = 1;
                uVar18 = (**(code **)(param_1 + 0x228))(param_1,4,0xb,0,0,&local_50);
                uVar23 = uVar18 & 0xffffffff;
                if ((int)uVar18 != 0) goto LAB_02085de8;
              }
              uVar23 = 0;
            }
          }
          else {
            uVar23 = uVar23 & 0xffffffff;
            uVar15 = FUN_0200218c();
            if (uVar15 < 3) {
              FUN_02002034(s__UFS__err__ufs_aio_configure_new_020af4be,uVar23,uVar23);
            }
          }
        }
      }
    }
  }
  else {
    uVar23 = uVar18 & 0xffffffff;
    if (uVar15 < 3) {
      FUN_02002034(s__UFS__err__ufs_aio_configure_new_020af2e7,uVar18 & 0xffffffff);
    }
  }
LAB_02085de8:
  if (DAT_020c8e70 != local_48) {
                    /* WARNING: Subroutine does not return */
    FUN_02090788();
  }
  return uVar23;
}

