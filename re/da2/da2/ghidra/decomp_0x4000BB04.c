// function: FUN_4000bb04 @ 0x4000BB04

void FUN_4000bb04(long param_1,long param_2,long param_3)

{
  undefined8 *puVar1;
  
  if (((param_1 != 0) && (param_2 != 0)) && (param_3 != 0)) {
    puVar1 = (undefined8 *)FUN_4000c344(0x28);
    if (puVar1 != (undefined8 *)0x0) {
      puVar1[1] = param_2;
      puVar1[2] = param_1;
      *(undefined4 *)(puVar1 + 3) = 0;
      puVar1[4] = param_3;
      *puVar1 = PTR_DAT_4006c2c0;
      PTR_DAT_4006c2c0 = (undefined *)puVar1;
      return;
    }
    FUN_40009f4c();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_40009f4c();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

