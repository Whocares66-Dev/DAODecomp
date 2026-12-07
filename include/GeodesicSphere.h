#pragma once
// Drafted by tools/gen_headers.py for GeodesicSphere: verify and fix; every
// line is from what matched files prove. sizeof 0x8 (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <stddef.h>
#include <vector>

class GeodesicSphere
{
  public:
    unsigned int AddUniqueVertex(Vector3 *point); // 0x00A3CA10
    Vector3f *GetRandomVertex();                  // 0x00A3C9E0
    void SubdivideTriangle(unsigned int i0, unsigned int i1, unsigned int i2,
                           ECBase::ECDynArray<unsigned int> *outIndices); // 0x00A3CAF0
    GeodesicSphere(int levels);               // 0x00A3CD60
    ~GeodesicSphere();                        // 0x0053E370 (folded with
                                              // GraphicsStructures::Array<?>::~Array)

    Vector3f *vertices; // +0x0
    unsigned int count; // +0x4
};
typedef char GeodesicSphere_off_unk0[offsetof(GeodesicSphere, vertices) == 0x0 ? 1 : -1];
typedef char GeodesicSphere_off_count[offsetof(GeodesicSphere, count) == 0x4 ? 1 : -1];
typedef char GeodesicSphere_size[sizeof(GeodesicSphere) == 0x8 ? 1 : -1];
