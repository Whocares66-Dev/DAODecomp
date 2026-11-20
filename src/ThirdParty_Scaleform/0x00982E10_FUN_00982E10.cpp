class GASFnCall {
public:
    int pad0[6];
    void* unk18;
    void FUN_00982E10();
};

// Calls the second virtual function on the object at offset 0x18.
// FUNCTION: 0x00982E10
void GASFnCall::FUN_00982E10()
{
    typedef void (__thiscall *Method)(void*);
    void* object = unk18;
    (*(Method**)object)[1](object);
}
