// function: FUN_4000c8d4 @ 0x4000C8D4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_4000c8d4(long param_1,long param_2)

{
  FUN_4000cf04(0x40090158);
  _DAT_40090138 = param_1;
  _DAT_40090140 = param_2;
  _DAT_40090148 = 0;
  _DAT_40090150 = 0;
  _DAT_40090190 = &DAT_40090190;
  _DAT_40090198 = &DAT_40090190;
  if (param_2 != 0) {
    *(long *)(param_1 + 0x10) = param_2;
    FUN_4000c7cc(param_1);
    return;
  }
  return;
}

