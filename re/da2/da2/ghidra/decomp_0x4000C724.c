// function: FUN_4000c724 @ 0x4000C724

long FUN_4000c724(long param_1,long param_2)

{
  long lVar1;
  
  if (param_1 != 0) {
    if (param_2 == 0) {
      *(undefined8 *)(*(long *)(param_1 + -0x10) + 0x10) = *(undefined8 *)(param_1 + -8);
      FUN_4000c7cc();
      lVar1 = 0;
    }
    else {
      lVar1 = FUN_4000c4e0(param_2,0);
      if (lVar1 != 0) {
        FUN_4000f9b0(lVar1,param_1,param_2);
        *(undefined8 *)(*(long *)(param_1 + -0x10) + 0x10) = *(undefined8 *)(param_1 + -8);
        FUN_4000c7cc();
      }
    }
    return lVar1;
  }
  lVar1 = FUN_4000c4e0(param_2,0);
  return lVar1;
}

