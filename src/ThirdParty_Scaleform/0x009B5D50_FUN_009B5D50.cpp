struct GLock { ~GLock(); };
struct FUN_0091DA20 { int unk0[2]; ~FUN_0091DA20(); };
void FUN_009B5D00();
// FUNCTION: 0x009B5D50
FUN_0091DA20::~FUN_0091DA20() {
    FUN_009B5D00();
    reinterpret_cast<GLock*>(reinterpret_cast<char*>(this) + 556)->~GLock();
}
