// Candidate for 0x005BDE90 EclipsePrivate::CContent::Set3DPanLevel. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EclipsePrivate {
class CContent {
public:
    int pad0[6];
    float panLevel;
    void Set3DPanLevel(float panLevel);
};
}

// FUNCTION: 0x005BDE90
void EclipsePrivate::CContent::Set3DPanLevel(float panLevel)
{
    this->panLevel = panLevel;
}
