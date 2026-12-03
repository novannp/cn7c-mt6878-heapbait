// function: FUN_4000b684 @ 0x4000B684

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_4000b684(void)

{
  if (_DAT_40090108 == 0) {
    _DAT_40090108 = FUN_4000c344(0x1000);
    if (_DAT_40090108 == 0) {
      FUN_40009f4c();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
  }
  FUN_4000fcd0(_DAT_40090108,0,0x1000);
  return;
}

