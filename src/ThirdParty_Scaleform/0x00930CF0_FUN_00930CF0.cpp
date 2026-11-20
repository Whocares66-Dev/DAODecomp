class GASEnvironment {
    char pad0[0x74];
    void* unk74;
public:
    bool FUN_00930CF0();
};

// Tests a byte on the object returned by the wrapped object's virtual method.
// FUNCTION: 0x00930CF0
bool GASEnvironment::FUN_00930CF0() {
    typedef void* (__thiscall *Method)(void*);
    void* object = unk74;
    void* result = ((Method)(*(void***)object)[16])(object);
    return *((char*)result + 0xe8) == 0;
}
