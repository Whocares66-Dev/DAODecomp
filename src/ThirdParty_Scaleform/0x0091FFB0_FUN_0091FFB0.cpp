struct Obj;
struct ObjOps {
    void* unk0;
    void(__fastcall* release)(Obj* self, int flag);
};
struct Obj {
    char pad0[8];
    ObjOps* ops;
};
struct Holder {
    char pad0[0x24];
    Obj* obj;
    void Reset();
};

// Releases the object at +0x24 through its ops table and clears the pointer.
// FUNCTION: 0x0091FFB0
void Holder::Reset()
{
    if (obj) {
        obj->ops->release(obj, 0);
        obj = 0;
    }
}
