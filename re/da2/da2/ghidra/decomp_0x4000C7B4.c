// function: FUN_4000c7b4 @ 0x4000C7B4

void FUN_4000c7b4(long param_1)

{
  long lVar1;
  
  if (param_1 != 0) {
    lVar1 = *(long *)(param_1 + -0x10);
    *(undefined8 *)(lVar1 + 0x10) = *(undefined8 *)(param_1 + -8);
    FUN_4000c7cc(lVar1);
    return;
  }
  return;
}

