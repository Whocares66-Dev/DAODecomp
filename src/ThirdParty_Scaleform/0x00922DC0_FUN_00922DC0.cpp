struct Ref { int pad[3]; int count; };
struct Callback;
struct VTable { void (__thiscall *call)(Callback*); };
struct Callback { int pad[2]; VTable* vtable; };
struct Object {
    int unk0; Ref* unk4; int unk8; Callback* unkC;
    Object(const Object& other);
};
// Copies the fields, retaining the referenced objects.
// FUNCTION: 0x00922DC0
Object::Object(const Object& other) {
    unk0 = other.unk0;
    unk4 = other.unk4;
    ++unk4->count;
    unk8 = other.unk8;
    Callback* p = other.unkC;
    if (p) p->vtable->call(p);
    unkC = other.unkC;
}
