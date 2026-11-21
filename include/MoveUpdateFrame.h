#pragma once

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
    Math::Vector4f position;  // +0x0 own, 1 files
    Math::Vector4f facing;  // +0x10 own, 1 files
    Math::Vector4f groundNormal;  // +0x20 own, 1 files
    int dtMs;  // +0x30 own, 1 files
    CCArea* area;  // +0x34 own, 1 files
    CCObject* targetObject;  // +0x38 own, 1 files
};
