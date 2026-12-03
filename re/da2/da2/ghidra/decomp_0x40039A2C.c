// function: FUN_40039a2c @ 0x40039A2C

int FUN_40039a2c(ulong param_1,long param_2,long param_3,int *param_4)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  long lVar7;
  long lVar8;
  ulong uVar9;
  ulong *puVar10;
  
  if ((param_2 == 0) || (param_4 == (int *)0x0)) {
    uVar5 = FUN_4000a1b8();
    if (4 < uVar5) {
      return -0x3ffcfff9;
    }
    FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    return -0x3ffcfff9;
  }
  iVar4 = FUN_4000b7e4();
  if (iVar4 == 1) {
    lVar7 = FUN_400147d8();
    uVar5 = FUN_400147e4();
    uVar6 = FUN_4000a1b8();
    if (uVar6 < 3) {
      FUN_4000a060(s__s__partial_protect_is_enabled__s_40067652,s_write_storage_4006767c);
    }
    iVar4 = 0;
    lVar8 = param_2;
    if (uVar5 != 0) {
      uVar9 = (ulong)uVar5;
      puVar10 = (ulong *)(lVar7 + 8);
      do {
        uVar5 = FUN_4000a1b8();
        if (uVar5 < 2) {
          FUN_4000a060(s__s______storage__d_vs__d___regio_4006768a,s_write_storage_4006767c,
                       (int)puVar10[-1],*param_4,*(undefined4 *)((long)puVar10 + -4),param_4[1]);
        }
        uVar5 = FUN_4000a1b8();
        if (uVar5 < 2) {
          FUN_4000a060(s_remain__addr__llx_vs__llx___len__400676b7,*puVar10,param_1,puVar10[1],
                       param_3,param_2,lVar8);
        }
        if (((int)puVar10[-1] == *param_4) && (*(int *)((long)puVar10 + -4) == param_4[1])) {
          uVar3 = *puVar10;
          uVar1 = puVar10[1] + uVar3;
          if (param_1 < uVar1) {
            uVar2 = param_3 + param_1;
            if ((uVar3 <= param_1) && (uVar2 <= uVar1)) {
              uVar5 = FUN_4000a1b8();
              if (uVar5 < 2) {
                FUN_4000a060(s_whole_region_is_in_protection__400676fc);
              }
              goto LAB_40039c8c;
            }
            if (uVar2 < uVar3) {
              uVar5 = FUN_4000a1b8();
              param_2 = lVar8;
              lVar7 = param_3;
              if (uVar5 < 2) {
                FUN_4000a060(s_not_included_in_the_tail__addr__0_4006771c,param_1,param_3);
              }
            }
            else {
              if ((uVar3 <= param_1) || (uVar1 < uVar2)) {
                if ((param_1 < uVar3) || (uVar2 <= uVar1)) {
                  if ((uVar3 <= param_1) || (uVar2 <= uVar1)) goto LAB_40039b3c;
                  uVar5 = FUN_4000a1b8();
                  if (uVar5 < 2) {
                    FUN_4000a060(s_whole_included_in_operation_area_40067797);
                  }
                  iVar4 = FUN_40039d54(param_1,lVar8,*puVar10 - param_1,param_4);
                  if (iVar4 < 0) goto LAB_40039c90;
                }
                else {
                  uVar5 = FUN_4000a1b8();
                  if (uVar5 < 2) {
                    FUN_4000a060(s_partial_included_and_in_the_fron_40067774);
                  }
                }
                lVar7 = (puVar10[1] + *puVar10) - param_1;
                lVar8 = lVar8 + lVar7;
                param_3 = param_3 - lVar7;
                param_1 = puVar10[1] + *puVar10;
                goto LAB_40039b3c;
              }
              uVar5 = FUN_4000a1b8();
              if (uVar5 < 2) {
                FUN_4000a060(s_partial_included_and_in_the_tail_40067752);
              }
              lVar7 = *puVar10 - param_1;
            }
            iVar4 = FUN_40039d54(param_1,param_2,lVar7,param_4);
            break;
          }
        }
LAB_40039b3c:
        puVar10 = puVar10 + 3;
        uVar9 = uVar9 - 1;
      } while (uVar9 != 0);
    }
    if (param_3 != 0) {
      uVar5 = FUN_4000a1b8();
      if (uVar5 < 2) {
        FUN_4000a060(s_still_have_data_to_handling__add_400677dc,param_1,param_3);
      }
      iVar4 = FUN_40039d54(param_1,lVar8,param_3,param_4);
      if (iVar4 < 0) goto LAB_40039c90;
    }
  }
  else {
    iVar4 = FUN_40039d54(param_1,param_2,param_3,param_4);
  }
LAB_40039c8c:
  if (iVar4 == 0) {
    return 0;
  }
LAB_40039c90:
  uVar5 = FUN_4000a1b8();
  if (uVar5 < 5) {
    FUN_4000a060(s_write_labor_failed__status__0x_x_400677b9,iVar4);
  }
  return iVar4;
}

