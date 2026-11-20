class GColor {
public:
    void SetHSI(float hue, float saturation, float intensity);
    void SetHSI(int hue, int saturation, int intensity);
};

// FUNCTION: 0x00978E50
void GColor::SetHSI(int hue, int saturation, int intensity)
{
    SetHSI((float)hue / 360.0f, (float)saturation / 255.0f, (float)intensity / 255.0f);
}
