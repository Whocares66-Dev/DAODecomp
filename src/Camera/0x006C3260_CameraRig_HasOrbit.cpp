// Candidate for 0x006C3260 CameraRig::HasOrbit. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraRig {
public:
    static bool __stdcall HasBehaviour(int a, int b);
    bool HasOrbit();
};

// FUNCTION: 0x006C3260
bool CameraRig::HasOrbit()
{
    return HasBehaviour(2, 0);
}
