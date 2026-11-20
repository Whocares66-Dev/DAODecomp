struct GFxResourceData {
    void FUN_0094A7D0(int value, float amount);
};
struct GFxShapeCharacterDef {
    int pad0[4];
    GFxResourceData resource;
    void vfunction13(int value, float amount);
};
// FUNCTION: 0x0094C4A0
void GFxShapeCharacterDef::vfunction13(int value, float amount) {
    resource.FUN_0094A7D0(value, amount);
}
