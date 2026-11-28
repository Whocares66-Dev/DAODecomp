#include "Math/Vector3Decl.h"

// The second executable copy owns a separate function-local zero vector.
// FUNCTION: 0x004D4F10
const Vector3 &Vector3::Zero()
{
    static Vector3 s_vector2(0.0f, 0.0f, 0.0f);
    return s_vector2;
}
