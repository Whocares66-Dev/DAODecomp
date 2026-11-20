struct ScaleformThing {
    int pad0[14];
    int unk38;
    void FUN_009B67F0(int);
    void FUN_009B68B0();
};

// Decrements the stored count and forwards it to the helper.
// FUNCTION: 0x009B68B0
void ScaleformThing::FUN_009B68B0() {
    int count = unk38;
    if (count != 0) {
        FUN_009B67F0(count - 1);
    }
}
