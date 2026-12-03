// function: FUN_4000b028 @ 0x4000B028

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_4000b028(undefined8 param_1,long param_2,long param_3,long param_4)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  if ((param_2 == 0) || (param_4 == 0)) {
    uVar4 = FUN_4000a1b8();
    if (uVar4 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    uVar2 = 0xc0030007;
  }
  else {
    iVar1 = FUN_4003a724();
    uVar2 = FUN_4003a488(param_1,param_2,param_3,param_4);
    iVar3 = FUN_4003a724();
    _DAT_400900b0 = (iVar3 - iVar1) + _DAT_400900b0;
    _DAT_400900b8 = _DAT_400900b8 + param_3;
  }
  return uVar2;
}

