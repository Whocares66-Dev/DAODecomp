struct Ref { int pad[3]; int count; void FUN_009802B0(); };
struct Object;
struct Methods { void (__fastcall *add)(Object*); void (__fastcall *release)(Object*, int); };
struct Object { int pad[2]; Methods* methods; };
struct Value {
    Ref* ref;
    int unk4;
    Object* object;
    Value& FUN_009248F0(const Value& other);
};
// Copies the reference and object, updating their reference counts.
// FUNCTION: 0x009248F0
Value& Value::FUN_009248F0(const Value& other) {
    Ref* p = other.ref;
    ++p->count;
    Ref* old = ref;
    if (--old->count == 0) old->FUN_009802B0();
    ref = p;
    unk4 = other.unk4;
    Object* incoming = other.object;
    if (incoming) incoming->methods->add(incoming);
    if (object) object->methods->release(object, 0);
    object = other.object;
    return *this;
}

