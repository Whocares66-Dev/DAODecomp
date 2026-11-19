namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() : x(0), y(0), z(0) {}
};
}

class CCArea;
class CCObject;

class MoveUpdateFrame {
public:
    MoveUpdateFrame();
    Math::Vector4f position;
    Math::Vector4f facing;
    Math::Vector4f groundNormal;
    int dtMs;
    CCArea* area;
    CCObject* targetObject;
};

// FUNCTION: 0x0069F750
MoveUpdateFrame::MoveUpdateFrame()
{
    area = 0;
    targetObject = 0;
}
