#include <vector>
#include "Elem16.h"
#include "Math/Matrix4x4f.h"

// The fill helper called by this push_back takes Math::Vector4f elements.
// FUNCTION: 0x0087EBD0 std::vector<Math::Vector4f>::push_back
template void std::vector<Math::Vector4f>::push_back(const Math::Vector4f&);
