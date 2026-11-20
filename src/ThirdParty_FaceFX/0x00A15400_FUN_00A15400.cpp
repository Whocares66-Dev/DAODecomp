int DAT_00C4BDBC;
int FUN_00A15320();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A15400
void FUN_00A15400()
{
  int v = DAT_00C4BDBC;
  if (v == 0) {
    v = FUN_00A15320();
    DAT_00C4BDBC = v;
  }
  FUN_00A0DB80(v);
}
