// Lazily creates the object cached in DAT_00C4BDB4 and forwards the cached value in ecx to FUN_00A0DB80.

int DAT_00C4BDB4;
int FUN_00A14A50();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A14B30
void FUN_00A14B30()
{
  int v = DAT_00C4BDB4;
  if (v == 0) {
    v = FUN_00A14A50();
    DAT_00C4BDB4 = v;
  }
  FUN_00A0DB80(v);
}
