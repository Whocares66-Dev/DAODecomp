// Candidate for 0x005C05E0 EclipsePrivate::CContent_FMOD::IsValid. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EclipsePrivate {
class CContent_FMOD {
public:
    bool HasEvent(bool flag);
    bool IsValid();
};
}

// FUNCTION: 0x005C05E0
bool EclipsePrivate::CContent_FMOD::IsValid()
{
    return HasEvent(false) ? true : false;
}
