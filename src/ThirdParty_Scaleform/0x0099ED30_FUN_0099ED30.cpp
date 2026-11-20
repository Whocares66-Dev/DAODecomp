struct ScaleformInner {
    void FUN_0099E9F0(int* value);
};
struct ScaleformWrapper {
    int pad0[4];
    ScaleformInner inner;
    int pad1[3];
    int field20;
    void FUN_0099ED30(int value);
};

// FUNCTION: 0x0099ED30
void ScaleformWrapper::FUN_0099ED30(int value)
{
    if (value != field20)
        inner.FUN_0099E9F0(&value);
}
