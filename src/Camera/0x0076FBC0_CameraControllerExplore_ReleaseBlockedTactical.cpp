class CameraControllerExplore {
public:
    void ReleaseBlockedTactical();
    bool IsTacticalViewClear(bool wide);
    char pad0[0x48];
    float zoomSetting;
    char pad1[0x64 - 0x4C];
    float zoomLeast;
    char pad2[0x9E - 0x68];
    unsigned char tacticalBlocked;
};

// FUNCTION: 0x0076FBC0
void CameraControllerExplore::ReleaseBlockedTactical()
{
    if (tacticalBlocked != 0) {
        if (IsTacticalViewClear(true)) {
            float z = zoomLeast;
            tacticalBlocked = 0;
            zoomSetting = z;
        }
    }
}
