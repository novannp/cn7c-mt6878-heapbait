// function: FUN_40040300 @ 0x40040300

undefined8 FUN_40040300(uint param_1,long *param_2,undefined8 *param_3,undefined4 *param_4)

{
  int iVar1;
  long lVar2;
  uint uVar3;
  short sVar4;
  uint *puVar5;
  long lVar6;
  
  puVar5 = (uint *)*param_3;
  uVar3 = *puVar5;
  if (((uVar3 & 0xffffff) == 0x4d4d4d) && (*(short *)((long)puVar5 + 6) == 0)) {
    lVar2 = 0x200;
    if (*(char *)((long)puVar5 + 0x1a) != '\x0e' && 1 < param_1) {
      lVar2 = 0;
    }
    lVar2 = *param_2 + lVar2;
    if (param_4 != (undefined4 *)0x0) {
      *param_4 = *(undefined4 *)(lVar2 + 0x20);
      uVar3 = *puVar5;
    }
    while ((uVar3 & 0xffffff) == 0x4d4d4d) {
      sVar4 = *(short *)((long)puVar5 + 6);
      if (sVar4 == 4) {
        lVar6 = 0x34;
      }
      else if (sVar4 == 1) {
        lVar6 = 0xc;
        *(uint *)(lVar2 + 0x38) = puVar5[2];
      }
      else if (sVar4 == 0) {
        *(undefined4 *)(lVar2 + 0x28) = 0x42424242;
        uVar3 = puVar5[6];
        iVar1 = puVar5[9] + *(int *)(lVar2 + 0x20);
        *(undefined1 *)(lVar2 + 0x2c) = *(undefined1 *)((long)puVar5 + 0x1a);
        lVar6 = 0x38;
        *(short *)(lVar2 + 0x2e) = (short)uVar3;
        *(int *)(lVar2 + 0x30) = *(int *)(lVar2 + 0x20);
        *(int *)(lVar2 + 0x34) = iVar1;
        *(int *)(lVar2 + 0x10) = iVar1;
      }
      else {
        lVar6 = 8;
      }
      puVar5 = (uint *)((long)puVar5 + lVar6);
      uVar3 = *puVar5;
    }
    return 0;
  }
  return 0xc0010001;
}

