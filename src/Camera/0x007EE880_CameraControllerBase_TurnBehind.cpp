class Vector3 {
public:
    float x;
    float y;
    float z;
    static float ToAngle(const Vector3& v);
};

class Angle {
public:
    static float Wrap(float angle, float lo, float hi);
};

class CameraRig {
public:
    void SetYaw(float value);
};

extern double DAT_00B10808;
extern float DAT_00AF2670;
extern double DAT_00AF14C0;

class CameraControllerBase {
public:
    virtual ~CameraControllerBase();
    CameraRig* rig;
    char pad0[0x20 - 8];
    static void* __stdcall FindCreature(unsigned int id);
    void TurnBehind(unsigned int id);
};

// FUNCTION: 0x007EE880
void CameraControllerBase::TurnBehind(unsigned int id)
{
    void* c = FindCreature(id);
    if (c != 0) {
        float yaw = Angle::Wrap((float)(Vector3::ToAngle(*(Vector3*)((char*)c + 0x130)) + DAT_00B10808), 0.0f, DAT_00AF2670);
        rig->SetYaw((float)(yaw * DAT_00AF14C0));
    }
}
