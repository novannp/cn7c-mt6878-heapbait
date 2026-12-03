// function: FUN_4000b480 @ 0x4000B480

void FUN_4000b480(char *param_1,undefined8 *param_2,int *param_3,char param_4)

{
  int iVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  
  if (((param_1 == (char *)0x0) || (param_2 == (undefined8 *)0x0)) || (param_3 == (int *)0x0)) {
    uVar4 = FUN_4000a1b8();
    if (uVar4 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
      return;
    }
  }
  else {
    iVar1 = *param_3;
    if (iVar1 != 0) {
      *param_2 = param_1;
      *param_3 = 1;
      cVar2 = *param_1;
      while (cVar2 != '\0') {
        pcVar5 = param_1 + 1;
        if (cVar2 == param_4) {
          *param_1 = '\0';
          iVar3 = *param_3;
          if (iVar1 <= iVar3) {
            return;
          }
          param_2[iVar3] = pcVar5;
          *param_3 = iVar3 + 1;
        }
        param_1 = pcVar5;
        cVar2 = *pcVar5;
      }
    }
  }
  return;
}

