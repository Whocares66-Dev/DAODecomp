struct First { int a,b,c,pad; First() : a(0),b(0),c(0) {} ~First(); };
struct Elem12 { int a,b,c; Elem12(); ~Elem12(); };
struct FUN_00A1BE10_Type {
 First first; int d,e,f,g; Elem12 items[0x80];
 FUN_00A1BE10_Type();
};
// Initializes the fields and constructs an array of 128 elements.
// FUNCTION: 0x00A0F720
FUN_00A1BE10_Type::FUN_00A1BE10_Type() : d(0),e(0),f(0),g(0) {}
