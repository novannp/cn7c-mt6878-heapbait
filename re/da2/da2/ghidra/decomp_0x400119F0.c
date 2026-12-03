// function: FUN_400119f0 @ 0x400119F0

undefined8 FUN_400119f0(int *param_1,long param_2)

{
  int iVar1;
  undefined8 *puVar2;
  int iVar3;
  
  if ((((param_1 != (int *)0x0) && (param_2 != 0)) && (*param_1 == 0)) && (0 < param_1[0xe])) {
    iVar3 = param_1[0xe] + 1;
    puVar2 = (undefined8 *)(*(long *)(param_1 + 0x10) + 8);
    do {
      iVar1 = FUN_4000fd74(puVar2[-1],param_2);
      if (iVar1 == 0) {
        return *puVar2;
      }
      puVar2 = puVar2 + 2;
      iVar3 = iVar3 + -1;
    } while (1 < iVar3);
  }
  return 0;
}

