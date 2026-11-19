// Candidate for 0x0076EF50 CameraControllerExplore::IsTacticalCamera. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerExplore {
public:
    bool IsTacticalCamera();
    int pad0[0x90 / 4];
    int tacticalViewFlag;
};

// FUNCTION: 0x0076EF50
bool CameraControllerExplore::IsTacticalCamera()
{
    return tacticalViewFlag == 1;
}
