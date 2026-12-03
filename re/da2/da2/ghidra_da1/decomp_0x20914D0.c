// function: FUN_020914b0 @ 0x20914B0

undefined8 FUN_020914b0(int param_1,undefined4 *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  long lVar3;
  
  if (DAT_020c8e78 != param_1) {
    lVar3 = 4;
    do {
      if (lVar3 == 0xd8) {
        return 0xc0020039;
      }
      piVar1 = (int *)((long)&DAT_020c8e78 + lVar3);
      lVar3 = lVar3 + 4;
    } while (*piVar1 != param_1);
  }
  *param_2 = 0;
  uVar2 = FUN_02090c88();
  *param_2 = uVar2;
  return 0;
}

