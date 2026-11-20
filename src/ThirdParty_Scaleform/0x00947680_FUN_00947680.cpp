struct ScaleformObject { int unk0; };
struct Temp116 { int data[29]; void FUN_00944BD0(int value); };
struct Temp8 { int a, b; ScaleformObject* FUN_00946A50(ScaleformObject* object); void FUN_00946A80(); };
// FUNCTION: 0x00947680
void __fastcall FUN_00947680(ScaleformObject* param) {
    Temp116 temp;
    temp.FUN_00944BD0(param->unk0);
    Temp8 local;
    local.FUN_00946A50((ScaleformObject*)&temp);
    local.FUN_00946A80();
}
