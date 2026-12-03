// function: FUN_4000c25c @ 0x4000C25C

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_4000c25c(void)

{
  undefined8 *puVar1;
  long ***ppplVar2;
  undefined8 uVar3;
  ulong uVar4;
  long ****pppplVar5;
  undefined *puVar6;
  long ***local_38;
  long ***local_30;
  long local_28;
  
  local_38 = (long ***)&local_38;
  local_28 = DAT_40070a68;
  uVar3 = daif;
  if (((uint)uVar3 >> 6 & 1) == 0) {
    uVar4 = daif;
    daif = uVar4 | 0x40;
  }
  local_30 = local_38;
  if ((undefined **)PTR_LOOP_4006c2f8 != &PTR_LOOP_4006c2f0) {
    do {
      puVar6 = PTR_LOOP_4006c2f8;
      puVar1 = *(undefined8 **)(PTR_LOOP_4006c2f8 + 8);
      *puVar1 = *(undefined8 *)PTR_LOOP_4006c2f8;
      *(undefined8 **)(*(long *)puVar6 + 8) = puVar1;
      *(undefined8 *)puVar6 = 0;
      *(undefined8 *)(puVar6 + 8) = 0;
      *(long *****)puVar6 = &local_38;
      *(long ****)(puVar6 + 8) = local_30;
      *local_30 = (long **)puVar6;
      local_30 = (long ***)puVar6;
    } while ((undefined **)PTR_LOOP_4006c2f8 != &PTR_LOOP_4006c2f0);
  }
  _DAT_40090130 = 0;
  if (((uint)uVar3 >> 6 & 1) == 0) {
    uVar4 = daif;
    daif = uVar4 & 0xffffffffffffffbf;
  }
  pppplVar5 = (long ****)local_30;
  while (local_30 = (long ***)pppplVar5, pppplVar5 != &local_38) {
    ppplVar2 = pppplVar5[1];
    *ppplVar2 = (long **)*pppplVar5;
    (*pppplVar5)[1] = (long **)ppplVar2;
    *pppplVar5 = (long ***)0x0;
    pppplVar5[1] = (long ***)0x0;
    FUN_4000c7b4();
    pppplVar5 = (long ****)local_30;
  }
  if (DAT_40070a68 != local_28) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return;
}

