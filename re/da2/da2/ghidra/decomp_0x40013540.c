// function: FUN_40013540 @ 0x40013540

undefined8 FUN_40013540(uint param_1,ulong *param_2,long *param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  long lVar3;
  byte *pbVar4;
  byte bVar5;
  
  lVar3 = *param_3;
  iVar2 = *param_4;
  if ((lVar3 + iVar2) - 4U <= *param_2) {
    iVar1 = iVar2 << 1;
    if (0x3ff < iVar2) {
      iVar1 = iVar2 + 0x400;
    }
    *param_4 = iVar1;
    lVar3 = FUN_4000c430(lVar3,(long)iVar1);
    if (lVar3 == 0) {
      thunk_FUN_4000c7b4(*param_3);
      FUN_40013ae8(s_Unable_to_expand_string_buffer_t_4005a5c7,*param_4);
      return 0xffffffff;
    }
    *param_2 = lVar3 + (*param_2 - *param_3);
    *param_3 = lVar3;
  }
  if ((int)param_1 < 0x80) {
    pbVar4 = (byte *)*param_2;
    *param_2 = (ulong)(pbVar4 + 1);
    *pbVar4 = (byte)param_1;
  }
  else {
    if (param_1 < 0x800) {
      pbVar4 = (byte *)*param_2;
      bVar5 = (byte)(param_1 >> 6) | 0xc0;
    }
    else {
      pbVar4 = (byte *)*param_2;
      *param_2 = (ulong)(pbVar4 + 1);
      if (param_1 >> 0x10 == 0) {
        bVar5 = (byte)(param_1 >> 0xc) | 0xe0;
      }
      else {
        *pbVar4 = (byte)(param_1 >> 0x12) | 0xf0;
        pbVar4 = (byte *)*param_2;
        bVar5 = (byte)(param_1 >> 0xc) & 0x3f | 0x80;
        *param_2 = (ulong)(pbVar4 + 1);
      }
      *pbVar4 = bVar5;
      pbVar4 = (byte *)*param_2;
      bVar5 = (byte)(param_1 >> 6) & 0x3f | 0x80;
    }
    *param_2 = (ulong)(pbVar4 + 1);
    *pbVar4 = bVar5;
    pbVar4 = (byte *)*param_2;
    *param_2 = (ulong)(pbVar4 + 1);
    *pbVar4 = (byte)param_1 & 0x3f | 0x80;
  }
  return 0;
}

