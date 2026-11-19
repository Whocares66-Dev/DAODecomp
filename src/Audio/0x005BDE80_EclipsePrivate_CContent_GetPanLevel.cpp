// Candidate for 0x005BDE80 EclipsePrivate::CContent::GetPanLevel. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EclipsePrivate {
class CContent {
public:
    int pad0[6];
    float panLevel;
    void GetPanLevel(float* panLevel);
};
}

// FUNCTION: 0x005BDE80
void EclipsePrivate::CContent::GetPanLevel(float* panLevel)
{
    *panLevel = this->panLevel;
}
