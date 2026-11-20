struct Wrapper;
struct Owner_0095BB00 { void FUN_0095BB00(Wrapper* obj); };
struct ScaleformValue { void FUN_009D5810(float value); };
void __fastcall FUN_009D5830(void* p);
struct GFxMorphCharacterDef {
    int pad0[0xD0 / 4];
    char* items;
    unsigned count;
    void vfunction13(Wrapper* obj, float value);
};
// FUNCTION: 0x0095BB60
void GFxMorphCharacterDef::vfunction13(Wrapper* obj, float value) {
    FUN_009D5830(obj);
    ((ScaleformValue*)obj)->FUN_009D5810(value);
    unsigned count = this->count;
    for (unsigned i = 0; i < count; ++i) {
        ((Owner_0095BB00*)(this->items + i * 0x24))->FUN_0095BB00(obj);
    }
}



