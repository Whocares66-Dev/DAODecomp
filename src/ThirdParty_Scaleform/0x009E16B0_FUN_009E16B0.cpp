struct ScaleformObject {
    int pad[24]; int unk60, unk64, unk68, unk6C;
    void FUN_009E16B0(float a, float b);
};
int _ftol2_sse();
// Converts two scaled values and stores them in both coordinate pairs.
// FUNCTION: 0x009E16B0
void ScaleformObject::FUN_009E16B0(float a, float b) {
    int x = (int)(a * 256.0);
    unk68 = x;
    unk60 = x;
    int y = (int)(b * 256.0);
    unk6C = y;
    unk64 = y;
}
