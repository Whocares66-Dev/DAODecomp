// Lazily creates the object cached in DAT_00C4BD44 and then forwards the cached value in ecx to FUN_00A0DB80.

int DAT_00C4BD44;
int FUN_00A0B410();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A0B540
void FUN_00A0B540()
{
  int v = DAT_00C4BD44;
  if (v == 0) {
    v = FUN_00A0B410();
    DAT_00C4BD44 = v;
  }
  FUN_00A0DB80(v);
}
