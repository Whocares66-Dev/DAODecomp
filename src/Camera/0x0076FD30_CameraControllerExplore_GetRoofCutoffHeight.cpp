// Candidate for 0x0076FD30 CameraControllerExplore::GetRoofCutoffHeight.

namespace Camera {
void* __cdecl GetCurrentAreaChunkManager();
}

class CameraControllerExplore {
public:
    float GetRoofCutoffHeight();
    char pad0[0x9D];
    unsigned char roomLevel;
};

// FUNCTION: 0x0076FD30
float CameraControllerExplore::GetRoofCutoffHeight()
{
    static const float s_roofCutoffHeights[3] = { 3.0f, 4.0f, 5.5f };
    float result = 5.5f;
    if (roomLevel != 0) {
        char* mgr = (char*)Camera::GetCurrentAreaChunkManager();
        if (mgr != 0) {
            unsigned int idx = *(unsigned int*)(mgr + 0x78);
            if (idx <= 2) {
                result = s_roofCutoffHeights[idx];
            }
        }
    }
    return result;
}
