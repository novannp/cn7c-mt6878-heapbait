// function: FUN_40009b84 @ 0x40009B84

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_40009b84(undefined8 *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  long lVar6;
  undefined4 local_16c;
  undefined1 auStack_168 [64];
  undefined1 local_128;
  undefined1 auStack_124 [68];
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined1 auStack_b8 [16];
  undefined1 auStack_a8 [16];
  undefined8 local_98;
  undefined8 uStack_90;
  undefined1 local_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined1 local_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  long local_48;
  
  local_48 = DAT_40070a68;
  uVar1 = FUN_4000a1b8();
  if (uVar1 < 3) {
    FUN_4000a060(s_SLA_EMSG_Received__40056c44);
  }
  if ((DAT_40090068 & 1) == 0) {
    uVar4 = 0xc001000b;
    uVar1 = FUN_4000a1b8();
    if (4 < uVar1) goto LAB_40009c74;
    pcVar3 = s_Fw_info_not_initialized__return_f_40056c58;
  }
  else {
    local_16c = 0;
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 3) {
      FUN_4000a060(s_Transsion_Customized_security_ve_40056c7f);
    }
    iVar2 = FUN_40040f6c(1,0,0,&DAT_4006c1dc,3,&DAT_4006c0dc,0x100,param_1,param_2,param_2,
                         &local_16c);
    if (iVar2 == 0) {
      local_58 = 0;
      uStack_50 = 0;
      local_68 = 0;
      uStack_60 = 0;
      thunk_FUN_400474bc(0x40090048,0x10,&local_68);
      local_70 = 0;
      local_80 = 0;
      uStack_78 = 0;
      local_88 = 0;
      local_98 = 0;
      uStack_90 = 0;
      FUN_4000eaf4(&local_80,&DAT_40056ba8,local_68 & 0xff);
      FUN_4000eaf4((ulong)&local_80 | 2,&DAT_40056ba8,local_68._1_1_);
      FUN_4000eaf4((ulong)&local_80 | 4,&DAT_40056ba8,local_68._2_1_);
      FUN_4000eaf4((ulong)&local_80 | 6,&DAT_40056ba8,local_68._3_1_);
      FUN_4000eaf4(&uStack_78,&DAT_40056ba8,local_68._4_1_);
      FUN_4000eaf4((long)&uStack_78 + 2,&DAT_40056ba8,local_68._5_1_);
      FUN_4000eaf4((long)&uStack_78 + 4,&DAT_40056ba8,local_68._6_1_);
      FUN_4000eaf4((long)&uStack_78 + 6,&DAT_40056ba8,local_68._7_1_);
      uVar1 = FUN_4000a1b8();
      if (uVar1 < 3) {
        FUN_4000a060(s_chipid_str___s_40056bad,&local_80);
      }
      FUN_4000eaf4(&local_98,s__08x_08x_08x_08x_4006acc7 + 0xc,_DAT_40090058);
      FUN_4000eaf4(&uStack_90,s__08x_08x_08x_08x_4006acc7 + 0xc,_DAT_4009005c);
      uVar1 = FUN_4000a1b8();
      if (uVar1 < 3) {
        FUN_4000a060(s_rnd_str___s_40056cbd,&local_98);
      }
      local_c0 = *param_1;
      FUN_4000f9b0(auStack_b8,&local_98,0x10);
      FUN_4000f9b0(auStack_a8,&local_80,0x10);
      local_d0 = 0;
      uStack_c8 = 0;
      local_e0 = 0;
      uStack_d8 = 0;
      thunk_FUN_400474bc(&local_c0,0x28,&local_e0);
      puVar5 = auStack_124;
      FUN_4000fcd0(auStack_124,0,0x41);
      lVar6 = 0;
      do {
        FUN_4000eaf4(puVar5,&DAT_40056ba8,*(undefined1 *)((long)&local_e0 + lVar6));
        lVar6 = lVar6 + 1;
        puVar5 = puVar5 + 2;
      } while (lVar6 != 0x20);
      uVar1 = FUN_4000a1b8();
      if (uVar1 < 3) {
        FUN_4000a060(s_DA_Calc_Hash___s_40056cca,auStack_124);
      }
      local_128 = 0;
      FUN_4000f9b0(auStack_168,param_1 + 1,0x40);
      uVar1 = FUN_4000a1b8();
      if (uVar1 < 3) {
        FUN_4000a060(s_Server_Calc_Hash___s_40056cdc,auStack_168);
      }
      iVar2 = FUN_4000f974(auStack_168,auStack_124,0x40);
      uVar1 = FUN_4000a1b8();
      if (iVar2 == 0) {
        if (uVar1 < 3) {
          FUN_4000a060(s__SEC_RND_key_match__40056cf2);
        }
        uVar4 = 0;
        _DAT_40090110 = 1;
        goto LAB_40009c74;
      }
      uVar4 = 0xc0020032;
      if (4 < uVar1) goto LAB_40009c74;
      pcVar3 = s__SEC_RND_key_mismatch__Lock_func_40056d06;
    }
    else {
      uVar1 = FUN_4000a1b8();
      uVar4 = 0xc002004a;
      if (4 < uVar1) goto LAB_40009c74;
      pcVar3 = s_SLA_signature_invalid__40056ca6;
    }
  }
  FUN_4000a060(pcVar3);
LAB_40009c74:
  if (DAT_40070a68 == local_48) {
    return uVar4;
  }
                    /* WARNING: Subroutine does not return */
  FUN_400399a4();
}

