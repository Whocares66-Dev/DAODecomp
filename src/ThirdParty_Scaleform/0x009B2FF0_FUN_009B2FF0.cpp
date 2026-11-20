struct ScaleformObject {
    int pad0[12];
    double unk30;
    void FUN_009B2FF0(int param1, int param2);
};
int FUN_009B2E20(double value, int param1, int param2);

// FUNCTION: 0x009B2FF0
void ScaleformObject::FUN_009B2FF0(int param1, int param2)
{
    FUN_009B2E20(unk30, param1, param2);
}
