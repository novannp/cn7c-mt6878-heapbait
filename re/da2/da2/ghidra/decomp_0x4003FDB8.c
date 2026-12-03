// function: FUN_4003fdb8 @ 0x4003FDB8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_4003fdb8(long *param_1,undefined8 *param_2,int *param_3,ulong *param_4)

{
  int iVar1;
  long lVar2;
  uint uVar3;
  char cVar4;
  short sVar5;
  uint uVar6;
  ulong uVar7;
  uint *puVar8;
  char cVar9;
  long lVar10;
  
  if (((*(uint *)*param_2 & 0xffffff) == 0x4d4d4d) && (*(short *)((long)*param_2 + 6) == 0)) {
    _DAT_40096b58 = param_4[2];
    _DAT_40096b60 = param_4[3];
    _DAT_40096b48 = *param_4;
    _DAT_40096b50 = param_4[1];
    uVar7 = _DAT_40096b48 >> 0x20;
    lVar2 = *param_1 + uVar7;
    if (param_3 != (int *)0x0) {
      *param_3 = *(int *)(lVar2 + 0x20) * (int)(_DAT_40096b48 >> 0x20);
      uVar7 = _DAT_40096b48 >> 0x20;
    }
    puVar8 = (uint *)*param_2;
    uVar3 = *puVar8;
    while ((uVar3 & 0xffffff) == 0x4d4d4d) {
      sVar5 = *(short *)((long)puVar8 + 6);
      if (sVar5 == 4) {
        lVar10 = 0x34;
      }
      else if (sVar5 == 1) {
        lVar10 = 0xc;
        *(uint *)(lVar2 + 0x38) = puVar8[2];
      }
      else if (sVar5 == 0) {
        cVar4 = *(char *)((long)puVar8 + 0x1a);
        *(undefined4 *)(lVar2 + 0x28) = 0x42424242;
        cVar9 = '\x02';
        if ((cVar4 != '\x05') && (cVar4 != '\f')) {
          cVar9 = cVar4;
        }
        uVar3 = puVar8[9];
        *(char *)(lVar2 + 0x2c) = cVar9;
        lVar10 = 0x38;
        uVar6 = 0;
        if ((uint)uVar7 != 0) {
          uVar6 = uVar3 / (uint)uVar7;
        }
        *(short *)(lVar2 + 0x2e) = (short)puVar8[6];
        iVar1 = uVar6 + *(int *)(lVar2 + 0x20);
        *(int *)(lVar2 + 0x30) = *(int *)(lVar2 + 0x20);
        *(int *)(lVar2 + 0x34) = iVar1;
        *(int *)(lVar2 + 0x10) = iVar1;
      }
      else {
        lVar10 = 8;
      }
      puVar8 = (uint *)((long)puVar8 + lVar10);
      uVar3 = *puVar8;
    }
    return 0;
  }
  return 0xc0010001;
}

