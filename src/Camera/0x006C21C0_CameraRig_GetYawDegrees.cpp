class Quaternion { public: float x, y, z, w; static float Yaw(Quaternion* q); };
struct Angle { static float Wrap(float angle, float lo, float hi); };
extern float DAT_00AF14D0;
extern float DAT_00B10810;
extern double DAT_00AF0E50;
extern double g_cameraYawOffsetDegrees;
class CameraRig {
public:
    unsigned char trailing;
    char pad0[0x1b];
    float yaw;
    char pad1[0x70];
    Quaternion orientation;
    float GetYawDegrees();
};
// FUNCTION: 0x006C21C0
float CameraRig::GetYawDegrees()
{
    if (trailing) return Quaternion::Yaw(&orientation);
    return Angle::Wrap(yaw * 57.29582595825195f - 270.0f, -180.0f, 180.0f);
}
