// function: FUN_4000367c @ 0x4000367C

int FUN_4000367c(long param_1,long param_2)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  long lVar5;
  int *piVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  char *pcVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined4 local_394;
  char *local_390;
  long local_388;
  undefined1 *puStack_380;
  int local_374;
  undefined8 local_370;
  undefined8 local_368;
  undefined8 uStack_360;
  undefined8 local_358;
  undefined1 *local_350;
  undefined1 auStack_348 [384];
  undefined8 local_1c8 [32];
  undefined1 auStack_c8 [8];
  undefined1 auStack_c0 [64];
  undefined8 local_80;
  undefined1 *local_78;
  long local_70;
  
  local_70 = DAT_40070a68;
  uVar3 = FUN_4000a1b8();
  if (uVar3 < 3) {
    FUN_4000a060(s____Enter___s__Cmd____40054c3b,s_cmd_write_partition_40054e49);
  }
  if ((param_1 == 0) || (param_2 == 0)) {
    iVar4 = -0x3ffcfff9;
    uVar3 = FUN_4000a1b8();
    if (uVar3 < 5) {
      FUN_4000a060(s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13);
    }
    goto LAB_400037d0;
  }
  FUN_4000b684();
  FUN_4000fcd0(auStack_c8,0,0x58);
  lVar5 = FUN_40011d38(0,param_2,&LAB_40013b9c);
  if (((((lVar5 == 0) ||
        (piVar6 = (int *)FUN_40013cf0(lVar5,s_da_arg_partition_40054e5d), piVar6 == (int *)0x0)) ||
       (*piVar6 != 2)) ||
      ((lVar7 = FUN_40013694(), lVar7 == 0 ||
       (piVar6 = (int *)FUN_40013cf0(lVar5,s_da_arg_source_file_40054e6e), piVar6 == (int *)0x0))))
     || ((*piVar6 != 2 || (lVar8 = FUN_40013694(), lVar8 == 0)))) {
    pcVar10 = s_Required_XML_node_path_not_found_40054b57;
LAB_400037b8:
    iVar4 = -0x3ffeffff;
LAB_400037c0:
    FUN_4000b6f4(pcVar10);
LAB_400037c4:
    if (lVar5 == 0) goto LAB_400037d0;
  }
  else {
    piVar6 = (int *)FUN_40013cf0(lVar5,s_da_arg_pre_erase_40054e81);
    if ((piVar6 == (int *)0x0) || (*piVar6 != 2)) {
      lVar9 = 0;
    }
    else {
      lVar9 = FUN_40013694();
    }
    uVar3 = FUN_4000a1b8();
    if (uVar3 < 3) {
      FUN_4000a060(s_Download_partition___s__40054e92,lVar7);
    }
    iVar4 = FUN_40016ee8(lVar7,auStack_c8);
    if (iVar4 == 0) {
      local_358 = 0;
      local_350 = (undefined1 *)0x0;
      local_368 = 0;
      uStack_360 = 0;
      local_370 = 0;
      local_374 = 0;
      iVar4 = FUN_40038368(&local_374);
      if (iVar4 == 0) {
        if (local_374 != 0) goto LAB_40003878;
      }
      else {
        local_374 = 1;
LAB_40003878:
        FUN_400383b8(lVar7,&local_370);
        uVar3 = FUN_4000a1b8();
        if (uVar3 < 3) {
          FUN_4000a060(s_hash_binding__d__img_auth_requir_40054ee1,local_370._1_1_,local_370._2_1_);
        }
        if (local_370._3_1_ != '\0') {
          pcVar10 = s_Security_deny_for___s___40054f08;
          iVar4 = -0x3ffeffff;
          goto LAB_400038bc;
        }
      }
      if ((lVar9 == 0) || (iVar4 = FUN_4000ff48(lVar9,&DAT_40054d3d,4), iVar4 == 0)) {
        cVar2 = FUN_400379dc(auStack_c0);
        if (cVar2 == '\0') {
          uVar3 = FUN_4000a1b8();
          if (uVar3 < 3) {
            FUN_4000a060(s_Erase___s__At_0x_llx__Len_0x_llx_40054f21,auStack_c0,local_80,local_78);
          }
          puStack_380 = &LAB_400365e4;
          local_388 = param_1;
          FUN_40036468(param_1,auStack_c0);
          iVar4 = (*(code *)PTR_FUN_4006c298)(auStack_c8,&local_388);
          FUN_40036780(param_1);
          if (iVar4 != 0) {
            pcVar10 = s_Erase_partition__s__Failed__40054f44;
            goto LAB_400038bc;
          }
        }
      }
      FUN_4000fcd0(local_1c8,0,0x100);
      FUN_4000fcd0(auStack_348,0,0x180);
      lVar7 = FUN_40013ba4(lVar5,lVar5,s_space_list_40054f61,0,0,1);
      puVar1 = local_350;
      if ((lVar7 != 0) &&
         (uVar3 = FUN_4000330c(lVar7,s_space_40054f6c), puVar1 = local_350, 0 < (int)uVar3)) {
        if (0xf < uVar3) {
          iVar4 = -0x3ffeffff;
          FUN_4000b6f4(s_Max_space_count_overflow___d_>_M_40054f72,uVar3,0xf);
          goto LAB_400037c8;
        }
        lVar9 = FUN_40013ba4(lVar7,lVar7,s_space_40054f6c,0,0,1);
        if (lVar9 != 0) {
          uVar3 = 0;
          do {
            uVar11 = FUN_400119f0(lVar9,s_da_arg_offset_4005535b + 7);
            uVar12 = FUN_400119f0(lVar9,s_da_arg_length_40055524 + 7);
            uVar11 = FUN_4000f834(uVar11);
            local_1c8[(ulong)uVar3 * 2] = uVar11;
            uVar11 = FUN_4000f834(uVar12);
            local_1c8[(ulong)uVar3 * 2 + 1] = uVar11;
            uVar3 = uVar3 + 1;
            lVar9 = FUN_40013ba4(lVar9,lVar7,s_space_40054f6c,0,0,1);
          } while (lVar9 != 0);
        }
        local_388 = 0;
        puStack_380 = local_78;
        iVar4 = FUN_40038d14(&local_388,local_1c8,auStack_348);
        puVar1 = auStack_348;
        if (iVar4 != 0) {
          pcVar10 = s_dynamic_partition_flash_address_m_40054f99;
          goto LAB_400037b8;
        }
      }
      local_350 = puVar1;
      local_390 = s____8_Enter_bootstrap2____400544f0 + 0x1b;
      lVar7 = FUN_4003873c(lVar8);
      if (lVar7 == 0) goto LAB_40003b14;
      iVar4 = FUN_400368bc(param_1,1,lVar7,&local_390);
      if (iVar4 < 0) {
LAB_40003bb4:
        pcVar10 = s_Host_file_operation_failed_Exist_40054fca;
      }
      else {
        iVar4 = FUN_4000fee8(local_390,s_EXISTS_40054ff3,7);
        if (iVar4 != 0) {
LAB_40003b14:
          lVar7 = FUN_40038660(lVar8);
          if ((lVar7 == 0) && (uVar3 = FUN_4000a1b8(), lVar7 = lVar8, uVar3 < 3)) {
            FUN_4000a060(s_get_verified_image_name_failed_b_4005501b);
          }
          iVar4 = FUN_400368bc(param_1,1,lVar7,&local_390);
          if (-1 < iVar4) {
            iVar4 = FUN_4000fee8(local_390,s_EXISTS_40054ff3,7);
            if (iVar4 != 0) {
              lVar7 = lVar8;
            }
            iVar4 = FUN_4003599c(param_1,lVar7,auStack_c8,&local_370,0);
            if (iVar4 == 0) {
              cVar2 = FUN_4003794c(auStack_c0);
              if (cVar2 == '\0') {
                iVar4 = 0;
              }
              else {
                iVar4 = FUN_40015f7c(auStack_c0);
                if (iVar4 < 0) {
                  pcVar10 = s_Fix_GPT_info_failed__4005509e;
                  goto LAB_400037c0;
                }
                FUN_40016e28();
              }
              FUN_4000a568();
            }
            else {
              FUN_4000b6f4(s_Write_partition__s__failed___s__4005507d,auStack_c0,lVar7);
            }
            goto LAB_400037c4;
          }
          goto LAB_40003bb4;
        }
        local_388 = 0;
        local_394 = 0;
        cVar2 = FUN_4003a7f4(&local_388,&local_394);
        if (cVar2 == '\0') goto LAB_40003b14;
        iVar4 = FUN_40035bf0(param_1,lVar7,&local_388,&local_394,&DAT_40054ffa);
        if (-1 < iVar4) {
          FUN_4003a8b0(local_394);
          goto LAB_40003b14;
        }
        pcVar10 = s_Read_host_file_failed___s__40054fff;
      }
      FUN_4000b6f4(pcVar10,lVar7);
      goto LAB_400037c4;
    }
    pcVar10 = s_Cannot_find_partition__s__info_f_40054eab;
LAB_400038bc:
    FUN_4000b6f4(pcVar10,lVar7);
  }
LAB_400037c8:
  FUN_400136cc(lVar5);
LAB_400037d0:
  if (DAT_40070a68 != local_70) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return iVar4;
}

