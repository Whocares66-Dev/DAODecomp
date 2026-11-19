// Candidate for 0x006C2550 CameraRig::GetObjectFade. Check: python tools/daocheck.py <this file>

class CCObject {
public:
    float GetAppliedFade();
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int objectId);
};

extern CClientExoApp* g_clientExoApp;

class CameraRig {
public:
    float GetObjectFade(unsigned int objectId);
};

// FUNCTION: 0x006C2550
float CameraRig::GetObjectFade(unsigned int objectId)
{
    float fade = 1.0f;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        fade = obj->GetAppliedFade();
    }
    return fade;
}
