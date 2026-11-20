struct RefOps {
    void (__fastcall *addRef)(void*);
    void (__fastcall *release)(void*, int);
};
struct RefObject { int unk0, unk4; RefOps* unk8; };
struct StringData { void FUN_0090F6E0(const char*); };
struct ObjectData {
    int pad0[11];
    RefObject* unk2C;
    StringData unk30;
    void FUN_0097FF80(RefObject*, const char*);
};

// Replaces a retained object and assigns its associated string.
// FUNCTION: 0x0097FF80
void ObjectData::FUN_0097FF80(RefObject* value, const char* text)
{
    if (value) value->unk8->addRef(value);
    if (unk2C) unk2C->unk8->release(unk2C, 0);
    unk2C = value;
    unk30.FUN_0090F6E0(text ? text : "");
}
