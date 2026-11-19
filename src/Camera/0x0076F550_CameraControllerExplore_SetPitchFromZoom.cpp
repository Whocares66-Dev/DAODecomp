class CameraRig {
public:
    void SetPitch(float pitch);
};

class CameraControllerBase {
public:
    virtual ~CameraControllerBase();
    float GetNormalizedZoom();
};

class CameraControllerExplore : public CameraControllerBase {
public:
    CameraRig* rig;
    int pad0[(0x94 - 0x08) / 4];
    float closePitchDegrees;
    static float s_tacticalPitchDegrees;
    void SetPitchFromZoom();
};

// FUNCTION: 0x0076F550
void CameraControllerExplore::SetPitchFromZoom()
{
    float z = GetNormalizedZoom();
    float pitch = (1.0f - z) * s_tacticalPitchDegrees + closePitchDegrees * z;
    rig->SetPitch(pitch * 0.017453279346227646);
}
