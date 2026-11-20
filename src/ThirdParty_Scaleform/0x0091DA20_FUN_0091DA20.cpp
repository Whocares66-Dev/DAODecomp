struct GLock { ~GLock(); };
struct FUN_0091DA20 { int unk0[2]; ~FUN_0091DA20(); };
void FUN_0091D880();
// FUNCTION: 0x0091DA20
FUN_0091DA20::~FUN_0091DA20() {
    FUN_0091D880();
    reinterpret_cast<GLock*>(reinterpret_cast<char*>(this) + 8)->~GLock();
}
