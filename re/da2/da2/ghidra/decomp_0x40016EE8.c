// function: FUN_40016ee8 @ 0x40016EE8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_40016ee8(long param_1,long param_2)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  long lVar4;
  long lVar5;
  
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar3 = 0xc0030007;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
  }
  else {
    if (0 < _DAT_40090cd4) {
      lVar4 = 0;
      lVar5 = 0;
      do {
        iVar1 = FUN_4000ff48(_DAT_40090cd8 + lVar4 + 8,param_1,0x40);
        if (iVar1 == 0) {
          lVar4 = _DAT_40090cd8 + lVar4;
          goto LAB_40017020;
        }
        lVar5 = lVar5 + 1;
        lVar4 = lVar4 + 0x58;
      } while (lVar5 < _DAT_40090cd4);
    }
    if (DAT_40090ce0 == '\0') {
      uVar2 = FUN_4000a1b8();
      uVar3 = 0xc0040006;
      if (uVar2 < 5) {
        FUN_4000a060(s_Not_have_GPT__On_finding___s__4005b044,param_1);
        uVar3 = 0xc0040006;
      }
    }
    else {
      uVar3 = 0xc0040006;
      if (0 < _DAT_40090ce4) {
        lVar4 = 0;
        lVar5 = 0;
        do {
          iVar1 = FUN_4000ff48(_DAT_40090ce8 + lVar4 + 8,param_1,0x40);
          if (iVar1 == 0) {
            lVar4 = _DAT_40090ce8 + lVar4;
LAB_40017020:
            FUN_4000f9b0(param_2,lVar4,0x58);
            return 0;
          }
          lVar5 = lVar5 + 1;
          lVar4 = lVar4 + 0x58;
        } while (lVar5 < _DAT_40090ce4);
      }
    }
  }
  return uVar3;
}

