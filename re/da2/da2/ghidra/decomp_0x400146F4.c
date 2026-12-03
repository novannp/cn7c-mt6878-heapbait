// function: FUN_400146f4 @ 0x400146F4

ulong FUN_400146f4(long param_1,undefined8 param_2,long param_3)

{
  ulong uVar1;
  
  uVar1 = FUN_4000fe9c(param_2);
  if (param_3 - 1U <= uVar1) {
    uVar1 = param_3 - 1U;
  }
  FUN_4000fac0(param_1,param_2,uVar1);
  *(undefined1 *)(param_1 + uVar1) = 0;
  return uVar1;
}

