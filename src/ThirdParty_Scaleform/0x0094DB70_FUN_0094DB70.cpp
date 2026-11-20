struct Value4 { int value; Value4(const Value4& rhs) : value(rhs.value) {} };
struct Receiver { void FUN_00965110(int, Value4); };
struct GFxRemoveObject2 { int vptr; int unk4; int unk8; void vfunction2(Receiver* receiver); };
// FUNCTION: 0x0094DB70
void GFxRemoveObject2::vfunction2(Receiver* receiver)
{
    Value4 value = *(Value4*)&unk8;
    receiver->FUN_00965110(unk4, value);
}
