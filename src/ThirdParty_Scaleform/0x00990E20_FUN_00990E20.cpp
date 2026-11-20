struct Target {
    void FUN_009884F0(void* value);
};
struct Wrapper {
    int pad0[4];
    Target* wrapped;
    void* FUN_00990E20(void* param_1);
};
// Forwards a value to the wrapped object at +0x10 and returns it.
// FUNCTION: 0x00990E20
void* Wrapper::FUN_00990E20(void* param_1) {
    wrapped->FUN_009884F0(param_1);
    return param_1;
}
