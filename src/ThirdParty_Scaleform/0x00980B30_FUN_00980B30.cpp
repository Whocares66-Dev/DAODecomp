struct HandleTarget { int unk0, unk4, unk8, unkC; };
struct RefObject { int unk0; char* unk4; HandleTarget* unk8; void FUN_009808A0(); };
struct Handle { HandleTarget* value; __forceinline Handle(HandleTarget* p) : value(p) { ++p->unkC; } };
struct Wrapper { RefObject* object; Handle FUN_00980B30(); };
// Retrieves an object handle and increments its reference count.
// FUNCTION: 0x00980B30
Handle Wrapper::FUN_00980B30() {
    if (!object->unk8) object->FUN_009808A0();
    RefObject* q = object;
    HandleTarget* p = q->unk8;
    if (!p) p = reinterpret_cast<HandleTarget*>(q->unk4 + 0x14);
    return Handle(p);
}
