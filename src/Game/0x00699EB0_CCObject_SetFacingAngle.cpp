// Candidate for 0x00699EB0 CCObject::SetFacingAngle. Check: python tools/daocheck.py <this file>

#include <dao_x87.h>
#include <xmmintrin.h>

class CCObject {
public:
    int pad0[0x94];
    unsigned char unk250;
    unsigned char unk251;
    unsigned char unk252;
    unsigned char unk253;
    unsigned char unk254;
    unsigned char active;
    int pad1[0x56];
    unsigned char unk3AE;
    unsigned char unk3AF;
    unsigned char unk3B0;
    unsigned char deactivationPending;
    int IsActive();
    void SetOrientation(float* v);
    void SetFacingAngle(float angle);
};

// FUNCTION: 0x00699EB0
void CCObject::SetFacingAngle(float angle)
{
    __declspec(align(16)) float v[3];
    float s;
    float c;
    float rad = (float)(-angle * 0.017453279346227646);
    DAO_SinCos(rad, &c, &s);
    v[0] = c;
    v[1] = s;
    v[2] = 0.0f;
    SetOrientation(v);
}
