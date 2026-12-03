// function: FUN_400132ec @ 0x400132EC

uint FUN_400132ec(long param_1,undefined8 param_2,undefined8 param_3,int *param_4)

{
  long lVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined *puVar5;
  char *pcVar6;
  long lVar7;
  char local_98 [64];
  long local_58;
  
  local_58 = DAT_40070a68;
  iVar2 = FUN_40013018(param_2,param_3);
  pcVar6 = local_98;
  if ((iVar2 != -1) && (iVar2 < 0x7f)) {
    lVar1 = 0;
    do {
      lVar7 = lVar1;
      iVar3 = FUN_4000f944(iVar2);
      if ((iVar3 == 0) && (iVar2 != 0x23)) {
        pcVar6 = local_98 + lVar7;
        goto LAB_400133dc;
      }
      if (lVar7 == 0x3f) {
        pcVar6 = local_98 + 0x3f;
        if (param_1 == 0) {
          puVar5 = &DAT_40056aaf;
        }
        else {
          puVar5 = *(undefined **)(param_1 + 0x30);
        }
        FUN_40013ae8(s_Entity_name_too_long_under_paren_4005a4bc,puVar5,*param_4);
        goto LAB_400133dc;
      }
      local_98[lVar7] = (char)iVar2;
      iVar2 = FUN_40013018(param_2,param_3);
    } while ((iVar2 != -1) && (lVar1 = lVar7 + 1, iVar2 < 0x7f));
    pcVar6 = local_98 + lVar7 + 1;
  }
LAB_400133dc:
  *pcVar6 = '\0';
  if (iVar2 == 0x3b) {
    if (local_98[0] == '#') {
      if (local_98[1] == 'x') {
        uVar4 = FUN_40010038((ulong)local_98 | 2,0,0x10);
      }
      else {
        uVar4 = FUN_40010038((ulong)local_98 | 1,0,10);
      }
LAB_40013490:
      if (0x1f < (int)uVar4) goto LAB_40013508;
    }
    else {
      uVar4 = FUN_40011c14(local_98);
      if (-1 < (int)uVar4) goto LAB_40013490;
      if (param_1 == 0) {
        puVar5 = &DAT_40056aaf;
      }
      else {
        puVar5 = *(undefined **)(param_1 + 0x30);
      }
      FUN_40013ae8(s_Entity_name___s___not_supported_u_4005a532,local_98,puVar5,*param_4);
    }
    if ((uVar4 < 0xe) && ((1 << (ulong)(uVar4 & 0x1f) & 0x2600U) != 0)) goto LAB_40013508;
    if (param_1 == 0) {
      puVar5 = &DAT_40056aaf;
    }
    else {
      puVar5 = *(undefined **)(param_1 + 0x30);
    }
    FUN_40013ae8(s_Bad_control_character_0x_02x_und_4005a570,uVar4,puVar5,*param_4);
  }
  else {
    if (param_1 == 0) {
      puVar5 = &DAT_40056aaf;
    }
    else {
      puVar5 = *(undefined **)(param_1 + 0x30);
    }
    FUN_40013ae8(s_Character_entity___s__not_termin_4005a4ef,local_98,puVar5,*param_4);
    if (iVar2 == 10) {
      uVar4 = 0xffffffff;
      *param_4 = *param_4 + 1;
      goto LAB_40013508;
    }
  }
  uVar4 = 0xffffffff;
LAB_40013508:
  if (DAT_40070a68 != local_58) {
                    /* WARNING: Subroutine does not return */
    FUN_400399a4();
  }
  return uVar4;
}

