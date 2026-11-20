struct Wrapped { void FUN_00987AF0(void*); };
struct Wrapper { int pad0[4]; void* FUN_00990E40(void* param); };
// FUNCTION: 0x00990E40
void* Wrapper::FUN_00990E40(void* param) {
    Wrapped* wrapped = *(Wrapped**)((char*)this + 0x10);
    wrapped->FUN_00987AF0(param);
    return param;
}
