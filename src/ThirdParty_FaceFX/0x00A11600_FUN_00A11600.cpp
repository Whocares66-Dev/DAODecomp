// Lazily creates the object cached in DAT_00C4BD9C and then forwards the cached value in ecx to FUN_00A0DB80.

int DAT_00C4BD9C;
int FUN_00A107F0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A11600
void FUN_00A11600()
{
  int v = DAT_00C4BD9C;
  if (v == 0) {
    v = FUN_00A107F0();
    DAT_00C4BD9C = v;
  }
  FUN_00A0DB80(v);
}
