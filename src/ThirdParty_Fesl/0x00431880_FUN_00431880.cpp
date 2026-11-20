__int64 FUN_00420D40();
struct FeslValue { int pad[6]; void FUN_0041DB20(unsigned __int64); };
struct FeslObject { int pad0[0x22]; FeslValue result; unsigned __int64 value; FeslValue* FUN_00431880(); };
// Updates the stored value using the current time and returns it.
// FUNCTION: 0x00431880
FeslValue* FeslObject::FUN_00431880() {
    unsigned __int64 time = FUN_00420D40();
    result.FUN_0041DB20(value + time);
    return &result;
}
