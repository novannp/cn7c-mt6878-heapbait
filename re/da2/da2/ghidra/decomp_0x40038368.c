// function: FUN_40038368 @ 0x40038368

undefined4 FUN_40038368(undefined4 *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  if (param_1 == (undefined4 *)0x0) {
    uVar2 = 0xc0030007;
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
  }
  else {
    uVar2 = 0;
    *param_1 = 1;
  }
  return uVar2;
}

