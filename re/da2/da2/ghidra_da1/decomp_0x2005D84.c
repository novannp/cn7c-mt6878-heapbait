// function: FUN_02005d84 @ 0x2005D84

void FUN_02005d84(undefined1 *param_1,undefined1 param_2,ulong param_3)

{
  undefined1 *puVar1;
  ulong uVar2;
  ulong uVar3;
  undefined1 *puVar4;
  ulong uVar5;
  
  if (param_3 != 0) {
    if (param_3 == 1) {
      uVar2 = 1;
      puVar1 = param_1;
    }
    else {
      uVar3 = param_3 & 0xfffffffffffffffe;
      uVar2 = param_3 & 1;
      puVar1 = param_1 + uVar3;
      puVar4 = param_1 + 1;
      uVar5 = uVar3;
      do {
        uVar5 = uVar5 - 2;
        puVar4[-1] = param_2;
        *puVar4 = param_2;
        puVar4 = puVar4 + 2;
      } while (uVar5 != 0);
      if (uVar3 == param_3) {
        return;
      }
    }
    do {
      uVar2 = uVar2 - 1;
      *puVar1 = param_2;
      puVar1 = puVar1 + 1;
    } while (uVar2 != 0);
  }
  return;
}

