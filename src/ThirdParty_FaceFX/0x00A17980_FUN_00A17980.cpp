// Lazily creates the object cached in DAT_00C4BDCC and forwards it in ecx to FUN_00A0DB80.

int DAT_00C4BDCC;
int FUN_00A178D0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A17980
void FUN_00A17980()
{
  int v = DAT_00C4BDCC;
  if (v == 0) {
    v = FUN_00A178D0();
    DAT_00C4BDCC = v;
  }
  FUN_00A0DB80(v);
}
