#include <math.h>
struct GMatrix2D {
    float unk0;
    float pad4[2];
    float unkC;
    double GetRotation() const;
};
// FUNCTION: 0x00977C80
 double GMatrix2D::GetRotation() const {
    return atan2((double)unkC, (double)unk0);
}
