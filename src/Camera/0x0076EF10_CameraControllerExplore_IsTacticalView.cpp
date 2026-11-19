// Candidate for 0x0076EF10 CameraControllerExplore::IsTacticalView. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerExplore {
public:
    bool IsTacticalView();
    int pad0[0x90 / 4];
    int tacticalViewFlag;
};

// FUNCTION: 0x0076EF10
bool CameraControllerExplore::IsTacticalView()
{
    return tacticalViewFlag != 0;
}
