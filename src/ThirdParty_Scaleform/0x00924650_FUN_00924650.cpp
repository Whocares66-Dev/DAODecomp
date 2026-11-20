#include <windows.h>
struct RefCounted { int unk0, unk4; LONG unk8; };
struct Callback;
struct CallbackTable { void (__thiscall *addRef)(Callback*); };
struct Callback { int unk0, unk4; CallbackTable* unk8; };
struct Value {
    int unk0;
    RefCounted* unk4;
    Callback* unk8;
    Value(const Value& other);
};
// Copies the fields and retains both referenced objects.
// FUNCTION: 0x00924650
Value::Value(const Value& other) {
    unk0 = other.unk0;
    unk4 = other.unk4;
    InterlockedExchangeAdd(&unk4->unk8, 1);
    Callback* p = other.unk8;
    if (p) p->unk8->addRef(p);
    unk8 = other.unk8;
}
