// Lazily creates the object cached in DAT_00C4BD6C and then forwards the cached value in ecx to FUN_00A0DB80.
int DAT_00C4BD6C;
int FUN_00A10120();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A10D40
void FUN_00A10D40()
{
  int v = DAT_00C4BD6C;
  if (v == 0) {
    v = FUN_00A10120();
    DAT_00C4BD6C = v;
  }
  FUN_00A0DB80(v);
}
