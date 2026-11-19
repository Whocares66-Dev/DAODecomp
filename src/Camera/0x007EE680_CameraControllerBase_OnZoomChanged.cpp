// Candidate for 0x007EE680 CameraControllerBase::OnZoomChanged.

class TutorialControl {
public:
    void SendEvent(int eventId, void* scriptEvent);
};

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorial;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class CameraControllerBase {
public:
    virtual void OnTargetChanged(void* a, void* b) = 0;
    virtual void OnZoomChanged(float zoom);
    char pad0[0x26 - 4];
    unsigned char blocked;
    char pad1[0x28 - 0x27];
    float field_0x28;
    char pad2[0x48 - 0x2c];
    float zoomSetting;
    char pad3[0x64 - 0x4c];
    float zoomLeast;
    float zoomMost;
};

// FUNCTION: 0x007EE680
void CameraControllerBase::OnZoomChanged(float param_1) {
    float fVar1;
    CCModule* pCVar2;

    if (zoomSetting > zoomLeast) {
        fVar1 = zoomSetting;
    } else {
        fVar1 = zoomLeast;
    }
    if (fVar1 < zoomMost) {
        if (zoomSetting > zoomLeast) {
            fVar1 = zoomSetting;
        } else {
            fVar1 = zoomLeast;
        }
    } else {
        fVar1 = zoomMost;
    }
    zoomSetting = fVar1;
    field_0x28 = 0.0f;
    if (((zoomMost == fVar1) || (param_1 > 0.0f)) &&
        (pCVar2 = g_clientExoApp->GetModule(), pCVar2 != 0) &&
        (pCVar2 = g_clientExoApp->GetModule(), pCVar2->tutorial != 0)) {
        pCVar2 = g_clientExoApp->GetModule();
        pCVar2->tutorial->SendEvent(0x429, 0);
    }
    blocked = 0;
}
