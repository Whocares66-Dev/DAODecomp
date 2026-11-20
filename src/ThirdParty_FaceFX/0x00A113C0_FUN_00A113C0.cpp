// Lazily creates the object cached in DAT_00C4BD90 and then forwards the cached value in ecx to FUN_00A0DB80.

int DAT_00C4BD90;
int FUN_00A10640();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A113C0
void FUN_00A0B540()
{
  int v = DAT_00C4BD90;
  if (v == 0) {
    v = FUN_00A10640();
    DAT_00C4BD90 = v;
  }
  FUN_00A0DB80(v);
}
