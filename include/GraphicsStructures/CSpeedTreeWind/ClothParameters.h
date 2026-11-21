#pragma once

namespace GraphicsStructures {
namespace CSpeedTreeWind {
struct Vector3 {
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    static Vector3& Zero() {
        static Vector3 s_vector;
        return s_vector;
    }
};

class ClothParameters {
public:
    Vector3 a, b, c;
    float d;
    float pad[2];
    struct V { float x, y, z; } v;
    ClothParameters();
};
}
}
