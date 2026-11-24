// FUNCTION: 0x00461FD0
#include "Math/Vector4f.h"
const Math::Vector4f* __cdecl Math::Vector4f::UnitW() {
    static Math::Vector4f s_vector(0.0f, 0.0f, 0.0f, 1.0f);
    return &s_vector;
}
