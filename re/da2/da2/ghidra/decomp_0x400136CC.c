// function: FUN_400136cc @ 0x400136CC

void FUN_400136cc(long param_1)

{
  long *plVar1;
  long lVar2;
  long *plVar3;
  long lVar4;
  long lVar5;
  
  if (param_1 == 0) {
    return;
  }
  lVar4 = *(long *)(param_1 + 0x18);
  if (lVar4 != 0) {
    plVar3 = (long *)(param_1 + 8);
    lVar5 = *plVar3;
    lVar2 = *(long *)(param_1 + 0x10);
    if (lVar2 == 0) {
      *(long *)(lVar4 + 0x20) = lVar5;
    }
    else {
      *(long *)(lVar2 + 8) = lVar5;
      lVar5 = *plVar3;
    }
    plVar1 = (long *)(lVar4 + 0x28);
    if (lVar5 != 0) {
      plVar1 = (long *)(lVar5 + 0x10);
    }
    *plVar1 = lVar2;
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *plVar3 = 0;
  }
  lVar4 = *(long *)(param_1 + 0x20);
  while (lVar5 = lVar4, lVar4 != 0) {
    while (lVar4 = *(long *)(lVar5 + 0x20), lVar4 != 0) {
      *(undefined8 *)(lVar5 + 0x20) = 0;
      lVar5 = lVar4;
      if (lVar4 == 0) goto LAB_40013764;
    }
    lVar4 = *(long *)(lVar5 + 8);
    if (*(long *)(lVar5 + 8) == 0) {
      lVar4 = 0;
      if (*(long *)(lVar5 + 0x18) != param_1) {
        lVar4 = *(long *)(lVar5 + 0x18);
      }
    }
    FUN_40013774();
  }
LAB_40013764:
  FUN_40013774(param_1);
  return;
}

