// function: HANDLER_40004f48 @ 0x40004F48

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int HANDLER_40004f48(long param_1,long param_2)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  int *piVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  ulong uVar9;
  undefined1 auStack_168 [256];
  long lStack_68;
  
  lStack_68 = DAT_40070a68;
  uVar2 = FUN_4000a1b8();
  if (uVar2 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_readback_partition_table_4005559c);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar3 = -0x3ffcfff9;
    uVar2 = FUN_4000a1b8();
    if (uVar2 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
  }
  else {
    FUN_4000b684();
    lVar4 = FUN_40011d38(0,param_2,&LAB_40013b9c);
    if (lVar4 == 0) {
      iVar3 = -0x3ffeffff;
      FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    }
    else {
      piVar5 = (int *)FUN_40013cf0(lVar4,s_da_arg_target_file_40054d96);
      if (((piVar5 == (int *)0x0) || (*piVar5 != 2)) || (lVar6 = FUN_40013694(), lVar6 == 0)) {
        iVar3 = -0x3ffeffff;
        FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
        FUN_400136cc(lVar4);
      }
      else {
        lVar7 = FUN_4000c3c8(1,0x4000);
        if (lVar7 == 0) {
          FUN_400136cc(lVar4);
          FUN_4000b6f4(s_cmd_readback_partition_table_mal_400555b9);
          iVar3 = -0x3ffefff9;
        }
        else {
          FUN_400146f4(lVar7,s_<_xml_version__1_0__encoding__ut_400555e5,0x4000);
          FUN_4000fcd0(auStack_168,0,0x100);
          if ((DAT_40090ce0 != '\0') && (_DAT_40090ce4 != 0)) {
            lVar8 = 0;
            uVar9 = 0;
            do {
              lVar1 = _DAT_40090ce8 + lVar8;
              FUN_4000eb74(auStack_168,0x100,s_<pt><name>_s<_name><start>0x_llx_4005562b,lVar1 + 8,
                           *(undefined8 *)(lVar1 + 0x48),*(undefined8 *)(lVar1 + 0x50));
              FUN_40014680(lVar7,auStack_168,0x4000);
              uVar9 = uVar9 + 1;
              lVar8 = lVar8 + 0x58;
            } while (uVar9 < _DAT_40090ce4);
          }
          FUN_40014680(lVar7,s_<_partition_table>_4005566c,0x4000);
          iVar3 = FUN_4000ffe0(lVar7,0x4000);
          iVar3 = FUN_40036190(param_1,lVar6,lVar7,iVar3 + 1,s_partition_table_4005567f);
          if (iVar3 != 0) {
            FUN_4000b6f4(s_Write_host_file_failed___s__40054db7,lVar6);
          }
          FUN_400136cc(lVar4);
          thunk_FUN_4000c7b4(lVar7);
        }
      }
    }
  }
  if (DAT_40070a68 == lStack_68) {
    return iVar3;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

