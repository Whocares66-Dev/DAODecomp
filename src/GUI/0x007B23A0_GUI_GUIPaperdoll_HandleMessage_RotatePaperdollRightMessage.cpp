// Candidate for 0x007B23A0 GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage.

struct GraphicsDevice {
    char pad0[0x48];
    double f48;
};
extern GraphicsDevice* g_graphics;

struct Quaternion {
    float x, y, z, w;
    static Quaternion* FromYawPitchRoll(Quaternion* out, float yaw, float pitch, float roll);
    static Quaternion* Multiply(Quaternion* out, Quaternion* a, Quaternion* b);
};

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x11c];
    float unk11c;
    Quaternion q120;
    void SetOrientation(Quaternion* q);
    bool HandleMessage_RotatePaperdollRightMessage(void* msg);
};
}

// FUNCTION: 0x007B23A0
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage(void* msg)
{
    Quaternion qa;
    Quaternion qb;
    float a = (float)g_graphics->f48;
    Quaternion* quat = &q120;
    float yaw = (float)(-a * unk11c * 0.0010000000474974513);
    Quaternion* r = Quaternion::FromYawPitchRoll(&qa, yaw, 0.0f, 0.0f);
    Quaternion* p = Quaternion::Multiply(&qb, quat, r);
    quat->x = p->x;
    quat->y = p->y;
    quat->z = p->z;
    quat->w = p->w;
    SetOrientation(quat);
    return true;
}
