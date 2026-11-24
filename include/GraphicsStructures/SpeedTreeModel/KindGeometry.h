#pragma once
#include <windows.h>
#include "Map.h"
#include "FixedArray.h"
namespace CSpeedTreeRT { struct SGeometry {
    SGeometry(); ~SGeometry(); char _Bytes[0x198];
}; }
namespace GraphicsStructures { namespace SpeedTreeModel {
class KindGeometry {
public:
    KindGeometry(); ~KindGeometry();
    void* vertexElements;
    unsigned int vertexSize;
    unsigned int vertexCount;
    Map<int, int> elementKinds;
    FixedArray<unsigned int> indices;
    CSpeedTreeRT::SGeometry sdkGeometry;
};
} }
