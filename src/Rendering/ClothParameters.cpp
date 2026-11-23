#include "../../include/GraphicsStructures/CSpeedTreeWind/ClothParameters.h"

// Preserve the shared zero vector and its function-local initialization guard.
struct GraphicsStructures::CSpeedTreeWind::Vector3 {
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    static Vector3& Zero() {
        static Vector3 s_vector;
        return s_vector;
    }
};

// FUNCTION: 0x00A55E30
GraphicsStructures::CSpeedTreeWind::ClothParameters::ClothParameters() {
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
    values[3] = 0.0f;
    values[4] = 0.0f;
    values[5] = 0.0f;
    values[6] = 0.0f;
    values[7] = 0.0f;
    values[8] = 0.0f;
    values[9] = 0.0f;
    Vector3& z = Vector3::Zero();
    direction.x = z.x;
    direction.y = z.y;
    direction.z = z.z;
}
