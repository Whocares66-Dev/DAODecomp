namespace ECBase {
template <class T>
class ECDynArray {
public:
    ~ECDynArray();
};
}

class CameraRig {
public:
    void SetCollisionMode(int mode, bool clearPullIn);
};

class CameraControllerBase {
public:
    CameraRig* rig;
    int targetId;
    virtual void ResetBehind();
};

class CameraControllerExplore : public CameraControllerBase {
public:
    virtual void ResetBehind();
    void SetPitchFromZoom();
    void ClearPan();
    void UpdateRoofFade(bool immediate);
    void* CollectActivePartyMembers();
    void EaseTacticalHeight(float height, void* out);
    int pad1[(0x90 - 0x0C) / 4];
    int tacticalViewFlag;
};

// FUNCTION: 0x00770FF0
void CameraControllerExplore::ResetBehind()
{
    int local[4];
    CameraControllerBase::ResetBehind();
    SetPitchFromZoom();
    ClearPan();
    rig->SetCollisionMode(0, true);
    UpdateRoofFade(true);
    if (tacticalViewFlag == 1) {
        ((CameraControllerExplore*)local)->CollectActivePartyMembers();
        EaseTacticalHeight(65505.0f, local);
        ((ECBase::ECDynArray<void*>*)local)->~ECDynArray();
    }
}
