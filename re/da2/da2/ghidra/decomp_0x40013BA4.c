// function: FUN_40013ba4 @ 0x40013BA4

int * FUN_40013ba4(int *param_1,int *param_2,long param_3,long param_4,long param_5,int param_6)

{
  int iVar1;
  long lVar2;
  int *piVar3;
  int *piVar4;
  
  if (param_1 == (int *)0x0) {
    return (int *)0x0;
  }
  if (param_2 == (int *)0x0) {
    return (int *)0x0;
  }
  if ((param_4 != 0) || (param_5 == 0)) {
    if ((param_6 == 0) || (piVar4 = *(int **)(param_1 + 8), *(int **)(param_1 + 8) == (int *)0x0)) {
      if (param_1 == param_2) {
        return (int *)0x0;
      }
      piVar4 = *(int **)(param_1 + 2);
      if (*(int **)(param_1 + 2) == (int *)0x0) {
        piVar3 = *(int **)(param_1 + 6);
        if (piVar3 == (int *)0x0) {
          return (int *)0x0;
        }
        if (piVar3 == param_2) {
          return (int *)0x0;
        }
        while (piVar4 = *(int **)(piVar3 + 2), *(int **)(piVar3 + 2) == (int *)0x0) {
          piVar3 = *(int **)(piVar3 + 6);
          if (piVar3 == param_2) {
            return (int *)0x0;
          }
          if (piVar3 == (int *)0x0) {
            return (int *)0x0;
          }
        }
      }
    }
    do {
      if (((*piVar4 == 0) && (*(long *)(piVar4 + 0xc) != 0)) &&
         ((param_3 == 0 || (iVar1 = FUN_4000fd74(*(long *)(piVar4 + 0xc),param_3), iVar1 == 0)))) {
        if (param_4 == 0) {
          return piVar4;
        }
        lVar2 = FUN_400119f0(piVar4,param_4);
        if (lVar2 != 0) {
          if (param_5 == 0) {
            return piVar4;
          }
          iVar1 = FUN_4000fd74(param_5,lVar2);
          if (iVar1 == 0) {
            return piVar4;
          }
        }
      }
      if (param_6 == 1) {
        piVar3 = *(int **)(piVar4 + 8);
        if (piVar3 == (int *)0x0) {
          if (piVar4 == param_2) {
            return (int *)0x0;
          }
          piVar3 = *(int **)(piVar4 + 2);
          if (piVar3 == (int *)0x0) {
            piVar4 = *(int **)(piVar4 + 6);
            if (piVar4 == (int *)0x0) {
              return (int *)0x0;
            }
            if (piVar4 == param_2) {
              return (int *)0x0;
            }
            while (piVar3 = *(int **)(piVar4 + 2), piVar3 == (int *)0x0) {
              piVar4 = *(int **)(piVar4 + 6);
              if (piVar4 == param_2) {
                return (int *)0x0;
              }
              if (piVar4 == (int *)0x0) {
                return (int *)0x0;
              }
            }
          }
        }
      }
      else {
        piVar3 = *(int **)(piVar4 + 2);
      }
      piVar4 = piVar3;
    } while (piVar3 != (int *)0x0);
  }
  return (int *)0x0;
}

