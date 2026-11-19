namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

void* operator_new(unsigned int size);

namespace Pathfinding {
struct Path {
    char pad0[0x84];
    Math::Vector4f* barredPosition;
    Math::Vector4f* GetBarredPosition();
};
}

// FUNCTION: 0x00A476B0
Math::Vector4f* Pathfinding::Path::GetBarredPosition()
{
    if (barredPosition == 0)
        barredPosition = new Math::Vector4f();
    return barredPosition;
}
