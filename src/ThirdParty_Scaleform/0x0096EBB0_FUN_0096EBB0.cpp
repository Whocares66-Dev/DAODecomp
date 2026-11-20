struct Data { int words[8]; };
struct Object {
    void (__thiscall **vtable)(Object*);
    int unk04[9];
    Data unk28;
};
// Copies eight words and invokes the second virtual function.
// FUNCTION: 0x0096EBB0
void __fastcall FUN_0096EBB0(Object* object, void*, const Data& data) {
    void (__thiscall **vtable)(Object*) = object->vtable;
    object->unk28 = data;
    vtable[1](object);
}
