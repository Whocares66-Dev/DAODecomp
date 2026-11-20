struct X {
    void* value;
    void FUN_00924320(int);
    void FUN_00926EA0();
};
void __stdcall GMemory_Free(void* ptr);
// FUNCTION: 0x00926EA0
void X::FUN_00926EA0() {
    FUN_00924320(0);
    if (value)
        GMemory_Free(value);
}