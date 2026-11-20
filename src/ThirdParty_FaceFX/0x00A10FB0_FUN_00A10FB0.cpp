// Lazily creates the cached object and forwards it in ecx to FUN_00A0DB80.

int DAT_00C4BD7C;
int FUN_00A10370();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A10FB0
void FUN_00A10FB0()
{
  int v = DAT_00C4BD7C;
  if (v == 0) {
    v = FUN_00A10370();
    DAT_00C4BD7C = v;
  }
  FUN_00A0DB80(v);
}
