#include "../../include/GraphicsStructures/StreamData.h"

// From src/Rendering/0x00599E90_GraphicsStructures_StreamData_StreamData.cpp
// FUNCTION: 0x00599E90
GraphicsStructures::StreamData::~StreamData() {}

// From src/Rendering/0x005B3FC0_GraphicsStructures_StreamData_StreamData.cpp
// FUNCTION: 0x005B3FC0
GraphicsStructures::StreamData::StreamData()
    : kind(0), semantic(-1), elementType(-1), indexType(-1), count(0), primitiveType(0),
      instance(0), looping(0), frequency(1) {
}
