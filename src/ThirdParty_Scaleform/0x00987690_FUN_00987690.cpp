struct FUN_00986B30 { int x[9]; FUN_00986B30(int, int); };
struct Owner { int pad[4]; void* FUN_00987690(void*); };
// FUNCTION: 0x00987690
void* Owner::FUN_00987690(void* param_1) {
    FUN_00986B30* p = (FUN_00986B30*)param_1;
    p->FUN_00986B30::FUN_00986B30((int)((char*)this + 0x10), (int)this);
    return param_1;
}
