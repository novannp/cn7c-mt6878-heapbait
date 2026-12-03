// function: FUN_02091360 @ 0x2091360

undefined8 FUN_02091360(long param_1,long param_2,int param_3,long param_4)

{
  byte *pbVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  undefined8 uVar5;
  long lVar6;
  
  uVar5 = 0xc0020039;
  if ((param_2 != 0) && (param_4 != 0)) {
    FUN_02005d84(param_1 + 0xc00,0x5c,0x40);
    FUN_02005d84(param_1,0x36,0x40);
    lVar6 = 0;
    do {
      pbVar1 = (byte *)(param_1 + lVar6);
      bVar2 = *(byte *)(lVar6 + 0x20da7bc);
      lVar6 = lVar6 + 1;
      pbVar1[0xc00] = bVar2 ^ pbVar1[0xc00];
      *pbVar1 = *pbVar1 ^ bVar2;
    } while (lVar6 != 0x20);
    iVar3 = thunk_FUN_02091c44(param_1,param_3 + 0x40,param_1 + 0xc40);
    if (iVar3 != 0) {
      uVar4 = FUN_0200218c();
      if (uVar4 < 5) {
        FUN_02002034(s_fail_to_execute_sha256__0x_x__020b41e5,iVar3);
      }
    }
    iVar3 = thunk_FUN_02091c44(param_1 + 0xc00,0x60,param_1 + 0xce0);
    if (iVar3 != 0) {
      uVar4 = FUN_0200218c();
      if (uVar4 < 5) {
        FUN_02002034(s_fail_to_execute_sha256__0x_x__020b41e5,iVar3);
      }
    }
    FUN_02005a64(param_4,param_1 + 0xce0,0x20);
    uVar5 = 0;
  }
  return uVar5;
}

