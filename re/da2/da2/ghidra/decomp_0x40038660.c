// function: FUN_40038660 @ 0x40038660

undefined8 FUN_40038660(long param_1)

{
  ulong uVar1;
  undefined8 uVar2;
  long lVar3;
  long lVar4;
  long lVar5;
  
  uVar2 = 0;
  if (param_1 != 0) {
    uVar1 = FUN_4000ffe0(param_1,0x200);
    if (uVar1 < 0x200) {
      FUN_4000fcd0(0x40096120,0,0x200);
      lVar3 = FUN_40010010(param_1,0x2e);
      uVar2 = 0;
      if (lVar3 != 0) {
        lVar4 = FUN_4000fe9c(param_1);
        uVar2 = 0;
        lVar5 = lVar3 - param_1;
        if ((0xfffffffffffffdfe < lVar5 - 0x1f7U) && ((ulong)(lVar4 - lVar5) < 9)) {
          FUN_4000f9b0(0x40096120,param_1,lVar5);
          lVar4 = FUN_4000fe9c(0x40096120);
          FUN_4000f9b0(lVar4 + 0x40096120,s__verified_40066ffe,10);
          lVar4 = FUN_4000fe9c(param_1);
          uVar2 = FUN_4000feb4(0x40096120,lVar3,lVar4 - lVar5);
        }
      }
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}

