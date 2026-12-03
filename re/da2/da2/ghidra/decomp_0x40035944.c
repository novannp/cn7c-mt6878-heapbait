// function: FUN_400357d4 @ 0x400357D4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_400357d4(char *param_1,uint param_2)

{
  uint uVar1;
  char *pcVar2;
  ulong uVar3;
  char *pcVar4;
  char *pcVar5;
  
  if ((param_1 == (char *)0x0) || (uVar3 = (ulong)param_2, param_2 == 0)) {
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s_Invalid_parameters__src_xml_file_40065a9a);
    }
    pcVar2 = &DAT_40056aaf;
  }
  else if ((_DAT_40096038 == (char *)0x0) &&
          (_DAT_40096038 = (char *)FUN_4000c344(0xc00), _DAT_40096038 == (char *)0x0)) {
    uVar1 = FUN_4000a1b8();
    if (uVar1 < 5) {
      FUN_4000a060(s_Malloc_buffer_failed__size_is_0x_40065ad6,0xc00);
    }
LAB_40035974:
    pcVar2 = s____8_Enter_bootstrap2____400544f0 + 0x1b;
  }
  else {
    pcVar2 = _DAT_40096038;
    FUN_4000fcd0(_DAT_40096038,0,0xc00);
    pcVar5 = pcVar2;
    do {
      if (0xbf9 < (long)pcVar5 - (long)pcVar2) {
        uVar1 = FUN_4000a1b8();
        if (uVar1 < 5) {
          FUN_4000a060(s_Dest_XML_file_name_buffer_overfl_40065b01);
        }
        goto LAB_40035974;
      }
      switch(*param_1) {
      case '\"':
        FUN_4000f9b0(pcVar5,s__quot__40065b2a,6);
        pcVar4 = pcVar5 + 6;
        break;
      default:
        pcVar4 = pcVar5 + 1;
        *pcVar5 = *param_1;
        break;
      case '&':
        FUN_4000f9b0(pcVar5,s__amp__40065b24,5);
        pcVar4 = pcVar5 + 5;
        break;
      case '<':
        builtin_strncpy(pcVar5,"&lt;",4);
        pcVar4 = pcVar5 + 4;
        break;
      case '>':
        builtin_strncpy(pcVar5,"&gt;",4);
        pcVar4 = pcVar5 + 4;
      }
      param_1 = param_1 + 1;
      uVar3 = uVar3 - 1;
      pcVar5 = pcVar4;
    } while (uVar3 != 0);
    *pcVar4 = '\0';
  }
  return pcVar2;
}

