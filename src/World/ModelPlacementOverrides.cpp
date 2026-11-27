#include "EC/ModelPlacementOverrides.h"

// From
// src/World/0x0054E770_EC_ModelPlacementOverrides_ModelPlacementOverrides.cpp
namespace EC {
// FUNCTION: 0x0054E770
ModelPlacementOverrides::ModelPlacementOverrides(Math::VectorUA4f v)
    : parameters(), value(&v) {}
} // namespace EC

// From
// src/World/0x005CED70_EC_ModelPlacementOverrides_ModelPlacementOverrides_constEC_ModelPlacementOverrid.cpp
namespace EC {
// FUNCTION: 0x005CED70
ModelPlacementOverrides::ModelPlacementOverrides(
    const ModelPlacementOverrides &other)
    : parameters(other.parameters) {}
} // namespace EC
