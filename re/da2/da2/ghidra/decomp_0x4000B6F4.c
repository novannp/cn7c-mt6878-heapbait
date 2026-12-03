// function: FUN_4000b6f4 @ 0x4000B6F4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_4000b6f4(undefined8 param_1)

{
  long lVar1;
  long lVar2;
  uint uVar3;
  uint uVar4;
  
  lVar2 = _DAT_40090108;
  lVar1 = DAT_40070a68;
  if (_DAT_40090108 != 0) {
    uVar3 = FUN_4000ffe0(_DAT_40090108,0x1000);
    FUN_4000ebe8(lVar2 + (ulong)uVar3,0x1000 - uVar3,param_1,&stack0xffffffffffffff78);
    uVar4 = FUN_4000a1b8();
    if (uVar4 < 5) {
      FUN_4000a060(s_Unsupported_function___s_400568a8 + 0x16,_DAT_40090108 + (ulong)uVar3);
    }
  }
  if (DAT_40070a68 == lVar1) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

