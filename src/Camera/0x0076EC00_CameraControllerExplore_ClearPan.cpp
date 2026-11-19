namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class CameraControllerExplore {
public:
    void ClearPan();
    int pad0[0xF0 / 4];
    Math::Vector4f dragPanOffset;
    Math::Vector4f panOffset;
};

// FUNCTION: 0x0076EC00
void CameraControllerExplore::ClearPan()
{
    panOffset.x = 0.0f;
    panOffset.y = 0.0f;
    panOffset.z = 0.0f;
    dragPanOffset.x = 0.0f;
    dragPanOffset.y = 0.0f;
    dragPanOffset.z = 0.0f;
}
