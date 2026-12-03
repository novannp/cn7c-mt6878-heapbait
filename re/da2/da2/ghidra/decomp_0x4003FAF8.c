// function: FUN_4003faf8 @ 0x4003FAF8

uint FUN_4003faf8(long param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = *(int *)(param_1 + 4) * 4;
  uVar1 = *(uint *)(param_1 + 8);
  if (*(uint *)(param_1 + 8) <= uVar2) {
    uVar1 = uVar2;
  }
  return uVar1;
}

