class GFxConstShapeWithStyles {
public:
    int pad0[0x48 / 4];
    float field_0x48;
    void FUN_0094A480(int, float, int, int, float);
    void vfunction5(int param1, float param2, int param3, int param4);
};
// FUNCTION: 0x0094C440
void GFxConstShapeWithStyles::vfunction5(int param1, float param2, int param3, int param4) {
    FUN_0094A480(param1, param2, param3, param4, field_0x48);
}
