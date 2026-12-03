// function: FUN_40016b98 @ 0x40016B98

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_40016b98(long param_1,int *param_2)

{
  uint uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  
  if ((param_1 == 0) || (param_2 == (int *)0x0)) {
    uVar1 = FUN_4000a1b8();
    if (4 < uVar1) {
      return 0;
    }
    FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    return 0;
  }
  uVar2 = FUN_40016934();
  uVar1 = (uint)uVar2;
  param_2[1] = uVar1;
  if (uVar1 == 0) {
    return uVar2;
  }
  if (_DAT_40096650 == 0) {
    if (_DAT_400966c0 == 0) {
      if (_DAT_40096790 != 0) {
        if (uVar1 != 0x200) {
          return 0;
        }
        *param_2 = _DAT_40096790;
        *(undefined8 *)(param_2 + 2) = _DAT_400967a8;
        return 1;
      }
      if (_DAT_400967c8 == 0) {
        return 0;
      }
      *param_2 = _DAT_400967c8;
      uVar3 = _DAT_400967d0;
      if (uVar1 != 0x300) {
        return 0;
      }
    }
    else {
      if (uVar1 - 0x104 < 0xfffffffc) {
        return 0;
      }
      *param_2 = _DAT_400966c0;
      uVar3 = _DAT_400966d8;
      if (((uVar1 != 0x102) && (uVar3 = _DAT_400966d0, uVar1 != 0x101)) &&
         (uVar3 = _DAT_400966c8, uVar1 != 0x100)) {
        return 0;
      }
    }
  }
  else {
    if (8 < uVar1) {
      return 0;
    }
    *param_2 = _DAT_40096650;
    uVar3 = _DAT_40096690;
    if ((uVar1 != 8) && (uVar3 = _DAT_40096660, uVar1 != 2)) {
      uVar3 = _DAT_40096658;
      if (uVar1 != 1) {
        return 0;
      }
      goto LAB_40016ce0;
    }
  }
  uVar2 = 1;
LAB_40016ce0:
  *(undefined8 *)(param_2 + 2) = uVar3;
  return uVar2;
}

