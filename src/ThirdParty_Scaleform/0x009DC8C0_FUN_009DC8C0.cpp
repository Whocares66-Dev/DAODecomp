int __fastcall FUN_0095E830(void* object, void* unused, int value);
// Returns the positive state at offset 0x28, initializing it when zero.
// FUNCTION: 0x009DC8C0
int __fastcall FUN_009DC8C0(void* object, void* unused, int value) {
    short* state = (short*)((char*)object + 0x28);
    if (*state == 0) FUN_0095E830(object, unused, value);
    if (*state <= 0) return 0;
    return *state;
}
