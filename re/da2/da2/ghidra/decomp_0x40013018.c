// function: FUN_40013018 @ 0x40013018

uint FUN_40013018(long *param_1,int *param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  byte bVar3;
  byte bVar4;
  char *pcVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  byte *pbVar9;
  int iVar10;
  uint uVar11;
  
  pbVar9 = (byte *)*param_1;
  iVar10 = *param_2;
  bVar3 = *pbVar9;
  iVar8 = iVar10;
  do {
    if (bVar3 == 0) {
      if (iVar10 == 2) {
        uVar7 = 0;
        *param_1 = (long)(pbVar9 + 1);
LAB_40013130:
        bVar3 = pbVar9[1];
        uVar6 = (uint)bVar3 << 8;
        uVar11 = uVar7 | uVar6;
        if (uVar11 == 0) {
          *param_1 = (long)pbVar9;
          return 0xffffffff;
        }
        *param_1 = (long)(pbVar9 + 2);
        if (((uVar11 < 0x20) && (uVar11 != 10)) && ((uVar7 & 0xfffffffb | uVar6) != 9)) {
LAB_400131b8:
          pcVar5 = s_Bad_control_character_0x_02x_not_4005a70c;
LAB_400131c4:
          FUN_40013ae8(pcVar5,uVar11);
        }
        else {
          if ((bVar3 & 0xfc) != 0xd8) {
            return uVar11;
          }
          bVar3 = pbVar9[3];
          if (bVar3 != 0) {
            bVar4 = pbVar9[2];
LAB_4001321c:
            *param_1 = (long)(pbVar9 + 4);
            if (0xfffffc00 < CONCAT11(bVar3,bVar4) - 0xdfff) {
              return ((uint)bVar4 | (bVar3 & 3) << 8 | (uVar11 & 0x3ff) << 10) + 0x10000;
            }
          }
        }
      }
      return 0xffffffff;
    }
    uVar11 = (uint)bVar3;
    uVar7 = (uint)bVar3;
    pbVar2 = pbVar9 + 1;
    *param_1 = (long)pbVar2;
    uVar6 = (uint)bVar3;
    if (iVar8 != 0) {
      if (iVar8 != 1) {
        if (iVar8 != 2) {
          return 0xffffffff;
        }
        goto LAB_40013130;
      }
      bVar4 = pbVar9[1];
      uVar11 = (uint)CONCAT11(bVar3,bVar4);
      *param_1 = (long)(pbVar9 + 2);
      if (((uVar11 < 0x20) && (uVar11 != 10)) && ((bVar4 & 0xfffffffb | uVar6 << 8) != 9))
      goto LAB_400131b8;
      if ((uVar6 & 0xfc) != 0xd8) {
        return uVar11;
      }
      bVar3 = pbVar9[2];
      if (bVar3 == 0) {
        return 0xffffffff;
      }
      bVar4 = pbVar9[3];
      goto LAB_4001321c;
    }
    uVar7 = (uint)bVar3;
    if (-1 < (char)bVar3) {
      if (0x1f < uVar7) {
        return uVar11;
      }
      if ((uVar6 < 0xe) && ((1 << (ulong)(uVar6 & 0x1f) & 0x2600U) != 0)) {
        return uVar11;
      }
      pcVar5 = s_Bad_control_character_0x_02x_not_4005a70c;
      goto LAB_400131c4;
    }
    if (uVar7 == 0xff) {
      if (*pbVar2 != 0xfe) {
        return 0xffffffff;
      }
      iVar10 = 2;
LAB_40013088:
      pbVar9 = pbVar9 + 2;
      *param_2 = iVar10;
      *param_1 = (long)pbVar9;
      iVar8 = iVar10;
    }
    else {
      if (uVar6 == 0xfe) {
        if (*pbVar2 != 0xff) {
          return 0xffffffff;
        }
        iVar10 = 1;
        goto LAB_40013088;
      }
      if ((uVar6 & 0xe0) == 0xc0) {
        if ((*pbVar2 & 0xc0) != 0x80) {
          return 0xffffffff;
        }
        uVar11 = *pbVar2 & 0x3f | (uVar7 & 0x1f) << 6;
        *param_1 = (long)(pbVar9 + 2);
        if (0x7f < uVar11) {
          return uVar11;
        }
LAB_40013270:
        pcVar5 = s_Invalid_UTF_8_sequence_for_chara_4005a746;
        goto LAB_400131c4;
      }
      if ((uVar7 & 0xf0) != 0xe0) {
        if ((uVar6 & 0xf8) != 0xf0) {
          return 0xffffffff;
        }
        if ((*pbVar2 & 0xc0) != 0x80) {
          return 0xffffffff;
        }
        if ((pbVar9[2] & 0xc0) != 0x80) {
          return 0xffffffff;
        }
        if ((pbVar9[3] & 0xc0) != 0x80) {
          return 0xffffffff;
        }
        uVar7 = *pbVar2 & 0x3f | (uVar6 & 7) << 6;
        uVar11 = uVar7 << 0xc | (pbVar9[2] & 0x3f) << 6 | pbVar9[3] & 0x3f;
        *param_1 = (long)(pbVar9 + 4);
        if (uVar7 >> 4 != 0) {
          return uVar11;
        }
        goto LAB_40013270;
      }
      if ((*pbVar2 & 0xc0) != 0x80) {
        return 0xffffffff;
      }
      pbVar1 = pbVar9 + 2;
      if ((*pbVar1 & 0xc0) != 0x80) {
        return 0xffffffff;
      }
      pbVar9 = pbVar9 + 3;
      uVar11 = *pbVar1 & 0x3f | (*pbVar2 & 0xfffffc3f | (uVar6 & 0xf) << 6) << 6;
      *param_1 = (long)pbVar9;
      if (uVar11 < 0x800) goto LAB_40013270;
      if (uVar11 != 0xfeff) {
        return uVar11;
      }
      iVar8 = 0;
    }
    bVar3 = *pbVar9;
  } while( true );
}

