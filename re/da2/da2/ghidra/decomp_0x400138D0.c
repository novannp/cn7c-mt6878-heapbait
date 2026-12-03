// function: FUN_400138d0 @ 0x400138D0

long FUN_400138d0(long param_1,long param_2)

{
  long *plVar1;
  long lVar2;
  undefined8 uVar3;
  long lVar4;
  
  if (param_2 == 0) {
    lVar2 = 0;
  }
  else {
    lVar2 = FUN_4000c3c8(1,0x58);
    if (lVar2 != 0) {
      *(undefined4 *)(lVar2 + 0x48) = 1;
      if (param_1 != 0) {
        lVar4 = *(long *)(param_1 + 0x28);
        plVar1 = (long *)(param_1 + 0x20);
        if (lVar4 != 0) {
          plVar1 = (long *)(lVar4 + 8);
        }
        *(long *)(lVar2 + 0x10) = lVar4;
        *(long *)(lVar2 + 0x18) = param_1;
        *plVar1 = lVar2;
        *(long *)(param_1 + 0x28) = lVar2;
      }
      uVar3 = FUN_40014648(param_2);
      *(undefined8 *)(lVar2 + 0x30) = uVar3;
    }
  }
  return lVar2;
}

