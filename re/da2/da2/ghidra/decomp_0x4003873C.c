// function: FUN_4003873c @ 0x4003873C

undefined8 FUN_4003873c(long param_1)

{
  ulong uVar1;
  long lVar2;
  long lVar3;
  undefined8 uVar4;
  
  uVar4 = 0;
  if (param_1 != 0) {
    uVar1 = FUN_4000ffe0(param_1,0x200);
    if (uVar1 < 0x200) {
      FUN_4000fcd0(0x40096320,0,0x200);
      lVar2 = FUN_40010010(param_1,0x2e);
      uVar4 = 0;
      if (lVar2 != 0) {
        lVar3 = FUN_4000fe9c(param_1);
        uVar4 = 0;
        if (((ulong)(lVar2 - param_1) < 0x1fc) && ((ulong)(lVar3 - (lVar2 - param_1)) < 9)) {
          FUN_4000f9b0(0x40096320,param_1);
          lVar2 = FUN_4000fe9c(0x40096320);
          FUN_4000f9b0(lVar2 + 0x40096320,&DAT_40054ffa,5);
          uVar4 = 0x40096320;
        }
      }
    }
    else {
      uVar4 = 0;
    }
  }
  return uVar4;
}

