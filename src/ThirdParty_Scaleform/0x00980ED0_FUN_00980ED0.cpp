struct Inner { int pad[12]; int unk30; };
struct X { Inner* p; bool FUN_00980D10(); int FUN_00980ED0(int); };
// FUNCTION: 0x00980ED0
int X::FUN_00980ED0(int param) {
 if (param == 0) return p == 0;
 if (FUN_00980D10() && p->unk30 == param) return true;
 return false;
}
