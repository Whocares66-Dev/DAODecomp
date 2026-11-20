// Lazily creates the object cached in DAT_00C4BDAC and forwards it in ecx to FUN_00A0DB80.

int DAT_00C4BDAC;
int FUN_00A13CE0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A13D90
void FUN_00A13D90()
{
  int v = DAT_00C4BDAC;
  if (v == 0) {
    v = FUN_00A13CE0();
    DAT_00C4BDAC = v;
  }
  FUN_00A0DB80(v);
}
