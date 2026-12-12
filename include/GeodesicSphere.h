#pragma once

#include "ECBase/ECDynArray.h"
#include "Math/Vector3f.h"

class GeodesicSphere
{
  public:
    unsigned int AddUniqueVertex(const Vector3f &point); // 0x00A3CA10
    Vector3f *GetRandomVertex();                         // 0x00A3C9E0
    void SubdivideTriangle(unsigned int i0, unsigned int i1, unsigned int i2,
                           ECBase::ECDynArray<unsigned int> *outIndices); // 0x00A3CAF0
    GeodesicSphere(int levels);                                           // 0x00A3CD60
    ~GeodesicSphere();                                                    // 0x0053E370 (folded)

    Vector3f *vertices; // +0x0
    unsigned int count; // +0x4
};
