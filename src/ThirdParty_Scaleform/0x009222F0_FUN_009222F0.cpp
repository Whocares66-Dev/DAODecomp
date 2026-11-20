struct GFxEditTextCharacter;
struct UnkObject {
    int unk0, unk4;
    struct VTable {
        void (__thiscall *acquire)(UnkObject*);
        void (__fastcall *release)(UnkObject*, int);
    } *unk8;
    void FUN_009997B0(int, int, int);
};
struct UnkOuter { char pad0[0x1c]; UnkObject* unk1C; };
struct UnkData { char pad0[0x11c]; UnkOuter* unk11C; };
struct UnkResult { char pad0[0x9ca]; char unk9CA; };
struct GFxEditTextCharacter {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual UnkResult* vf40();
    char pad4[0x98]; UnkData* unk9C;
    void FUN_009222F0(int, int, int);
};
// Updates the attached object and marks the associated result dirty.
// FUNCTION: 0x009222F0
void GFxEditTextCharacter::FUN_009222F0(int a, int b, int c) {
    UnkOuter* outer = unk9C->unk11C;
    if (outer) {
        UnkObject* obj = outer->unk1C;
        if (obj) {
            obj->unk8->acquire(obj);
            obj->FUN_009997B0(a,b,c);
            UnkResult* result = vf40();
            if (result) result->unk9CA = 1;
            obj->unk8->release(obj, 0);
        }
    }
}
