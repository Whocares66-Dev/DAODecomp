#include "Quaternion.h"  // verified class header (tools/adopt.py)
namespace std {
    struct wstring {
        int pad[7];
        wstring(const wchar_t* s);
        ~wstring();
    };
}

class AnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void PlayAnimationById(int row, float a, float b, float c, float d, void* e, bool f);
    virtual void vf5C();
    virtual void StopAnimationById(int row);
    bool HasAnimationById(int row, std::wstring* name);
    int GetNodeLengthById(int row);
};

struct PartConfig {
    int centreRow;
    int upRow;
    int downRow;
    char pad0[0x24 - 0xC];
    float minSpeed;
    float maxSpeed;
};

extern double g_secondsPerAnimationFrame;

// Retain scalar construction of the original by-value quaternion argument.
struct QuaternionArgument : Quaternion {
    QuaternionArgument(const Quaternion& q) {
        x = q.x;
        y = q.y;
        z = q.z;
        w = q.w;
    }
};

class PartLookAtController {
public:
    virtual ~PartLookAtController();
    PartConfig* settings;
    float speedMultiplier;
    float minSpeed;
    float maxSpeed;
    float speed;
    AnimBase* host;
    bool hasClips;
    float sweepLength;
    Quaternion rotation;
    float lastCentre;
    float lastUp;
    float lastDown;
    float lastTime;
    void StartClips();
    void Update(float dt, QuaternionArgument q, bool forceApply);
};

// FUNCTION: 0x007F5A20
void PartLookAtController::StartClips()
{
    host->StopAnimationById(settings->centreRow);
    host->StopAnimationById(settings->upRow);
    host->StopAnimationById(settings->downRow);
    {
        std::wstring name(L"");
        hasClips = host->HasAnimationById(settings->centreRow, &name);
    }
    if (hasClips) {
        int len = host->GetNodeLengthById(settings->centreRow);
        sweepLength = len * 0.0010000000474974513 - g_secondsPerAnimationFrame;
        host->PlayAnimationById(settings->centreRow, 0.0, 0.0, 1.0, -1.0f, 0, true);
        host->PlayAnimationById(settings->upRow, 0.0, 0.0, 0.0, -1.0f, 0, true);
        host->PlayAnimationById(settings->downRow, 0.0, 0.0, 0.0, -1.0f, 0, true);
        Update(0.0, rotation, true);
    }
}
