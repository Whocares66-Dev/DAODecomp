// Candidate for 0x005BF580 EclipsePrivate::CContent_FMOD::SetPitchOffset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x36];
    float unkD8;
    void SetPitchOffset(float offset);
};
}

// FUNCTION: 0x005BF580
void EclipsePrivate::CContent_FMOD::SetPitchOffset(float offset)
{
    unkD8 = offset;
}
