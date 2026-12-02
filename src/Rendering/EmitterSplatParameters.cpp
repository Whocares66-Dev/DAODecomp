#include "GraphicsStructures/AgeMapKey.h"
#include <vector>

// This unit calls the folded AgeMapKey-vector cleanup out of line.
template <> void std::vector<GraphicsStructures::AgeMapKey>::_Tidy() throw();

#include "GraphicsStructures/EmitterSplatParameters.h"

// Emit the callable copy of the destructor, which also inlines into its owners.
#pragma inline_depth(0)
// FUNCTION: 0x00561960 GraphicsStructures::EmitterSplatParameters::~EmitterSplatParameters
void DestroyEmitterSplatParameters(GraphicsStructures::EmitterSplatParameters *parameters)
{
    parameters->~EmitterSplatParameters();
}
#pragma inline_depth()
