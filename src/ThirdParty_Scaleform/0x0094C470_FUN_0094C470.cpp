class GFxShapeWithStyles {
public:
    int pad0[0x74 / 4];
    float field_0x74;
    void FUN_0094A640(int, float, int, int, float);
    void vfunction5(int param1, float param2, int param3, int param4);
};
// FUNCTION: 0x0094C470
void GFxShapeWithStyles::vfunction5(int param1, float param2, int param3, int param4) {
    FUN_0094A640(param1, param2, param3, param4, field_0x74);
}
