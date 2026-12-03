// function: FUN_400383b8 @ 0x400383B8

void FUN_400383b8(undefined8 param_1,long param_2)

{
  undefined1 uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  undefined8 uVar5;
  char *pcVar6;
  
  if (param_2 == 0) {
    uVar3 = FUN_4000a1b8();
    if (4 < uVar3) {
      return;
    }
    pcVar6 = s__SEC_POLICY___s__d_Invalid_param_40066d4b + 0x13;
  }
  else {
    uVar2 = FUN_40038030();
    uVar1 = FUN_400381b4();
    *(undefined1 *)(param_2 + 1) = uVar1;
    uVar1 = FUN_40038324(uVar2);
    *(undefined1 *)(param_2 + 2) = uVar1;
    uVar1 = FUN_4003833c(uVar2);
    *(undefined1 *)(param_2 + 3) = uVar1;
    uVar5 = FUN_40038114(uVar2);
    *(undefined8 *)(param_2 + 8) = uVar5;
    uVar5 = FUN_400380fc(uVar2);
    *(undefined8 *)(param_2 + 0x10) = uVar5;
    uVar3 = FUN_4000a1b8();
    if (uVar3 < 2) {
      FUN_4000a060(s___________security_policy________40066e48);
    }
    uVar3 = FUN_4000a1b8();
    if (uVar3 < 2) {
      FUN_4000a060(s_policy_of_partition___s_40066e6d,param_1);
    }
    uVar3 = FUN_4000a1b8();
    if (uVar3 < 2) {
      FUN_4000a060(s_hash_binding____d_40066e86,*(undefined1 *)(param_2 + 1));
    }
    if (*(char *)(param_2 + 1) != '\0') {
      uVar3 = FUN_4000a1b8();
      if (uVar3 < 2) {
        FUN_4000a060(s_expected_hash___40067abc + 9);
      }
      uVar3 = 1;
      do {
        if (((uVar3 & 0xf) == 0) && (uVar4 = FUN_4000a1b8(), uVar4 < 2)) {
          FUN_4000a060(s____8_Enter_bootstrap2____400544f0 + 0x1a);
        }
        uVar3 = uVar3 + 1;
      } while (uVar3 != 0x21);
    }
    uVar3 = FUN_4000a1b8();
    if (uVar3 < 2) {
      FUN_4000a060(s_img_auth_required____d_40066e99,*(undefined1 *)(param_2 + 2));
    }
    uVar3 = FUN_4000a1b8();
    if (uVar3 < 2) {
      FUN_4000a060(s_dl_forbidden____d_40066eb1,*(undefined1 *)(param_2 + 3));
    }
    uVar3 = FUN_4000a1b8();
    if (1 < uVar3) {
      return;
    }
    pcVar6 = s__________________________________40066ec4;
  }
  FUN_4000a060(pcVar6);
  return;
}

