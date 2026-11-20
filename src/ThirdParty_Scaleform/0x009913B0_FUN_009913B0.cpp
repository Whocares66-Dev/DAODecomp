struct Arg { int value; };
void __fastcall FUN_00998810(void*, Arg, Arg, Arg);
struct FUN_009913B0 { int pad[0x11c / 4]; void* unk11C; void Update(int a, int b, int c, char enabled); };
// Forwards three arguments when the stored object and flag are set.
// FUNCTION: 0x009913B0
void FUN_009913B0::Update(int a, int b, int c, char enabled) {
    void* p = unk11C;
    if (p && enabled) { Arg x = {a}, y = {b}, z = {c}; FUN_00998810(p, x, y, z); }
}

