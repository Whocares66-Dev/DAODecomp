typedef void (*Callback)();
extern void* DAT_00BF1E10;
extern void FUN_00437BD0();
extern void FUN_00437500();
struct Iter { int* p; __forceinline Iter(int* x):p(x) {} __forceinline Iter(const Iter& x):p(x.p) {} };
struct Val { int p; __forceinline Val(int x):p(x) {} __forceinline Val(const Val& x):p(x.p) {} };
extern void __cdecl FUN_00437F20(Val, Iter, Callback);
class FUN_004383E0_this { public: int pad; int value; void FUN_004383E0(void* param); };
// Initializes a helper while temporarily setting a callback.
// FUNCTION: 0x004383E0
void FUN_004383E0_this::FUN_004383E0(void* param) {
 if (param) DAT_00BF1E10=param;
 FUN_00437F20(Val(value), Iter(&value), FUN_00437BD0);
 DAT_00BF1E10=(void*)FUN_00437500;
}
