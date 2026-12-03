// function: FUN_4000f834 @ 0x4000F834

long FUN_4000f834(byte *param_1)

{
  byte bVar1;
  long lVar2;
  byte *pbVar3;
  ulong uVar4;
  uint uVar5;
  int iVar6;
  
  bVar1 = *param_1;
  if (bVar1 == 0x30) {
    if (param_1[1] == 0x78) {
      bVar1 = param_1[2];
      if (bVar1 == 0) {
        return 0;
      }
      lVar2 = 0;
      pbVar3 = param_1 + 3;
      do {
        uVar5 = (uint)bVar1;
        if (uVar5 - 0x30 < 10) {
          iVar6 = -0x30;
        }
        else {
          iVar6 = -0x57;
          if (5 < uVar5 - 0x61) {
            if (5 < uVar5 - 0x41) {
              return lVar2;
            }
            iVar6 = -0x37;
          }
        }
        bVar1 = *pbVar3;
        lVar2 = (ulong)(iVar6 + uVar5) + lVar2 * 0x10;
        pbVar3 = pbVar3 + 1;
      } while (bVar1 != 0);
      return lVar2;
    }
  }
  else if (9 < bVar1 - 0x30) {
    return 0;
  }
  lVar2 = 0;
  do {
    uVar4 = (ulong)bVar1;
    param_1 = param_1 + 1;
    bVar1 = *param_1;
    lVar2 = lVar2 * 10 + uVar4 + -0x30;
  } while (bVar1 - 0x30 < 10);
  return lVar2;
}

