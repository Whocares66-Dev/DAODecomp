class GColor {
public:
    unsigned char red, green, blue, alpha;
    static void __stdcall ConvertHSIToRGB(double, double, double, double*, double*, double*);
    void SetHSI(float, float, float);
};
// FUNCTION: 0x00978C80
void GColor::SetHSI(float hue, float saturation, float intensity)
{
    __declspec(align(64)) double unused; double b, g, r;
    ConvertHSIToRGB(hue, saturation, intensity, &r, &g, &b);
    blue = (unsigned char)((float)r * 255.0);
    green = (unsigned char)((float)g * 255.0);
    red = (unsigned char)((float)b * 255.0);
}


