// function: FUN_0208fa84 @ 0x208FA84

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * FUN_0208fa84(undefined1 *param_1,uint param_2)

{
  uint uVar1;
  undefined1 *puVar2;
  ulong uVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  
  if ((param_1 == (undefined1 *)0x0) || (uVar3 = (ulong)param_2, param_2 == 0)) {
    uVar1 = FUN_0200218c();
    if (uVar1 < 5) {
      FUN_02002034(s_Invalid_parameters__src_xml_file_020b31bc);
    }
    puVar2 = &DAT_02095588;
  }
  else if ((_DAT_020da558 == (undefined1 *)0x0) &&
          (_DAT_020da558 = (undefined1 *)FUN_020037ac(0xc00), _DAT_020da558 == (undefined1 *)0x0)) {
    uVar1 = FUN_0200218c();
    if (uVar1 < 5) {
      FUN_02002034(s_Malloc_buffer_failed__size_is_0x_020b31f8,0xc00);
    }
LAB_0208fc24:
    puVar2 = &DAT_02095a92;
  }
  else {
    puVar2 = _DAT_020da558;
    FUN_02005d84(_DAT_020da558,0,0xc00);
    puVar5 = puVar2;
    do {
      if (0xbf9 < (long)puVar5 - (long)puVar2) {
        uVar1 = FUN_0200218c();
        if (uVar1 < 5) {
          FUN_02002034(s_Dest_XML_file_name_buffer_overfl_020b3223);
        }
        goto LAB_0208fc24;
      }
      switch(*param_1) {
      case 0x22:
        FUN_02005a64(puVar5,s__quot__020b324c,6);
        puVar4 = puVar5 + 6;
        break;
      default:
        puVar4 = puVar5 + 1;
        *puVar5 = *param_1;
        break;
      case 0x26:
        FUN_02005a64(puVar5,s__amp__020b3246,5);
        puVar4 = puVar5 + 5;
        break;
      case 0x3c:
        *puVar5 = 0x26;
        puVar5[3] = 0x3b;
        puVar5[2] = 0x74;
        puVar5[1] = 0x6c;
        puVar4 = puVar5 + 4;
        break;
      case 0x3e:
        *puVar5 = 0x26;
        puVar5[3] = 0x3b;
        puVar5[2] = 0x74;
        puVar5[1] = 0x67;
        puVar4 = puVar5 + 4;
      }
      param_1 = param_1 + 1;
      uVar3 = uVar3 - 1;
      puVar5 = puVar4;
    } while (uVar3 != 0);
    *puVar4 = 0;
  }
  return puVar2;
}

