// function: FUN_40038030 @ 0x40038030

ulong FUN_40038030(long param_1)

{
  int iVar1;
  uint uVar2;
  ulong uVar3;
  undefined **ppuVar4;
  
  if (param_1 == 0) {
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b,s_get_policy_entry_idx_40066d73,0x8e)
      ;
    }
  }
  else {
    uVar3 = 0;
    ppuVar4 = &PTR_s__400544f0_0x1b_4006f900;
    do {
      iVar1 = FUN_4000fd74(param_1,ppuVar4[-3]);
      if ((((iVar1 == 0) || (iVar1 = FUN_4000fd74(param_1,ppuVar4[-2]), iVar1 == 0)) ||
          (iVar1 = FUN_4000fd74(param_1,ppuVar4[-1]), iVar1 == 0)) ||
         (iVar1 = FUN_4000fd74(param_1,*ppuVar4), iVar1 == 0)) goto LAB_400380e8;
      uVar3 = uVar3 + 1;
      ppuVar4 = ppuVar4 + 8;
    } while (uVar3 != 0x46);
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 2) {
      FUN_4000a060(s__SEC_POLICY__WARNNING__reached_t_40066d88);
    }
  }
  uVar3 = 0;
LAB_400380e8:
  return uVar3 & 0xffffffff;
}

