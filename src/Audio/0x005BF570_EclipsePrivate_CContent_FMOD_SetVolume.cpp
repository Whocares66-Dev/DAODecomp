// Candidate for 0x005BF570 EclipsePrivate::CContent_FMOD::SetVolume. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x35];
    float unkD4;
    void SetVolume(float volume);
};
}

// FUNCTION: 0x005BF570
void EclipsePrivate::CContent_FMOD::SetVolume(float volume)
{
    unkD4 = volume;
}
