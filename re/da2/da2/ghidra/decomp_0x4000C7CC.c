// function: FUN_4000c7cc @ 0x4000C7CC

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_4000c7cc(long *param_1)

{
  long *plVar1;
  long *plVar2;
  long lVar3;
  long lVar4;
  long *plVar5;
  long lVar6;
  undefined8 *puVar7;
  
  FUN_4000cf34(0x40090158,0xffffffff);
  lVar3 = param_1[2];
  _DAT_40090148 = _DAT_40090148 + lVar3;
  plVar2 = (long *)&DAT_40090190;
  plVar5 = _DAT_40090198;
  if (_DAT_40090198 != (long *)&DAT_40090190) {
    do {
      plVar2 = plVar5;
      if (param_1 < plVar5) break;
      plVar1 = plVar5 + 1;
      plVar2 = (long *)&DAT_40090190;
      plVar5 = (long *)*plVar1;
    } while ((long *)*plVar1 != (long *)&DAT_40090190);
  }
  lVar4 = *plVar2;
  param_1[1] = (long)plVar2;
  *param_1 = lVar4;
  lVar4 = *plVar2;
  *plVar2 = (long)param_1;
  plVar5 = (long *)*param_1;
  *(long **)(lVar4 + 8) = param_1;
  if (((plVar5 != (long *)&DAT_40090190) && (plVar5 != (long *)0x0)) &&
     (lVar4 = plVar5[2], (long *)(lVar4 + (long)plVar5) == param_1)) {
    puVar7 = (undefined8 *)param_1[1];
    *puVar7 = plVar5;
    lVar6 = *param_1;
    plVar5[2] = lVar4 + lVar3;
    *(undefined8 **)(lVar6 + 8) = puVar7;
    *param_1 = 0;
    param_1[1] = 0;
    param_1 = plVar5;
  }
  lVar3 = param_1[2];
  if ((long *)(lVar3 + (long)param_1) == plVar2) {
    plVar5 = (long *)plVar2[1];
    lVar4 = plVar2[2];
    *plVar5 = *plVar2;
    lVar6 = *plVar2;
    param_1[2] = lVar4 + lVar3;
    *(long **)(lVar6 + 8) = plVar5;
    *plVar2 = 0;
    plVar2[1] = 0;
  }
  FUN_4000cfe4(0x40090158);
  return;
}

