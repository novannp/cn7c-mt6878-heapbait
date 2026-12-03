// function: FUN_40010038 @ 0x40010038

long FUN_40010038(byte *param_1,undefined8 *param_2,uint param_3)

{
  long lVar1;
  int iVar2;
  byte bVar3;
  long lVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  byte *pbVar10;
  uint uVar12;
  long lVar13;
  long lVar14;
  byte *pbVar11;
  
  pbVar10 = param_1;
  do {
    pbVar11 = pbVar10;
    pbVar10 = pbVar11 + 1;
    bVar3 = *pbVar11;
    iVar5 = FUN_4000f8e8(bVar3);
  } while (iVar5 != 0);
  uVar12 = (uint)bVar3;
  if ((bVar3 == 0x2b) || (uVar8 = uVar12, bVar3 == 0x2d)) {
    bVar3 = *pbVar10;
    pbVar10 = pbVar11 + 2;
    uVar8 = (uint)bVar3;
  }
  if (((param_3 & 0xffffffef) == 0) && (uVar8 == 0x30)) {
    if ((*pbVar10 | 0x20) == 0x78) {
      uVar8 = (uint)pbVar10[1];
      pbVar10 = pbVar10 + 2;
      param_3 = 0x10;
    }
    else {
      uVar8 = 0x30;
      if (param_3 == 0) {
        param_3 = 8;
      }
    }
  }
  else {
    uVar9 = 8;
    if (uVar8 != 0x30) {
      uVar9 = 10;
    }
    if (param_3 == 0) {
      param_3 = uVar9;
    }
  }
  lVar1 = -0x8000000000000000;
  if (uVar12 != 0x2d) {
    lVar1 = 0x7fffffffffffffff;
  }
  lVar14 = (long)(int)param_3;
  lVar13 = 0;
  iVar5 = 0;
  lVar4 = 0;
  if (lVar14 != 0) {
    lVar4 = lVar1 / lVar14;
  }
  iVar6 = (int)lVar1 - (int)lVar4 * param_3;
  uVar9 = param_3;
  if (iVar6 < 1) {
    uVar9 = 0;
  }
  pbVar10 = pbVar10 + -1;
  iVar2 = uVar9 - iVar6;
  if (uVar12 != 0x2d) {
    iVar2 = iVar6;
  }
  lVar4 = lVar4 + (ulong)(uVar12 == 0x2d && 0 < iVar6);
  do {
    uVar9 = uVar8 - 0x30;
    if (9 < uVar9) {
      iVar6 = FUN_4000f930(uVar8);
      if (iVar6 == 0) {
LAB_40010200:
        if (param_2 != (undefined8 *)0x0) {
          if (iVar5 != 0) {
            param_1 = pbVar10;
          }
          *param_2 = param_1;
        }
        return lVar13;
      }
      iVar7 = FUN_4000f920(uVar8);
      iVar6 = -0x57;
      if (iVar7 != 0) {
        iVar6 = -0x37;
      }
      uVar9 = iVar6 + uVar8;
    }
    if ((int)param_3 <= (int)uVar9) goto LAB_40010200;
    if (iVar5 < 0) {
      pbVar10 = pbVar10 + 1;
      uVar8 = (uint)*pbVar10;
      iVar5 = -1;
    }
    else if (uVar12 == 0x2d) {
      if ((lVar13 < lVar4) || ((lVar13 == lVar4 && (iVar2 < (int)uVar9)))) {
        pbVar10 = pbVar10 + 1;
        uVar8 = (uint)*pbVar10;
        iVar5 = -1;
        lVar13 = -0x8000000000000000;
      }
      else {
        lVar13 = lVar13 * lVar14 - (long)(int)uVar9;
LAB_400101f4:
        pbVar10 = pbVar10 + 1;
        uVar8 = (uint)*pbVar10;
        iVar5 = 1;
      }
    }
    else {
      if ((lVar13 <= lVar4) && ((lVar13 != lVar4 || ((int)uVar9 <= iVar2)))) {
        lVar13 = lVar13 * lVar14 + (long)(int)uVar9;
        goto LAB_400101f4;
      }
      pbVar10 = pbVar10 + 1;
      uVar8 = (uint)*pbVar10;
      iVar5 = -1;
      lVar13 = 0x7fffffffffffffff;
    }
  } while( true );
}

