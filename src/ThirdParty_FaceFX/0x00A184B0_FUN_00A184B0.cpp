// Lazily creates the object cached in DAT_00C4BDDC and forwards the cached value in ecx to FUN_00A0DB80.

int DAT_00C4BDDC;
int FUN_00A18400();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A184B0
void FUN_00A184B0()
{
  int v = DAT_00C4BDDC;
  if (v == 0) {
    v = FUN_00A18400();
    DAT_00C4BDDC = v;
  }
  FUN_00A0DB80(v);
}
