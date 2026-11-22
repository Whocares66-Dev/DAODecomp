#include <xmmintrin.h>
// Candidate for 0x007B2430 GUI::GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage.

__declspec(align(16)) struct Vector3 {
    union { struct { float x, y, z, w; }; __m128 v; };
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

__declspec(align(16)) struct Quaternion {
    float x, y, z, w;
    static Quaternion* FromYawPitchRoll(Quaternion* out, float yaw, float pitch, float roll);
    static Quaternion* Multiply(Quaternion* out, const Quaternion* a, const Quaternion* b);
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
    Quaternion* FromAxisAngle(const float* axis, float angle);
    Quaternion* Conjugate(Quaternion* out);
    Vector3* GetXAxis(Vector3* out);
};

class CameraRig {
public:
    void SetPosition(float* pos, float duration, int ease);
    void SetOrientation(float* q, float duration, int ease);
};

class GameModeController {
public:
    char pad0[0x5c];
    CameraRig* cameraRig;
};

class ClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};
extern ClientExoApp* g_clientExoApp;


namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class PaperObserver {
public:
    virtual void vf0();
    virtual void vf04(Vector3* a, Quaternion* b);
};

namespace GUI {
class GUIPaperdoll {
public:
    static float s_cameraBlendExtraSeconds;
    char pad0[0x88];
    PaperObserver* field_0x88;
    char pad1[0x120 - 0x8c];
    Quaternion field_0x120;
    char pad2[0x140 - 0x130];
    int field_0x140;
    SmartData::Attribute field_0x144;
    char pad3[0x164 - 0x148];
    float field_0x164;
    char pad4[0x170 - 0x168];
    Vector3 field_0x170;
    Vector3 field_0x180;
    Vector3 field_0x190;
    Quaternion field_0x1A0;
    Quaternion field_0x1B0;
    int field_0x1C0;
    char pad6[0x1C8 - 0x1C4];
    float field_0x1C8;
    void SetOrientation(float* q);
    bool HandleMessage_RotatePaperdollCameraMessage(void* msg);
};
}

__forceinline void CopyQ(Quaternion* d, const Quaternion* s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

// FUNCTION: 0x007B2430
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage(void* msg)
{
    float* m = (float*)msg;
    if (field_0x1C0 != 0) {
        field_0x1C0 = 0;
        field_0x1C8 = (float)((double)s_cameraBlendExtraSeconds + 4.0);
        g_clientExoApp->gameModeController->cameraRig->SetPosition(&field_0x180.x, 0.0f, 0);
        g_clientExoApp->gameModeController->cameraRig->SetOrientation(&field_0x1B0.x, 0.0f, 0);
    }
    Quaternion local30;
    Quaternion local50;
    Quaternion local40;
    Quaternion* r = Quaternion::Multiply(&local50, &field_0x120, Quaternion::FromYawPitchRoll(&local40, -m[1], 0.0f, 0.0f));
    CopyQ(&field_0x120, r);
    SetOrientation(&field_0x120.x);
    if (field_0x144.Get() == 1) {
        float local54 = m[2];
        if (-60.0 > local54 + field_0x164) {
            local54 = (float)(-60.0 - field_0x164);
        } else if (10.0 < local54 + field_0x164) {
            local54 = (float)(10.0 - field_0x164);
        }
        field_0x164 = local54 + field_0x164;
        local54 = (float)(local54 * 0.017453279346227646);
        local40.FromAxisAngle(&Vector3::Normalized((Vector3*)&local30, field_0x1A0.GetXAxis((Vector3*)&local50))->x, local54);
        field_0x170.v = _mm_sub_ps(field_0x170.v, _mm_load_ps(&field_0x190.x));
        Vector3* rv = Quaternion::RotateVector((Vector3*)&local30, &local40, &field_0x170);
        _mm_store_ps(&field_0x170.x, _mm_load_ps(&rv->x));
        field_0x170.v = _mm_add_ps(_mm_load_ps(&field_0x190.x), _mm_load_ps(&field_0x170.x));
        Quaternion* mq = Quaternion::Multiply(&local30, &local40, &field_0x1A0);
        CopyQ(&field_0x1A0, mq);
        if (field_0x140 == 1) {
            g_clientExoApp->gameModeController->cameraRig->SetPosition(&field_0x170.x, 0.0f, 0);
            g_clientExoApp->gameModeController->cameraRig->SetOrientation(&field_0x1A0.x, 0.0f, 0);
            return true;
        }
        if (field_0x88 != 0) {
            CopyQ(&local50, &field_0x1A0);
            Quaternion tail2;
            Quaternion* t2 = Quaternion::FromYawPitchRoll(&local30, 0.0f, 90.0f, 0.0f);
            Quaternion* p = Quaternion::Multiply(&tail2, &local50, t2);
            CopyQ(&local50, p);
            Quaternion* c = local50.Conjugate(&tail2);
            CopyQ(&local50, c);
            field_0x88->vf04(&field_0x170, &local50);
        }
    }
    return true;
}


