class GFxResourceData {
public:
    void FUN_0094A5E0(int param, float value);
};
class GFxConstShapeCharacterDef {
    int pad0[4];
public:
    GFxResourceData resourceData;
    void vfunction13(int param, float value);
};

// FUNCTION: 0x0094C4F0
void GFxConstShapeCharacterDef::vfunction13(int param, float value) {
    resourceData.FUN_0094A5E0(param, value);
}
