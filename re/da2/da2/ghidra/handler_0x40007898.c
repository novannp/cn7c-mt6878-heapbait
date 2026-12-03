// function: FUN_40007898 @ 0x40007898

int FUN_40007898(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  int *piVar4;
  long lVar5;
  long lVar6;
  
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_read_efuse_40055d41);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar2 = -0x3ffcfff9;
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
  }
  else {
    FUN_4000b684();
    lVar3 = FUN_40011d38(0,param_2,&LAB_40013b9c);
    if (lVar3 == 0) {
      iVar2 = -0x3ffeffff;
      FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
    }
    else {
      piVar4 = (int *)FUN_40013cf0(lVar3,s_da_arg_target_file_40054d96);
      if (((piVar4 == (int *)0x0) || (*piVar4 != 2)) || (lVar5 = FUN_40013694(), lVar5 == 0)) {
        iVar2 = -0x3ffeffff;
        FUN_4000b6f4(s_Required_XML_node_path_not_found_40054b57);
      }
      else {
        lVar6 = FUN_4000c3c8(1,0x5000);
        if (lVar6 == 0) {
          FUN_4000b6f4(s_malloc_efuse_xml_buffer_failed__40055d50);
          FUN_400136cc(lVar3);
          return -0x3ffefff9;
        }
        iVar2 = FUN_4000b3d8(lVar6,0x5000);
        if (iVar2 != 0) {
          FUN_4000b6f4(s_efuse_read_failed_0x_x___40055d71,iVar2);
          FUN_400136cc(lVar3);
          thunk_FUN_4000c7b4(lVar6);
          return -0x3ffeffff;
        }
        *(undefined1 *)(lVar6 + 0x4fff) = 0;
        iVar2 = FUN_4000ffe0(lVar6,0x5000);
        iVar2 = FUN_40036190(param_1,lVar5,lVar6,iVar2 + 1,s_cmd_read_efuse_40055d41 + 9);
        if (iVar2 != 0) {
          FUN_4000b6f4(s_Write_host_file_failed___s__40054db7,lVar5);
        }
        thunk_FUN_4000c7b4(lVar6);
      }
      FUN_400136cc(lVar3);
    }
  }
  return iVar2;
}

