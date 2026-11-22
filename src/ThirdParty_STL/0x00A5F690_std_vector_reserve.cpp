#include <vector>
#include "Elem16.h"
#include "Math/Matrix4x4f.h"

// Vec4Vector::Reserve computes capacity in 16-byte Math::Vector4f elements.
// FUNCTION: 0x00A5F690 std::vector<Math::Vector4f>::reserve
template void std::vector<Math::Vector4f>::reserve(size_type);
