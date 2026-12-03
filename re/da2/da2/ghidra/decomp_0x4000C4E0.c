// function: FUN_4000c4e0 @ 0x4000C4E0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long * FUN_4000c4e0(long param_1,uint param_2)

{
  ulong uVar1;
  long *plVar2;
  uint uVar3;
  ulong uVar4;
  long *plVar5;
  ulong uVar6;
  uint uVar7;
  long *plVar8;
  long lVar9;
  ulong uVar10;
  ulong uVar11;
  
  if ((param_2 & param_2 - 1) == 0) {
    uVar1 = param_1 + 0x10;
    if (uVar1 < 0x19) {
      uVar1 = 0x18;
    }
    uVar7 = param_2;
    if (param_2 < 0x11) {
      uVar7 = 0x10;
    }
    uVar3 = 0;
    if (param_2 != 0) {
      uVar3 = uVar7;
    }
    uVar11 = (ulong)uVar3;
    uVar1 = (uVar1 + 7 & 0xfffffffffffffff8) + uVar11;
    FUN_4000cf34(0x40090158,0xffffffff);
    plVar5 = _DAT_40090198;
    if (_DAT_40090198 != (long *)&DAT_40090190) {
      do {
        plVar8 = (long *)plVar5[1];
        uVar6 = plVar5[2];
        if (uVar1 <= uVar6) goto LAB_4000c640;
        plVar5 = plVar8;
      } while (plVar8 != (long *)&DAT_40090190);
    }
    uVar6 = uVar1 + 0xffff;
    uVar10 = uVar6 & 0xffffffffffff0000;
    FUN_4000cfe4(0x40090158);
    uVar4 = thunk_FUN_4000d07c(uVar6 >> 0x10,0xffffffff);
    if (uVar4 == 0) {
      FUN_4000ea7c(s__s__d__40057bd9,s_heap_grow_40057be1,0x1eb);
      FUN_4000ea7c(s_failed_to_grow_kernel_heap_by_0x_40057beb,uVar10);
    }
    else {
      *(ulong *)(uVar4 + 0x10) = uVar10;
      FUN_4000c7cc();
      if ((uVar4 < _DAT_40090138) || (_DAT_40090138 == 0)) {
        _DAT_40090138 = uVar4;
      }
      if (_DAT_40090140 + _DAT_40090138 < uVar10 + uVar4) {
        _DAT_40090140 = (uVar10 + uVar4) - _DAT_40090138;
      }
      if (-1 < (long)uVar6) {
        FUN_4000cf34(0x40090158,0xffffffff);
        plVar5 = _DAT_40090198;
        if (_DAT_40090198 != (long *)&DAT_40090190) {
          do {
            plVar8 = (long *)plVar5[1];
            uVar6 = plVar5[2];
            if (uVar1 <= uVar6) {
LAB_4000c640:
              *plVar8 = *plVar5;
              *(long **)(*plVar5 + 8) = plVar8;
              *plVar5 = 0;
              plVar5[1] = 0;
              if (uVar1 + 0x18 < uVar6) {
                plVar2 = (long *)((long)plVar5 + uVar1);
                *plVar2 = *plVar8;
                plVar2[2] = uVar6 - uVar1;
                lVar9 = *plVar8;
                plVar5[2] = uVar1;
                plVar2[1] = (long)plVar8;
                *(long **)(lVar9 + 8) = plVar2;
                *plVar8 = (long)plVar2;
                uVar6 = uVar1;
              }
              uVar1 = _DAT_40090150;
              plVar8 = plVar5 + 2;
              if (param_2 != 0) {
                plVar8 = (long *)((uVar11 - 1) + (long)(plVar5 + 2) & -uVar11);
              }
              plVar8[-2] = (long)plVar5;
              plVar8[-1] = uVar6;
              _DAT_40090148 = _DAT_40090148 - uVar6;
              if (_DAT_40090148 < uVar1) {
                _DAT_40090150 = _DAT_40090148;
              }
              FUN_4000cfe4(0x40090158);
              return plVar8;
            }
            plVar5 = plVar8;
          } while (plVar8 != (long *)&DAT_40090190);
        }
        FUN_4000cfe4(0x40090158);
      }
    }
  }
  return (long *)0x0;
}

