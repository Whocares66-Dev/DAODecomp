// Candidate for 0x006C3240 CameraRig::IsPositionBlending. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraRig {
public:
    static bool __stdcall HasBehaviour(int a, int b);
    bool IsPositionBlending();
};

// FUNCTION: 0x004323B0
bool CameraRig::IsPositionBlending()
{
    return HasBehaviour(0, 0);
}
