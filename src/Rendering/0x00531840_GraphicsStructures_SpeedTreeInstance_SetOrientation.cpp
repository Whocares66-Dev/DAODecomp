namespace Quaternion {
float Yaw(void* q);
}

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[0x18];
    float yaw;
    void SetOrientation(void* quaternion);
    void UpdateRenderTransform();
    void UpdateYawVector();
};
}

// FUNCTION: 0x00531840
void GraphicsStructures::SpeedTreeInstance::SetOrientation(void* quaternion)
{
    yaw = (float)(Quaternion::Yaw(quaternion) * 0.017453279346227646);
    UpdateRenderTransform();
    UpdateYawVector();
}
