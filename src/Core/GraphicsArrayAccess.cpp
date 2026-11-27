#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/Splat.h"
#include "Math/Vector3.h"

// FUNCTION: 0x0053DD10
template <>
GraphicsStructures::Splat &
GraphicsStructures::Array<GraphicsStructures::Splat>::operator[](
    unsigned int index) {
  return data[index];
}

// FUNCTION: 0x0053DD20
template <>
Vector3 &GraphicsStructures::Array<Vector3>::operator[](unsigned int index) {
  return data[index];
}
