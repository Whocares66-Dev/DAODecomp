struct ScaleformThing {
    int pad0[0x78 / 4];
    int unk78;
    void Init(void*);
    void FUN_00930C90(void* value);
};
// Initializes the object and stores the result of the supplied object's virtual method.
// FUNCTION: 0x00930C90
void ScaleformThing::FUN_00930C90(void* value)
{
    Init(value);
    unk78 = ((int (__thiscall *)(void*))(*(void***)value)[0xA8 / 4])(value);
}
