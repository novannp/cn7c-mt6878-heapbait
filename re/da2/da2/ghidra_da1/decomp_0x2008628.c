// function: FUN_02008628 @ 0x2008628

void FUN_02008628(int *param_1,char *param_2)

{
  char *pcVar1;
  ulong uVar2;
  int iVar3;
  int iVar4;
  long lVar5;
  int *piVar6;
  int *piVar7;
  undefined1 auStack_158 [256];
  long local_58;
  
  local_58 = DAT_020c8e70;
  piVar6 = (int *)0x0;
  if ((param_1 != (int *)0x0) && (param_2 != (char *)0x0)) {
    if (*param_2 == '\0') {
LAB_02008794:
      piVar6 = (int *)0x0;
    }
    else {
      do {
        iVar3 = FUN_02005eb4(param_2,&DAT_020981fc,2);
        pcVar1 = param_2 + (ulong)(iVar3 == 0) * 2;
        param_2 = (char *)FUN_02005dd8(pcVar1,0x2f);
        if (param_2 == (char *)0x0) {
          lVar5 = FUN_02005e9c(pcVar1);
          param_2 = pcVar1 + lVar5;
        }
        uVar2 = (long)param_2 - (long)pcVar1;
        if ((uVar2 == 0) || (0xff < uVar2)) goto LAB_02008794;
        FUN_02005a64(auStack_158,pcVar1,uVar2);
        auStack_158[uVar2] = 0;
        piVar6 = *(int **)(param_1 + 8);
        if (*param_2 != '\0') {
          param_2 = param_2 + 1;
        }
        while( true ) {
          piVar7 = piVar6;
          if (piVar7 == (int *)0x0) goto LAB_02008794;
          if (((*piVar7 == 0) && (*(long *)(piVar7 + 0xc) != 0)) &&
             (iVar4 = FUN_02005e04(*(long *)(piVar7 + 0xc),auStack_158), iVar4 == 0)) break;
          if (iVar3 == 0) {
            piVar6 = *(int **)(piVar7 + 8);
            if (*(int **)(piVar7 + 8) == (int *)0x0) {
              if (piVar7 == param_1) goto LAB_02008794;
              piVar6 = *(int **)(piVar7 + 2);
              if (*(int **)(piVar7 + 2) == (int *)0x0) {
                piVar7 = *(int **)(piVar7 + 6);
                piVar6 = (int *)0x0;
                if ((piVar7 == (int *)0x0) || (piVar7 == param_1)) goto LAB_02008798;
                while (piVar6 = *(int **)(piVar7 + 2), *(int **)(piVar7 + 2) == (int *)0x0) {
                  piVar7 = *(int **)(piVar7 + 6);
                  piVar6 = (int *)0x0;
                  if ((piVar7 == param_1) || (piVar7 == (int *)0x0)) goto LAB_02008798;
                }
              }
            }
          }
          else {
            piVar6 = *(int **)(piVar7 + 2);
          }
        }
        param_1 = piVar7;
      } while (*param_2 != '\0');
      piVar6 = *(int **)(piVar7 + 8);
      if ((piVar6 == (int *)0x0) || (*piVar6 == 0)) {
        piVar6 = piVar7;
      }
    }
  }
LAB_02008798:
  if (DAT_020c8e70 != local_58) {
                    /* WARNING: Subroutine does not return */
    FUN_02090788(piVar6);
  }
  return;
}

