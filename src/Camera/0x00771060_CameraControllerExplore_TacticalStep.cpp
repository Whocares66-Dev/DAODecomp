#include <xmmintrin.h>
#include <math.h>

class CCObject;
namespace std { template<class T> class vector; }

struct PanInput { int x, y; unsigned char flag; };

struct Vector3 {
    float x, y, z;
    static Vector3* __cdecl Normalized(Vector3* out, const Vector3* v);
    static Vector3* __cdecl Cross(Vector3* out, const Vector3* a, const Vector3* b);
    static Vector3* __cdecl UnitZ();
};

__declspec(align(16)) struct Vector4f { float x, y, z, w; };

class Quaternion {
public:
    void GetYAxis(float* out);
};

class CameraRig {
public:
    char pad0[0x90];
    Quaternion orientation;
};

class Input {
public:
    static Input* Get();
    bool IsDown(const int& key);
};

class CameraControllerBase {
public:
    void ReadInput(float* a, float* b, float* c, float dt, unsigned* d, int* e, unsigned char* f);
};

class CameraControllerExplore : public CameraControllerBase {
public:
    int pad0;
    CameraRig* rig;
    char pad1[0x48 - 0x8];
    float zoomSetting;
    char pad2[0x64 - 0x4c];
    float zoomLeast;
    char pad3[0x110 - 0x68];
    Vector4f flatForward;
    Vector4f flatRight;
    char pad4[0x188 - 0x130];
    unsigned char focusEaseActive;

    void EaseTacticalHeight(float dt, std::vector<unsigned>* p3);
    void* GetFocusOffset(void* out);
    void EaseFocusBackToTarget(CCObject* target);
    bool PartyInView(CCObject* p2, std::vector<unsigned>* p3, int zero);
    void PullToParty(float dt, bool inView, std::vector<unsigned>* p3);
    void PlayerPan(float dt, PanInput* v, CCObject* p2, std::vector<unsigned>* p3);
    void KeepInView(CCObject* p2, std::vector<unsigned>* p3);
    void TacticalStep(float dt, CCObject* p2, std::vector<unsigned>* p3);
};

// FUNCTION: 0x00771060
void CameraControllerExplore::TacticalStep(float dt, CCObject* p2, std::vector<unsigned>* p3)
{
    Vector4f local;
    float local30;
    unsigned x;
    int y;
    EaseTacticalHeight(dt, p3);
    if (!focusEaseActive) {
        if (zoomSetting > zoomLeast) {
            float* q = (float*)GetFocusOffset(&local);
            float sq = q[1] * q[1] + q[0] * q[0] + q[2] * q[2];
            if (sq > 0.0f) {
                EaseFocusBackToTarget(p2);
            }
        } else {
            bool inView = PartyInView(p2, p3, 0);
            PullToParty(dt, inView, p3);
            if (inView) {
                rig->orientation.GetYAxis(&local.x);
                *(__m128*)&flatForward = *(__m128*)&local;
                flatForward.z = 0.0f;
                Vector3* n = Vector3::Normalized((Vector3*)&local, (Vector3*)&flatForward);
                *(__m128*)&flatForward = *(__m128*)n;
                Vector3* uz = Vector3::UnitZ();
                Vector3* c = Vector3::Cross((Vector3*)&local, (Vector3*)&flatForward, (Vector3*)uz);
                *(__m128*)&flatRight = *(__m128*)c;
                local30 = 65505.0f;
                x = 0; y = 0;
                unsigned char local31 = 0;
                ReadInput(&local30, &local30, &local30, dt, (unsigned*)&x, (int*)&y, &local31);
                bool d1 = Input::Get()->IsDown(0xe);
                bool d2 = Input::Get()->IsDown(0x10);
                if (!d1 && (d2 || local31)) {
                    PanInput* v = (PanInput*)&local;
                    v->x = x;
                    v->y = y;
                    v->flag = local31;
                    PlayerPan(dt, v, p2, p3);
                    return;
                }
                KeepInView(p2, p3);
            }
        }
    }
}
