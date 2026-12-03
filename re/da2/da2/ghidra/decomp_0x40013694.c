// function: FUN_40013694 @ 0x40013694

undefined8 FUN_40013694(int *param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (param_1 != (int *)0x0) {
    if (*param_1 != 2) {
      if (*param_1 != 0) {
        return 0;
      }
      param_1 = *(int **)(param_1 + 8);
      if (param_1 == (int *)0x0) {
        return 0;
      }
      if (*param_1 != 2) {
        return 0;
      }
    }
    uVar1 = *(undefined8 *)(param_1 + 0xc);
  }
  return uVar1;
}

