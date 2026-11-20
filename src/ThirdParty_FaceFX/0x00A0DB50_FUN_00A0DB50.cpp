struct FxNamedObject {
    int unk0;
    int unk4;
    void vfunction4(void* p);
};
struct FxObjectData {
    void FUN_00A0D9B0(void* p);
};
struct FxName {
    void FUN_00A0F520(const char*, int, int);
};
struct FxAnimGroup : FxNamedObject {
    FxObjectData FxObject_data;
    void vfunction4(void* p);
};
// FUNCTION: 0x00A0DB50
void FxAnimGroup::vfunction4(void* p) {
    FxNamedObject::vfunction4(p);
    ((FxName*)p)->FUN_00A0F520("FxAnimGroup", 0, 0);
    FxObject_data.FUN_00A0D9B0(p);
}
