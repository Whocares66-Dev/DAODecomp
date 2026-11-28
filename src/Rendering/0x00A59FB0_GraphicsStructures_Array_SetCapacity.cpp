#include "GraphicsStructures/Array.h"
#include "Math/PointUA4f.h"

// FUNCTION: 0x00A59FB0
template <> void GraphicsStructures::Array<Math::PointUA4f>::SetCapacity(unsigned int n)
{
    Math::PointUA4f *old = data;
    capacity = n;
    data = new Math::PointUA4f[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        float *d = &data[i].x;
        float *s = &old[i].x;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }
    if (old != 0)
    {
        delete[] old;
    }
}
