// Candidate for 0x006C3240 CameraRig::Initialize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraRig {
public:
    static bool __stdcall HasBehaviour(int a, int b);
    bool Initialize();
};

// FUNCTION: 0x00898F90
bool CameraRig::Initialize()
{
    return HasBehaviour(0, 0);
}
