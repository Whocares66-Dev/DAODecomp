class CAppearance {
public:
    char pad0[0x180];
    float gore[7];
    char pad1[0x14];
    float headPartGore[6];
    void SetGore(float value);
};
// FUNCTION: 0x00747C40
void CAppearance::SetGore(float value)
{
    value = (0.0 > (value < 1.0 ? value : 1.0f)) ? 0.0f : (value < 1.0 ? value : 1.0f);
    gore[0] = value; gore[1] = value; gore[2] = value; gore[3] = value; gore[4] = value; gore[5] = value; gore[6] = value;
    headPartGore[0] = value; headPartGore[1] = value; headPartGore[2] = value; headPartGore[3] = value; headPartGore[4] = value; headPartGore[5] = value;
}


