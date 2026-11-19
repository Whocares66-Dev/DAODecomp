// Candidate for 0x006C3250 CameraRig::HasLookAt. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraRig {
public:
    void HasBehaviour(int a, int b);
    void HasLookAt();
};

// FUNCTION: 0x006C3250
void CameraRig::HasLookAt()
{
    HasBehaviour(3, 1);
}
