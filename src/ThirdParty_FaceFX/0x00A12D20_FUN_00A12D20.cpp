struct FxObject { void vfunction4(void*); };
struct FxNamedObject : FxObject { int unk4; void vfunction4(void*); };
struct FxNamedInfo { void Register(const char*, int, int); };
void FUN_00A09630(void*, void*);
// FUNCTION: 0x00A12D20
void FxNamedObject::vfunction4(void* p) {
    FxObject::vfunction4(p);
    ((FxNamedInfo*)p)->Register("FxNamedObject", 0, 0);
    void* allocator = (char*)this + 4;
    FUN_00A09630(p, allocator);
}
