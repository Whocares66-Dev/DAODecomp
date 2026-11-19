// Candidate for 0x00750F90 CCPlaceable::IsUsableNow. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// keeps its own CCPlaceable: C2065 'field_0x42C' : undeclared identifier
class CCPlaceable {
public:
    int pad0[0x42C / 4];
    unsigned char field_0x42C;
    unsigned char pad1[0x6CC - 0x42D];
    unsigned char stateAnimationPlaying;
    bool IsUsableNow();
};

// FUNCTION: 0x00750F90
bool CCPlaceable::IsUsableNow()
{
    return (stateAnimationPlaying == 0) & field_0x42C;
}
