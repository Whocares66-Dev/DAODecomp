extern float DAT_00AF0D18;
extern float DAT_00B35794;
extern double DAT_00B0EC48;
extern double DAT_00B57368;
struct FxFaceState {
    int unk0;
    int unk4;
    int unk8;
    float* values;
    int unk10;
    unsigned count;
    void GetRange(float* minimum, float* maximum);
};
// FUNCTION: 0x00A16BF0
void FxFaceState::GetRange(float* minimum, float* maximum)
{
    *minimum = DAT_00AF0D18;
    *maximum = DAT_00B35794;
    if (count <= 0) {
    } else {
        *maximum = values[count * 5 - 5];
        *minimum = values[0];
    }
    if (*minimum == DAT_00B0EC48 && *maximum == DAT_00B57368) {
        *minimum = 0.0f;
        *maximum = 0.0f;
    }
}
