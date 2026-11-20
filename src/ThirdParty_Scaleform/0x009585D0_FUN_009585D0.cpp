struct Link { char pad0[0x28]; void* unk28; };
struct Object { char pad0[0x28]; Link* unk28; char unk2C[4]; char unk30[0x2e0]; void* unk310; };
// Unnamed receiver: FUN_009575E0 saves incoming ecx and writes its fields.
struct Unnamed {
    void FUN_009575E0(void*, int, void*);
    void FUN_009585D0(Object*, int);
};
// Forwards the selected stream, argument, and nested value to the same receiver.
// FUNCTION: 0x009585D0
void Unnamed::FUN_009585D0(Object* object, int arg) {
    void* value = object->unk310;
    if (!value) value = object->unk30;
    FUN_009575E0(value, arg, object->unk28->unk28);
}
