struct FUN_00427090 {
    void Call(void* value);
};

// Forwards one callback argument to FUN_00427090 on the other.
// FUNCTION: 0x00427480
void __cdecl FUN_00427480(void* value, FUN_00427090* context) {
    context->Call(value);
}
