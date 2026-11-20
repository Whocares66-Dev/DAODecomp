// Lazily creates the object cached in DAT_00C4BD68 and forwards it in ecx to FUN_00A0DB80.

int DAT_00C4BD68;
int FUN_00A10030();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A10100
void FUN_00A10100()
{
  int v = DAT_00C4BD68;
  if (v == 0) {
    v = FUN_00A10030();
    DAT_00C4BD68 = v;
  }
  FUN_00A0DB80(v);
}
