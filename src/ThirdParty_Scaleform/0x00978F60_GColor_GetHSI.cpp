class GColor {
public:
    void GetHSI(float* hue, float* saturation, float* intensity) const;
    void GetHSI(int* hue, int* saturation, int* intensity) const;
};

// FUNCTION: 0x00978F60
void GColor::GetHSI(int* hue, int* saturation, int* intensity) const
{
    float h, s, i;
    GetHSI(&h, &s, &i);
    *hue = (int)(h * 360.0);
    *saturation = (int)(s * 255.0);
    *intensity = (int)(i * 255.0);
}
