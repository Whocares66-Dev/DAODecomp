class GColor {
public:
    unsigned char red, green, blue, alpha;
    static void __stdcall ConvertRGBToHSI(double, double, double, double*, double*, double*);
    void GetHSI(float* hue, float* saturation, float* intensity) const;
};

// FUNCTION: 0x00978EA0
void GColor::GetHSI(float* hue, float* saturation, float* intensity) const
{
    __declspec(align(64)) double unused; double h, s, i;
    float b = !blue ? 0.0 : (float)blue / 255.0;
    float g = !green ? 0.0 : (float)green / 255.0;
    float r = !red ? 0.0 : (float)red / 255.0;
    ConvertRGBToHSI(b, g, r, &i, &s, &h);
    *hue = (float)i;
    *saturation = (float)s;
    *intensity = (float)h;
}
