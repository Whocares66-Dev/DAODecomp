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

// FUNCTION: 0x00A55E30
ClothParameters::ClothParameters() : d(0.0f) {
    Vector3& z = Vector3::Zero();
    v.x = z.x;
    v.y = z.y;
    v.z = z.z;
}
}
}
