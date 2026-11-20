class CallbackTarget {
public:
    void Forward(void* value);
};

// FUNCTION: 0x0042C2C0
void __cdecl FUN_0042C2C0(void* value, void* userData) {
    ((CallbackTarget*)userData)->Forward(value);
}
