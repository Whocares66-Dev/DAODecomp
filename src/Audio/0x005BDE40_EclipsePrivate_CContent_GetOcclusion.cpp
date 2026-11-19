// Candidate for 0x005BDE40 EclipsePrivate::CContent::GetOcclusion. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EclipsePrivate {
class CContent {
public:
    int pad0[4];
    float directOcclusion;
    float reverbOcclusion;
    void GetOcclusion(float* direct, float* reverb);
};
}

// FUNCTION: 0x005BDE40
void EclipsePrivate::CContent::GetOcclusion(float* direct, float* reverb)
{
    *direct = this->directOcclusion;
    *reverb = this->reverbOcclusion;
}
