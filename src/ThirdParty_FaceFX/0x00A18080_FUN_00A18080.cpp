// Lazily creates the object cached in DAT_00C4BDD8 and then forwards the cached value in ecx to FUN_00A0DB80.

int DAT_00C4BDD8;
int FUN_00A17FD0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A18080
void FUN_00A18080()
{
  int v = DAT_00C4BDD8;
  if (v == 0) {
    v = FUN_00A17FD0();
    DAT_00C4BDD8 = v;
  }
  FUN_00A0DB80(v);
}
