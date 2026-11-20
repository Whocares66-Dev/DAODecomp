// Lazily creates the object cached in DAT_00C4BDA0 and forwards the cached value in ecx to FUN_00A0DB80.

int DAT_00C4BDA0;
int FUN_00A12A70();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A12B40
void FUN_00A12B40()
{
  int v = DAT_00C4BDA0;
  if (v == 0) {
    v = FUN_00A12A70();
    DAT_00C4BDA0 = v;
  }
  FUN_00A0DB80(v);
}
