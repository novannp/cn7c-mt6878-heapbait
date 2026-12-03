// function: FUN_02000b04 @ 0x2000B04

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_02000b04(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  int *piVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  ulong uVar8;
  uint local_88;
  undefined4 local_84;
  long local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  long local_48;
  
  local_48 = DAT_020c8e70;
  uVar1 = FUN_0200218c();
  if (uVar1 < 3) {
    FUN_02002034(s____Enter___s__Cmd____02093578,s_cmd_boot_to_020935b9);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar2 = -0x3ffcfff9;
    uVar1 = FUN_0200218c();
    if (uVar1 < 5) {
      FUN_02002034(s_Invalid_parameters__02093000);
    }
  }
  else {
    FUN_02002ba4();
    lVar3 = FUN_020067bc(0,param_2,&LAB_02008620);
    if (lVar3 == 0) {
      iVar2 = -0x3ffeffff;
      FUN_02002c14(s_Required_XML_node_path_not_found_02093494);
    }
    else {
      piVar4 = (int *)FUN_02008628(lVar3,s_da_arg_at_address_020935c5);
      if ((((((piVar4 == (int *)0x0) || (*piVar4 != 2)) || (lVar5 = FUN_02008118(), lVar5 == 0)) ||
           ((piVar4 = (int *)FUN_02008628(lVar3,s_da_arg_jmp_address_020935d7), piVar4 == (int *)0x0
            || (*piVar4 != 2)))) ||
          ((lVar6 = FUN_02008118(), lVar6 == 0 ||
           ((piVar4 = (int *)FUN_02008628(lVar3,s_da_arg_source_file_020935ea), piVar4 == (int *)0x0
            || (*piVar4 != 2)))))) || (lVar7 = FUN_02008118(), lVar7 == 0)) {
        iVar2 = -0x3ffeffff;
        FUN_02002c14(s_Required_XML_node_path_not_found_02093494);
      }
      else {
        lVar6 = FUN_020061e0(lVar6,0,0);
        local_80 = FUN_020061e0(lVar5,0,0);
        local_84 = 0x1000000;
        if ((local_80 != 0x40000000) || (lVar6 != 0x40000000)) {
          iVar2 = -0x3ffeffff;
          FUN_02002c14(s_2nd_DA_address_is_invalid__reset_020935fd);
          FUN_02008150(lVar3);
          _DAT_020d2008 = FUN_02090c40;
          _DAT_020d2010 = (undefined1 *)0x0;
          goto LAB_02000ce0;
        }
        iVar2 = FUN_0208fc4c(param_1,lVar7,&local_80,&local_84,s_2nd_DA_02093620);
        if (iVar2 == 0) {
          FUN_02008150(lVar3);
          uVar1 = FUN_0200218c();
          if (uVar1 < 3) {
            FUN_02002034(s_2ndDA_baseaddress___p__size__0x__02093643,local_80,local_84);
          }
          local_88 = 0;
          uVar1 = FUN_0200218c();
          if (uVar1 < 3) {
            FUN_02002034(s_DA_hash_validation_02093666);
          }
          local_58 = 0;
          local_50 = 0;
          local_68 = 0;
          local_60 = 0;
          local_78 = 0;
          local_70 = 0;
          iVar2 = FUN_02091484(local_80,local_84,&local_78,&local_88);
          if (iVar2 == 0) {
            if (local_88 != 0) {
              uVar8 = 0;
              do {
                if (*(char *)((long)&DAT_020c8f58 + uVar8) != *(char *)((long)&local_78 + uVar8)) {
                  uVar1 = FUN_0200218c();
                  if (uVar1 < 3) {
                    FUN_02002034(s_H1C____X__X__X__X____X__X__X__X___02093699,DAT_020c8f58,
                                 DAT_020c8f5c,DAT_020c8f60,DAT_020c8f64,DAT_020c8f68,DAT_020c8f6c,
                                 DAT_020c8f70,DAT_020c8f74,DAT_020c8f78,DAT_020c8f7c,DAT_020c8f80,
                                 DAT_020c8f84);
                  }
                  uVar1 = FUN_0200218c();
                  if (uVar1 < 3) {
                    FUN_02002034(s_H2C____X__X__X__X____X__X__X__X___020936c9,local_78 & 0xffffffff,
                                 local_78._4_4_,local_70 & 0xffffffff,local_70._4_4_,
                                 local_68 & 0xffffffff,local_68._4_4_,local_60 & 0xffffffff,
                                 local_60._4_4_,(undefined4)local_58,local_58._4_4_,
                                 (undefined4)local_50,local_50._4_4_);
                  }
                  FUN_02002c14(s_DA_Hash_mismatch__Check_these__1_020936f9);
                  goto LAB_02000dc4;
                }
                uVar8 = uVar8 + 1;
              } while (local_88 != uVar8);
            }
            uVar1 = FUN_0200218c();
            if (uVar1 < 3) {
              FUN_02002034(s_DA_hash_validation_OK_0209375c);
            }
            DAT_020da5fc = DAT_020da5f0 >> 1 & 1;
            _DAT_020da5f8 = 0xfe4a4d42;
            _DAT_020da600 = _DAT_020da5d0;
            _DAT_020da608 = _DAT_020da5d8;
            _DAT_020da610 = _DAT_020da5e0;
            FUN_02005a64(0x20da618,&DAT_020da5a8,0x28);
            iVar2 = 0;
            _DAT_020d2008 = (code *)0x40000000;
            _DAT_020d2010 = &DAT_020da5f8;
          }
          else {
            FUN_02002c14(s_hash_calculation_fail___0x_x__0209367a,iVar2);
LAB_02000dc4:
            iVar2 = -0x3ff8fffc;
            FUN_02005d84(local_80,0,local_84);
          }
          goto LAB_02000ce0;
        }
        FUN_02002c14(s_Read_host_file_failed___s__02093627,lVar7);
        FUN_02005d84(local_80,0,local_84);
      }
      FUN_02008150(lVar3);
    }
  }
LAB_02000ce0:
  if (DAT_020c8e70 == local_48) {
    return iVar2;
  }
                    /* WARNING: Subroutine does not return */
  FUN_02090788();
}

