class Vector3;
class Quaternion;

class Vector3 {
public:
    float x, y, z;
    static float ToAngle(const Vector3& v);
    static float Elevation(const Vector3* v);
};

class Quaternion {
public:
    float x, y, z, w;
    Quaternion() {}
    Quaternion(const Quaternion& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    ~Quaternion() {}
    static float Pitch(Quaternion* q);
    static float Roll(Quaternion q);
    static Quaternion* FromYawPitchRoll(Quaternion* out, float yaw, float pitch, float roll);
};

class AnimModelLods {
public:
    int unk0;
    void* currentModel;
};

// object at currentModel-4
class LodPart {
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void GetOrientation(Quaternion* out);
};

// object at currentModel
class ModelObj {
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void SetRotation(Quaternion* q);
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    bool SetFacingFromDirection(Vector3* direction, bool useElevation);
};

// FUNCTION: 0x00A5CBE0
bool AnimBase::SetFacingFromDirection(Vector3* direction, bool useElevation)
{
    char* cur = (char*)modelLods->currentModel;
    if (cur != 0) {
        char* base = cur - 8;
        if (base != 0) {
            LodPart* part = (LodPart*)(base + 4);
            Quaternion q;
            part->GetOrientation(&q);
            float yaw = Vector3::ToAngle(*direction);
            float pitch = useElevation ? Vector3::Elevation(direction) : Quaternion::Pitch(&q);
            float roll = Quaternion::Roll(q);
            Quaternion out;
            ModelObj* m = (ModelObj*)(base + 8);
            m->SetRotation(Quaternion::FromYawPitchRoll(&out, yaw, pitch, roll));
            return true;
        }
    }
    return false;
}
