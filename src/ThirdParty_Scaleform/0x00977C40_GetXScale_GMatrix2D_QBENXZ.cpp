// Candidate for 0x00977C40 ?GetXScale@GMatrix2D@@QBENXZ. Check: python tools/daocheck.py <this file>
#include <math.h>

class GMatrix2D {
public:
    float M00;
    float unk4;
    float unk8;
    float M10;
    float unk10;
    float unk14;

    double GetXScale() const;
};

// FUNCTION: 0x00977C40
double GMatrix2D::GetXScale() const
{
    return sqrt((double)(M10 * M10 + M00 * M00));
}
