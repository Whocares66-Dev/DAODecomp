class GMemory { public: static void __stdcall Free(void*); };
struct Local {
    void* ptr; int unk4, unk8;
    __declspec(noalias) void FUN_00934BF0(int);
};
struct ResourceData { int pad[5]; int unk14; };
struct Resource {
    int pad[4]; ResourceData* unk10;
    __declspec(noalias) void FUN_0093DF70(int, int, int, int, Local*, int);
    void FUN_00943160(int);
};
__forceinline void Parse(Resource* self, int arg, int value, Local* local) { local->ptr = 0; local->unk4 = 0; local->unk8 = 0; self->FUN_0093DF70(arg, 0, value, 0, local, 0); }
__forceinline void* ParseResource(Resource* self, int arg, int value) {
    Local local;
    Parse(self, arg, value, &local);
    local.FUN_00934BF0(0);
    return local.ptr;
}
// Parses a resource using a temporary buffer and frees it.
// FUNCTION: 0x00943160
void Resource::FUN_00943160(int arg) {
    void* ptr = ParseResource(this, arg, unk10->unk14);
    if (ptr) GMemory::Free(ptr);
}


