struct Value { int x; Value(const Value& v) : x(v.x) {} };
struct Sub { void FUN_009DB6B0(int a, Value b); };
struct Outer { int pad[0xa4 / 4]; Sub sub; void FUN_00965110(int a, Value b); };
void __fastcall FUN_00964E90(Outer* self);
// Forwards two values to the subobject, then updates the outer object.
// FUNCTION: 0x00965110
void Outer::FUN_00965110(int a, Value b) {
    sub.FUN_009DB6B0(a, b);
    FUN_00964E90(this);
}
