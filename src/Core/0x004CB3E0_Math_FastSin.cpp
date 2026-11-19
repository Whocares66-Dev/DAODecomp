class Math {
public:
    static float __cdecl FastSin(float x);
};

// FUNCTION: 0x004CB3E0
float __cdecl Math::FastSin(float x)
{
    float a = x * x;
    float b = (float)(a * -2.3900000201138027e-08);
    b = (float)(b + 2.7526000394573202e-06);
    b = (float)(b * a);
    b = (float)(b - 0.00019840900495182723);
    b = (float)(b * a);
    b = (float)(b + 0.008333331905305386);
    b = (float)(b * a);
    b = (float)(b - 0.1666666716337204);
    b = (float)(a * b);
    b = (float)(b + 1.0);
    return x * b;
}
