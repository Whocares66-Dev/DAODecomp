struct Ref { int pad[3]; int unkC; };
struct Ptr { Ref* p; __forceinline Ptr(const Ptr& other) : p(other.p) { ++p->unkC; } };
struct Payload {
    unsigned char unk0, unk1;
    void FUN_00982A50(const Payload&);
    __forceinline Payload(const Payload& other) { FUN_00982A50(other); unk1 = other.unk1; }
};
struct Obj { int unk0; Ptr ref; Payload payload; Obj(const Obj& other); };
// Copies fields and the payload while retaining the referenced object.
// FUNCTION: 0x0099B6D0
Obj::Obj(const Obj& other) : unk0(other.unk0), ref(other.ref), payload(other.payload) {}
