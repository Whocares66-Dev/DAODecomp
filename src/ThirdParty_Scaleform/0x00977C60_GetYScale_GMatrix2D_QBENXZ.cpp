#include <math.h>

// Stand-in: only the two floats the function reads are named (offsets 4 and 0x10).
class GMatrix2D {
public:
    int unk0;
    float unk4;
    int unk8;
    int unkC;
    float unk10;

    double GetYScale() const;
};

// FUNCTION: 0x00977C60
double GMatrix2D::GetYScale() const
{
    double a = unk10;
    double b = unk4;
    return sqrt(b * b + a * a);
}
