struct ScaleformObject {
    char pad0[0x68];
    int unk68, unk6C;
    void FUN_009E1F50(int, int, int, int);
    void FUN_009E2440(float, float);
};
// Converts coordinates to fixed point and updates the stored pair.
// FUNCTION: 0x009E2440
void ScaleformObject::FUN_009E2440(float x, float y) {
    int newX = (int)(x * 256.0);
    int newY = (int)(y * 256.0);
    FUN_009E1F50(unk68, unk6C, newX, newY);
    unk68 = newX;
    unk6C = newY;
}
